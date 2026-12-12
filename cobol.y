%{
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stddef.h>

#include "ast.h"
#include "symtab.h"
#include "cobol_btree.h"

extern int yylex();
extern FILE *yyin;
extern int yylineno;
extern char *yytext;

FILE *out;
FILE* preprocess_cobol(const char *input_filename);
void yyerror(const char *s);
char current_01_record[64] = "";
char current_sub_group[64] = "";
int current_sub_level = 0;
char struct_init_buf[2048] = "";
int struct_init_count = 0;
int parse_failed = 0;
char last_declared_var[64] = "";

ScreenEntry *current_screen = NULL;

static void flush_sub_group(void) {
    if (current_sub_group[0] != '\0') {
        Symbol *sg = find_symbol(current_sub_group);
        char sub_c[64];
        to_c_name(current_sub_group, sub_c);
        if (sg && sg->occurs > 0) {
            fprintf(out, "    } %s[%d];\n", sub_c, sg->occurs);
        } else {
            fprintf(out, "    } %s;\n", sub_c);
        }
        current_sub_group[0] = '\0';
        current_sub_level = 0;
    }
}

static void flush_current_01_record(void) {
    flush_sub_group();
    if (current_01_record[0] != '\0') {
        Symbol *rec = find_symbol(current_01_record);
        char prev_c[64];
        to_c_name(current_01_record, prev_c);
        if (rec && rec->occurs > 0) {
            fprintf(out, "} %s[%d];\n", prev_c, rec->occurs);
        } else if (struct_init_count > 0) {
            fprintf(out, "} %s = { %s };\n", prev_c, struct_init_buf);
        } else {
            fprintf(out, "} %s;\n", prev_c);
        }
        current_01_record[0] = '\0';
        struct_init_buf[0] = '\0';
        struct_init_count = 0;
    }
}

static void append_struct_init(const char *val_str) {
    if (struct_init_count > 0) {
        strncat(struct_init_buf, ", ", sizeof(struct_init_buf) - strlen(struct_init_buf) - 1);
    }
    strncat(struct_init_buf, val_str, sizeof(struct_init_buf) - strlen(struct_init_buf) - 1);
    struct_init_count++;
}

static int filler_counter = 0;

static char* next_filler_name(void) {
    char buf[32];
    snprintf(buf, sizeof(buf), "FILLER-%d", ++filler_counter);
    return strdup(buf);
}

%}

%define parse.error verbose

%union {
    char *str;
    int num;
    ASTNode *node;
    ExprNode *expr;
    Condition *cond;
    Condition simple_cond;
    struct {
        int sign_separate;
        int occurs_cnt;
        char *idx_var;
        int has_val;
        int is_dec;
        int num_val;
        char *str_val;
    } var_attrs;
    struct {
        int is_indexed;
        int access_mode;   /* 0 = sequential, 1 = random, 2 = dynamic */
        char key_name[64];
        char status_name[64];
        int alt_count;
        char alt_names[8][64];
        int alt_dups[8];
    } file_opts;    
    struct { 
        int fg; 
        int bg; 
        int reverse;
        int highlight;
        int blink;
        int secure;
        int auto_skip;
        int blank_zero;
        char rev_var[64];
    } scr_colors;
    WhenBranch *when_branch;
    int occurs_cnt;

    VarRef var_ref;
    CallArg *call_arg;
    DisplayItem *disp_item;

    StringPart *str_part;
    UnstringTarget *unstr_target;
    struct { 
        int dtype; 
        char *dstr; 
    } str_delim;
    FuncCall func_call;
}

%token AUTHOR_KW INSTALLATION_KW DATE_WRITTEN_KW DATE_COMPILED_KW
%token CONFIGURATION SOURCE_COMPUTER OBJECT_COMPUTER
%token ENVIRONMENT INPUT_OUTPUT FILE_CONTROL SELECT ASSIGN ORGANIZATION IS LINE SEQUENTIAL
%token FILE_KW FD OPEN OUTPUT EXTEND INPUT READ WRITE CLOSE AT END_KW NOT END_READ
%token IDENTIFICATION DIVISION PROGRAM_ID DATA WORKING_STORAGE SECTION PIC VALUE
%token PROCEDURE DISPLAY MOVE TO ADD SUBTRACT FROM MULTIPLY BY DIVIDE INTO GIVING
%token WITH NO ADVANCING INITIALIZE FILLER CONTINUE_KW
%token INSPECT TALLYING REPLACING FOR ALL LEADING FIRST CHARACTERS
%token IF ELSE END_IF PERFORM UNTIL END_PERFORM SET REDEFINES
%token STOP RUN DOT EQ GT LT GE LE NE
%token SIGN TRAILING SEPARATE
%token <str> STRING_LITERAL IDENTIFIER PIC_PATTERN DEC_LITERAL
%token <num> NUMBER
%token COMMAND_LINE_KW LENGTH_KW
%token LOW_VALUES HIGH_VALUES
%token COMPUTE PLUS MINUS MUL DIV LPAREN RPAREN COLON
%token AND OR 
%token INDEXED ACCESS MODE RANDOM DYNAMIC RECORD KEY STATUS I_O
%token INVALID NEXT PREVIOUS REWRITE DELETE START
%token END_WRITE END_REWRITE END_DELETE END_START ALTERNATE DUPLICATES
%token SCREEN BLANK COLUMN USING ACCEPT
%token FOREGROUND_COLOR BACKGROUND_COLOR BOX HLINE WIDTH HEIGHT REVERSE_VIDEO
%token HIGHLIGHT BLINK SECURE AUTO_SKIP
%token EVALUATE WHEN OTHER TRUE_KW END_EVALUATE
%token SPACES_KW ZEROS_KW NUMERIC_KW
%token OCCURS TIMES VARYING
%token STRING_KW UNSTRING_KW DELIMITED SIZE_KW END_STRING END_UNSTRING
%token LINKAGE CALL REFERENCE CONTENT EXIT_KW PROGRAM_KW GOBACK PARAGRAPH_KW
%token DATE_KW YYYYMMDD_KW TIME_KW DAY_OF_WEEK_KW
%token SEARCH END_SEARCH UP DOWN
%token FUNCTION_KW

%left OR
%left AND
%left PLUS MINUS
%left MUL DIV

%type <expr> expr arith_operand
%type <node> top_statements plain_statements plain_statement paragraphs paragraph inner_statements stmt_core
%type <cond> condition
%type <simple_cond> simple_condition
%type <var_attrs> var_clauses group_clauses
%type <file_opts> file_clauses
%type <num> opt_duplicates
%type <num> opt_access_mode start_op opt_sign
%type <str> rel_op opt_record_kw field_name opt_redefines
%type <when_branch> when_clauses when_clause when_true_clauses when_true_clause
%type <scr_colors> opt_colors
%type <occurs_cnt> opt_occurs
%type <var_ref> var_ref
%type <str_part> string_parts string_part
%type <str_delim> opt_delimited
%type <unstr_target> unstring_targets
%type <call_arg> call_args call_arg
%type <disp_item> display_items display_item
%type <num> opt_by_mode opt_no_advancing inspect_mode accept_dt_source
%type <when_branch> search_whens search_when
%type <node> opt_search_at_end
%type <str> refmod_arg
%type <func_call> func_call

%%

program:
    id_division env_division data_division proc_division
    ;

id_division:
    IDENTIFICATION DIVISION DOT
    PROGRAM_ID DOT IDENTIFIER DOT id_paragraphs {
        set_program_name($6);
        fprintf(out, "/* Gegenereerd uit COBOL programma: %s */\n", $6);
        fprintf(out, "#include <stdio.h>\n#include <string.h>\n#include <stdlib.h>\n#include <stddef.h>\n#include <time.h>\n#include <sys/time.h>\n#include \"cobol_btree.h\"\n#include \"cobol_screen.h\"\n#include \"cobol_string.h\"\n\n");
        add_symbol("WS-CRT-STATUS", TYPE_NUM, 4, 0, 0, 0, 0, "9(4)");
        add_cond88("KEY-ENTER",    "WS-CRT-STATUS", 1, 0,    NULL);
        add_cond88("KEY-F1",       "WS-CRT-STATUS", 1, 1001, NULL);
        add_cond88("KEY-F2",       "WS-CRT-STATUS", 1, 1002, NULL);
        add_cond88("KEY-F3",       "WS-CRT-STATUS", 1, 1003, NULL);
        add_cond88("KEY-F4",       "WS-CRT-STATUS", 1, 1004, NULL);
        add_cond88("KEY-F5",       "WS-CRT-STATUS", 1, 1005, NULL);
        add_cond88("KEY-F6",       "WS-CRT-STATUS", 1, 1006, NULL);
        add_cond88("KEY-F7",       "WS-CRT-STATUS", 1, 1007, NULL);
        add_cond88("KEY-F8",       "WS-CRT-STATUS", 1, 1008, NULL);
        add_cond88("KEY-F9",       "WS-CRT-STATUS", 1, 1009, NULL);
        add_cond88("KEY-F10",      "WS-CRT-STATUS", 1, 1010, NULL);
        add_cond88("KEY-F11",      "WS-CRT-STATUS", 1, 1011, NULL);
        add_cond88("KEY-F12",      "WS-CRT-STATUS", 1, 1012, NULL);
        add_cond88("KEY-UP",       "WS-CRT-STATUS", 1, 2001, NULL);
        add_cond88("KEY-DOWN",     "WS-CRT-STATUS", 1, 2002, NULL);
        add_cond88("KEY-PAGEUP",   "WS-CRT-STATUS", 1, 2003, NULL);
        add_cond88("KEY-PAGEDOWN", "WS-CRT-STATUS", 1, 2004, NULL);
        add_cond88("KEY-ESC",      "WS-CRT-STATUS", 1, 2005, NULL);
        free($6);
    }
    ;

id_paragraphs:
    /* leeg */
    | id_paragraphs AUTHOR_KW DOT id_words DOT
    | id_paragraphs INSTALLATION_KW DOT id_words DOT
    | id_paragraphs DATE_WRITTEN_KW DOT id_words DOT
    | id_paragraphs DATE_COMPILED_KW DOT id_words DOT
    ;

id_words:
    /* leeg */
    | id_words IDENTIFIER { free($2); }
    | id_words NUMBER
    | id_words STRING_LITERAL { free($2); }
    ;

env_division:
    /* leeg */
    | ENVIRONMENT DIVISION DOT opt_config_section opt_io_section
    ;

opt_config_section:
    /* leeg */
    | CONFIGURATION SECTION DOT config_paragraphs
    ;

config_paragraphs:
    /* leeg */
    | config_paragraphs SOURCE_COMPUTER DOT IDENTIFIER DOT { free($4); }
    | config_paragraphs OBJECT_COMPUTER DOT IDENTIFIER DOT { free($4); }
    ;

opt_io_section:
    /* leeg */
    | INPUT_OUTPUT SECTION DOT FILE_CONTROL DOT file_controls
    ;

file_controls:
    /* leeg */
    | file_controls file_control
    ;

file_control:
    SELECT IDENTIFIER ASSIGN TO STRING_LITERAL file_clauses DOT {
        add_file($2, $5, 0);
        char c_name[64];
        to_c_name($2, c_name);
        if ($6.is_indexed) {
            set_file_indexed($2, $6.access_mode, $6.key_name, $6.status_name);
            for (int i = 0; i < $6.alt_count; i++) {
                add_file_alt_key($2, $6.alt_names[i], $6.alt_dups[i]);
            }
            fprintf(out, "static CobolBTreeFile bt_%s;\n", c_name);
            if ($6.status_name[0] == '\0') {
                fprintf(out, "static char _dummy_status_%s[2] = \"00\";\n", c_name);
            }
        } else {
            FileEntry *f = find_file($2);
            if (f && $6.status_name[0] != '\0') {
                strncpy(f->status_name, $6.status_name, 63);
                f->status_name[63] = '\0';
            }
            fprintf(out, "static FILE *fp_%s = NULL;\n", c_name);
        }
        free($2);
        free($5);
    }
    | SELECT IDENTIFIER ASSIGN TO IDENTIFIER file_clauses DOT {
        add_file($2, $5, 1);
        char c_name[64];
        to_c_name($2, c_name);
        if ($6.is_indexed) {
            set_file_indexed($2, $6.access_mode, $6.key_name, $6.status_name);
            for (int i = 0; i < $6.alt_count; i++) {
                add_file_alt_key($2, $6.alt_names[i], $6.alt_dups[i]);
            }
            fprintf(out, "static CobolBTreeFile bt_%s;\n", c_name);
            if ($6.status_name[0] == '\0') {
                fprintf(out, "static char _dummy_status_%s[2] = \"00\";\n", c_name);
            }
        } else {
            FileEntry *f = find_file($2);
            if (f && $6.status_name[0] != '\0') {
                strncpy(f->status_name, $6.status_name, 63);
                f->status_name[63] = '\0';
            }
            fprintf(out, "static FILE *fp_%s = NULL;\n", c_name);
        }
        free($2);
        free($5);
    }
    ;

file_clauses:
    /* leeg */ {
        memset(&$$, 0, sizeof($$));
    }
    | file_clauses ORGANIZATION opt_is LINE SEQUENTIAL {
        $$ = $1; $$.is_indexed = 0;
    }
    | file_clauses ORGANIZATION opt_is INDEXED {
        $$ = $1; $$.is_indexed = 1;
    }
    | file_clauses ACCESS opt_mode opt_is opt_access_mode {
        $$ = $1; $$.access_mode = $5;
    }
    | file_clauses ALTERNATE opt_record_kw KEY opt_is IDENTIFIER opt_duplicates {
        $$ = $1;
        if ($$.alt_count < 8) {
            strncpy($$.alt_names[$$.alt_count], $6, 63);
            $$.alt_names[$$.alt_count][63] = '\0';
            $$.alt_dups[$$.alt_count] = $7;
            $$.alt_count++;
        }
        free($6);
    }
    | file_clauses RECORD KEY opt_is IDENTIFIER {
        $$ = $1;
        strncpy($$.key_name, $5, 63); $$.key_name[63] = '\0';
        free($5);
    }
    | file_clauses opt_file STATUS opt_is IDENTIFIER {
        $$ = $1;
        strncpy($$.status_name, $5, 63); $$.status_name[63] = '\0';
        free($5);
    }
    ;

opt_duplicates:
    /* leeg */              { $$ = 0; }
    | WITH DUPLICATES       { $$ = 1; }
    | DUPLICATES            { $$ = 1; }
    ;
opt_is:   /* leeg */ | IS ;
opt_mode: /* leeg */ | MODE ;
opt_file: /* leeg */ | FILE_KW ;

opt_access_mode:
    SEQUENTIAL { $$ = 0; }
    | RANDOM   { $$ = 1; }
    | DYNAMIC  { $$ = 2; }
    ;

data_division:
    | DATA DIVISION DOT file_section working_storage linkage_section screen_section
    ;

linkage_section:
    /* leeg */
    | LINKAGE SECTION DOT linkage_declarations
    ;

linkage_declarations:
    /* leeg */
    | linkage_declarations linkage_decl
    ;

linkage_decl:
    NUMBER IDENTIFIER PIC PIC_PATTERN opt_occurs DOT {
        int is_signed = (toupper((unsigned char)$4[0]) == 'S');
        const char *pat = is_signed ? $4 + 1 : $4;
        char pic_type = toupper((unsigned char)pat[0]);

        if (pic_type == '9' || pic_type == 'Z') {
            int is_edited = (strchr(pat, 'Z') != NULL || strchr(pat, 'z') != NULL || strchr(pat, '.') != NULL);
            int has_dot = (strchr(pat, '.') != NULL);
            int int_digits = 0, scale = 0, after_sep = 0;
            for (int i = 0; pat[i] != '\0'; i++) {
                char c = toupper((unsigned char)pat[i]);
                if (c == 'V' || c == '.') after_sep = 1;
                else if (c == '9' || c == 'Z') {
                    int count = 1;
                    if (pat[i + 1] == '(') {
                        count = atoi(pat + i + 2);
                        while (pat[i] != ')' && pat[i] != '\0') i++;
                    }
                    if (after_sep) scale += count;
                    else int_digits += count;
                }
            }
            add_symbol($2, TYPE_NUM, int_digits + scale, scale, is_edited, has_dot, is_signed, $4);
        } else {
            int len = (pat[1] == '(') ? atoi(pat + 2) : (int)strlen(pat);
            add_symbol($2, TYPE_STR, len, 0, 0, 0, 0, $4);
        }
        if ($5 > 0) set_symbol_occurs($2, $5);
        set_symbol_linkage($2);
        free($2);
        free($4);
    }
    ;
	
screen_section:
    /* leeg */
    | SCREEN SECTION DOT screen_entries {
        if (current_screen != NULL) {
            fprintf(out, "};\n\n");
            current_screen = NULL;
        }
    }
    ;

screen_entries:
    /* leeg */
    | screen_entries screen_header
    | screen_entries screen_item
    ;

screen_header:
    NUMBER IDENTIFIER DOT {
        if (current_screen != NULL) {
            fprintf(out, "};\n\n");
        }
        add_screen($2);
        current_screen = find_screen($2);
        fprintf(out, "static ScreenField %s[] = {\n", current_screen->c_name);
        free($2);
    }
    ;

opt_when: /* leeg */ | WHEN ;

opt_colors:
    /* leeg */ {
        memset(&$$, 0, sizeof($$));
        $$.fg = -1;
        $$.bg = -1;
    }
    | opt_colors FOREGROUND_COLOR opt_is NUMBER {
        $$ = $1; $$.fg = $4;
    }
    | opt_colors BACKGROUND_COLOR opt_is NUMBER {
        $$ = $1; $$.bg = $4;
    }
    | opt_colors REVERSE_VIDEO {
        $$ = $1; $$.reverse = 1;
    }
    | opt_colors REVERSE_VIDEO USING IDENTIFIER {
        $$ = $1;
        strncpy($$.rev_var, $4, 63);
        $$.rev_var[63] = '\0';
        free($4);
    }
    | opt_colors HIGHLIGHT {
        $$ = $1; $$.highlight = 1;
    }
    | opt_colors BLINK {
        $$ = $1; $$.blink = 1;
    }
    | opt_colors SECURE {
        $$ = $1; $$.secure = 1;
    }
    | opt_colors AUTO_SKIP {
        $$ = $1; $$.auto_skip = 1;
    }
    | opt_colors BLANK opt_when ZEROS_KW {
        $$ = $1; $$.blank_zero = 1;
    }
    ;

screen_item:
    NUMBER BLANK SCREEN DOT {
        if (current_screen) current_screen->blank_screen = 1;
    }
    | NUMBER LINE NUMBER BLANK LINE DOT {
        if (current_screen) {
            fprintf(out, "    { SCR_BLANK_LINE, %d, 1, 0, 0, 0, -1, -1, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL },\n", $3);
            current_screen->item_count++;
        }
    }
    | NUMBER LINE NUMBER COLUMN NUMBER BLANK LINE DOT {
        if (current_screen) {
            fprintf(out, "    { SCR_BLANK_LINE, %d, %d, 0, 0, 0, -1, -1, 0, 0, 0, 0, 0, 0, NULL, NULL, NULL, NULL },\n", $3, $5);
            current_screen->item_count++;
        }
    }
    | NUMBER BOX LINE NUMBER COLUMN NUMBER WIDTH NUMBER HEIGHT NUMBER opt_colors DOT {
        if (current_screen) {
            fprintf(out, "    { SCR_BOX, %d, %d, %d, %d, 0, %d, %d, %d, %d, %d, %d, %d, %d, NULL, NULL, NULL, NULL },\n",
                    $4, $6, $8, $10, $11.fg, $11.bg, $11.reverse, $11.highlight, $11.blink, $11.secure, $11.auto_skip, $11.blank_zero);
            current_screen->item_count++;
        }
    }
    | NUMBER HLINE LINE NUMBER COLUMN NUMBER WIDTH NUMBER opt_colors DOT {
        if (current_screen) {
            fprintf(out, "    { SCR_HLINE, %d, %d, %d, 0, 0, %d, %d, %d, %d, %d, %d, %d, %d, NULL, NULL, NULL, NULL },\n",
                    $4, $6, $8, $9.fg, $9.bg, $9.reverse, $9.highlight, $9.blink, $9.secure, $9.auto_skip, $9.blank_zero);
            current_screen->item_count++;
        }
    }
    | NUMBER LINE NUMBER COLUMN NUMBER VALUE STRING_LITERAL opt_colors DOT {
        if (current_screen) {
            fprintf(out, "    { SCR_LABEL, %d, %d, 0, 0, 0, %d, %d, %d, %d, %d, %d, %d, %d, NULL, %s, NULL, NULL },\n",
                    $3, $5, $8.fg, $8.bg, $8.reverse, $8.highlight, $8.blink, $8.secure, $8.auto_skip, $8.blank_zero, $7);
            current_screen->item_count++;
        }
        free($7);
    }
    | NUMBER LINE NUMBER COLUMN NUMBER PIC PIC_PATTERN USING var_ref opt_occurs opt_colors DOT {
        Symbol *s = find_symbol($9.name);
        if (!s) {
            fprintf(stderr, "Fout op regel %d: Onbekende variabele '%s' in SCREEN SECTION\n", yylineno, $9.name);
            exit(1);
        }
        Symbol *rs = NULL;
        if ($11.rev_var[0] != '\0') {
            rs = find_symbol($11.rev_var);
            if (!rs || rs->type != TYPE_NUM) {
                fprintf(stderr, "Fout op regel %d: REVERSE-VIDEO USING variabele '%s' bestaat niet of is geen getal\n", yylineno, $11.rev_var);
                exit(1);
            }
        }
        if (current_screen) {
            if ($10 > 0) {
                for (int i = 0; i < $10; i++) {
                    char rev_expr[256] = "NULL";
                    if (rs) {
                        if (rs->occurs > 0) {
                            char base_ref[128];
                            format_var_ref($11.rev_var, NULL, 1, base_ref);
                            char *br = strrchr(base_ref, '[');
                            if (br) *br = '\0';
                            snprintf(rev_expr, sizeof(rev_expr), "&%s[%d]", base_ref, i);
                        } else {
                            char base_ref[128];
                            format_var_ref($11.rev_var, NULL, 0, base_ref);
                            snprintf(rev_expr, sizeof(rev_expr), "&%s", base_ref);
                        }
                    }

                    char var_base[128];
                    format_var_ref($9.name, NULL, 1, var_base);
                    char *vbr = strrchr(var_base, '[');
                    if (vbr) *vbr = '\0';

                    if (s->type == TYPE_STR) {
                        fprintf(out, "    { SCR_INPUT_STR, %d, %d, %d, 0, 0, %d, %d, %d, %d, %d, %d, %d, %d, %s, NULL, %s[%d], NULL },\n",
                                $3 + i, $5, s->length, $11.fg, $11.bg, $11.reverse, $11.highlight, $11.blink, $11.secure, $11.auto_skip, $11.blank_zero, rev_expr, var_base, i);
                    } else {
                        fprintf(out, "    { SCR_INPUT_NUM, %d, %d, %d, 0, %d, %d, %d, %d, %d, %d, %d, %d, %d, %s, NULL, NULL, &%s[%d] },\n",
                                $3 + i, $5, s->length, s->scale, $11.fg, $11.bg, $11.reverse, $11.highlight, $11.blink, $11.secure, $11.auto_skip, $11.blank_zero, rev_expr, var_base, i);
                    }
                    current_screen->item_count++;
                }
            } else {
                char ref[128];
                char rev_expr[256] = "NULL";
                if (rs) {
                    char base_ref[128];
                    format_var_ref($11.rev_var, NULL, 0, base_ref);
                    snprintf(rev_expr, sizeof(rev_expr), "&%s", base_ref);
                }
                format_var_ref($9.name, $9.idx_var, $9.idx_num, ref);
                if (s->type == TYPE_STR) {
                    fprintf(out, "    { SCR_INPUT_STR, %d, %d, %d, 0, 0, %d, %d, %d, %d, %d, %d, %d, %d, %s, NULL, %s, NULL },\n",
                            $3, $5, s->length, $11.fg, $11.bg, $11.reverse, $11.highlight, $11.blink, $11.secure, $11.auto_skip, $11.blank_zero, rev_expr, ref);
                } else {
                    fprintf(out, "    { SCR_INPUT_NUM, %d, %d, %d, 0, %d, %d, %d, %d, %d, %d, %d, %d, %d, %s, NULL, NULL, &%s },\n",
                            $3, $5, s->length, s->scale, $11.fg, $11.bg, $11.reverse, $11.highlight, $11.blink, $11.secure, $11.auto_skip, $11.blank_zero, rev_expr, ref);
                }
                current_screen->item_count++;
            }
        }
        free($7);
    }
    | NUMBER LINE NUMBER COLUMN NUMBER PIC PIC_PATTERN FROM var_ref opt_occurs opt_colors DOT {
        Symbol *s = find_symbol($9.name);
        if (!s) {
            fprintf(stderr, "Fout op regel %d: Onbekende variabele '%s' in SCREEN SECTION\n", yylineno, $9.name);
            exit(1);
        }
        Symbol *rs = NULL;
        if ($11.rev_var[0] != '\0') {
            rs = find_symbol($11.rev_var);
            if (!rs || rs->type != TYPE_NUM) {
                fprintf(stderr, "Fout op regel %d: REVERSE-VIDEO USING variabele '%s' bestaat niet of is geen getal\n", yylineno, $11.rev_var);
                exit(1);
            }
        }
        if (current_screen) {
            if ($10 > 0) {
                for (int i = 0; i < $10; i++) {
                    char rev_expr[256] = "NULL";
                    if (rs) {
                        if (rs->occurs > 0) {
                            char base_ref[128];
                            format_var_ref($11.rev_var, NULL, 1, base_ref);
                            char *br = strrchr(base_ref, '[');
                            if (br) *br = '\0';
                            snprintf(rev_expr, sizeof(rev_expr), "&%s[%d]", base_ref, i);
                        } else {
                            char base_ref[128];
                            format_var_ref($11.rev_var, NULL, 0, base_ref);
                            snprintf(rev_expr, sizeof(rev_expr), "&%s", base_ref);
                        }
                    }

                    char var_base[128];
                    format_var_ref($9.name, NULL, 1, var_base);
                    char *vbr = strrchr(var_base, '[');
                    if (vbr) *vbr = '\0';

                    if (s->type == TYPE_STR) {
                        fprintf(out, "    { SCR_OUTPUT_STR, %d, %d, %d, 0, 0, %d, %d, %d, %d, %d, %d, %d, %d, %s, NULL, %s[%d], NULL },\n",
                                $3 + i, $5, s->length, $11.fg, $11.bg, $11.reverse, $11.highlight, $11.blink, $11.secure, $11.auto_skip, $11.blank_zero, rev_expr, var_base, i);
                    } else {
                        fprintf(out, "    { SCR_OUTPUT_NUM, %d, %d, %d, 0, %d, %d, %d, %d, %d, %d, %d, %d, %d, %s, NULL, NULL, &%s[%d] },\n",
                                $3 + i, $5, s->length, s->scale, $11.fg, $11.bg, $11.reverse, $11.highlight, $11.blink, $11.secure, $11.auto_skip, $11.blank_zero, rev_expr, var_base, i);
                    }
                    current_screen->item_count++;
                }
            } else {
                char ref[128];
                char rev_expr[256] = "NULL";
                if (rs) {
                    char base_ref[128];
                    format_var_ref($11.rev_var, NULL, 0, base_ref);
                    snprintf(rev_expr, sizeof(rev_expr), "&%s", base_ref);
                }
                format_var_ref($9.name, $9.idx_var, $9.idx_num, ref);
                if (s->type == TYPE_STR) {
                    fprintf(out, "    { SCR_OUTPUT_STR, %d, %d, %d, 0, 0, %d, %d, %d, %d, %d, %d, %d, %d, %s, NULL, %s, NULL },\n",
                            $3, $5, s->length, $11.fg, $11.bg, $11.reverse, $11.highlight, $11.blink, $11.secure, $11.auto_skip, $11.blank_zero, rev_expr, ref);
                } else {
                    fprintf(out, "    { SCR_OUTPUT_NUM, %d, %d, %d, 0, %d, %d, %d, %d, %d, %d, %d, %d, %d, %s, NULL, NULL, &%s },\n",
                            $3, $5, s->length, s->scale, $11.fg, $11.bg, $11.reverse, $11.highlight, $11.blink, $11.secure, $11.auto_skip, $11.blank_zero, rev_expr, ref);
                }
                current_screen->item_count++;
            }
        }
        free($7);
    }
    ;

file_section:
    /* leeg */
    | FILE_KW SECTION DOT fd_entries
    ;

fd_entries:
    /* leeg */
    | fd_entries fd_entry
    ;

fd_entry:
    FD IDENTIFIER DOT NUMBER IDENTIFIER PIC PIC_PATTERN DOT {
        set_file_record($2, $5);
        char c_name[64];
        to_c_name($5, c_name);
        int len = ($7[1] == '(') ? atoi($7 + 2) : (int)strlen($7);
        add_symbol($5, TYPE_STR, len, 0, 0, 0, 0, $7);
        fprintf(out, "static char %s[%d] = \"\";\n", c_name, len + 1);
        current_01_record[0] = '\0';
        free($2); free($5); free($7);
    }
    | FD IDENTIFIER DOT NUMBER IDENTIFIER DOT {
        set_file_record($2, $5);
        add_symbol($5, TYPE_STR, 0, 0, 0, 0, 0, "");
        strncpy(current_01_record, $5, 63);
        current_01_record[63] = '\0';
        fprintf(out, "static struct {\n");
        free($2); free($5);
    } sub_fields {
        char c_name[64];
        to_c_name(current_01_record, c_name);
        fprintf(out, "} %s;\n", c_name);
        current_01_record[0] = '\0';
    }
    ;

field_name:
    IDENTIFIER  { $$ = $1; }
    | FILLER    { $$ = next_filler_name(); }
    ;

opt_sign:
    /* leeg */                          { $$ = 0; }
    | SIGN opt_is LEADING SEPARATE      { $$ = 1; }
    | SIGN opt_is TRAILING SEPARATE     { $$ = 2; }
    ;

sub_fields:
    sub_field
    | sub_fields sub_field
    ;

sub_field:
    NUMBER field_name PIC PIC_PATTERN opt_sign DOT {
        int is_signed = (toupper((unsigned char)$4[0]) == 'S');
        const char *pat = is_signed ? $4 + 1 : $4;
        char pic_type = toupper((unsigned char)pat[0]);
        char c_name[64];
        to_c_name($2, c_name);

        if (pic_type == '9' || pic_type == 'Z') {
            int int_digits = 0, scale = 0, after_sep = 0;
            for (int i = 0; pat[i] != '\0'; i++) {
                char c = toupper((unsigned char)pat[i]);
                if (c == 'V' || c == '.') after_sep = 1;
                else if (c == '9' || c == 'Z') {
                    int count = 1;
                    if (pat[i + 1] == '(') {
                        count = atoi(pat + i + 2);
                        while (pat[i] != ')' && pat[i] != '\0') i++;
                    }
                    if (after_sep) scale += count;
                    else int_digits += count;
                }
            }
            add_symbol($2, TYPE_NUM, int_digits + scale, scale, 0, 0, is_signed, $4);
            if ($5 > 0) {
                Symbol *sym = find_symbol($2);
                if (sym) sym->sign_separate = $5;
            }
            fprintf(out, "    long long %s;\n", c_name);
        } else {
            int len = (pat[1] == '(') ? atoi(pat + 2) : (int)strlen(pat);
            add_symbol($2, TYPE_STR, len, 0, 0, 0, 0, $4);
            fprintf(out, "    char %s[%d];\n", c_name, len + 1);
        }
        set_symbol_parent($2, current_01_record);
        strncpy(last_declared_var, $2, 63);
        last_declared_var[63] = '\0';
        free($2); free($4);
    }
    | NUMBER field_name PIC NUMBER DOT {
        char pic_buf[32];
        snprintf(pic_buf, sizeof(pic_buf), "%d", $4);
        int len = (int)strlen(pic_buf);
        char c_name[64];
        to_c_name($2, c_name);
        add_symbol($2, TYPE_NUM, len, 0, 0, 0, 0, pic_buf);
        fprintf(out, "    long long %s;\n", c_name);
        set_symbol_parent($2, current_01_record);
        strncpy(last_declared_var, $2, 63);
        last_declared_var[63] = '\0';
        free($2);
    }
    ;

working_storage:
    /* leeg */
    | WORKING_STORAGE SECTION DOT var_declarations {
        flush_current_01_record();
    }
    ;

var_declarations:
    /* leeg */
    | var_declarations var_decl
    ;

func_call:
    FUNCTION_KW IDENTIFIER {
        VarRef empty = {0};
        $$ = make_func_call($2, 0, 0, NULL, empty, NULL);
        free($2);
    }
    | FUNCTION_KW IDENTIFIER LPAREN STRING_LITERAL RPAREN {
        VarRef empty = {0};
        $$ = make_func_call($2, 1, 1, $4, empty, NULL);
        free($2);
    }
    | FUNCTION_KW IDENTIFIER LPAREN var_ref RPAREN {
        $$ = make_func_call($2, 1, 0, NULL, $4, NULL);
        free($2);
    }
    | FUNCTION_KW IDENTIFIER LPAREN func_call RPAREN {
        VarRef empty = {0};
        $$ = make_func_call($2, 1, 2, NULL, empty, alloc_func_call($4));
        free($2);
    }
    | FUNCTION_KW LENGTH_KW LPAREN STRING_LITERAL RPAREN {
        VarRef empty = {0};
        $$ = make_func_call("LENGTH", 1, 1, $4, empty, NULL);
    }
    | FUNCTION_KW LENGTH_KW LPAREN var_ref RPAREN {
        $$ = make_func_call("LENGTH", 1, 0, NULL, $4, NULL);
    }
    | FUNCTION_KW LENGTH_KW LPAREN func_call RPAREN {
        VarRef empty = {0};
        $$ = make_func_call("LENGTH", 1, 2, NULL, empty, alloc_func_call($4));
    }
    ;

opt_occurs:
    /* leeg */ { $$ = 0; }
    | OCCURS NUMBER TIMES { $$ = $2; }
    | OCCURS NUMBER { $$ = $2; }
    ;

opt_redefines:
    /* leeg */                { $$ = NULL; }
    | REDEFINES IDENTIFIER    { $$ = $2; }
    ;

group_clauses:
    /* leeg */ {
        memset(&$$, 0, sizeof($$));
    }
    | group_clauses OCCURS NUMBER TIMES {
        $$ = $1;
        $$.occurs_cnt = $3;
    }
    | group_clauses OCCURS NUMBER {
        $$ = $1;
        $$.occurs_cnt = $3;
    }
    | group_clauses INDEXED opt_by IDENTIFIER {
        $$ = $1;
        $$.idx_var = $4;
    }
    ;

var_clauses:
    /* leeg */ {
        memset(&$$, 0, sizeof($$));
    }
    | var_clauses SIGN opt_is LEADING SEPARATE {
        $$ = $1;
        $$.sign_separate = 1;
    }
    | var_clauses SIGN opt_is TRAILING SEPARATE {
        $$ = $1;
        $$.sign_separate = 2;
    }
    | var_clauses OCCURS NUMBER TIMES {
        $$ = $1;
        $$.occurs_cnt = $3;
    }
    | var_clauses OCCURS NUMBER {
        $$ = $1;
        $$.occurs_cnt = $3;
    }
    | var_clauses INDEXED opt_by IDENTIFIER {
        $$ = $1;
        $$.idx_var = $4;
    }
    | var_clauses VALUE NUMBER {
        $$ = $1;
        $$.has_val = 1; $$.is_dec = 0; $$.num_val = $3; $$.str_val = NULL;
    }
    | var_clauses VALUE DEC_LITERAL {
        $$ = $1;
        $$.has_val = 1; $$.is_dec = 1; $$.num_val = 0; $$.str_val = $3;
    }
    | var_clauses VALUE STRING_LITERAL {
        $$ = $1;
        $$.has_val = 1; $$.is_dec = 0; $$.num_val = 0; $$.str_val = $3;
    }
    | var_clauses VALUE SPACES_KW {
        $$ = $1;
        $$.has_val = 1; $$.is_dec = 0; $$.num_val = 0; $$.str_val = strdup("\"\"");
    }
    | var_clauses VALUE ZEROS_KW {
        $$ = $1;
        $$.has_val = 1; $$.is_dec = 0; $$.num_val = 0; $$.str_val = NULL;
    }
    | var_clauses VALUE LOW_VALUES {
        $$ = $1;
        $$.has_val = 1; $$.is_dec = 0; $$.num_val = 0; $$.str_val = strdup("\"\"");
    }
    | var_clauses VALUE HIGH_VALUES {
        $$ = $1;
        $$.has_val = 1; $$.is_dec = 0; $$.num_val = 0; $$.str_val = strdup("\"\\xFF\"");
    }
    ;

var_decl:
    NUMBER field_name opt_redefines group_clauses DOT {
        if ($1 == 1) {
            flush_current_01_record();
            if ($4.idx_var) {
                char idx_c[64];
                to_c_name($4.idx_var, idx_c);
                add_symbol($4.idx_var, TYPE_NUM, 4, 0, 0, 0, 1, "S9(4)");
                fprintf(out, "static long long %s = 1LL;\n", idx_c);
            }
            add_symbol($2, TYPE_STR, 0, 0, 0, 0, 0, "");
            if ($3) {
                set_symbol_redefines($2, $3);
                free($3);
            }
            if ($4.occurs_cnt > 0) {
                set_symbol_occurs($2, $4.occurs_cnt);
            }
            if ($4.idx_var) {
                set_symbol_index_var($2, $4.idx_var);
                free($4.idx_var);
            }
            strncpy(current_01_record, $2, 63);
            current_01_record[63] = '\0';
            fprintf(out, "static struct {\n");
        } else {
            flush_sub_group();
            add_symbol($2, TYPE_STR, 0, 0, 0, 0, 0, "");
            if ($3) {
                set_symbol_redefines($2, $3);
                free($3);
            }
            if ($4.occurs_cnt > 0) {
                set_symbol_occurs($2, $4.occurs_cnt);
            }
            if (current_01_record[0] != '\0') {
                set_symbol_parent($2, current_01_record);
            }
            strncpy(current_sub_group, $2, 63);
            current_sub_group[63] = '\0';
            current_sub_level = $1;
            fprintf(out, "    struct {\n");
            if ($4.idx_var) {
                char idx_c[64];
                to_c_name($4.idx_var, idx_c);
                add_symbol($4.idx_var, TYPE_NUM, 4, 0, 0, 0, 1, "S9(4)");
                fprintf(out, "        long long %s;\n", idx_c);
                set_symbol_parent($4.idx_var, current_sub_group);
                set_symbol_index_var($2, $4.idx_var);
                free($4.idx_var);
            }
        }
        strncpy(last_declared_var, $2, 63);
        last_declared_var[63] = '\0';
        free($2);
    }
    | NUMBER field_name opt_redefines PIC PIC_PATTERN var_clauses DOT {
        if ($1 == 1) flush_current_01_record();
        else if (current_sub_group[0] != '\0' && $1 <= current_sub_level) flush_sub_group();

        const char *active_parent = (current_sub_group[0] != '\0') ? current_sub_group : current_01_record;
        int in_group = (active_parent[0] != '\0');
        int is_signed = (toupper((unsigned char)$5[0]) == 'S');
        const char *pat = is_signed ? $5 + 1 : $5;
        char pic_type = toupper((unsigned char)pat[0]);
        char c_name[64];
        to_c_name($2, c_name);

        if (pic_type == '9' || pic_type == 'Z') {
            int is_edited = (strchr(pat, 'Z') != NULL || strchr(pat, 'z') != NULL || strchr(pat, '.') != NULL);
            int has_dot = (strchr(pat, '.') != NULL);
            int int_digits = 0, scale = 0, after_sep = 0;

            for (int i = 0; pat[i] != '\0'; i++) {
                char c = toupper((unsigned char)pat[i]);
                if (c == 'V' || c == '.') {
                    after_sep = 1;
                } else if (c == '9' || c == 'Z') {
                    int count = 1;
                    if (pat[i + 1] == '(') {
                        count = atoi(pat + i + 2);
                        while (pat[i] != ')' && pat[i] != '\0') i++;
                    }
                    if (after_sep) scale += count;
                    else int_digits += count;
                }
            }

            add_symbol($2, TYPE_NUM, int_digits + scale, scale, is_edited, has_dot, is_signed, $5);
            if ($6.sign_separate > 0) {
                Symbol *sym = find_symbol($2);
                if (sym) sym->sign_separate = $6.sign_separate;
            }

            long long init_v = 0;
            if ($6.has_val) {
                if ($6.is_dec) {
                    init_v = parse_scaled_decimal($6.str_val, scale);
                    free($6.str_val);
                } else {
                    init_v = (long long)$6.num_val * pow10_int(scale);
                }
            }

            if ($6.occurs_cnt > 0) {
                set_symbol_occurs($2, $6.occurs_cnt);
                if (in_group) {
                    fprintf(out, "    long long %s[%d];\n", c_name, $6.occurs_cnt);
                } else {
                    fprintf(out, "static long long %s[%d] = {0};\n", c_name, $6.occurs_cnt);
                }
            } else if (in_group) {
                if (current_sub_group[0] == '\0' && init_v != 0) {
                    char vbuf[128];
                    snprintf(vbuf, sizeof(vbuf), ".%s = %lldLL", c_name, init_v);
                    append_struct_init(vbuf);
                }
                fprintf(out, "    long long %s;\n", c_name);
            } else {
                fprintf(out, "static long long %s = %lldLL;\n", c_name, init_v);
            }
        } else {
            int len = (pat[1] == '(') ? atoi(pat + 2) : (int)strlen(pat);
            add_symbol($2, TYPE_STR, len, 0, 0, 0, 0, $5);
            if ($6.occurs_cnt > 0) {
                set_symbol_occurs($2, $6.occurs_cnt);
                if ($6.has_val && $6.str_val) free($6.str_val);
                if (in_group) {
                    fprintf(out, "    char %s[%d][%d];\n", c_name, $6.occurs_cnt, len + 1);
                } else {
                    fprintf(out, "static char %s[%d][%d] = {{0}};\n", c_name, $6.occurs_cnt, len + 1);
                }
            } else if (in_group) {
                if (current_sub_group[0] == '\0') {
                    if ($6.has_val && $6.str_val) {
                        char vbuf[256];
                        snprintf(vbuf, sizeof(vbuf), ".%s = %s", c_name, $6.str_val);
                        append_struct_init(vbuf);
                        free($6.str_val);
                    }
                } else if ($6.has_val && $6.str_val) {
                    free($6.str_val);
                }
                fprintf(out, "    char %s[%d];\n", c_name, len + 1);
            } else {
                if ($6.has_val && $6.str_val) {
                    fprintf(out, "static char %s[%d] = %s;\n", c_name, len + 1, $6.str_val);
                    free($6.str_val);
                } else {
                    fprintf(out, "static char %s[%d] = \"\";\n", c_name, len + 1);
                }
            }
        }

        if ($6.idx_var) {
            char idx_c[64];
            to_c_name($6.idx_var, idx_c);
            add_symbol($6.idx_var, TYPE_NUM, 4, 0, 0, 0, 1, "S9(4)");
            if (in_group) {
                if (current_sub_group[0] == '\0') {
                    char vbuf[128];
                    snprintf(vbuf, sizeof(vbuf), ".%s = 1LL", idx_c);
                    append_struct_init(vbuf);
                }
                fprintf(out, "    long long %s;\n", idx_c);
                set_symbol_parent($6.idx_var, active_parent);
            } else {
                fprintf(out, "static long long %s = 1LL;\n", idx_c);
            }
            set_symbol_index_var($2, $6.idx_var);
            free($6.idx_var);
        }

        if ($3) {
            set_symbol_redefines($2, $3);
            free($3);
        }
        if (in_group) {
            set_symbol_parent($2, active_parent);
        }
        strncpy(last_declared_var, $2, 63);
        last_declared_var[63] = '\0';
        free($2);
        free($5);
    }
    | NUMBER field_name opt_redefines PIC NUMBER var_clauses DOT {
        if ($1 == 1) flush_current_01_record();
        else if (current_sub_group[0] != '\0' && $1 <= current_sub_level) flush_sub_group();

        const char *active_parent = (current_sub_group[0] != '\0') ? current_sub_group : current_01_record;
        int in_group = (active_parent[0] != '\0');
        char pic_buf[32];
        snprintf(pic_buf, sizeof(pic_buf), "%d", $5);
        int len = (int)strlen(pic_buf);
        char c_name[64];
        to_c_name($2, c_name);
        add_symbol($2, TYPE_NUM, len, 0, 0, 0, 0, pic_buf);
        long long init_v = ($6.has_val && !$6.is_dec) ? (long long)$6.num_val : 0;
        if ($6.has_val && $6.is_dec && $6.str_val) free($6.str_val);

        if ($3) {
            set_symbol_redefines($2, $3);
            free($3);
        }
        if (in_group) {
            if (current_sub_group[0] == '\0' && init_v != 0) {
                char vbuf[128];
                snprintf(vbuf, sizeof(vbuf), ".%s = %lldLL", c_name, init_v);
                append_struct_init(vbuf);
            }
            fprintf(out, "    long long %s;\n", c_name);
            set_symbol_parent($2, active_parent);
        } else {
            fprintf(out, "static long long %s = %lldLL;\n", c_name, init_v);
        }
        strncpy(last_declared_var, $2, 63);
        last_declared_var[63] = '\0';
        free($2);
    }
    | NUMBER IDENTIFIER VALUE NUMBER DOT {
        if ($1 != 88 || last_declared_var[0] == '\0') {
            fprintf(stderr, "Fout op regel %d: Ongeldige 88-level declaratie '%s'\n", yylineno, $2);
            exit(1);
        }
        add_cond88($2, last_declared_var, 1, $4, NULL);
        free($2);
    }
    | NUMBER IDENTIFIER VALUE STRING_LITERAL DOT {
        if ($1 != 88 || last_declared_var[0] == '\0') {
            fprintf(stderr, "Fout op regel %d: Ongeldige 88-level declaratie '%s'\n", yylineno, $2);
            exit(1);
        }
        add_cond88($2, last_declared_var, 0, 0, $4);
        free($2); free($4);
    }
    | NUMBER IDENTIFIER VALUE SPACES_KW DOT {
        if ($1 != 88 || last_declared_var[0] == '\0') {
            fprintf(stderr, "Fout op regel %d: Ongeldige 88-level declaratie '%s'\n", yylineno, $2);
            exit(1);
        }
        add_cond88($2, last_declared_var, 0, 0, "\"\"");
        free($2);
    }
    | NUMBER IDENTIFIER VALUE ZEROS_KW DOT {
        if ($1 != 88 || last_declared_var[0] == '\0') {
            fprintf(stderr, "Fout op regel %d: Ongeldige 88-level declaratie '%s'\n", yylineno, $2);
            exit(1);
        }
        add_cond88($2, last_declared_var, 1, 0, NULL);
        free($2);
    }
    ;

refmod_arg:
    NUMBER {
        char buf[32];
        snprintf(buf, sizeof(buf), "#%d", $1); /* '#' markeert een vast getal */
        $$ = strdup(buf);
    }
    | IDENTIFIER {
        $$ = $1;
    }
    ;

var_ref:
    IDENTIFIER {
        $$ = make_var_ref($1, NULL, 0);
        free($1);
    }
    | IDENTIFIER LPAREN NUMBER RPAREN {
        $$ = make_var_ref($1, NULL, $3);
        free($1);
    }
    | IDENTIFIER LPAREN IDENTIFIER RPAREN {
        $$ = make_var_ref($1, $3, 0);
        free($1); free($3);
    }
    | IDENTIFIER LPAREN refmod_arg COLON refmod_arg RPAREN {
        $$ = make_var_ref_mod($1, $3, $5);
        free($1); free($3); free($5);
    }
    | IDENTIFIER LPAREN refmod_arg COLON RPAREN {
        $$ = make_var_ref_mod($1, $3, NULL);
        free($1); free($3);
    }
    ;

proc_division:
    PROCEDURE DIVISION opt_proc_using DOT top_statements {
        generate_c_code($5, out);
    }
    ;

opt_proc_using:
    /* leeg */
    | USING proc_using_list
    ;

proc_using_list:
    IDENTIFIER {
        Symbol *s = find_symbol($1);
        if (!s || !s->is_linkage) {
            fprintf(stderr, "Fout op regel %d: USING parameter '%s' moet in LINKAGE SECTION staan\n", yylineno, $1);
            exit(1);
        }
        add_proc_using($1);
        free($1);
    }
    | proc_using_list IDENTIFIER {
        Symbol *s = find_symbol($2);
        if (!s || !s->is_linkage) {
            fprintf(stderr, "Fout op regel %d: USING parameter '%s' moet in LINKAGE SECTION staan\n", yylineno, $2);
            exit(1);
        }
        add_proc_using($2);
        free($2);
    }
    ;

top_statements:
    plain_statements paragraphs {
        $$ = append_node($1, $2);
    }
    ;

plain_statements:
    /* leeg */ { $$ = NULL; }
    | plain_statements plain_statement { $$ = append_node($1, $2); }
    ;

plain_statement:
    stmt_core DOT { $$ = $1; }
    ;

paragraphs:
    /* leeg */ { $$ = NULL; }
    | paragraphs paragraph { $$ = append_node($1, $2); }
    ;

paragraph:
    IDENTIFIER DOT plain_statements {
        $$ = new_paragraph($1, $3);
        free($1);
    }
    ;

inner_statements:
    /* leeg */ { $$ = NULL; }
    | inner_statements stmt_core { $$ = append_node($1, $2); }
    ;

rel_op:
    EQ   { $$ = "=="; }
    | GT { $$ = ">"; }
    | LT { $$ = "<"; }
    | GE { $$ = ">="; }
    | LE { $$ = "<="; }
    | NE { $$ = "!="; }
    ;

simple_condition:
    var_ref rel_op NUMBER {
        memset(&$$, 0, sizeof($$));
        $$.left_ref = $1;
        strncpy($$.op, $2, 3); $$.op[3] = '\0';
        $$.right_type = OP_NUM;
        $$.right_num = $3;
    }
    | var_ref IS NUMERIC_KW {
        memset(&$$, 0, sizeof($$));
        $$.left_ref = $1;
        $$.right_type = OP_NUMERIC;
    }
    | var_ref NUMERIC_KW {
        memset(&$$, 0, sizeof($$));
        $$.left_ref = $1;
        $$.right_type = OP_NUMERIC;
    }
    | var_ref IS NOT NUMERIC_KW {
        memset(&$$, 0, sizeof($$));
        $$.left_ref = $1;
        $$.right_type = OP_NOT_NUMERIC;
    }
    | var_ref NOT NUMERIC_KW {
        memset(&$$, 0, sizeof($$));
        $$.left_ref = $1;
        $$.right_type = OP_NOT_NUMERIC;
    }
    | var_ref rel_op DEC_LITERAL {
        memset(&$$, 0, sizeof($$));
        $$.left_ref = $1;
        strncpy($$.op, $2, 3); $$.op[3] = '\0';
        $$.right_type = OP_DEC;
        $$.right_dec = $3;
    }
    | var_ref rel_op STRING_LITERAL {
        memset(&$$, 0, sizeof($$));
        $$.left_ref = $1;
        strncpy($$.op, $2, 3); $$.op[3] = '\0';
        $$.right_type = OP_STR;
        $$.right_str = $3;
    }
    | var_ref rel_op var_ref {
        memset(&$$, 0, sizeof($$));
        $$.left_ref = $1;
        strncpy($$.op, $2, 3); $$.op[3] = '\0';
        $$.right_type = OP_VAR;
        $$.right_ref = $3;
    }
    | var_ref rel_op SPACES_KW {
        memset(&$$, 0, sizeof($$));
        $$.left_ref = $1;
        strncpy($$.op, $2, 3); $$.op[3] = '\0';
        $$.right_type = OP_STR;
        $$.right_str = strdup("\"\"");
    }
    | var_ref rel_op ZEROS_KW {
        memset(&$$, 0, sizeof($$));
        $$.left_ref = $1;
        strncpy($$.op, $2, 3); $$.op[3] = '\0';
        $$.right_type = OP_NUM;
        $$.right_num = 0;
    }
    | var_ref NOT SPACES_KW {
        memset(&$$, 0, sizeof($$));
        $$.left_ref = $1;
        strcpy($$.op, "!=");
        $$.right_type = OP_STR;
        $$.right_str = strdup("\"\"");
    }
    | var_ref NOT ZEROS_KW {
        memset(&$$, 0, sizeof($$));
        $$.left_ref = $1;
        strcpy($$.op, "!=");
        $$.right_type = OP_NUM;
        $$.right_num = 0;
    }
    | var_ref NOT rel_op NUMBER {
        memset(&$$, 0, sizeof($$));
        $$.left_ref = $1;
        if (strcmp($3, "==") == 0) strcpy($$.op, "!=");
        else if (strcmp($3, "!=") == 0) strcpy($$.op, "==");
        else if (strcmp($3, ">") == 0) strcpy($$.op, "<=");
        else if (strcmp($3, "<") == 0) strcpy($$.op, ">=");
        else if (strcmp($3, ">=") == 0) strcpy($$.op, "<");
        else strcpy($$.op, ">");
        $$.right_type = OP_NUM;
        $$.right_num = $4;
    }
    | var_ref NOT rel_op STRING_LITERAL {
        memset(&$$, 0, sizeof($$));
        $$.left_ref = $1;
        if (strcmp($3, "==") == 0) strcpy($$.op, "!=");
        else if (strcmp($3, "!=") == 0) strcpy($$.op, "==");
        else if (strcmp($3, ">") == 0) strcpy($$.op, "<=");
        else if (strcmp($3, "<") == 0) strcpy($$.op, ">=");
        else if (strcmp($3, ">=") == 0) strcpy($$.op, "<");
        else strcpy($$.op, ">");
        $$.right_type = OP_STR;
        $$.right_str = $4;
    }
    | var_ref NOT rel_op var_ref {
        memset(&$$, 0, sizeof($$));
        $$.left_ref = $1;
        if (strcmp($3, "==") == 0) strcpy($$.op, "!=");
        else if (strcmp($3, "!=") == 0) strcpy($$.op, "==");
        else if (strcmp($3, ">") == 0) strcpy($$.op, "<=");
        else if (strcmp($3, "<") == 0) strcpy($$.op, ">=");
        else if (strcmp($3, ">=") == 0) strcpy($$.op, "<");
        else strcpy($$.op, ">");
        $$.right_type = OP_VAR;
        $$.right_ref = $4;
    }
    | var_ref NOT rel_op SPACES_KW {
        memset(&$$, 0, sizeof($$));
        $$.left_ref = $1;
        strcpy($$.op, (strcmp($3, "==") == 0) ? "!=" : "==");
        $$.right_type = OP_STR;
        $$.right_str = strdup("\"\"");
    }
    | var_ref NOT rel_op ZEROS_KW {
        memset(&$$, 0, sizeof($$));
        $$.left_ref = $1;
        strcpy($$.op, (strcmp($3, "==") == 0) ? "!=" : "==");
        $$.right_type = OP_NUM;
        $$.right_num = 0;
    }
    | var_ref rel_op LOW_VALUES {
        memset(&$$, 0, sizeof($$));
        $$.left_ref = $1;
        strncpy($$.op, $2, 3); $$.op[3] = '\0';
        $$.right_type = OP_STR;
        $$.right_str = strdup("\"\"");
    }
    | var_ref rel_op HIGH_VALUES {
        memset(&$$, 0, sizeof($$));
        $$.left_ref = $1;
        strncpy($$.op, $2, 3); $$.op[3] = '\0';
        $$.right_type = OP_STR;
        $$.right_str = strdup("\"\\xFF\"");
    }
    | var_ref NOT rel_op LOW_VALUES {
        memset(&$$, 0, sizeof($$));
        $$.left_ref = $1;
        strcpy($$.op, (strcmp($3, "==") == 0) ? "!=" : "==");
        $$.right_type = OP_STR;
        $$.right_str = strdup("\"\"");
    }
    | var_ref NOT rel_op HIGH_VALUES {
        memset(&$$, 0, sizeof($$));
        $$.left_ref = $1;
        strcpy($$.op, (strcmp($3, "==") == 0) ? "!=" : "==");
        $$.right_type = OP_STR;
        $$.right_str = strdup("\"\\xFF\"");
    }
    | var_ref {
        Cond88Entry *c88 = find_cond88($1.name);
        if (!c88) {
            fprintf(stderr, "Fout op regel %d: '%s' is geen geldige 88-level conditienaam\n", yylineno, $1.name);
            exit(1);
        }
        memset(&$$, 0, sizeof($$));
        $$.left_ref = make_var_ref(c88->parent_var, $1.idx_var, $1.idx_num);
        strcpy($$.op, "==");
        if (c88->is_num) {
            $$.right_type = OP_NUM;
            $$.right_num = c88->num_val;
        } else {
            $$.right_type = OP_STR;
            $$.right_str = strdup(c88->str_val);
        }
    }
    | NOT var_ref {
        Cond88Entry *c88 = find_cond88($2.name);
        if (!c88) {
            fprintf(stderr, "Fout op regel %d: '%s' is geen geldige 88-level conditienaam\n", yylineno, $2.name);
            exit(1);
        }
        memset(&$$, 0, sizeof($$));
        $$.left_ref = make_var_ref(c88->parent_var, $2.idx_var, $2.idx_num);
        strcpy($$.op, "!=");
        if (c88->is_num) {
            $$.right_type = OP_NUM;
            $$.right_num = c88->num_val;
        } else {
            $$.right_type = OP_STR;
            $$.right_str = strdup(c88->str_val);
        }
    }
    | LENGTH_KW var_ref rel_op NUMBER {
        memset(&$$, 0, sizeof($$));
        $$.left_expr = new_expr_func_len(0, NULL, $2, NULL);
        strncpy($$.op, $3, 3); $$.op[3] = '\0';
        $$.right_type = OP_NUM;
        $$.right_num = $4;
    }
    | LENGTH_KW STRING_LITERAL rel_op NUMBER {
        VarRef empty = {0};
        memset(&$$, 0, sizeof($$));
        $$.left_expr = new_expr_func_len(1, $2, empty, NULL);
        strncpy($$.op, $3, 3); $$.op[3] = '\0';
        $$.right_type = OP_NUM;
        $$.right_num = $4;
    }
    | LENGTH_KW func_call rel_op NUMBER {
        VarRef empty = {0};
        memset(&$$, 0, sizeof($$));
        $$.left_expr = new_expr_func_len(2, NULL, empty, alloc_func_call($2));
        strncpy($$.op, $3, 3); $$.op[3] = '\0';
        $$.right_type = OP_NUM;
        $$.right_num = $4;
    }
    ;

condition:
    simple_condition {
        $$ = new_cond_simple($1);
    }
    | condition AND condition {
        $$ = new_cond_logic(COND_AND, $1, $3);
    }
    | condition OR condition {
        $$ = new_cond_logic(COND_OR, $1, $3);
    }
    | LPAREN condition RPAREN {
        $$ = $2;
    }
    ;

stmt_core:
    DISPLAY display_items opt_no_advancing {
        if ($2 && $2->next == NULL && $2->is_literal == 0 &&
            $2->var_ref.idx_num == 0 && $2->var_ref.idx_var[0] == '\0' &&
            find_screen($2->var_ref.name) != NULL) {
            $$ = new_display_screen($2->var_ref.name);
        } else {
            $$ = new_display_list($2, $3);
        }
    }
    | SET var_ref TO TRUE_KW {
        Cond88Entry *c88 = find_cond88($2.name);
        if (!c88) {
            fprintf(stderr, "Fout op regel %d: Onbekende 88-level conditienaam '%s' bij SET\n", yylineno, $2.name);
            exit(1);
        }
        VarRef target = make_var_ref(c88->parent_var, $2.idx_var, $2.idx_num);
        if (c88->is_num) {
            $$ = new_move_num(target, c88->num_val);
        } else {
            $$ = new_move_str(target, strdup(c88->str_val));
        }
    }
    | CONTINUE_KW {
        $$ = NULL;
    }
    | INITIALIZE var_ref {
        if (!find_symbol($2.name)) {
            fprintf(stderr, "Fout op regel %d: Onbekende variabele '%s' in INITIALIZE\n", yylineno, $2.name);
            exit(1);
        }
        $$ = new_initialize($2);
    }
    | ACCEPT var_ref FROM accept_dt_source {
        if (!find_symbol($2.name)) {
            fprintf(stderr, "Fout op regel %d: Onbekende variabele '%s' bij ACCEPT\n", yylineno, $2.name);
            exit(1);
        }
        $$ = new_accept_datetime($2, $4);
    }
    | ACCEPT var_ref {
        if ($2.idx_num == 0 && $2.idx_var[0] == '\0' && find_screen($2.name) != NULL) {
            $$ = new_accept_screen($2.name);
        } else if (find_symbol($2.name) != NULL) {
            $$ = new_accept_var($2);
        } else {
            fprintf(stderr, "Fout op regel %d: Onbekend scherm of variabele '%s' bij ACCEPT\n", yylineno, $2.name);
            exit(1);
        }
    }
    | INSPECT var_ref TALLYING var_ref FOR CHARACTERS {
        VarRef empty = {0};
        $$ = new_inspect_tally($2, $4, 3, 1, NULL, empty);
    }
    | INSPECT var_ref TALLYING var_ref FOR inspect_mode STRING_LITERAL {
        VarRef empty = {0};
        $$ = new_inspect_tally($2, $4, $6, 1, $7, empty);
    }
    | INSPECT var_ref TALLYING var_ref FOR inspect_mode var_ref {
        $$ = new_inspect_tally($2, $4, $6, 0, NULL, $7);
    }
    | INSPECT var_ref REPLACING inspect_mode STRING_LITERAL BY STRING_LITERAL {
        VarRef empty = {0};
        $$ = new_inspect_replace($2, $4, 1, $5, empty, 1, $7, empty);
    }
    | INSPECT var_ref REPLACING inspect_mode var_ref BY STRING_LITERAL {
        VarRef empty = {0};
        $$ = new_inspect_replace($2, $4, 0, NULL, $5, 1, $7, empty);
    }
    | INSPECT var_ref REPLACING inspect_mode STRING_LITERAL BY var_ref {
        VarRef empty = {0};
        $$ = new_inspect_replace($2, $4, 1, $5, empty, 0, NULL, $7);
    }
    | INSPECT var_ref REPLACING inspect_mode var_ref BY var_ref {
        $$ = new_inspect_replace($2, $4, 0, NULL, $5, 0, NULL, $7);
    }
    | MOVE NUMBER TO var_ref {
        Symbol *s = find_symbol($4.name);
        if (!s || s->type != TYPE_NUM) {
            fprintf(stderr, "Fout op regel %d: Kan getal niet plaatsen in '%s'\n", yylineno, $4.name);
            exit(1);
        }
        $$ = new_move_num($4, $2);
    }
    | MOVE DEC_LITERAL TO var_ref {
        Symbol *s = find_symbol($4.name);
        if (!s || s->type != TYPE_NUM) {
            fprintf(stderr, "Fout op regel %d: Kan bedrag niet plaatsen in '%s'\n", yylineno, $4.name);
            exit(1);
        }
        $$ = new_move_dec($4, $2);
    }
    | MOVE var_ref TO var_ref {
        Symbol *src = find_symbol($2.name);
        Symbol *dest = find_symbol($4.name);
        if (!src || !dest) {
            fprintf(stderr, "Fout op regel %d: Onbekende variabele in MOVE\n", yylineno);
            exit(1);
        }
        if (src->type != dest->type) {
            fprintf(stderr, "Fout op regel %d: Kan '%s' niet kopiëren naar '%s' (ongelijk type)\n", yylineno, $2.name, $4.name);
            exit(1);
        }
        $$ = new_move_var($2, $4);
    }
    | MOVE STRING_LITERAL TO var_ref {
        Symbol *s = find_symbol($4.name);
        if (!s || s->type != TYPE_STR) {
            fprintf(stderr, "Fout op regel %d: Kan tekst niet plaatsen in '%s'\n", yylineno, $4.name);
            exit(1);
        }
        $$ = new_move_str($4, $2);
    }
    | MOVE func_call TO var_ref {
        Symbol *s = find_symbol($4.name);
        if (!s) {
            fprintf(stderr, "Fout op regel %d: Onbekende variabele '%s' in MOVE\n", yylineno, $4.name);
            exit(1);
        }
        if (strcasecmp($2.func_name, "NUMVAL") == 0 || strcasecmp($2.func_name, "LENGTH") == 0) {
            if (s->type != TYPE_NUM) {
                fprintf(stderr, "Fout op regel %d: Kan numerieke functie '%s' niet plaatsen in tekstveld '%s'\n",
                        yylineno, $2.func_name, $4.name);
                exit(1);
            }
            ExprNode *fn_expr = (strcasecmp($2.func_name, "LENGTH") == 0)
                ? new_expr_func_len($2.arg_is_lit, $2.arg_str, $2.arg_ref, $2.inner_func)
                : new_expr_func_numval($2.arg_is_lit, $2.arg_str, $2.arg_ref, $2.inner_func);
            $$ = new_compute($4, fn_expr);
        } else {
            if (s->type != TYPE_STR) {
                fprintf(stderr, "Fout op regel %d: Kan tekstfunctie '%s' niet plaatsen in '%s'\n",
                        yylineno, $2.func_name, $4.name);
                exit(1);
            }
            $$ = new_move_func($2, $4);
        }
    }
    | MOVE SPACES_KW TO var_ref {
        Symbol *s = find_symbol($4.name);
        if (!s || s->type != TYPE_STR) {
            fprintf(stderr, "Fout op regel %d: Kan SPACES niet plaatsen in '%s'\n", yylineno, $4.name);
            exit(1);
        }
        $$ = new_move_str($4, strdup("\"\""));
    }
    | MOVE ZEROS_KW TO var_ref {
        Symbol *s = find_symbol($4.name);
        if (!s || s->type != TYPE_NUM) {
            fprintf(stderr, "Fout op regel %d: Kan ZEROS niet plaatsen in '%s'\n", yylineno, $4.name);
            exit(1);
        }
        $$ = new_move_num($4, 0);
    }
    | MOVE LOW_VALUES TO var_ref {
        Symbol *s = find_symbol($4.name);
        if (!s || (s->type != TYPE_STR && !s->is_group)) {
            fprintf(stderr, "Fout op regel %d: Kan LOW-VALUES niet plaatsen in '%s'\n", yylineno, $4.name);
            exit(1);
        }
        $$ = new_move_low_high($4, 0);
    }
    | MOVE HIGH_VALUES TO var_ref {
        Symbol *s = find_symbol($4.name);
        if (!s || (s->type != TYPE_STR && !s->is_group)) {
            fprintf(stderr, "Fout op regel %d: Kan HIGH-VALUES niet plaatsen in '%s'\n", yylineno, $4.name);
            exit(1);
        }
        $$ = new_move_low_high($4, 1);
    }
    | ADD arith_operand TO var_ref {
        Symbol *s = find_symbol($4.name);
        if (!s || s->type != TYPE_NUM) {
            fprintf(stderr, "Fout op regel %d: Kan niet optellen bij '%s'\n", yylineno, $4.name);
            exit(1);
        }
        VarRef empty = {0};
        $$ = new_add_stmt($2, $4, 0, empty);
    }
    | ADD arith_operand TO var_ref GIVING var_ref {
        Symbol *s1 = find_symbol($4.name);
        Symbol *s2 = find_symbol($6.name);
        if (!s1 || s1->type != TYPE_NUM || !s2 || s2->type != TYPE_NUM) {
            fprintf(stderr, "Fout op regel %d: Ongeldige numerieke variabele in ADD ... GIVING\n", yylineno);
            exit(1);
        }
        $$ = new_add_stmt($2, $4, 1, $6);
    }
    | SUBTRACT arith_operand FROM var_ref {
        Symbol *s = find_symbol($4.name);
        if (!s || s->type != TYPE_NUM) {
            fprintf(stderr, "Fout op regel %d: Kan niet aftrekken van '%s'\n", yylineno, $4.name);
            exit(1);
        }
        VarRef empty = {0};
        $$ = new_sub_stmt($2, $4, 0, empty);
    }
    | SUBTRACT arith_operand FROM var_ref GIVING var_ref {
        Symbol *s1 = find_symbol($4.name);
        Symbol *s2 = find_symbol($6.name);
        if (!s1 || s1->type != TYPE_NUM || !s2 || s2->type != TYPE_NUM) {
            fprintf(stderr, "Fout op regel %d: Ongeldige numerieke variabele in SUBTRACT ... GIVING\n", yylineno);
            exit(1);
        }
        $$ = new_sub_stmt($2, $4, 1, $6);
    }
    | MULTIPLY var_ref BY arith_operand {
        Symbol *s = find_symbol($2.name);
        if (!s || s->type != TYPE_NUM) {
            fprintf(stderr, "Fout op regel %d: Kan '%s' niet vermenigvuldigen\n", yylineno, $2.name);
            exit(1);
        }
        VarRef empty = {0};
        $$ = new_mul_stmt($4, $2, 0, empty);
    }
    | MULTIPLY var_ref BY arith_operand GIVING var_ref {
        Symbol *s1 = find_symbol($2.name);
        Symbol *s2 = find_symbol($6.name);
        if (!s1 || s1->type != TYPE_NUM || !s2 || s2->type != TYPE_NUM) {
            fprintf(stderr, "Fout op regel %d: Ongeldige numerieke variabele in MULTIPLY ... GIVING\n", yylineno);
            exit(1);
        }
        $$ = new_mul_stmt($4, $2, 1, $6);
    }
    | DIVIDE arith_operand INTO var_ref {
        Symbol *s = find_symbol($4.name);
        if (!s || s->type != TYPE_NUM) {
            fprintf(stderr, "Fout op regel %d: Kan '%s' niet delen\n", yylineno, $4.name);
            exit(1);
        }
        VarRef empty = {0};
        $$ = new_div_stmt($2, $4, 0, empty);
    }
    | DIVIDE arith_operand INTO var_ref GIVING var_ref {
        Symbol *s1 = find_symbol($4.name);
        Symbol *s2 = find_symbol($6.name);
        if (!s1 || s1->type != TYPE_NUM || !s2 || s2->type != TYPE_NUM) {
            fprintf(stderr, "Fout op regel %d: Ongeldige numerieke variabele in DIVIDE ... GIVING\n", yylineno);
            exit(1);
        }
        $$ = new_div_stmt($2, $4, 1, $6);
    }
    | DIVIDE var_ref BY arith_operand GIVING var_ref {
        Symbol *s1 = find_symbol($2.name);
        Symbol *s2 = find_symbol($6.name);
        if (!s1 || s1->type != TYPE_NUM || !s2 || s2->type != TYPE_NUM) {
            fprintf(stderr, "Fout op regel %d: Ongeldige numerieke variabele in DIVIDE ... BY ... GIVING\n", yylineno);
            exit(1);
        }
        $$ = new_div_stmt($4, $2, 1, $6);
    }
    | IF condition inner_statements END_IF {
        $$ = new_if($2, $3, NULL);
    }
    | IF condition inner_statements ELSE inner_statements END_IF {
        $$ = new_if($2, $3, $5);
    }
    | PERFORM IDENTIFIER {
        $$ = new_perform_para($2);
        free($2);
    }
    | PERFORM UNTIL condition inner_statements END_PERFORM {
        $$ = new_perform_until($3, $4);
    }
    | PERFORM VARYING IDENTIFIER FROM NUMBER BY NUMBER UNTIL condition inner_statements END_PERFORM {
        $$ = new_perform_varying($3, $5, NULL, $7, $9, $10);
        free($3);
    }
    | PERFORM NUMBER TIMES inner_statements END_PERFORM {
        VarRef empty = {0};
        $$ = new_perform_times_inline(0, $2, empty, $4);
    }
    | PERFORM var_ref TIMES inner_statements END_PERFORM {
        $$ = new_perform_times_inline(1, 0, $2, $4);
    }
    | PERFORM IDENTIFIER NUMBER TIMES {
        VarRef empty = {0};
        $$ = new_perform_times_para($2, 0, $3, empty);
        free($2);
    }
    | PERFORM IDENTIFIER var_ref TIMES {
        $$ = new_perform_times_para($2, 1, 0, $3);
        free($2);
    }
	| CALL STRING_LITERAL {
        $$ = new_call_stmt($2, NULL);
        free($2);
    }
    | CALL STRING_LITERAL USING call_args {
        $$ = new_call_stmt($2, $4);
        free($2);
    }
    | EXIT_KW PROGRAM_KW {
        $$ = new_exit_program();
    }
    | EXIT_KW PARAGRAPH_KW {
        $$ = new_exit_program();
    }    
    | GOBACK {
        $$ = new_exit_program();
    }	
    | PERFORM VARYING IDENTIFIER FROM IDENTIFIER BY NUMBER UNTIL condition inner_statements END_PERFORM {
        $$ = new_perform_varying($3, 0, $5, $7, $9, $10);
        free($3); free($5);
    }
    | EVALUATE var_ref when_clauses END_EVALUATE {
        if (!find_symbol($2.name)) {
            fprintf(stderr, "Fout op regel %d: Onbekende variabele '%s' in EVALUATE\n", yylineno, $2.name);
            exit(1);
        }
        $$ = new_evaluate(0, $2, $3);
    }
    | EVALUATE TRUE_KW when_true_clauses END_EVALUATE {
        VarRef empty_ref = {0};
        $$ = new_evaluate(1, empty_ref, $3);
    }
    | COMPUTE var_ref EQ expr {
        Symbol *s = find_symbol($2.name);
        if (!s || s->type != TYPE_NUM) {
            fprintf(stderr, "Fout op regel %d: Doelvariabele '%s' in COMPUTE is geen getal\n", yylineno, $2.name);
            exit(1);
        }
        $$ = new_compute($2, $4);
    }
    | OPEN OUTPUT IDENTIFIER {
        $$ = new_open_file($3, "w");
        free($3);
    }
    | OPEN EXTEND IDENTIFIER {
        $$ = new_open_file($3, "a");
        free($3);
    }
    | OPEN INPUT IDENTIFIER {
        $$ = new_open_file($3, "r");
        free($3);
    }
    | OPEN I_O IDENTIFIER {
        $$ = new_open_file($3, "r+");
        free($3);
    }
    | WRITE IDENTIFIER {
        $$ = new_write_record($2);
        free($2);
    }
    | WRITE IDENTIFIER INVALID KEY inner_statements END_WRITE {
        $$ = new_write_indexed($2, $5, NULL);
        free($2);
    }
    | WRITE IDENTIFIER INVALID KEY inner_statements NOT INVALID KEY inner_statements END_WRITE {
        $$ = new_write_indexed($2, $5, $9);
        free($2);
    }
    | REWRITE IDENTIFIER {
        $$ = new_rewrite_indexed($2, NULL, NULL);
        free($2);
    }
    | REWRITE IDENTIFIER INVALID KEY inner_statements END_REWRITE {
        $$ = new_rewrite_indexed($2, $5, NULL);
        free($2);
    }
    | REWRITE IDENTIFIER INVALID KEY inner_statements NOT INVALID KEY inner_statements END_REWRITE {
        $$ = new_rewrite_indexed($2, $5, $9);
        free($2);
    }
    | DELETE IDENTIFIER opt_record_kw {
        $$ = new_delete_indexed($2, NULL, NULL);
        free($2);
    }
    | DELETE IDENTIFIER opt_record_kw INVALID KEY inner_statements END_DELETE {
        $$ = new_delete_indexed($2, $6, NULL);
        free($2);
    }
    | DELETE IDENTIFIER opt_record_kw INVALID KEY inner_statements NOT INVALID KEY inner_statements END_DELETE {
        $$ = new_delete_indexed($2, $6, $10);
        free($2);
    }
    | READ IDENTIFIER {
        $$ = new_read_file($2, NULL, NULL);
        free($2);
    }
    | READ IDENTIFIER AT END_KW inner_statements END_READ {
        $$ = new_read_file($2, $5, NULL);
        free($2);
    }
    | READ IDENTIFIER AT END_KW inner_statements NOT AT END_KW inner_statements END_READ {
        $$ = new_read_file($2, $5, $9);
        free($2);
    }
    | READ IDENTIFIER INVALID KEY inner_statements END_READ {
        $$ = new_read_random($2, $5, NULL);
        free($2);
    }
    | READ IDENTIFIER INVALID KEY inner_statements NOT INVALID KEY inner_statements END_READ {
        $$ = new_read_random($2, $5, $9);
        free($2);
    }
    | READ IDENTIFIER NEXT opt_record_kw {
        $$ = new_read_next($2, NULL, NULL);
        free($2);
    }
    | READ IDENTIFIER NEXT opt_record_kw AT END_KW inner_statements END_READ {
        $$ = new_read_next($2, $7, NULL);
        free($2);
    }
    | READ IDENTIFIER NEXT opt_record_kw AT END_KW inner_statements NOT AT END_KW inner_statements END_READ {
        $$ = new_read_next($2, $7, $11);
        free($2);
    }
    | READ IDENTIFIER PREVIOUS opt_record_kw {
        $$ = new_read_previous($2, NULL, NULL);
        free($2);
    }
    | READ IDENTIFIER PREVIOUS opt_record_kw AT END_KW inner_statements END_READ {
        $$ = new_read_previous($2, $7, NULL);
        free($2);
    }
    | READ IDENTIFIER PREVIOUS opt_record_kw AT END_KW inner_statements NOT AT END_KW inner_statements END_READ {
        $$ = new_read_previous($2, $7, $11);
        free($2);
    }
    | READ IDENTIFIER KEY opt_is IDENTIFIER INVALID KEY inner_statements END_READ {
        $$ = new_read_random_key($2, $5, $8, NULL);
        free($2); free($5);
    }
    | READ IDENTIFIER KEY opt_is IDENTIFIER INVALID KEY inner_statements NOT INVALID KEY inner_statements END_READ {
        $$ = new_read_random_key($2, $5, $8, $12);
        free($2); free($5);
    }
    | START IDENTIFIER KEY opt_is start_op IDENTIFIER INVALID KEY inner_statements END_START {
        $$ = new_start_indexed($2, $5, $6, $9, NULL);
        free($2); free($6);
    }
    | START IDENTIFIER KEY opt_is start_op IDENTIFIER INVALID KEY inner_statements NOT INVALID KEY inner_statements END_START {
        $$ = new_start_indexed($2, $5, $6, $9, $13);
        free($2); free($6);
    }
    | CLOSE IDENTIFIER {
        $$ = new_close_file($2);
        free($2);
    }
    | STOP RUN {
        $$ = new_stop_run();
    }
    | STRING_KW string_parts INTO var_ref opt_end_string {
        $$ = new_string_stmt($2, $4);
    }
    | UNSTRING_KW var_ref DELIMITED opt_by opt_all SPACES_KW INTO unstring_targets opt_end_unstring {
        $$ = new_unstring_stmt($2, 1, NULL, $8);
    }
    | UNSTRING_KW var_ref DELIMITED opt_by opt_all STRING_LITERAL INTO unstring_targets opt_end_unstring {
        $$ = new_unstring_stmt($2, 0, $6, $8);
    }
    | SET var_ref TO NUMBER {
        Symbol *s = find_symbol($2.name);
        if (!s || s->type != TYPE_NUM) {
            fprintf(stderr, "Fout op regel %d: Ongeldige index '%s' bij SET\n", yylineno, $2.name);
            exit(1);
        }
        $$ = new_move_num($2, $4);
    }
    | SET var_ref TO var_ref {
        Symbol *s = find_symbol($2.name);
        if (!s || s->type != TYPE_NUM) {
            fprintf(stderr, "Fout op regel %d: Ongeldige index '%s' bij SET\n", yylineno, $2.name);
            exit(1);
        }
        $$ = new_move_var($4, $2);
    }
    | SET IDENTIFIER UP BY NUMBER {
        $$ = new_add_num($2, $5);
        free($2);
    }
    | SET IDENTIFIER DOWN BY NUMBER {
        $$ = new_sub_num($2, $5);
        free($2);
    }
    | SEARCH IDENTIFIER opt_search_at_end search_whens END_SEARCH {
        $$ = new_search($2, $3, $4);
        free($2);
    }
    ;

arith_operand:
    NUMBER {
        $$ = new_expr_num($1);
    }
    | DEC_LITERAL {
        $$ = new_expr_dec($1);
    }
    | var_ref {
        Symbol *s = find_symbol($1.name);
        if (!s || s->type != TYPE_NUM) {
            fprintf(stderr, "Fout op regel %d: Variabele '%s' is niet gedeclareerd of geen getal\n", yylineno, $1.name);
            exit(1);
        }
        $$ = new_expr_var($1);
    }
    ;

display_items:
    display_item { $$ = $1; }
    | display_items display_item { $$ = append_display_item($1, $2); }
    ;

display_item:
    STRING_LITERAL {
        $$ = new_display_item_str($1);
    }
    | var_ref {
        $$ = new_display_item_var($1);
    }
    | func_call {
        $$ = new_display_item_func($1);
    }    
    ;

inspect_mode:
    ALL         { $$ = 0; }
    | LEADING   { $$ = 1; }
    | FIRST     { $$ = 2; }
    ;

accept_dt_source:
    DATE_KW                 { $$ = 1; }
    | DATE_KW YYYYMMDD_KW   { $$ = 2; }
    | TIME_KW               { $$ = 3; }
    | DAY_OF_WEEK_KW        { $$ = 4; }
    | COMMAND_LINE_KW       { $$ = 5; }
    ;

opt_no_advancing:
    /* leeg */                { $$ = 0; }
    | NO ADVANCING            { $$ = 1; }
    | WITH NO ADVANCING       { $$ = 1; }
    ;

opt_search_at_end:
    /* leeg */                        { $$ = NULL; }
    | AT END_KW inner_statements      { $$ = $3; }
    ;

search_whens:
    search_when                       { $$ = $1; }
    | search_whens search_when        { $$ = append_when($1, $2); }
    ;

search_when:
    WHEN condition inner_statements   { $$ = new_when_cond($2, $3); }
    ;

opt_record_kw: /* leeg */ { $$ = NULL; } | RECORD { $$ = NULL; } ;

start_op:
    EQ   { $$ = 1; } /* COB_START_EQ */
    | GT { $$ = 2; } /* COB_START_GT */
    | GE { $$ = 3; } /* COB_START_GE */
    | LT { $$ = 4; } /* COB_START_LT */
    | LE { $$ = 5; } /* COB_START_LE */
    ;

expr:
    NUMBER {
        $$ = new_expr_num($1);
    }
    | DEC_LITERAL {
        $$ = new_expr_dec($1);
    }
    | var_ref {
        Symbol *s = find_symbol($1.name);
        if (!s || s->type != TYPE_NUM) {
            fprintf(stderr, "Fout op regel %d: Variabele '%s' is niet gedeclareerd of geen getal\n", yylineno, $1.name);
            exit(1);
        }
        $$ = new_expr_var($1);
    }
    | expr PLUS expr {
        $$ = new_expr_binop('+', $1, $3);
    }
    | expr MINUS expr {
        $$ = new_expr_binop('-', $1, $3);
    }
    | expr MUL expr {
        $$ = new_expr_binop('*', $1, $3);
    }
    | expr DIV expr {
        $$ = new_expr_binop('/', $1, $3);
    }
    | LPAREN expr RPAREN {
        $$ = $2;
    }
    | FUNCTION_KW IDENTIFIER LPAREN STRING_LITERAL RPAREN {
        VarRef empty = {0};
        if (strcasecmp($2, "LENGTH") == 0) $$ = new_expr_func_len(1, $4, empty, NULL);
        else if (strcasecmp($2, "NUMVAL") == 0) $$ = new_expr_func_numval(1, $4, empty, NULL);
        else { fprintf(stderr, "Fout op regel %d: Onbekende numerieke functie '%s'\n", yylineno, $2); exit(1); }
        free($2);
    }
    | FUNCTION_KW IDENTIFIER LPAREN var_ref RPAREN {
        if (strcasecmp($2, "LENGTH") == 0) $$ = new_expr_func_len(0, NULL, $4, NULL);
        else if (strcasecmp($2, "NUMVAL") == 0) $$ = new_expr_func_numval(0, NULL, $4, NULL);
        else { fprintf(stderr, "Fout op regel %d: Onbekende numerieke functie '%s'\n", yylineno, $2); exit(1); }
        free($2);
    }
    | FUNCTION_KW IDENTIFIER LPAREN func_call RPAREN {
        VarRef empty = {0};
        if (strcasecmp($2, "LENGTH") == 0) $$ = new_expr_func_len(2, NULL, empty, alloc_func_call($4));
        else if (strcasecmp($2, "NUMVAL") == 0) $$ = new_expr_func_numval(2, NULL, empty, alloc_func_call($4));
        else { fprintf(stderr, "Fout op regel %d: Onbekende numerieke functie '%s'\n", yylineno, $2); exit(1); }
        free($2);
    }
    | FUNCTION_KW LENGTH_KW LPAREN STRING_LITERAL RPAREN {
        VarRef empty = {0};
        $$ = new_expr_func_len(1, $4, empty, NULL);
    }
    | FUNCTION_KW LENGTH_KW LPAREN var_ref RPAREN {
        $$ = new_expr_func_len(0, NULL, $4, NULL);
    }
    | FUNCTION_KW LENGTH_KW LPAREN func_call RPAREN {
        VarRef empty = {0};
        $$ = new_expr_func_len(2, NULL, empty, alloc_func_call($4));
    }
    ;

when_clauses:
    when_clause { $$ = $1; }
    | when_clauses when_clause { $$ = append_when($1, $2); }
    ;

when_clause:
    WHEN NUMBER inner_statements {
        VarRef empty = {0};
        $$ = new_when_val(OP_NUM, $2, NULL, NULL, empty, $3);
    }
    | WHEN DEC_LITERAL inner_statements {
        VarRef empty = {0};
        $$ = new_when_val(OP_DEC, 0, $2, NULL, empty, $3);
    }
    | WHEN STRING_LITERAL inner_statements {
        VarRef empty = {0};
        $$ = new_when_val(OP_STR, 0, NULL, $2, empty, $3);
    }
    | WHEN var_ref inner_statements {
        $$ = new_when_val(OP_VAR, 0, NULL, NULL, $2, $3);
    }
    | WHEN OTHER inner_statements {
        $$ = new_when_other($3);
    }
    ;

when_true_clauses:
    when_true_clause { $$ = $1; }
    | when_true_clauses when_true_clause { $$ = append_when($1, $2); }
    ;

when_true_clause:
    WHEN condition inner_statements {
        $$ = new_when_cond($2, $3);
    }
    | WHEN OTHER inner_statements {
        $$ = new_when_other($3);
    }
    ;

opt_by:         
    /* leeg */ 
    | BY
    ;
opt_all:        /* leeg */ | ALL ;    
opt_end_string: /* leeg */ | END_STRING ;
opt_end_unstring: /* leeg */ | END_UNSTRING ;

opt_delimited:
    /* leeg */ { $$.dtype = 0; $$.dstr = NULL; }
    | DELIMITED opt_by SIZE_KW { $$.dtype = 0; $$.dstr = NULL; }
    | DELIMITED opt_by SPACES_KW { $$.dtype = 1; $$.dstr = NULL; }
    | DELIMITED opt_by STRING_LITERAL { $$.dtype = 2; $$.dstr = $3; }
    ;

string_parts:
    string_part { $$ = $1; }
    | string_parts string_part { $$ = append_string_part($1, $2); }
    ;

string_part:
    STRING_LITERAL opt_delimited {
        $$ = new_string_part_lit($1, $2.dtype, $2.dstr);
    }
    | var_ref opt_delimited {
        $$ = new_string_part_var($1, $2.dtype, $2.dstr);
    }
    | func_call opt_delimited {
        $$ = new_string_part_func($1, $2.dtype, $2.dstr);
    }
    ;

unstring_targets:
    var_ref { $$ = new_unstring_target($1); }
    | unstring_targets var_ref { $$ = append_unstring_target($1, new_unstring_target($2)); }
    ;

opt_by_mode:
    /* leeg */         { $$ = 0; } /* Standaard: BY REFERENCE */
    | BY REFERENCE     { $$ = 0; }
    | REFERENCE        { $$ = 0; }
    | BY CONTENT       { $$ = 1; }
    | CONTENT          { $$ = 1; }
    ;

call_args:
    call_arg { $$ = $1; }
    | call_args call_arg { $$ = append_call_arg($1, $2); }
    ;

call_arg:
    opt_by_mode var_ref {
        if (!find_symbol($2.name)) {
            fprintf(stderr, "Fout op regel %d: Onbekende variabele '%s' in CALL USING\n", yylineno, $2.name);
            exit(1);
        }
        $$ = new_call_arg_var($2, $1);
    }
    | opt_by_mode NUMBER {
        $$ = new_call_arg_lit(1, $2, NULL);
    }
    | opt_by_mode STRING_LITERAL {
        $$ = new_call_arg_lit(0, 0, $2);
    }
    ;
	
%%

void yyerror(const char *s) {
    parse_failed = 1;
    fprintf(stderr, "Fout op regel %d bij '%s': %s\n", yylineno, yytext, s);
}

int main(int argc, char **argv) {
    if (argc < 2) {
        fprintf(stderr, "Gebruik: %s <bestand.cob>\n", argv[0]);
        return 1;
    }

    yyin = preprocess_cobol(argv[1]);
    if (!yyin) return 1;

    out = fopen("output.c", "w");
    if (!out) return 1;

    yyparse();

    fclose(yyin);
    fclose(out);
    return parse_failed;
}
