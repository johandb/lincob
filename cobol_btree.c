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
    memset(f, 0, sizeof(CobolBTreeFile));
    f->file_status = status;
    f->active_key_idx = -1;
    strncpy(f->filename, filename, sizeof(f->filename) - 1);
    strncpy(f->open_mode, mode, sizeof(f->open_mode) - 1);

    f->max_leaf_keys = (PAGE_SIZE - NODE_HEADER_SIZE) / (key_len + rec_len);
    f->max_internal_keys = (PAGE_SIZE - NODE_HEADER_SIZE - 8) / (key_len + 8);

    if (strcmp(mode, "w") == 0) {
        f->fp = NULL;
    } else if (strcmp(mode, "r") == 0) {
        f->fp = fopen(filename, "rb");
        if (!f->fp) {
            set_status(f, "35");
            return;
        }
    } else {
        f->fp = fopen(filename, "r+b");
    }

    if (!f->fp) {
        f->fp = fopen(filename, "w+b");
        if (!f->fp) {
            set_status(f, "30");
            return;
        }
        alloc_page(f->fp);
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

        if (f->hdr.key_len != key_len || f->hdr.rec_len != rec_len || f->hdr.key_offset != key_off) {
            fprintf(stderr, "Fout: Bestand '%s' heeft een andere recordindeling.\n", filename);
            fclose(f->fp);
            f->fp = NULL;
            set_status(f, "39");
            return;
        }
    }

    f->cur_leaf_offset = f->hdr.first_leaf_offset;
    f->cur_key_index = 0;
    set_status(f, "00");
}

void cob_bt_add_alt_key(CobolBTreeFile *f, uint32_t key_off, uint32_t key_len,
                        uint32_t key_type, bool allow_duplicates) {
    if (!f->fp || f->num_alt_keys >= MAX_ALT_KEYS) return;

    int idx = f->num_alt_keys;
    AltKeyDef *ak = &f->alt_keys[idx];
    ak->key_offset = key_off;
    ak->key_len = key_len;
    ak->key_type = key_type;
    ak->allow_duplicates = allow_duplicates;
    ak->idx_bt = calloc(1, sizeof(CobolBTreeFile));

    char idx_filename[272];
    snprintf(idx_filename, sizeof(idx_filename), "%s.idx%d", f->filename, idx);

    uint32_t idx_klen = allow_duplicates ? (key_len + f->hdr.key_len) : key_len;
    uint32_t idx_rlen = f->hdr.key_len;

    /* Record-buffer bevat [samengestelde sleutel (idx_klen)] + [primaire sleutel (idx_rlen)] */
    cob_bt_open(ak->idx_bt, idx_filename, f->open_mode, 0, idx_klen, idx_klen + idx_rlen, COB_KEY_STR, ak->status);
    if (memcmp(ak->status, "00", 2) != 0) {
        free(ak->idx_bt);
        ak->idx_bt = NULL;
        set_status(f, ak->status);
        return;
    }
    f->num_alt_keys++;
}

static void build_alt_entry(const CobolBTreeFile *f, const AltKeyDef *ak,
                            const char *record, char *out_buf) {
    uint32_t klen = ak->key_len;
    uint32_t pklen = f->hdr.key_len;

    memcpy(out_buf, record + ak->key_offset, klen);
    if (ak->allow_duplicates) {
        memcpy(out_buf + klen, record + f->hdr.key_offset, pklen);
        memcpy(out_buf + klen + pklen, record + f->hdr.key_offset, pklen);
    } else {
        memcpy(out_buf + klen, record + f->hdr.key_offset, pklen);
    }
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

static void write_single_bt(CobolBTreeFile *f, const char *record) {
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
    set_status(f, duplicate ? "22" : "00");
}

static void delete_single_bt(CobolBTreeFile *f, const char *record) {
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
                        memmove(entry, leaf_entry_ptr(page, i + 1, klen, rlen), (n - i - 1) * entry_sz);
                    }
                    memset(leaf_entry_ptr(page, n - 1, klen, rlen), 0, entry_sz);
                    node_set_num_keys(page, n - 1);
                    write_page(f->fp, curr, page);
                    if (f->cur_leaf_offset == curr && f->cur_key_index > i) f->cur_key_index--;
                    set_status(f, "00");
                    return;
                }
                if (cmp < 0) break;
            }
            set_status(f, "23");
            return;
        } else {
            uint16_t pos = 0;
            while (pos < n && compare_keys(f, key, internal_key_ptr(page, pos, klen)) >= 0) pos++;
            curr = internal_get_child(page, pos, klen);
        }
    }
    set_status(f, "23");
}

void cob_bt_write(CobolBTreeFile *f, const char *record) {
    for (int i = 0; i < f->num_alt_keys; i++) {
        AltKeyDef *ak = &f->alt_keys[i];
        if (!ak->allow_duplicates && ak->idx_bt) {
            char *chk_buf = malloc(ak->idx_bt->hdr.rec_len);
            memcpy(chk_buf, record + ak->key_offset, ak->key_len);
            cob_bt_read_random(ak->idx_bt, chk_buf);
            free(chk_buf);
            if (memcmp(ak->status, "00", 2) == 0) {
                set_status(f, "22");
                return;
            }
        }
    }

    write_single_bt(f, record);
    if (memcmp(f->file_status, "00", 2) != 0) return;

    for (int i = 0; i < f->num_alt_keys; i++) {
        AltKeyDef *ak = &f->alt_keys[i];
        if (ak->idx_bt) {
            char *idx_rec = malloc(ak->idx_bt->hdr.rec_len + f->hdr.key_len);
            build_alt_entry(f, ak, record, idx_rec);
            write_single_bt(ak->idx_bt, idx_rec);
            free(idx_rec);
        }
    }
}

void cob_bt_read_random(CobolBTreeFile *f, char *record) {
    f->active_key_idx = -1;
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
            while (pos < n && compare_keys(f, key, internal_key_ptr(page, pos, klen)) >= 0) pos++;
            curr = internal_get_child(page, pos, klen);
        }
    }
    set_status(f, "23");
}

void cob_bt_read_random_alt(CobolBTreeFile *f, char *record, int alt_idx) {
    if (alt_idx < 0 || alt_idx >= f->num_alt_keys || !f->alt_keys[alt_idx].idx_bt) {
        set_status(f, "23");
        return;
    }
    cob_bt_start_alt(f, record, COB_START_EQ, alt_idx);
    if (memcmp(f->file_status, "00", 2) == 0) cob_bt_read_next(f, record);
}

void cob_bt_read_next(CobolBTreeFile *f, char *record) {
    if (f->active_key_idx >= 0 && f->active_key_idx < f->num_alt_keys) {
        AltKeyDef *ak = &f->alt_keys[f->active_key_idx];
        char *idx_buf = malloc(ak->idx_bt->hdr.rec_len);
        cob_bt_read_next(ak->idx_bt, idx_buf);
        if (memcmp(ak->status, "00", 2) == 0) {
            int saved_idx = f->active_key_idx;
            memcpy(record + f->hdr.key_offset, idx_buf + ak->idx_bt->hdr.key_len, f->hdr.key_len);
            cob_bt_read_random(f, record);
            f->active_key_idx = saved_idx;
        } else {
            set_status(f, ak->status);
        }
        free(idx_buf);
        return;
    }
    if (f->last_dir == -1) step_forward(f, NULL);
    if (step_forward(f, record)) { f->last_dir = 1; set_status(f, "00"); }
    else { f->last_dir = 0; set_status(f, "10"); }
}

void cob_bt_read_previous(CobolBTreeFile *f, char *record) {
    if (f->active_key_idx >= 0 && f->active_key_idx < f->num_alt_keys) {
        AltKeyDef *ak = &f->alt_keys[f->active_key_idx];
        char *idx_buf = malloc(ak->idx_bt->hdr.rec_len);
        cob_bt_read_previous(ak->idx_bt, idx_buf);
        if (memcmp(ak->status, "00", 2) == 0) {
            int saved_idx = f->active_key_idx;
            memcpy(record + f->hdr.key_offset, idx_buf + ak->idx_bt->hdr.key_len, f->hdr.key_len);
            cob_bt_read_random(f, record);
            f->active_key_idx = saved_idx;
        } else {
            set_status(f, ak->status);
        }
        free(idx_buf);
        return;
    }
    if (f->last_dir == 1) step_backward(f, NULL);
    if (step_backward(f, record)) { f->last_dir = -1; set_status(f, "00"); }
    else { f->last_dir = 0; set_status(f, "10"); }
}

void cob_bt_start(CobolBTreeFile *f, const char *record, int op) {
    f->active_key_idx = -1;
    const char *key = record + f->hdr.key_offset;
    uint64_t curr = f->hdr.root_offset;
    uint8_t page[PAGE_SIZE];
    uint32_t klen = f->hdr.key_len;
    uint32_t rlen = f->hdr.rec_len;

    while (curr != 0) {
        read_page(f->fp, curr, page);
        uint16_t n = node_num_keys(page);

        if (node_is_leaf(page)) {
            if (op == COB_START_LT || op == COB_START_LE) {
                for (int i = (int)n - 1; i >= 0; i--) {
                    uint8_t *entry = leaf_entry_ptr(page, (uint16_t)i, klen, rlen);
                    int cmp = compare_keys(f, entry, key);
                    if ((op == COB_START_LT) ? (cmp < 0) : (cmp <= 0)) {
                        f->cur_leaf_offset = curr;
                        f->cur_key_index = (uint16_t)(i + 1);
                        set_status(f, "00");
                        return;
                    }
                }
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

            for (uint16_t i = 0; i < n; i++) {
                uint8_t *entry = leaf_entry_ptr(page, i, klen, rlen);
                int cmp = compare_keys(f, entry, key);
                if ((op == COB_START_EQ && cmp == 0) ||
                    (op == COB_START_GT && cmp > 0) ||
                    (op == COB_START_GE && cmp >= 0)) {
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
                while (pos < n && compare_keys(f, key, internal_key_ptr(page, pos, klen)) > 0) pos++;
            } else {
                while (pos < n && compare_keys(f, key, internal_key_ptr(page, pos, klen)) >= 0) pos++;
            }
            curr = internal_get_child(page, pos, klen);
        }
    }
    set_status(f, "23");
}

void cob_bt_start_alt(CobolBTreeFile *f, const char *record, int op, int alt_idx) {
    if (alt_idx < 0 || alt_idx >= f->num_alt_keys || !f->alt_keys[alt_idx].idx_bt) {
        set_status(f, "23");
        return;
    }

    AltKeyDef *ak = &f->alt_keys[alt_idx];
    uint32_t klen = ak->key_len;
    uint32_t pklen = f->hdr.key_len;
    char *search_rec = calloc(1, ak->idx_bt->hdr.rec_len + pklen);

    memcpy(search_rec, record + ak->key_offset, klen);
    int effective_op = op;

    if (ak->allow_duplicates) {
        if (op == COB_START_EQ) {
            memset(search_rec + klen, 0x00, pklen);
            effective_op = COB_START_GE;
        } else if (op == COB_START_GT || op == COB_START_LE) {
            memset(search_rec + klen, 0xFF, pklen);
        } else {
            memset(search_rec + klen, 0x00, pklen);
        }
    }

    cob_bt_start(ak->idx_bt, search_rec, effective_op);

    if (ak->allow_duplicates && op == COB_START_EQ && memcmp(ak->status, "00", 2) == 0) {
        uint8_t page[PAGE_SIZE];
        read_page(ak->idx_bt->fp, ak->idx_bt->cur_leaf_offset, page);
        uint8_t *entry = leaf_entry_ptr(page, ak->idx_bt->cur_key_index,
                                        ak->idx_bt->hdr.key_len, ak->idx_bt->hdr.rec_len);
        if (memcmp(entry, record + ak->key_offset, klen) != 0) {
            set_status(f, "23");
            free(search_rec);
            return;
        }
    }

    free(search_rec);
    f->active_key_idx = alt_idx;
    set_status(f, ak->status);
}

void cob_bt_rewrite(CobolBTreeFile *f, const char *record) {
    char *old_rec = malloc(f->hdr.rec_len);
    memcpy(old_rec, record, f->hdr.rec_len);
    int saved_active = f->active_key_idx;

    cob_bt_read_random(f, old_rec);
    if (memcmp(f->file_status, "00", 2) != 0) {
        f->active_key_idx = saved_active;
        free(old_rec);
        return;
    }

    const char *key = record + f->hdr.key_offset;
    uint64_t curr = f->hdr.root_offset;
    uint8_t page[PAGE_SIZE];
    uint32_t klen = f->hdr.key_len;
    uint32_t rlen = f->hdr.rec_len;
    bool updated = false;

    while (curr != 0 && !updated) {
        read_page(f->fp, curr, page);
        uint16_t n = node_num_keys(page);
        if (node_is_leaf(page)) {
            for (uint16_t i = 0; i < n; i++) {
                uint8_t *entry = leaf_entry_ptr(page, i, klen, rlen);
                int cmp = compare_keys(f, key, entry);
                if (cmp == 0) {
                    memcpy(entry + klen, record, rlen);
                    write_page(f->fp, curr, page);
                    updated = true;
                    break;
                }
                if (cmp < 0) break;
            }
            break;
        } else {
            uint16_t pos = 0;
            while (pos < n && compare_keys(f, key, internal_key_ptr(page, pos, klen)) >= 0) pos++;
            curr = internal_get_child(page, pos, klen);
        }
    }

    if (!updated) {
        f->active_key_idx = saved_active;
        free(old_rec);
        set_status(f, "23");
        return;
    }

    for (int i = 0; i < f->num_alt_keys; i++) {
        AltKeyDef *ak = &f->alt_keys[i];
        if (ak->idx_bt) {
            size_t sz = ak->idx_bt->hdr.rec_len + f->hdr.key_len;
            char *old_entry = malloc(sz);
            char *new_entry = malloc(sz);
            build_alt_entry(f, ak, old_rec, old_entry);
            build_alt_entry(f, ak, record, new_entry);

            if (memcmp(old_entry, new_entry, ak->idx_bt->hdr.key_len) != 0) {
                delete_single_bt(ak->idx_bt, old_entry);
                write_single_bt(ak->idx_bt, new_entry);
            }
            free(old_entry);
            free(new_entry);
        }
    }

    f->active_key_idx = saved_active;
    free(old_rec);
    set_status(f, "00");
}

void cob_bt_delete(CobolBTreeFile *f, const char *record) {
    char *old_rec = malloc(f->hdr.rec_len);
    memcpy(old_rec, record, f->hdr.rec_len);
    int saved_active = f->active_key_idx;

    cob_bt_read_random(f, old_rec);
    if (memcmp(f->file_status, "00", 2) != 0) {
        f->active_key_idx = saved_active;
        free(old_rec);
        return;
    }

    for (int i = 0; i < f->num_alt_keys; i++) {
        AltKeyDef *ak = &f->alt_keys[i];
        if (ak->idx_bt) {
            char *old_entry = malloc(ak->idx_bt->hdr.rec_len + f->hdr.key_len);
            build_alt_entry(f, ak, old_rec, old_entry);
            delete_single_bt(ak->idx_bt, old_entry);
            free(old_entry);
        }
    }

    delete_single_bt(f, old_rec);
    f->active_key_idx = saved_active;
    free(old_rec);
}

void cob_bt_close(CobolBTreeFile *f) {
    for (int i = 0; i < f->num_alt_keys; i++) {
        if (f->alt_keys[i].idx_bt) {
            cob_bt_close(f->alt_keys[i].idx_bt);
            free(f->alt_keys[i].idx_bt);
            f->alt_keys[i].idx_bt = NULL;
        }
    }
    f->num_alt_keys = 0;
    if (f->fp) {
        fclose(f->fp);
        f->fp = NULL;
    }
    set_status(f, "00");
}
