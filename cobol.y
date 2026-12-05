%{
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "ast.h"
#include "symtab.h"

extern int yylex();
extern FILE *yyin;
extern int yylineno;
extern char *yytext;

FILE* preprocess_cobol(const char *input_filename);
void yyerror(const char *s);
FILE *out;
char current_01_record[64] = "";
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
        int has_val;
        int is_dec;
        int num_val;
        char *str_val;
    } init_val;
}

%token ENVIRONMENT INPUT_OUTPUT FILE_CONTROL SELECT ASSIGN ORGANIZATION IS LINE SEQUENTIAL
%token FILE_KW FD OPEN OUTPUT EXTEND INPUT READ WRITE CLOSE AT END_KW NOT END_READ
%token IDENTIFICATION DIVISION PROGRAM_ID DATA WORKING_STORAGE SECTION PIC VALUE
%token PROCEDURE DISPLAY MOVE TO ADD SUBTRACT FROM MULTIPLY BY DIVIDE INTO GIVING
%token IF ELSE END_IF PERFORM UNTIL END_PERFORM
%token STOP RUN DOT EQ GT LT GE LE NE
%token <str> STRING_LITERAL IDENTIFIER PIC_PATTERN DEC_LITERAL
%token <num> NUMBER
%token COMPUTE PLUS MINUS MUL DIV LPAREN RPAREN
%token AND OR

%left OR
%left AND
%left PLUS MINUS
%left MUL DIV

%type <expr> expr
%type <str> rel_op
%type <node> top_statements plain_statements plain_statement paragraphs paragraph inner_statements stmt_core
%type <cond> condition
%type <simple_cond> simple_condition
%type <init_val> opt_value

%%

program:
    id_division env_division data_division proc_division
    ;

id_division:
    IDENTIFICATION DIVISION DOT
    PROGRAM_ID DOT IDENTIFIER DOT {
        fprintf(out, "/* Gegenereerd uit COBOL programma: %s */\n", $6);
        fprintf(out, "#include <stdio.h>\n#include <string.h>\n#include <stdlib.h>\n\n");
        free($6);
    }
    ;

env_division:
    /* leeg */
    | ENVIRONMENT DIVISION DOT INPUT_OUTPUT SECTION DOT FILE_CONTROL DOT file_controls
    ;

file_controls:
    /* leeg */
    | file_controls file_control
    ;

file_control:
    SELECT IDENTIFIER ASSIGN TO STRING_LITERAL opt_org DOT {
        add_file($2, $5);
        char c_name[64];
        to_c_name($2, c_name);
        fprintf(out, "FILE *fp_%s = NULL;\n", c_name);
        free($2);
        free($5);
    }
    ;

opt_org:
    /* leeg */
    | ORGANIZATION IS LINE SEQUENTIAL
    | ORGANIZATION LINE SEQUENTIAL
    ;

data_division:
    | DATA DIVISION DOT file_section working_storage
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
        int len = ($7[1] == '(') ? atoi($7 + 2) : 1;
        add_symbol($5, TYPE_STR, len, 0, 0, 0, 0, $7);
        fprintf(out, "char %s[%d] = \"\";\n", c_name, len + 1);
        current_01_record[0] = '\0';
        free($2); free($5); free($7);
    }
    | FD IDENTIFIER DOT NUMBER IDENTIFIER DOT {
        set_file_record($2, $5);
        add_symbol($5, TYPE_STR, 0, 0, 0, 0, 0, "");
        strncpy(current_01_record, $5, 63);
        current_01_record[63] = '\0';
        fprintf(out, "struct {\n");
        free($2); free($5);
    } sub_fields {
        char c_name[64];
        to_c_name(current_01_record, c_name);
        fprintf(out, "} %s;\n", c_name);
        current_01_record[0] = '\0';
    }
    ;

sub_fields:
    sub_field
    | sub_fields sub_field
    ;

sub_field:
    NUMBER IDENTIFIER PIC PIC_PATTERN DOT {
        int is_signed = (toupper((unsigned char)$4[0]) == 'S');
        const char *pat = is_signed ? $4 + 1 : $4;
        char pic_type = toupper((unsigned char)pat[0]);
        char c_name[64];
        to_c_name($2, c_name);

        if (pic_type == '9' || pic_type == 'Z') {
            int len = (pat[1] == '(') ? atoi(pat + 2) : 1;
            add_symbol($2, TYPE_NUM, len, 0, 0, 0, is_signed, $4);
            fprintf(out, "    long long %s;\n", c_name);
        } else {
            int len = (pat[1] == '(') ? atoi(pat + 2) : 1;
            add_symbol($2, TYPE_STR, len, 0, 0, 0, 0, $4);
            fprintf(out, "    char %s[%d];\n", c_name, len + 1);
        }
        set_symbol_parent($2, current_01_record);
        free($2); free($4);
    }
    ;

working_storage:
    | WORKING_STORAGE SECTION DOT var_declarations
    ;

var_declarations:
    | var_declarations var_decl
    ;

opt_value:
    /* leeg */ {
        $$.has_val = 0; $$.is_dec = 0; $$.num_val = 0; $$.str_val = NULL;
    }
    | VALUE NUMBER {
        $$.has_val = 1; $$.is_dec = 0; $$.num_val = $2; $$.str_val = NULL;
    }
    | VALUE DEC_LITERAL {
        $$.has_val = 1; $$.is_dec = 1; $$.num_val = 0; $$.str_val = $2;
    }
    | VALUE STRING_LITERAL {
        $$.has_val = 1; $$.is_dec = 0; $$.num_val = 0; $$.str_val = $2;
    }
    ;

var_decl:
    NUMBER IDENTIFIER PIC PIC_PATTERN opt_value DOT {
        int is_signed = (toupper((unsigned char)$4[0]) == 'S');
        const char *pat = is_signed ? $4 + 1 : $4;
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

            add_symbol($2, TYPE_NUM, int_digits + scale, scale, is_edited, has_dot, is_signed, $4);
            long long init_v = 0;
            if ($5.has_val) {
                if ($5.is_dec) {
                    init_v = parse_scaled_decimal($5.str_val, scale);
                    free($5.str_val);
                } else {
                    init_v = (long long)$5.num_val * pow10_int(scale);
                }
            }
            fprintf(out, "long long %s = %lldLL;\n", c_name, init_v);
        } else {
            int len = (pat[1] == '(') ? atoi(pat + 2) : 1;
            add_symbol($2, TYPE_STR, len, 0, 0, 0, 0, $4);
            if ($5.has_val && $5.str_val) {
                fprintf(out, "char %s[%d] = %s;\n", c_name, len + 1, $5.str_val);
                free($5.str_val);
            } else {
                fprintf(out, "char %s[%d] = \"\";\n", c_name, len + 1);
            }
        }
        free($2);
        free($4);
    }
    ;

proc_division:
    PROCEDURE DIVISION DOT top_statements {
        generate_c_code($4, out);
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
    IDENTIFIER rel_op NUMBER {
        strncpy($$.left_var, $1, 63); $$.left_var[63] = '\0';
        strncpy($$.op, $2, 3); $$.op[3] = '\0';
        $$.right_type = OP_NUM;
        $$.right_num = $3;
        free($1);
    }
    | IDENTIFIER rel_op DEC_LITERAL {
        strncpy($$.left_var, $1, 63); $$.left_var[63] = '\0';
        strncpy($$.op, $2, 3); $$.op[3] = '\0';
        $$.right_type = OP_DEC;
        $$.right_dec = $3;
        free($1);
    }
    | IDENTIFIER rel_op STRING_LITERAL {
        strncpy($$.left_var, $1, 63); $$.left_var[63] = '\0';
        strncpy($$.op, $2, 3); $$.op[3] = '\0';
        $$.right_type = OP_STR;
        $$.right_str = $3;
        free($1);
    }
    | IDENTIFIER rel_op IDENTIFIER {
        strncpy($$.left_var, $1, 63); $$.left_var[63] = '\0';
        strncpy($$.op, $2, 3); $$.op[3] = '\0';
        $$.right_type = OP_VAR;
        strncpy($$.right_var, $3, 63); $$.right_var[63] = '\0';
        free($1); free($3);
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
    DISPLAY STRING_LITERAL {
        $$ = new_display_str($2);
    }
    | DISPLAY IDENTIFIER {
        $$ = new_display_var($2);
        free($2);
    }
    | MOVE NUMBER TO IDENTIFIER {
        Symbol *s = find_symbol($4);
        if (!s || s->type != TYPE_NUM) {
            fprintf(stderr, "Fout op regel %d: Kan getal niet plaatsen in '%s'\n", yylineno, $4);
            exit(1);
        }
        $$ = new_move_num($4, $2);
        free($4);
    }
    | MOVE DEC_LITERAL TO IDENTIFIER {
        Symbol *s = find_symbol($4);
        if (!s || s->type != TYPE_NUM) {
            fprintf(stderr, "Fout op regel %d: Kan bedrag niet plaatsen in '%s'\n", yylineno, $4);
            exit(1);
        }
        $$ = new_move_dec($4, $2);
        free($4);
    }
    | MOVE IDENTIFIER TO IDENTIFIER {
        Symbol *src = find_symbol($2);
        Symbol *dest = find_symbol($4);
        if (!src || !dest) {
            fprintf(stderr, "Fout op regel %d: Onbekende variabele in MOVE\n", yylineno);
            exit(1);
        }
        if (src->type != dest->type) {
            fprintf(stderr, "Fout op regel %d: Kan '%s' niet kopiëren naar '%s' (ongelijk type)\n", yylineno, $2, $4);
            exit(1);
        }
        $$ = new_move_var($2, $4);
        free($2); free($4);
    }
    | MOVE STRING_LITERAL TO IDENTIFIER {
        Symbol *s = find_symbol($4);
        if (!s || s->type != TYPE_STR) {
            fprintf(stderr, "Fout op regel %d: Kan tekst niet plaatsen in '%s'\n", yylineno, $4);
            exit(1);
        }
        $$ = new_move_str($4, $2);
        free($4);
    }
    | ADD NUMBER TO IDENTIFIER {
        Symbol *s = find_symbol($4);
        if (!s || s->type != TYPE_NUM) {
            fprintf(stderr, "Fout op regel %d: Kan niet optellen bij '%s'\n", yylineno, $4);
            exit(1);
        }
        $$ = new_add_num($4, $2);
        free($4);
    }
    | SUBTRACT NUMBER FROM IDENTIFIER {
        Symbol *s = find_symbol($4);
        if (!s || s->type != TYPE_NUM) {
            fprintf(stderr, "Fout op regel %d: Kan niet aftrekken van '%s'\n", yylineno, $4);
            exit(1);
        }
        $$ = new_sub_num($4, $2);
        free($4);
    }
    | MULTIPLY IDENTIFIER BY NUMBER {
        Symbol *s = find_symbol($2);
        if (!s || s->type != TYPE_NUM) {
            fprintf(stderr, "Fout op regel %d: Kan '%s' niet vermenigvuldigen\n", yylineno, $2);
            exit(1);
        }
        $$ = new_mul_num($2, $4);
        free($2);
    }
    | DIVIDE NUMBER INTO IDENTIFIER {
        Symbol *s = find_symbol($4);
        if (!s || s->type != TYPE_NUM) {
            fprintf(stderr, "Fout op regel %d: Kan '%s' niet delen\n", yylineno, $4);
            exit(1);
        }
        $$ = new_div_num($4, $2);
        free($4);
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
    | COMPUTE IDENTIFIER EQ expr {
        Symbol *s = find_symbol($2);
        if (!s || s->type != TYPE_NUM) {
            fprintf(stderr, "Fout op regel %d: Doelvariabele '%s' in COMPUTE is geen getal\n", yylineno, $2);
            exit(1);
        }
        $$ = new_compute($2, $4);
        free($2);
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
    | WRITE IDENTIFIER {
        $$ = new_write_record($2);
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
    | CLOSE IDENTIFIER {
        $$ = new_close_file($2);
        free($2);
    }
    | STOP RUN {
        $$ = new_stop_run();
    }
    ;

expr:
    NUMBER {
        $$ = new_expr_num($1);
    }
    | DEC_LITERAL {
        $$ = new_expr_dec($1);
    }
    | IDENTIFIER {
        Symbol *s = find_symbol($1);
        if (!s || s->type != TYPE_NUM) {
            fprintf(stderr, "Fout op regel %d: Variabele '%s' is niet gedeclareerd of geen getal\n", yylineno, $1);
            exit(1);
        }
        $$ = new_expr_var($1);
        free($1);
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
    ;

%%

void yyerror(const char *s) {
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
    return 0;
}
