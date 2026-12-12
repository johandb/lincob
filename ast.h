#ifndef AST_H
#define AST_H

#include <stdio.h>

/* Statement-types voor de AST */
typedef enum {
    NODE_DISPLAY_STR,
    NODE_DISPLAY_VAR,
    NODE_DISPLAY_SCREEN,
    NODE_DISPLAY_LIST,
    NODE_ACCEPT_SCREEN,
    NODE_ACCEPT_VAR,
    NODE_MOVE_NUM,
    NODE_MOVE_STR,
    NODE_MOVE_DEC,
    NODE_MOVE_VAR,
    NODE_ADD_NUM,
    NODE_SUB_NUM,
    NODE_MUL_NUM,
    NODE_DIV_NUM,
    NODE_ADD_STMT,
    NODE_SUB_STMT,
    NODE_MUL_STMT,
    NODE_DIV_STMT,
    NODE_COMPUTE,
    NODE_IF,
    NODE_INITIALIZE,
    NODE_EVALUATE,
    NODE_PERFORM_UNTIL,
    NODE_PERFORM_VARYING,
    NODE_PERFORM_PARA,
    NODE_PERFORM_TIMES,
    NODE_PARAGRAPH,
    NODE_OPEN_FILE,
    NODE_WRITE_RECORD,
    NODE_READ_FILE,
    NODE_CLOSE_FILE,
    NODE_STOP_RUN,
    NODE_WRITE_INDEXED,
    NODE_REWRITE_INDEXED,
    NODE_DELETE_INDEXED,
    NODE_READ_RANDOM,
    NODE_READ_NEXT,
    NODE_READ_PREVIOUS,
    NODE_START_INDEXED,
    NODE_STRING,
    NODE_UNSTRING,
    NODE_INSPECT_TALLY,
    NODE_INSPECT_REPLACE,    
    NODE_CALL,
    NODE_EXIT_PROGRAM,
    NODE_ACCEPT_DATETIME,
    NODE_SEARCH,
    NODE_MOVE_FUNC,
    NODE_MOVE_LOW_HIGH,
} NodeType;

/* Variabele-referentie (met optionele array-index voor OCCURS) */
typedef struct {
    char name[64];
    char idx_var[64];
    int idx_num;
    int has_refmod;         /* 1 als (start:lengte) is gebruikt */
    int refmod_start_num;   /* Vaste startpositie (1-gebaseerd) */
    char refmod_start_var[64];
    int refmod_len_num;     /* Vaste lengte (-1 als weggelaten, bijv. VAR(3:)) */
    char refmod_len_var[64];
} VarRef;

/* Expressie-types en struct voor COMPUTE */
typedef enum {
    EXPR_NUM,
    EXPR_DEC,
    EXPR_VAR,
    EXPR_BINOP,
    EXPR_FUNC_LEN,
    EXPR_FUNC_NUMVAL
} ExprType;

typedef struct ExprNode {
    ExprType type;
    union {
        int num;
        char *dec_str;
        VarRef var_ref;
        struct {
            char op;
            struct ExprNode *left;
            struct ExprNode *right;
        } binop;
        struct {
            int is_lit;     /* 0 = VarRef, 1 = STRING_LITERAL, 2 = geneste FuncCall */
            char *lit_str;
            VarRef var_ref;
            struct FuncCall *inner_func;
        } func_arg;        
    } data;
} ExprNode;

/* Voorwaarden voor IF, PERFORM UNTIL en EVALUATE */
typedef enum {
    COND_SIMPLE,
    COND_AND,
    COND_OR
} CondType;

typedef enum {
    OP_NUM,
    OP_DEC,
    OP_STR,
    OP_VAR,
    OP_NUMERIC,
    OP_NOT_NUMERIC
} OperandType;

typedef struct Condition {
    CondType type;
    /* Voor COND_SIMPLE */
    VarRef left_ref;
    ExprNode *left_expr; /* Optioneel: voor expressies zoals LENGTH OF ... */
    char op[4];          /* "==", ">", "<", ">=", "<=", "!=" */
    OperandType right_type;
    int right_num;
    char *right_dec;
    char *right_str;
    VarRef right_ref;
    /* Voor COND_AND / COND_OR */
    struct Condition *left;
    struct Condition *right;
} Condition;

/* 5. Takken voor EVALUATE / WHEN */
typedef struct WhenBranch {
    int is_other;
    OperandType val_type;
    int num_val;
    char *dec_val;
    char *str_val;
    VarRef var_ref;
    Condition *cond;
    struct ASTNode *body;
    struct WhenBranch *next;
} WhenBranch;

typedef struct FuncCall {
    char func_name[64];
    int has_arg;
    int arg_is_lit;         /* 0 = VarRef, 1 = STRING_LITERAL, 2 = geneste FuncCall */
    char *arg_str;
    VarRef arg_ref;
    struct FuncCall *inner_func;
} FuncCall;

typedef struct StringPart {
    int is_literal;         /* 1 = STRING_LITERAL, 0 = VarRef, 2 = FuncCall */
    char *literal_str;
    VarRef var_ref;
    FuncCall func_call;
    int delim_type;         /* 0 = SIZE, 1 = SPACE, 2 = LITERAL */
    char *delim_str;
    struct StringPart *next;
} StringPart;

typedef struct UnstringTarget {
    VarRef var_ref;
    struct UnstringTarget *next;
} UnstringTarget;

/* Voeg CallArg struct toe boven ASTNode */
typedef struct CallArg {
    int by_content;         /* 0 = BY REFERENCE (standaard), 1 = BY CONTENT */
    int is_literal;         /* 1 = literal, 0 = var_ref */
    int num_val;
    char *str_val;
    VarRef var_ref;
    struct CallArg *next;
} CallArg;

typedef struct DisplayItem {
    int is_literal;         /* 1 = string literal, 0 = var_ref, 2 = func_call */
    char *str_val;
    VarRef var_ref;
    FuncCall func_call;
    struct DisplayItem *next;
} DisplayItem;

/* 6. De hoofd-node van de Abstract Syntax Tree */
typedef struct ASTNode {
    NodeType type;
    struct ASTNode *next;

    union {
        char *str_val;
        VarRef display_var;
        VarRef accept_var;
        struct { char screen_name[64]; } screen_stmt;
        struct { VarRef target; int num; } move_num;
        struct { VarRef target; char *str; } move_str;
        struct { VarRef target; char *dec_str; } move_dec;
        struct { VarRef src; VarRef dest; } move_var;
        struct { char var_name[64]; int num; } add_num;
        struct {
            struct ExprNode *val_expr;
            VarRef target;
            int has_giving;
            VarRef giving_target;
        } arith_stmt;
        struct {
            VarRef target;
            struct ExprNode *expr;
        } compute_stmt;
        struct {
            Condition *cond;
            struct ASTNode *then_branch;
            struct ASTNode *else_branch;
        } if_stmt;
        struct {
            int is_true;
            VarRef subject_ref;
            WhenBranch *branches;
        } eval_stmt;
        struct {
            Condition *cond;
            struct ASTNode *body;
        } perform_stmt;
        struct {
            char var_name[64];
            int from_num;
            char from_var[64];
            int by_num;
            Condition *until_cond;
            struct ASTNode *body;
        } perform_varying;
        struct { char para_name[64]; } perform_para;
        struct {
            char name[64];
            struct ASTNode *body;
        } paragraph;
        struct { char file_name[64]; char mode[8]; } open_file;
        struct { char record_var[64]; } write_record;
        struct {
            char file_name[64];
            struct ASTNode *at_end_branch;
            struct ASTNode *not_at_end_branch;
        } read_file;
        struct { char file_name[64]; } close_file;
        struct {
            char target_name[64];
            char key_name[64];
            struct ASTNode *invalid_branch;
            struct ASTNode *not_invalid_branch;
        } idx_io;
        struct {
            char file_name[64];
            int op;
            char key_name[64];
            struct ASTNode *invalid_branch;
            struct ASTNode *not_invalid_branch;
        } start_stmt;
        struct {
            StringPart *parts;
            VarRef dest;
        } string_stmt;
        struct {
            VarRef src;
            int delim_is_space;
            char *delim_str;
            UnstringTarget *targets;
        } unstring_stmt;
        struct {
            VarRef target;
        } init_stmt;
		struct {
            char prog_name[64];
            CallArg *args;
        } call_stmt;
        struct {
            DisplayItem *items;
            int no_advancing;
        } display_list;
        struct {
            VarRef target;
            VarRef counter;
            int mode;           /* 0 = ALL, 1 = LEADING, 2 = FIRST, 3 = CHARACTERS */
            int pat_is_lit;
            char *pat_str;
            VarRef pat_var;
        } inspect_tally;
        struct {
            int count_num;
            VarRef count_var;
            int is_var;
            char para_name[64];     /* Leeg bij inline block, gevuld bij PERFORM PARA N TIMES */
            struct ASTNode *body;
        } perform_times;
        struct {
            VarRef target;
            int mode;           /* 0 = ALL, 1 = LEADING, 2 = FIRST */
            int from_is_lit;
            char *from_str;
            VarRef from_var;
            int to_is_lit;
            char *to_str;
            VarRef to_var;
        } inspect_replace;
        struct {
            VarRef target;
            int dt_type;    /* 1=DATE, 2=YYYYMMDD, 3=TIME, 4=DAY-OF-WEEK, 5=COMMAND-LINE */
        } accept_dt;
        struct {
            char table_name[64];
            struct ASTNode *at_end_branch;
            WhenBranch *when_branches;
        } search_stmt;
        struct { 
            FuncCall func; 
            VarRef dest; 
        } move_func;
        struct {
            VarRef target;
            int is_high;    /* 0 = LOW-VALUES (0x00), 1 = HIGH-VALUES (0xFF) */
        } move_low_high;        
    } data;
} ASTNode;

/* 7. Hulpfuncties en AST-constructie */
long long parse_scaled_decimal(const char *dec_str, int target_scale);
VarRef make_var_ref(const char *name, const char *idx_var, int idx_num);
VarRef make_var_ref_mod(const char *name, const char *start_arg, const char *len_arg);

ExprNode* new_expr_num(int num);
ExprNode* new_expr_dec(char *dec_str);
ExprNode* new_expr_var(VarRef ref);
ExprNode* new_expr_binop(char op, ExprNode *left, ExprNode *right);

Condition* new_cond_simple(Condition base);
Condition* new_cond_logic(CondType type, Condition *left, Condition *right);

WhenBranch* new_when_val(OperandType type, int num, char *dec_str, char *str, VarRef ref, ASTNode *body);
WhenBranch* new_when_cond(Condition *cond, ASTNode *body);
WhenBranch* new_when_other(ASTNode *body);
WhenBranch* append_when(WhenBranch *list, WhenBranch *branch);
ASTNode* new_evaluate(int is_true, VarRef subject_ref, WhenBranch *branches);

ASTNode* new_display_str(char *str);
ASTNode* new_display_var(VarRef ref);
ASTNode* new_display_screen(const char *screen_name);
ASTNode* new_accept_screen(const char *screen_name);
ASTNode* new_accept_var(VarRef target);
ASTNode* new_move_num(VarRef target, int num);
ASTNode* new_move_str(VarRef target, char *str);
ASTNode* new_move_dec(VarRef target, char *dec_str);
ASTNode* new_move_var(VarRef src, VarRef dest);

ASTNode* new_add_num(const char *var_name, int num);
ASTNode* new_sub_num(const char *var_name, int num);
ASTNode* new_mul_num(const char *var_name, int num);
ASTNode* new_div_num(const char *var_name, int num);
ASTNode* new_add_stmt(ExprNode *val_expr, VarRef target, int has_giving, VarRef giving_target);
ASTNode* new_sub_stmt(ExprNode *val_expr, VarRef target, int has_giving, VarRef giving_target);
ASTNode* new_mul_stmt(ExprNode *val_expr, VarRef target, int has_giving, VarRef giving_target);
ASTNode* new_div_stmt(ExprNode *val_expr, VarRef target, int has_giving, VarRef giving_target);

ASTNode* new_compute(VarRef target, ExprNode *expr);
ASTNode* new_if(Condition *cond, ASTNode *then_b, ASTNode *else_b);
ASTNode* new_perform_until(Condition *cond, ASTNode *body);
ASTNode* new_perform_varying(const char *var, int from_num, const char *from_var, int by_num, Condition *cond, ASTNode *body);
ASTNode* new_perform_para(const char *para_name);
ASTNode* new_paragraph(const char *name, ASTNode *body);
ASTNode* new_open_file(const char *file_name, const char *mode);
ASTNode* new_write_record(const char *record_var);
ASTNode* new_read_file(const char *file_name, ASTNode *at_end, ASTNode *not_at_end);
ASTNode* new_close_file(const char *file_name);
ASTNode* new_stop_run(void);
ASTNode* append_node(ASTNode *list, ASTNode *node);

ASTNode* new_write_indexed(const char *record_var, ASTNode *invalid_b, ASTNode *not_invalid_b);
ASTNode* new_rewrite_indexed(const char *record_var, ASTNode *invalid_b, ASTNode *not_invalid_b);
ASTNode* new_delete_indexed(const char *file_name, ASTNode *invalid_b, ASTNode *not_invalid_b);
ASTNode* new_read_random(const char *file_name, ASTNode *invalid_b, ASTNode *not_invalid_b);
ASTNode* new_read_next(const char *file_name, ASTNode *at_end_b, ASTNode *not_at_end_b);
ASTNode* new_read_previous(const char *file_name, ASTNode *at_end_b, ASTNode *not_at_end_b);
ASTNode* new_start_indexed(const char *file_name, int op, const char *key_name, ASTNode *invalid_b, ASTNode *not_invalid_b);
ASTNode* new_read_random_key(const char *file_name, const char *key_name, ASTNode *invalid_b, ASTNode *not_invalid_b);

void generate_c_code(ASTNode *root, FILE *out);

StringPart* new_string_part_lit(char *lit, int delim_type, char *delim_str);
StringPart* new_string_part_var(VarRef ref, int delim_type, char *delim_str);
StringPart* new_string_part_func(FuncCall func, int delim_type, char *delim_str);

StringPart* append_string_part(StringPart *list, StringPart *part);
ASTNode* new_string_stmt(StringPart *parts, VarRef dest);

UnstringTarget* new_unstring_target(VarRef ref);
UnstringTarget* append_unstring_target(UnstringTarget *list, UnstringTarget *t);
ASTNode* new_unstring_stmt(VarRef src, int delim_is_space, char *delim_str, UnstringTarget *targets);

ASTNode* new_inspect_tally(VarRef target, VarRef counter, int mode, int pat_is_lit, char *pat_str, VarRef pat_var);
ASTNode* new_inspect_replace(VarRef target, int mode, int from_is_lit, char *from_str, VarRef from_var, int to_is_lit, char *to_str, VarRef to_var);

ASTNode* new_initialize(VarRef target);

void set_program_name(const char *name);

CallArg* new_call_arg_var(VarRef ref, int by_content);
CallArg* new_call_arg_lit(int is_num, int num, char *str);
CallArg* append_call_arg(CallArg *list, CallArg *arg);
ASTNode* new_call_stmt(const char *prog_name, CallArg *args);
ASTNode* new_exit_program(void);

DisplayItem* new_display_item_str(char *str);
DisplayItem* new_display_item_var(VarRef ref);
DisplayItem* append_display_item(DisplayItem *list, DisplayItem *item);
ASTNode* new_display_list(DisplayItem *items, int no_advancing);

ASTNode* new_accept_datetime(VarRef target, int dt_type);

ASTNode* new_perform_times_inline(int is_var, int count_num, VarRef count_var, ASTNode *body);
ASTNode* new_perform_times_para(const char *para_name, int is_var, int count_num, VarRef count_var);

ASTNode* new_search(const char *table_name, ASTNode *at_end_b, WhenBranch *when_branches);

ASTNode* new_move_func(FuncCall func, VarRef dest);
DisplayItem* new_display_item_func(FuncCall func);

ExprNode* new_expr_func_len(int is_lit, char *lit_str, VarRef ref, FuncCall *inner);
ExprNode* new_expr_func_numval(int is_lit, char *lit_str, VarRef ref, FuncCall *inner);
FuncCall make_func_call(const char *name, int has_arg, int arg_is_lit, char *arg_str, VarRef arg_ref, FuncCall *inner);
FuncCall* alloc_func_call(FuncCall fc);
ASTNode* new_move_func(FuncCall func, VarRef dest);
DisplayItem* new_display_item_func(FuncCall func);

ASTNode* new_move_low_high(VarRef target, int is_high);


#endif
