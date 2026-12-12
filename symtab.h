#ifndef SYMTAB_H
#define SYMTAB_H

#include <stddef.h>

#define MAX_FILE_ALT_KEYS 8

typedef enum { 
    TYPE_NUM, 
    TYPE_STR 
} VarType;

typedef struct {
    char cobol_name[64];
    char c_name[64];
    VarType type;
    int length;
    int scale;                 /* Aantal cijfers achter V of . */
    int is_edited;             /* 1 als het een Z-veld is, anders 0 */
    int has_dot;               /* 1 als er een echte '.' in het PIC-patroon staat */
    char pic_pattern[64];      /* Het originele PIC-patroon (bijv. "Z(4)9.99") */
    char parent_record[64];    /* Leeg voor normale vars, naam van 01-record voor 05-velden */
    int is_group;              /* 1 als het een 01-groepsrecord is, anders 0 */
    int is_signed;             /* 1 als PIC begint met S (bijv. S9(4)V99), anders 0 */
    int sign_separate;         /* 0 = geen, 1 = LEADING SEPARATE, 2 = TRAILING SEPARATE */
    int occurs;                /* 0 = gewone variabele, > 0 = array grootte */
    int is_linkage;            /* 1 als variabele uit LINKAGE SECTION komt */
    char redefines_var[64];    /* Naam van de variabele die herdefinieerd wordt (of leeg) */
    int redefines_offset;      /* Byte-offset binnen de hoofdvariabele */
    char index_var[64];        /* Naam van INDEXED BY variabele (of leeg) */
} Symbol;

typedef struct {
    char key_name[64];
    int allow_duplicates;
} FileAltKey;

typedef struct {
    char file_name[64];
    int filename_is_var; 
    char c_fp_name[64];     /* Bij LINE SEQUENTIAL: fp_..., bij INDEXED: bt_... */
    char filename_str[256];
    char record_var[64];
    int is_indexed;         /* 1 = INDEXED, 0 = LINE SEQUENTIAL */
    int access_mode;        /* 0 = SEQUENTIAL, 1 = RANDOM, 2 = DYNAMIC */
    char key_name[64];      /* Naam van RECORD KEY veld */
    char status_name[64];   /* Naam van FILE STATUS variabele (of leeg) */
    int alt_key_count;
    FileAltKey alt_keys[MAX_FILE_ALT_KEYS];
} FileEntry;

typedef struct {
    char screen_name[64];
    char c_name[64];
    int blank_screen;
    int item_count;
} ScreenEntry;

typedef struct {
    char cond_name[64];
    char parent_var[64];
    int is_num;             /* 1 = getal, 0 = string */
    int num_val;
    char str_val[128];      /* Inclusief aanhalingstekens, bijv. "\"J\"" */
} Cond88Entry;

void add_file(const char *file_name, const char *filename_str, int is_var);
void set_file_record(const char *file_name, const char *record_var);
FileEntry* find_file(const char *file_name);
FileEntry* find_file_by_record(const char *record_var);
void set_symbol_parent(const char *child_name, const char *parent_name);
int get_record_fields(const char *record_name, Symbol **out_fields, int max_fields);

void set_file_indexed(const char *file_name, int access_mode, const char *key_name, const char *status_name);
int get_file_count(void);
FileEntry* get_file_by_index(int idx);

void add_file_alt_key(const char *file_name, const char *key_name, int allow_duplicates);
int find_file_alt_key_index(FileEntry *f, const char *key_name);

void to_c_name(const char *src, char *dest);
void add_symbol(const char *name, VarType type, int len, int scale, int is_edited, int has_dot, int is_signed, const char *pic_pattern);
Symbol* find_symbol(const char *name);
long long pow10_int(int exp);

void set_symbol_occurs(const char *name, int count);
void format_var_ref(const char *var_name, const char *idx_var, int idx_num, char *out_buf);

void add_screen(const char *screen_name);
ScreenEntry* find_screen(const char *screen_name);

void set_symbol_linkage(const char *name);
void add_proc_using(const char *var_name);
int get_proc_using_count(void);
Symbol* get_proc_using_symbol(int idx);

void add_cond88(const char *cond_name, const char *parent_var, int is_num, int num_val, const char *str_val);
Cond88Entry* find_cond88(const char *cond_name);

void set_symbol_redefines(const char *name, const char *target_name);
const char* get_redefine_root(const char *name);
int get_redefine_group(const char *root_name, char *out_group_name, size_t max_len);

void set_symbol_index_var(const char *name, const char *idx_name);

#endif
