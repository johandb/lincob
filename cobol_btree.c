#include "cobol_btree.h"
#include <stdlib.h>
#include <string.h>

static void set_status(CobolBTreeFile *f, const char *s) {
    if (f->file_status) memcpy(f->file_status, s, 2);
}

static void read_page(FILE *fp, uint64_t offset, uint8_t *buf) {
    fseek(fp, offset, SEEK_SET);
    size_t r = fread(buf, 1, PAGE_SIZE, fp);
    if (r < PAGE_SIZE) {
        memset(buf + r, 0, PAGE_SIZE - r);
    }
}

static void write_page(FILE *fp, uint64_t offset, const uint8_t *buf) {
    fseek(fp, offset, SEEK_SET);
    fwrite(buf, 1, PAGE_SIZE, fp);
    fflush(fp);
}

static uint64_t alloc_page(FILE *fp) {
    fseek(fp, 0, SEEK_END);
    uint64_t offset = (uint64_t)ftell(fp);
    uint8_t zero[PAGE_SIZE] = {0};
    fwrite(zero, 1, PAGE_SIZE, fp);
    return offset;
}

static void save_header(CobolBTreeFile *f) {
    uint8_t buf[PAGE_SIZE] = {0};
    memcpy(buf, &f->hdr, sizeof(BTreeHeader));
    write_page(f->fp, 0, buf);
}

static bool node_is_leaf(const uint8_t *p) { return p[0] != 0; }
static void node_set_leaf(uint8_t *p, bool leaf) { p[0] = leaf ? 1 : 0; }

static uint16_t node_num_keys(const uint8_t *p) {
    uint16_t n;
    memcpy(&n, p + 2, 2);
    return n;
}
static void node_set_num_keys(uint8_t *p, uint16_t n) {
    memcpy(p + 2, &n, 2);
}

static uint64_t node_next_leaf(const uint8_t *p) {
    uint64_t nxt;
    memcpy(&nxt, p + 8, 8);
    return nxt;
}
static void node_set_next_leaf(uint8_t *p, uint64_t nxt) {
    memcpy(p + 8, &nxt, 8);
}

static uint64_t node_prev_leaf(const uint8_t *p) {
    uint64_t prv;
    memcpy(&prv, p + 16, 8);
    return prv;
}
static void node_set_prev_leaf(uint8_t *p, uint64_t prv) {
    memcpy(p + 16, &prv, 8);
}

static uint8_t* leaf_entry_ptr(uint8_t *p, uint16_t idx, uint32_t klen, uint32_t rlen) {
    return p + NODE_HEADER_SIZE + idx * (klen + rlen);
}

static uint64_t internal_get_child(const uint8_t *p, uint16_t idx, uint32_t klen) {
    uint64_t child;
    size_t off = NODE_HEADER_SIZE + idx * (8 + klen);
    memcpy(&child, p + off, 8);
    return child;
}

static void internal_set_child(uint8_t *p, uint16_t idx, uint32_t klen, uint64_t child) {
    size_t off = NODE_HEADER_SIZE + idx * (8 + klen);
    memcpy(p + off, &child, 8);
}

static uint8_t* internal_key_ptr(uint8_t *p, uint16_t idx, uint32_t klen) {
    return p + NODE_HEADER_SIZE + 8 + idx * (8 + klen);
}

static int compare_keys(const CobolBTreeFile *f, const void *a, const void *b) {
    if (f->hdr.key_type == COB_KEY_NUM && f->hdr.key_len == sizeof(long long)) {
        long long va, vb;
        memcpy(&va, a, sizeof(long long));
        memcpy(&vb, b, sizeof(long long));
        if (va < vb) return -1;
        if (va > vb) return 1;
        return 0;
    }
    return memcmp(a, b, f->hdr.key_len);
}

void cob_bt_open(CobolBTreeFile *f, const char *filename, const char *mode,
                 uint32_t key_off, uint32_t key_len, uint32_t rec_len,
                 uint32_t key_type, char *status) {
    f->file_status = status;
    f->max_leaf_keys = (PAGE_SIZE - NODE_HEADER_SIZE) / (key_len + rec_len);
    f->max_internal_keys = (PAGE_SIZE - NODE_HEADER_SIZE - 8) / (key_len + 8);

    if (strcmp(mode, "w") == 0) {
        f->fp = NULL; /* OPEN OUTPUT: altijd nieuw leeg bestand */
    } else if (strcmp(mode, "r") == 0) {
        f->fp = fopen(filename, "rb"); /* OPEN INPUT: alleen lezen */
        if (!f->fp) {
            set_status(f, "35");
            return;
        }
    } else {
        f->fp = fopen(filename, "r+b"); /* OPEN I-O: open bestaand of maak nieuw */
    }

    if (!f->fp) {
        f->fp = fopen(filename, "w+b");
        if (!f->fp) {
            set_status(f, "30");
            return;
        }

        alloc_page(f->fp); /* Pagina 0 voor header */
        uint64_t root_off = alloc_page(f->fp);

        f->hdr.root_offset = root_off;
        f->hdr.first_leaf_offset = root_off;
        f->hdr.key_offset = key_off;
        f->hdr.key_len = key_len;
        f->hdr.rec_len = rec_len;
        f->hdr.key_type = key_type;
        save_header(f);

        uint8_t root[PAGE_SIZE] = {0};
        node_set_leaf(root, true);
        write_page(f->fp, root_off, root);
    } else {
        uint8_t buf[PAGE_SIZE];
        read_page(f->fp, 0, buf);
        memcpy(&f->hdr, buf, sizeof(BTreeHeader));

        /* Controleer of het bestaande bestand bij dit COBOL-record past */
        if (f->hdr.key_len != key_len || f->hdr.rec_len != rec_len || f->hdr.key_offset != key_off) {
            fprintf(stderr, "Fout: Bestand '%s' heeft een andere recordindeling (verwacht key=%u/rec=%u, bestand heeft key=%u/rec=%u).\n",
                    filename, key_len, rec_len, f->hdr.key_len, f->hdr.rec_len);
            fclose(f->fp);
            f->fp = NULL;
            set_status(f, "39"); /* Standaard COBOL File Status 39: Conflict in bestandsattributen */
            return;
        }
    }

    f->cur_leaf_offset = f->hdr.first_leaf_offset;
    f->cur_key_index = 0;
    set_status(f, "00");
}

static bool step_forward(CobolBTreeFile *f, char *record) {
    uint8_t page[PAGE_SIZE];
    while (f->cur_leaf_offset != 0) {
        read_page(f->fp, f->cur_leaf_offset, page);
        uint16_t n = node_num_keys(page);

        if (f->cur_key_index < n) {
            if (record) {
                uint8_t *entry = leaf_entry_ptr(page, f->cur_key_index, f->hdr.key_len, f->hdr.rec_len);
                memcpy(record, entry + f->hdr.key_len, f->hdr.rec_len);
            }
            f->cur_key_index++;
            return true;
        } else {
            f->cur_leaf_offset = node_next_leaf(page);
            f->cur_key_index = 0;
        }
    }
    return false;
}

static bool step_backward(CobolBTreeFile *f, char *record) {
    uint8_t page[PAGE_SIZE];
    while (f->cur_leaf_offset != 0) {
        read_page(f->fp, f->cur_leaf_offset, page);

        if (f->cur_key_index > 0) {
            f->cur_key_index--;
            if (record) {
                uint8_t *entry = leaf_entry_ptr(page, f->cur_key_index, f->hdr.key_len, f->hdr.rec_len);
                memcpy(record, entry + f->hdr.key_len, f->hdr.rec_len);
            }
            return true;
        } else {
            uint64_t prv = node_prev_leaf(page);
            if (prv == 0) {
                f->cur_leaf_offset = 0;
                break;
            }
            f->cur_leaf_offset = prv;
            read_page(f->fp, prv, page);
            f->cur_key_index = node_num_keys(page);
        }
    }
    return false;
}

static bool insert_recursive(CobolBTreeFile *f, uint64_t node_off, const char *key, const char *record,
                             uint8_t *up_key, uint64_t *right_child, bool *duplicate) {
    uint8_t page[PAGE_SIZE];
    read_page(f->fp, node_off, page);
    uint16_t n = node_num_keys(page);
    uint32_t klen = f->hdr.key_len;
    uint32_t rlen = f->hdr.rec_len;

    if (node_is_leaf(page)) {
        uint16_t pos = 0;
        while (pos < n) {
            uint8_t *entry = leaf_entry_ptr(page, pos, klen, rlen);
            int cmp = compare_keys(f, key, entry);
            if (cmp == 0) {
                *duplicate = true;
                return false;
            }
            if (cmp < 0) break;
            pos++;
        }

        size_t entry_sz = klen + rlen;
        uint8_t *temp = malloc((n + 1) * entry_sz);
        memcpy(temp, page + NODE_HEADER_SIZE, pos * entry_sz);
        memcpy(temp + pos * entry_sz, key, klen);
        memcpy(temp + pos * entry_sz + klen, record, rlen);
        memcpy(temp + (pos + 1) * entry_sz, page + NODE_HEADER_SIZE + pos * entry_sz, (n - pos) * entry_sz);
        n++;

        if (n <= f->max_leaf_keys) {
            node_set_num_keys(page, n);
            memcpy(page + NODE_HEADER_SIZE, temp, n * entry_sz);
            write_page(f->fp, node_off, page);
            free(temp);
            return false;
        }

        uint16_t split = n / 2;
        uint64_t new_leaf_off = alloc_page(f->fp);
        uint8_t new_page[PAGE_SIZE] = {0};
        node_set_leaf(new_page, true);

        node_set_num_keys(page, split);
        memcpy(page + NODE_HEADER_SIZE, temp, split * entry_sz);

        node_set_num_keys(new_page, n - split);
        memcpy(new_page + NODE_HEADER_SIZE, temp + split * entry_sz, (n - split) * entry_sz);

        uint64_t old_next = node_next_leaf(page);
        node_set_next_leaf(new_page, old_next);
        node_set_prev_leaf(new_page, node_off);
        node_set_next_leaf(page, new_leaf_off);

        write_page(f->fp, node_off, page);
        write_page(f->fp, new_leaf_off, new_page);

        if (old_next != 0) {
            uint8_t next_p[PAGE_SIZE];
            read_page(f->fp, old_next, next_p);
            node_set_prev_leaf(next_p, new_leaf_off);
            write_page(f->fp, old_next, next_p);
        }

        memcpy(up_key, temp + split * entry_sz, klen);
        *right_child = new_leaf_off;
        free(temp);
        return true;
    } else {
        uint16_t pos = 0;
        while (pos < n && compare_keys(f, key, internal_key_ptr(page, pos, klen)) >= 0) {
            pos++;
        }
        uint64_t child_off = internal_get_child(page, pos, klen);

        uint8_t *child_up_key = malloc(klen);
        uint64_t child_right = 0;
        if (!insert_recursive(f, child_off, key, record, child_up_key, &child_right, duplicate)) {
            free(child_up_key);
            return false;
        }

        size_t pair_sz = klen + 8;
        uint8_t *temp = malloc(8 + (n + 1) * pair_sz);
        memcpy(temp, page + NODE_HEADER_SIZE, 8 + pos * pair_sz);
        memcpy(temp + 8 + pos * pair_sz, child_up_key, klen);
        memcpy(temp + 8 + pos * pair_sz + klen, &child_right, 8);
        memcpy(temp + 8 + (pos + 1) * pair_sz, page + NODE_HEADER_SIZE + 8 + pos * pair_sz, (n - pos) * pair_sz);
        free(child_up_key);
        n++;

        if (n <= f->max_internal_keys) {
            node_set_num_keys(page, n);
            memcpy(page + NODE_HEADER_SIZE, temp, 8 + n * pair_sz);
            write_page(f->fp, node_off, page);
            free(temp);
            return false;
        }

        uint16_t split = n / 2;
        uint64_t new_int_off = alloc_page(f->fp);
        uint8_t new_page[PAGE_SIZE] = {0};
        node_set_leaf(new_page, false);

        node_set_num_keys(page, split);
        memcpy(page + NODE_HEADER_SIZE, temp, 8 + split * pair_sz);

        memcpy(up_key, temp + 8 + split * pair_sz, klen);

        uint16_t right_keys = n - split - 1;
        node_set_num_keys(new_page, right_keys);
        memcpy(new_page + NODE_HEADER_SIZE, temp + 8 + split * pair_sz + klen, 8 + right_keys * pair_sz);

        write_page(f->fp, node_off, page);
        write_page(f->fp, new_int_off, new_page);
        *right_child = new_int_off;
        free(temp);
        return true;
    }
}

void cob_bt_write(CobolBTreeFile *f, const char *record) {
    const char *key = record + f->hdr.key_offset;
    uint8_t *up_key = malloc(f->hdr.key_len);
    uint64_t right_child = 0;
    bool duplicate = false;

    if (insert_recursive(f, f->hdr.root_offset, key, record, up_key, &right_child, &duplicate)) {
        uint64_t new_root_off = alloc_page(f->fp);
        uint8_t new_root[PAGE_SIZE] = {0};
        node_set_leaf(new_root, false);
        node_set_num_keys(new_root, 1);

        internal_set_child(new_root, 0, f->hdr.key_len, f->hdr.root_offset);
        memcpy(internal_key_ptr(new_root, 0, f->hdr.key_len), up_key, f->hdr.key_len);
        internal_set_child(new_root, 1, f->hdr.key_len, right_child);

        write_page(f->fp, new_root_off, new_root);
        f->hdr.root_offset = new_root_off;
        save_header(f);
    }

    free(up_key);
    if (duplicate) set_status(f, "22");
    else set_status(f, "00");
}

void cob_bt_read_random(CobolBTreeFile *f, char *record) {
    const char *key = record + f->hdr.key_offset;
    uint64_t curr = f->hdr.root_offset;
    uint8_t page[PAGE_SIZE];
    uint32_t klen = f->hdr.key_len;
    uint32_t rlen = f->hdr.rec_len;

    while (curr != 0) {
        read_page(f->fp, curr, page);
        uint16_t n = node_num_keys(page);

        if (node_is_leaf(page)) {
            for (uint16_t i = 0; i < n; i++) {
                uint8_t *entry = leaf_entry_ptr(page, i, klen, rlen);
                int cmp = compare_keys(f, key, entry);
                if (cmp == 0) {
                    memcpy(record, entry + klen, rlen);
                    set_status(f, "00");
                    return;
                }
                if (cmp < 0) break;
            }
            set_status(f, "23");
            return;
        } else {
            uint16_t pos = 0;
            while (pos < n && compare_keys(f, key, internal_key_ptr(page, pos, klen)) >= 0) {
                pos++;
            }
            curr = internal_get_child(page, pos, klen);
        }
    }
    set_status(f, "23");
}

void cob_bt_read_next(CobolBTreeFile *f, char *record) {
    if (f->last_dir == -1) {
        step_forward(f, NULL); /* Sla het laatst gelezen PREVIOUS-record over */
    }
    if (step_forward(f, record)) {
        f->last_dir = 1;
        set_status(f, "00");
    } else {
        f->last_dir = 0;
        set_status(f, "10");
    }
}

void cob_bt_read_previous(CobolBTreeFile *f, char *record) {
    if (f->last_dir == 1) {
        step_backward(f, NULL); /* Sla het laatst gelezen NEXT-record over */
    }
    if (step_backward(f, record)) {
        f->last_dir = -1;
        set_status(f, "00");
    } else {
        f->last_dir = 0;
        set_status(f, "10");
    }
}

void cob_bt_start(CobolBTreeFile *f, const char *record, int op) {
    const char *key = record + f->hdr.key_offset;
    uint64_t curr = f->hdr.root_offset;
    uint8_t page[PAGE_SIZE];
    uint32_t klen = f->hdr.key_len;
    uint32_t rlen = f->hdr.rec_len;

    while (curr != 0) {
        read_page(f->fp, curr, page);
        uint16_t n = node_num_keys(page);

        if (node_is_leaf(page)) {
            /* Achterwaarts zoeken: vind de grootste sleutel die < of <= key is */
            if (op == COB_START_LT || op == COB_START_LE) {
                for (int i = (int)n - 1; i >= 0; i--) {
                    uint8_t *entry = leaf_entry_ptr(page, (uint16_t)i, klen, rlen);
                    int cmp = compare_keys(f, entry, key);
                    bool match = (op == COB_START_LT) ? (cmp < 0) : (cmp <= 0);
                    if (match) {
                        f->cur_leaf_offset = curr;
                        f->cur_key_index = (uint16_t)(i + 1);
                        set_status(f, "00");
                        return;
                    }
                }
                /* Niet in deze leaf; loop terug via prev_leaf en sla lege pagina's over */
                uint64_t prv = node_prev_leaf(page);
                while (prv != 0) {
                    uint8_t prev_p[PAGE_SIZE];
                    read_page(f->fp, prv, prev_p);
                    uint16_t pn = node_num_keys(prev_p);
                    if (pn > 0) {
                        f->cur_leaf_offset = prv;
                        f->cur_key_index = pn;
                        set_status(f, "00");
                        return;
                    }
                    prv = node_prev_leaf(prev_p);
                }
                set_status(f, "23");
                return;
            }

            /* Voorwaarts zoeken: =, >, >= */
            for (uint16_t i = 0; i < n; i++) {
                uint8_t *entry = leaf_entry_ptr(page, i, klen, rlen);
                int cmp = compare_keys(f, entry, key);

                bool match = false;
                if (op == COB_START_EQ && cmp == 0) match = true;
                else if (op == COB_START_GT && cmp > 0) match = true;
                else if (op == COB_START_GE && cmp >= 0) match = true;

                if (match) {
                    f->cur_leaf_offset = curr;
                    f->cur_key_index = i;
                    set_status(f, "00");
                    return;
                }
            }
            if (op == COB_START_GT || op == COB_START_GE) {
                uint64_t nxt = node_next_leaf(page);
                while (nxt != 0) {
                    uint8_t next_p[PAGE_SIZE];
                    read_page(f->fp, nxt, next_p);
                    if (node_num_keys(next_p) > 0) {
                        f->cur_leaf_offset = nxt;
                        f->cur_key_index = 0;
                        set_status(f, "00");
                        return;
                    }
                    nxt = node_next_leaf(next_p);
                }
            }
            set_status(f, "23");
            return;
        } else {
            uint16_t pos = 0;
            if (op == COB_START_LT || op == COB_START_LE) {
                /* Bij < of <= mag de gezochte sleutel ook in de linker-subboom liggen als key == separator */
                while (pos < n && compare_keys(f, key, internal_key_ptr(page, pos, klen)) > 0) {
                    pos++;
                }
            } else {
                while (pos < n && compare_keys(f, key, internal_key_ptr(page, pos, klen)) >= 0) {
                    pos++;
                }
            }
            curr = internal_get_child(page, pos, klen);
        }
    }
    set_status(f, "23");
}

void cob_bt_rewrite(CobolBTreeFile *f, const char *record) {
    const char *key = record + f->hdr.key_offset;
    uint64_t curr = f->hdr.root_offset;
    uint8_t page[PAGE_SIZE];
    uint32_t klen = f->hdr.key_len;
    uint32_t rlen = f->hdr.rec_len;

    while (curr != 0) {
        read_page(f->fp, curr, page);
        uint16_t n = node_num_keys(page);

        if (node_is_leaf(page)) {
            for (uint16_t i = 0; i < n; i++) {
                uint8_t *entry = leaf_entry_ptr(page, i, klen, rlen);
                int cmp = compare_keys(f, key, entry);
                if (cmp == 0) {
                    memcpy(entry + klen, record, rlen);
                    write_page(f->fp, curr, page);
                    set_status(f, "00");
                    return;
                }
                if (cmp < 0) break;
            }
            set_status(f, "23");
            return;
        } else {
            uint16_t pos = 0;
            while (pos < n && compare_keys(f, key, internal_key_ptr(page, pos, klen)) >= 0) {
                pos++;
            }
            curr = internal_get_child(page, pos, klen);
        }
    }
    set_status(f, "23");
}

void cob_bt_delete(CobolBTreeFile *f, const char *record) {
    const char *key = record + f->hdr.key_offset;
    uint64_t curr = f->hdr.root_offset;
    uint8_t page[PAGE_SIZE];
    uint32_t klen = f->hdr.key_len;
    uint32_t rlen = f->hdr.rec_len;
    size_t entry_sz = klen + rlen;

    while (curr != 0) {
        read_page(f->fp, curr, page);
        uint16_t n = node_num_keys(page);

        if (node_is_leaf(page)) {
            for (uint16_t i = 0; i < n; i++) {
                uint8_t *entry = leaf_entry_ptr(page, i, klen, rlen);
                int cmp = compare_keys(f, key, entry);

                if (cmp == 0) {
                    if (i + 1 < n) {
                        uint8_t *next_entry = leaf_entry_ptr(page, i + 1, klen, rlen);
                        memmove(entry, next_entry, (n - i - 1) * entry_sz);
                    }
                    memset(leaf_entry_ptr(page, n - 1, klen, rlen), 0, entry_sz);
                    node_set_num_keys(page, n - 1);
                    write_page(f->fp, curr, page);

                    if (f->cur_leaf_offset == curr && f->cur_key_index > i) {
                        f->cur_key_index--;
                    }

                    set_status(f, "00");
                    return;
                }
                if (cmp < 0) break;
            }
            set_status(f, "23");
            return;
        } else {
            uint16_t pos = 0;
            while (pos < n && compare_keys(f, key, internal_key_ptr(page, pos, klen)) >= 0) {
                pos++;
            }
            curr = internal_get_child(page, pos, klen);
        }
    }
    set_status(f, "23");
}

void cob_bt_close(CobolBTreeFile *f) {
    if (f->fp) {
        fclose(f->fp);
        f->fp = NULL;
    }
    set_status(f, "00");
}
