#ifndef AST_H
#define AST_H

#include <stdio.h>

/* 1. Expressie-types en struct voor COMPUTE */
typedef enum {
    EXPR_NUM,
    EXPR_DEC,
    EXPR_VAR,
    EXPR_BINOP
} ExprType;

typedef struct ExprNode {
    ExprType type;
    union {
        int num;
        char *dec_str;
        char var_name[64];
        struct {
            char op;
            struct ExprNode *left;
            struct ExprNode *right;
        } binop;
    } data;
} ExprNode;

/* 2. Statement-types voor de AST */
typedef enum {
    NODE_DISPLAY_STR,
    NODE_DISPLAY_VAR,
    NODE_MOVE_NUM,
    NODE_MOVE_STR,
    NODE_MOVE_DEC,
    NODE_MOVE_VAR,
    NODE_ADD_NUM,
    NODE_SUB_NUM,
    NODE_MUL_NUM,
    NODE_DIV_NUM,
    NODE_COMPUTE,
    NODE_EVALUATE,
    NODE_IF,
    NODE_PERFORM_UNTIL,
    NODE_PERFORM_PARA,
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
    NODE_START_INDEXED,
    NODE_DISPLAY_SCREEN,
    NODE_ACCEPT_SCREEN
} NodeType;

/* 3. Voorwaarden voor IF en PERFORM UNTIL (met AND / OR ondersteuning) */
typedef enum {
    COND_SIMPLE,
    COND_AND,
    COND_OR
} CondType;

typedef enum {
    OP_NUM,
    OP_DEC,
    OP_STR,
    OP_VAR
} OperandType;

typedef struct Condition {
    CondType type;
    /* Voor COND_SIMPLE */
    char left_var[64];
    char op[4];          /* "==", ">", "<", ">=", "<=", "!=" */
    OperandType right_type;
    int right_num;
    char *right_dec;
    char *right_str;
    char right_var[64];
    /* Voor COND_AND / COND_OR */
    struct Condition *left;
    struct Condition *right;
} Condition;

typedef struct WhenBranch {
    int is_other;           /* 1 bij WHEN OTHER */
    OperandType val_type;   /* OP_NUM, OP_DEC, OP_STR, OP_VAR (bij EVALUATE <var>) */
    int num_val;
    char *dec_val;
    char *str_val;
    char var_val[64];
    Condition *cond;        /* Gebruikt bij EVALUATE TRUE */
    struct ASTNode *body;
    struct WhenBranch *next;
} WhenBranch;

/* 4. De hoofd-node van de Abstract Syntax Tree */
typedef struct ASTNode {
    NodeType type;
    struct ASTNode *next;

    union {
        char *str_val;
        struct { char var_name[64]; } display_var;
        struct { char var_name[64]; int num; } move_num;
        struct { char var_name[64]; char *str; } move_str;
        struct { char var_name[64]; char *dec_str; } move_dec;
        struct { char src_var[64]; char dest_var[64]; } move_var;
        struct { char var_name[64]; int num; } add_num;
        struct {
            char target_var[64];
            struct ExprNode *expr;
        } compute_stmt;
        struct {
            Condition *cond;
            struct ASTNode *then_branch;
            struct ASTNode *else_branch;
        } if_stmt;
        struct {
            Condition *cond;
            struct ASTNode *body;
        } perform_stmt;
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
            char target_name[64]; /* Recordnaam bij WRITE/REWRITE, bestandsnaam bij DELETE/READ */
            struct ASTNode *invalid_branch;
            struct ASTNode *not_invalid_branch;
        } idx_io;
        struct {
            char file_name[64];
            int op; /* 1 = EQ, 2 = GT, 3 = GE */
            char key_name[64];
            struct ASTNode *invalid_branch;
            struct ASTNode *not_invalid_branch;
        } start_stmt;    
        struct { 
            char screen_name[64]; 
        } screen_stmt;    
        struct {
            int is_true;            /* 1 bij EVALUATE TRUE, 0 bij EVALUATE <var> */
            char subject_var[64];   /* Variabele bij EVALUATE <var> */
            WhenBranch *branches;
        } eval_stmt;

    } data;
} ASTNode;

/* 5. Hulpfunctie voor decimale schaling (ook gebruikt in cobol.y) */
long long parse_scaled_decimal(const char *dec_str, int target_scale);

/* 6. Functie-declaraties voor AST-constructie */
ExprNode* new_expr_num(int num);
ExprNode* new_expr_dec(char *dec_str);
ExprNode* new_expr_var(const char *var_name);
ExprNode* new_expr_binop(char op, ExprNode *left, ExprNode *right);

Condition* new_cond_simple(Condition base);
Condition* new_cond_logic(CondType type, Condition *left, Condition *right);

ASTNode* new_display_str(char *str);
ASTNode* new_display_var(const char *var_name);
ASTNode* new_move_num(const char *var_name, int num);
ASTNode* new_move_str(const char *var_name, char *str);
ASTNode* new_move_dec(const char *var_name, char *dec_str);
ASTNode* new_move_var(const char *src_var, const char *dest_var);
ASTNode* new_add_num(const char *var_name, int num);
ASTNode* new_sub_num(const char *var_name, int num);
ASTNode* new_mul_num(const char *var_name, int num);
ASTNode* new_div_num(const char *var_name, int num);
ASTNode* new_compute(const char *target_var, ExprNode *expr);
ASTNode* new_if(Condition *cond, ASTNode *then_b, ASTNode *else_b);
ASTNode* new_perform_until(Condition *cond, ASTNode *body);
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
ASTNode* new_start_indexed(const char *file_name, int op, const char *key_name, ASTNode *invalid_b, ASTNode *not_invalid_b);

ASTNode* new_display_screen(const char *screen_name);
ASTNode* new_accept_screen(const char *screen_name);

WhenBranch* new_when_val(OperandType type, int num, char *dec_str, char *str, const char *var, ASTNode *body);
WhenBranch* new_when_cond(Condition *cond, ASTNode *body);
WhenBranch* new_when_other(ASTNode *body);
WhenBranch* append_when(WhenBranch *list, WhenBranch *branch);
ASTNode* new_evaluate(int is_true, const char *subject_var, WhenBranch *branches);

void generate_c_code(ASTNode *root, FILE *out);

#endif
