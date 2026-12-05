#ifndef SYMTAB_H
#define SYMTAB_H

typedef enum { 
    TYPE_NUM, 
    TYPE_STR 
} VarType;

typedef struct {
    char cobol_name[64];
    char c_name[64];
    VarType type;
    int length;
    int scale;              /* Aantal cijfers achter V of . */
    int is_edited;          /* 1 als het een Z-veld is, anders 0 */
    int has_dot;            /* 1 als er een echte '.' in het PIC-patroon staat */
    char pic_pattern[64];   /* Het originele PIC-patroon (bijv. "Z(4)9.99") */
    char parent_record[64]; /* Leeg voor normale vars, naam van 01-record voor 05-velden */
    int is_group;           /* 1 als het een 01-groepsrecord is, anders 0 */
    int is_signed;          /* 1 als PIC begint met S (bijv. S9(4)V99), anders 0 */
} Symbol;

typedef struct {
    char file_name[64];     /* COBOL bestandsnaam, bijv. KLANT-BESTAND */
    char c_fp_name[64];     /* C pointer naam, bijv. fp_klant_bestand */
    char filename_str[256]; /* Bestandsnaam op schijf, bijv. "\"klanten.txt\"" */
    char record_var[64];    /* Bijbehorende 01-record variabele, bijv. KLANT-RECORD */
} FileEntry;

void add_file(const char *file_name, const char *filename_str);
void set_file_record(const char *file_name, const char *record_var);
FileEntry* find_file(const char *file_name);
FileEntry* find_file_by_record(const char *record_var);
void set_symbol_parent(const char *child_name, const char *parent_name);
int get_record_fields(const char *record_name, Symbol **out_fields, int max_fields);

void to_c_name(const char *src, char *dest);
void add_symbol(const char *name, VarType type, int len, int scale, int is_edited, int has_dot, int is_signed, const char *pic_pattern);
Symbol* find_symbol(const char *name);
long long pow10_int(int exp);

#endif
