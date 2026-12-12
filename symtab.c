#include "symtab.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

static Symbol symtab[256];
static int sym_count = 0;

static FileEntry filetab[32];
static int file_count = 0;

static ScreenEntry screentab[32];
static int screen_count = 0;

static char proc_using_vars[32][64];
static int proc_using_count = 0;

static Cond88Entry cond88tab[128];
static int cond88_count = 0;

void to_c_name(const char *src, char *dest) {
    int i;
    for (i = 0; src[i] != '\0' && i < 63; i++) {
        dest[i] = (src[i] == '-') ? '_' : tolower((unsigned char)src[i]);
    }
    dest[i] = '\0';
}

void add_symbol(const char *name, VarType type, int len, int scale, int is_edited, int has_dot, int is_signed, const char *pic_pattern) {
    if (sym_count >= 256) {
        fprintf(stderr, "Fout: Symbol table is vol\n");
        exit(1);
    }
    if (find_symbol(name) != NULL) {
        fprintf(stderr, "Fout: Variabele '%s' is al gedeclareerd\n", name);
        exit(1);
    }

    strncpy(symtab[sym_count].cobol_name, name, 63);
    symtab[sym_count].cobol_name[63] = '\0';

    to_c_name(name, symtab[sym_count].c_name);

    symtab[sym_count].type = type;
    symtab[sym_count].length = len;
    symtab[sym_count].scale = scale;
    symtab[sym_count].is_edited = is_edited;
    symtab[sym_count].has_dot = has_dot;
    symtab[sym_count].is_signed = is_signed;
    symtab[sym_count].sign_separate = 0;
    symtab[sym_count].occurs = 0;
    symtab[sym_count].is_linkage = 0;

    if (pic_pattern != NULL) {
        strncpy(symtab[sym_count].pic_pattern, pic_pattern, 63);
        symtab[sym_count].pic_pattern[63] = '\0';
    } else {
        symtab[sym_count].pic_pattern[0] = '\0';
    }

    symtab[sym_count].parent_record[0] = '\0';
    symtab[sym_count].is_group = 0;
    symtab[sym_count].redefines_var[0] = '\0';
    symtab[sym_count].redefines_offset = 0;
    symtab[sym_count].index_var[0] = '\0';

    sym_count++;
}

Symbol* find_symbol(const char *name) {
    for (int i = 0; i < sym_count; i++) {
        if (strcasecmp(symtab[i].cobol_name, name) == 0) {
            return &symtab[i];
        }
    }
    return NULL;
}

long long pow10_int(int exp) {
    long long res = 1;
    for (int i = 0; i < exp; i++) res *= 10;
    return res;
}

void set_symbol_occurs(const char *name, int count) {
    Symbol *s = find_symbol(name);
    if (s) s->occurs = count;
}

void format_var_ref(const char *var_name, const char *idx_var, int idx_num, char *out_buf) {
    Symbol *s = find_symbol(var_name);
    if (!s) {
        snprintf(out_buf, 128, "%.127s", var_name);
        return;
    }

    char idx_part[72] = "";
    if (idx_var && idx_var[0] != '\0') {
        Symbol *idx_s = find_symbol(idx_var);
        char idx_expr[64];
        if (idx_s) {
            snprintf(idx_expr, sizeof(idx_expr), "%s%s", idx_s->is_linkage ? "*" : "", idx_s->c_name);
        } else {
            snprintf(idx_expr, sizeof(idx_expr), "%s", idx_var);
        }
        snprintf(idx_part, sizeof(idx_part), "[(%.58s) - 1]", idx_expr);
    } else if (idx_num > 0) {
        snprintf(idx_part, sizeof(idx_part), "[%d]", idx_num - 1);
    }

    /* Controleer of een ouder-groep een OCCURS heeft (bijv. 05 REGEL OCCURS 10 -> 10 VELD) */
    if (s->occurs == 0 && s->parent_record[0] != '\0') {
        Symbol *p = find_symbol(s->parent_record);
        if (p && p->occurs > 0) {
            char leaf_c[64];
            to_c_name(s->cobol_name, leaf_c);
            snprintf(out_buf, 128, "%.60s%.32s.%.32s", p->c_name, idx_part, leaf_c);
            return;
        }
    }

    if (idx_part[0] != '\0') {
        snprintf(out_buf, 128, "%.60s%.64s", s->c_name, idx_part);
    } else {
        if (s->type == TYPE_NUM && s->is_linkage) {
            snprintf(out_buf, 128, "(*%s)", s->c_name);
        } else {
            snprintf(out_buf, 128, "%s", s->c_name);
        }
    }
}

void add_file(const char *file_name, const char *filename_str, int is_var) {
    if (file_count >= 32) {
        fprintf(stderr, "Fout: Te veel bestanden gedeclareerd\n");
        exit(1);
    }
    strncpy(filetab[file_count].file_name, file_name, 63);
    filetab[file_count].file_name[63] = '\0';

    char clean_name[64];
    to_c_name(file_name, clean_name);
    snprintf(filetab[file_count].c_fp_name, 64, "fp_%.60s", clean_name);

    strncpy(filetab[file_count].filename_str, filename_str, 255);
    filetab[file_count].filename_str[255] = '\0';
    filetab[file_count].record_var[0] = '\0';

    filetab[file_count].is_indexed = 0;
    filetab[file_count].access_mode = 0;
    filetab[file_count].key_name[0] = '\0';
    filetab[file_count].alt_key_count = 0;
    filetab[file_count].status_name[0] = '\0';
    filetab[file_count].filename_is_var = is_var;

    file_count++;
}

void set_file_record(const char *file_name, const char *record_var) {
    FileEntry *f = find_file(file_name);
    if (!f) {
        fprintf(stderr, "Fout: FD voor onbekend bestand '%s'\n", file_name);
        exit(1);
    }
    strncpy(f->record_var, record_var, 63);
    f->record_var[63] = '\0';
}

FileEntry* find_file(const char *file_name) {
    for (int i = 0; i < file_count; i++) {
        if (strcasecmp(filetab[i].file_name, file_name) == 0) {
            return &filetab[i];
        }
    }
    return NULL;
}

FileEntry* find_file_by_record(const char *record_var) {
    for (int i = 0; i < file_count; i++) {
        if (strcasecmp(filetab[i].record_var, record_var) == 0) {
            return &filetab[i];
        }
    }
    return NULL;
}

void set_symbol_parent(const char *child_name, const char *parent_name) {
    Symbol *child = find_symbol(child_name);
    Symbol *parent = find_symbol(parent_name);
    if (child && parent) {
        strncpy(child->parent_record, parent->cobol_name, 63);
        child->parent_record[63] = '\0';
        parent->is_group = 1;

        char c_c[64];
        to_c_name(child->cobol_name, c_c);
        snprintf(child->c_name, 64, "%.31s.%.31s", parent->c_name, c_c);
    }
}

int get_record_fields(const char *record_name, Symbol **out_fields, int max_fields) {
    int count = 0;
    for (int i = 0; i < sym_count; i++) {
        if (strcasecmp(symtab[i].parent_record, record_name) == 0) {
            if (count < max_fields) {
                out_fields[count++] = &symtab[i];
            }
        }
    }
    return count;
}

void set_file_indexed(const char *file_name, int access_mode, const char *key_name, const char *status_name) {
    FileEntry *f = find_file(file_name);
    if (!f) return;

    char clean_name[64];
    to_c_name(file_name, clean_name);
    snprintf(f->c_fp_name, 64, "bt_%.60s", clean_name);

    f->is_indexed = 1;
    f->access_mode = access_mode;
    strncpy(f->key_name, key_name, 63);
    f->key_name[63] = '\0';
    strncpy(f->status_name, status_name, 63);
    f->status_name[63] = '\0';
}

int get_file_count(void) { return file_count; }
FileEntry* get_file_by_index(int idx) { return &filetab[idx]; }

void add_screen(const char *screen_name) {
    if (screen_count >= 32) {
        fprintf(stderr, "Fout: Te veel schermen gedeclareerd\n");
        exit(1);
    }
    strncpy(screentab[screen_count].screen_name, screen_name, 63);
    screentab[screen_count].screen_name[63] = '\0';

    char clean[64];
    to_c_name(screen_name, clean);
    snprintf(screentab[screen_count].c_name, 64, "scr_%.59s", clean);

    screentab[screen_count].blank_screen = 0;
    screentab[screen_count].item_count = 0;
    screen_count++;
}

ScreenEntry* find_screen(const char *screen_name) {
    for (int i = 0; i < screen_count; i++) {
        if (strcasecmp(screentab[i].screen_name, screen_name) == 0) {
            return &screentab[i];
        }
    }
    return NULL;
}

void set_symbol_linkage(const char *name) {
    Symbol *s = find_symbol(name);
    if (s) s->is_linkage = 1;
}

void add_proc_using(const char *var_name) {
    if (proc_using_count >= 32) {
        fprintf(stderr, "Fout: Te veel USING parameters\n");
        exit(1);
    }
    strncpy(proc_using_vars[proc_using_count], var_name, 63);
    proc_using_vars[proc_using_count][63] = '\0';
    proc_using_count++;
}

int get_proc_using_count(void) { return proc_using_count; }

Symbol* get_proc_using_symbol(int idx) {
    return find_symbol(proc_using_vars[idx]);
}

void add_cond88(const char *cond_name, const char *parent_var, int is_num, int num_val, const char *str_val) {
    if (cond88_count >= 128) {
        fprintf(stderr, "Fout: Te veel 88-level conditienamen\n");
        exit(1);
    }
    strncpy(cond88tab[cond88_count].cond_name, cond_name, 63);
    cond88tab[cond88_count].cond_name[63] = '\0';

    strncpy(cond88tab[cond88_count].parent_var, parent_var, 63);
    cond88tab[cond88_count].parent_var[63] = '\0';

    cond88tab[cond88_count].is_num = is_num;
    cond88tab[cond88_count].num_val = num_val;
    if (str_val) {
        strncpy(cond88tab[cond88_count].str_val, str_val, 127);
        cond88tab[cond88_count].str_val[127] = '\0';
    } else {
        cond88tab[cond88_count].str_val[0] = '\0';
    }
    cond88_count++;
}

Cond88Entry* find_cond88(const char *cond_name) {
    for (int i = 0; i < cond88_count; i++) {
        if (strcasecmp(cond88tab[i].cond_name, cond_name) == 0) {
            return &cond88tab[i];
        }
    }
    return NULL;
}

void set_symbol_redefines(const char *name, const char *target_name) {
    Symbol *s = find_symbol(name);
    if (s && target_name) {
        strncpy(s->redefines_var, target_name, 63);
        s->redefines_var[63] = '\0';
    }
}

/* Geeft de oorspronkelijke hoofdvariabele terug (volgt eventuele ketens) */
const char* get_redefine_root(const char *name) {
    Symbol *s = find_symbol(name);
    if (!s) return NULL;
    if (s->parent_record[0] != '\0') {
        s = find_symbol(s->parent_record);
    }
    while (s && s->redefines_var[0] != '\0') {
        s = find_symbol(s->redefines_var);
    }
    return s ? s->cobol_name : NULL;
}

/* Zoekt een eventueel groepsrecord dat 'root_name' herdefinieert */
int get_redefine_group(const char *root_name, char *out_group_name, size_t max_len) {
    for (int i = 0; i < sym_count; i++) {
        if (symtab[i].is_group && strcasecmp(symtab[i].redefines_var, root_name) == 0) {
            snprintf(out_group_name, max_len, "%s", symtab[i].cobol_name);
            return 1;
        }
    }
    return 0;
}

void set_symbol_index_var(const char *name, const char *idx_name) {
    Symbol *s = find_symbol(name);
    if (s && idx_name) {
        strncpy(s->index_var, idx_name, 63);
        s->index_var[63] = '\0';
    }
}

void add_file_alt_key(const char *file_name, const char *key_name, int allow_duplicates) {
    FileEntry *f = find_file(file_name);
    if (!f || f->alt_key_count >= MAX_FILE_ALT_KEYS) return;
    int idx = f->alt_key_count++;
    strncpy(f->alt_keys[idx].key_name, key_name, 63);
    f->alt_keys[idx].key_name[63] = '\0';
    f->alt_keys[idx].allow_duplicates = allow_duplicates;
}

int find_file_alt_key_index(FileEntry *f, const char *key_name) {
    if (!f || !key_name || key_name[0] == '\0') return -1;
    for (int i = 0; i < f->alt_key_count; i++) {
        if (strcasecmp(f->alt_keys[i].key_name, key_name) == 0) {
            return i;
        }
    }
    return -1;
}
