#include "ast.h"
#include "symtab.h"
#include <stdlib.h>
#include <string.h>
#include "cobol_string.h"

static void gen_condition(Condition *cond, FILE *out);
static void gen_nodes(ASTNode *node, FILE *out, int indent);
static void gen_init_symbol(Symbol *s, VarRef ref_override, int has_index, FILE *out, int indent);
static void gen_display_symbol(Symbol *s, VarRef ref_override, int has_index, FILE *out, int indent);
static void gen_sync_redefines(const char *changed_var, FILE *out, int indent);

static char program_c_name[64] = "cobol_program";

static void print_indent(FILE *out, int indent) {
    for (int i = 0; i < indent; i++) fprintf(out, "    ");
}

/* Zet start- en lengte-parameters van een VarRef om naar C-expressies */
static void get_refmod_args(VarRef ref, char *start_expr, size_t s_sz, char *len_expr, size_t l_sz) {
    if (ref.refmod_start_var[0] != '\0') {
        Symbol *st = find_symbol(ref.refmod_start_var);
        if (!st || st->type != TYPE_NUM) {
            fprintf(stderr, "Fout: Ongeldige startvariabele '%s' in reference modification\n", ref.refmod_start_var);
            exit(1);
        }
        format_var_ref(ref.refmod_start_var, NULL, 0, start_expr);
    } else {
        snprintf(start_expr, s_sz, "%dLL", ref.refmod_start_num);
    }

    if (ref.refmod_len_var[0] != '\0') {
        Symbol *ln = find_symbol(ref.refmod_len_var);
        if (!ln || ln->type != TYPE_NUM) {
            fprintf(stderr, "Fout: Ongeldige lengtevariabele '%s' in reference modification\n", ref.refmod_len_var);
            exit(1);
        }
        format_var_ref(ref.refmod_len_var, NULL, 0, len_expr);
    } else {
        snprintf(len_expr, l_sz, "%dLL", ref.refmod_len_num);
    }
}

/* Formatteert een string-bron: geeft cob_substr_read(...) terug als has_refmod == 1 */
static void format_str_source(VarRef ref, char *out_buf, size_t out_sz) {
    char base[128];
    format_var_ref(ref.name, ref.idx_var, ref.idx_num, base);
    if (!ref.has_refmod) {
        snprintf(out_buf, out_sz, "%s", base);
        return;
    }
    Symbol *s = find_symbol(ref.name);
    if (!s || s->type != TYPE_STR) {
        fprintf(stderr, "Fout: Reference modification is alleen toegestaan op tekstvelden ('%s')\n", ref.name);
        exit(1);
    }
    char start_e[128], len_e[128];
    get_refmod_args(ref, start_e, sizeof(start_e), len_e, sizeof(len_e));
    snprintf(out_buf, out_sz, "cob_substr_read(%s, %d, %s, %s)", base, s->length, start_e, len_e);
}

static void format_func_call(FuncCall fc, char *out_buf, size_t out_sz) {
    if (strcasecmp(fc.func_name, "CURRENT-DATE") == 0) {
        snprintf(out_buf, out_sz, "cob_func_current_date()");
        return;
    }

    char arg_expr[512] = "\"\"";
    if (fc.has_arg) {
        if (fc.arg_is_lit == 1) {
            snprintf(arg_expr, sizeof(arg_expr), "%s", fc.arg_str);
        } else if (fc.arg_is_lit == 2 && fc.inner_func != NULL) {
            format_func_call(*(fc.inner_func), arg_expr, sizeof(arg_expr));
        } else {
            format_str_source(fc.arg_ref, arg_expr, sizeof(arg_expr));
        }
    }

    if (strcasecmp(fc.func_name, "UPPER-CASE") == 0) {
        snprintf(out_buf, out_sz, "cob_func_upper_case(%s)", arg_expr);
    } else if (strcasecmp(fc.func_name, "LOWER-CASE") == 0) {
        snprintf(out_buf, out_sz, "cob_func_lower_case(%s)", arg_expr);
    } else if (strcasecmp(fc.func_name, "TRIM") == 0) {
        snprintf(out_buf, out_sz, "cob_func_trim(%s)", arg_expr);
    } else if (strcasecmp(fc.func_name, "REVERSE") == 0) {
        snprintf(out_buf, out_sz, "({ static char _rev[512]; const char *_s = %s; size_t _l = strlen(_s); if (_l > 511) _l = 511; for (size_t _i = 0; _i < _l; _i++) _rev[_i] = _s[_l - 1 - _i]; _rev[_l] = '\\0'; _rev; })", arg_expr);
    }else {
        fprintf(stderr, "Fout: Onbekende tekstfunctie 'FUNCTION %s'\n", fc.func_name);
        exit(1);
    }
}

VarRef make_var_ref(const char *name, const char *idx_var, int idx_num) {
    VarRef r;
    memset(&r, 0, sizeof(VarRef));
    if (name) {
        strncpy(r.name, name, 63);
        r.name[63] = '\0';
    }
    if (idx_var) {
        strncpy(r.idx_var, idx_var, 63);
        r.idx_var[63] = '\0';
    }
    r.idx_num = idx_num;
    return r;
}

VarRef make_var_ref_mod(const char *name, const char *start_arg, const char *len_arg) {
    VarRef r = make_var_ref(name, NULL, 0);
    r.has_refmod = 1;
    r.refmod_len_num = -1; /* -1 betekent: tot het einde van het veld */

    if (start_arg[0] == '#') {
        r.refmod_start_num = atoi(start_arg + 1);
    } else {
        strncpy(r.refmod_start_var, start_arg, 63);
        r.refmod_start_var[63] = '\0';
    }

    if (len_arg != NULL) {
        if (len_arg[0] == '#') {
            r.refmod_len_num = atoi(len_arg + 1);
        } else {
            strncpy(r.refmod_len_var, len_arg, 63);
            r.refmod_len_var[63] = '\0';
        }
    }
    return r;
}

static ASTNode* make_idx_io(NodeType type, const char *name, ASTNode *b1, ASTNode *b2) {
    ASTNode *n = calloc(1, sizeof(ASTNode));
    n->type = type;
    strncpy(n->data.idx_io.target_name, name, 63);
    n->data.idx_io.target_name[63] = '\0';
    n->data.idx_io.invalid_branch = b1;
    n->data.idx_io.not_invalid_branch = b2;
    return n;
}

ASTNode* new_write_indexed(const char *record_var, ASTNode *invalid_b, ASTNode *not_invalid_b) {
    return make_idx_io(NODE_WRITE_INDEXED, record_var, invalid_b, not_invalid_b);
}

ASTNode* new_rewrite_indexed(const char *record_var, ASTNode *invalid_b, ASTNode *not_invalid_b) {
    return make_idx_io(NODE_REWRITE_INDEXED, record_var, invalid_b, not_invalid_b);
}

ASTNode* new_delete_indexed(const char *file_name, ASTNode *invalid_b, ASTNode *not_invalid_b) {
    return make_idx_io(NODE_DELETE_INDEXED, file_name, invalid_b, not_invalid_b);
}

ASTNode* new_read_random(const char *file_name, ASTNode *invalid_b, ASTNode *not_invalid_b) {
    return make_idx_io(NODE_READ_RANDOM, file_name, invalid_b, not_invalid_b);
}

ASTNode* new_read_random_key(const char *file_name, const char *key_name, ASTNode *invalid_b, ASTNode *not_invalid_b) {
    ASTNode *n = make_idx_io(NODE_READ_RANDOM, file_name, invalid_b, not_invalid_b);
    if (key_name) {
        strncpy(n->data.idx_io.key_name, key_name, 63);
        n->data.idx_io.key_name[63] = '\0';
    }
    return n;
}

ASTNode* new_read_next(const char *file_name, ASTNode *at_end_b, ASTNode *not_at_end_b) {
    return make_idx_io(NODE_READ_NEXT, file_name, at_end_b, not_at_end_b);
}

ASTNode* new_read_previous(const char *file_name, ASTNode *at_end_b, ASTNode *not_at_end_b) {
    return make_idx_io(NODE_READ_PREVIOUS, file_name, at_end_b, not_at_end_b);
}

ASTNode* new_start_indexed(const char *file_name, int op, const char *key_name, ASTNode *invalid_b, ASTNode *not_invalid_b) {
    ASTNode *n = calloc(1, sizeof(ASTNode));
    n->type = NODE_START_INDEXED;
    strncpy(n->data.start_stmt.file_name, file_name, 63);
    n->data.start_stmt.file_name[63] = '\0';
    n->data.start_stmt.op = op;
    strncpy(n->data.start_stmt.key_name, key_name, 63);
    n->data.start_stmt.key_name[63] = '\0';
    n->data.start_stmt.invalid_branch = invalid_b;
    n->data.start_stmt.not_invalid_branch = not_invalid_b;
    return n;
}

long long parse_scaled_decimal(const char *dec_str, int target_scale) {
    char buf[64];
    strncpy(buf, dec_str, 63);
    buf[63] = '\0';

    char *dot = strchr(buf, '.');
    long long whole = 0;
    long long frac = 0;
    int frac_digits = 0;

    if (dot) {
        *dot = '\0';
        whole = atoll(buf);
        char *frac_part = dot + 1;
        frac_digits = (int)strlen(frac_part);
        if (frac_digits > target_scale) {
            frac_part[target_scale] = '\0';
            frac_digits = target_scale;
        }
        frac = atoll(frac_part);
    } else {
        whole = atoll(buf);
    }

    while (frac_digits < target_scale) {
        frac *= 10;
        frac_digits++;
    }

    long long sign = (dec_str[0] == '-') ? -1 : 1;
    return sign * (llabs(whole) * pow10_int(target_scale) + frac);
}

Condition* new_cond_simple(Condition base) {
    Condition *c = calloc(1, sizeof(Condition));
    *c = base;
    c->type = COND_SIMPLE;
    return c;
}

Condition* new_cond_logic(CondType type, Condition *left, Condition *right) {
    Condition *c = calloc(1, sizeof(Condition));
    c->type = type;
    c->left = left;
    c->right = right;
    return c;
}

WhenBranch* new_when_val(OperandType type, int num, char *dec_str, char *str, VarRef ref, ASTNode *body) {
    WhenBranch *w = calloc(1, sizeof(WhenBranch));
    w->val_type = type;
    w->num_val = num;
    w->dec_val = dec_str;
    w->str_val = str;
    w->var_ref = ref;
    w->body = body;
    return w;
}

WhenBranch* new_when_cond(Condition *cond, ASTNode *body) {
    WhenBranch *w = calloc(1, sizeof(WhenBranch));
    w->cond = cond;
    w->body = body;
    return w;
}

WhenBranch* new_when_other(ASTNode *body) {
    WhenBranch *w = calloc(1, sizeof(WhenBranch));
    w->is_other = 1;
    w->body = body;
    return w;
}

WhenBranch* append_when(WhenBranch *list, WhenBranch *branch) {
    if (!list) return branch;
    WhenBranch *curr = list;
    while (curr->next) curr = curr->next;
    curr->next = branch;
    return list;
}

ASTNode* new_evaluate(int is_true, VarRef subject_ref, WhenBranch *branches) {
    ASTNode *n = calloc(1, sizeof(ASTNode));
    n->type = NODE_EVALUATE;
    n->data.eval_stmt.is_true = is_true;
    n->data.eval_stmt.subject_ref = subject_ref;
    n->data.eval_stmt.branches = branches;
    return n;
}

ASTNode* new_display_str(char *str) {
    ASTNode *n = calloc(1, sizeof(ASTNode));
    n->type = NODE_DISPLAY_STR;
    n->data.str_val = str;
    return n;
}

ASTNode* new_display_var(VarRef ref) {
    ASTNode *n = calloc(1, sizeof(ASTNode));
    n->type = NODE_DISPLAY_VAR;
    n->data.display_var = ref;
    return n;
}

ASTNode* new_display_screen(const char *screen_name) {
    ASTNode *n = calloc(1, sizeof(ASTNode));
    n->type = NODE_DISPLAY_SCREEN;
    strncpy(n->data.screen_stmt.screen_name, screen_name, 63);
    n->data.screen_stmt.screen_name[63] = '\0';
    return n;
}

ASTNode* new_accept_screen(const char *screen_name) {
    ASTNode *n = calloc(1, sizeof(ASTNode));
    n->type = NODE_ACCEPT_SCREEN;
    strncpy(n->data.screen_stmt.screen_name, screen_name, 63);
    n->data.screen_stmt.screen_name[63] = '\0';
    return n;
}

ASTNode* new_move_num(VarRef target, int num) {
    ASTNode *n = calloc(1, sizeof(ASTNode));
    n->type = NODE_MOVE_NUM;
    n->data.move_num.target = target;
    n->data.move_num.num = num;
    return n;
}

ASTNode* new_move_str(VarRef target, char *str) {
    ASTNode *n = calloc(1, sizeof(ASTNode));
    n->type = NODE_MOVE_STR;
    n->data.move_str.target = target;
    n->data.move_str.str = str;
    return n;
}

ASTNode* new_move_dec(VarRef target, char *dec_str) {
    ASTNode *n = calloc(1, sizeof(ASTNode));
    n->type = NODE_MOVE_DEC;
    n->data.move_dec.target = target;
    n->data.move_dec.dec_str = dec_str;
    return n;
}

ASTNode* new_move_var(VarRef src, VarRef dest) {
    ASTNode *n = calloc(1, sizeof(ASTNode));
    n->type = NODE_MOVE_VAR;
    n->data.move_var.src = src;
    n->data.move_var.dest = dest;
    return n;
}

ASTNode* new_move_low_high(VarRef target, int is_high) {
    ASTNode *n = calloc(1, sizeof(ASTNode));
    n->type = NODE_MOVE_LOW_HIGH;
    n->data.move_low_high.target = target;
    n->data.move_low_high.is_high = is_high;
    return n;
}

ASTNode* new_add_num(const char *var_name, int num) {
    ASTNode *n = calloc(1, sizeof(ASTNode));
    n->type = NODE_ADD_NUM;
    strncpy(n->data.add_num.var_name, var_name, 63);
    n->data.add_num.var_name[63] = '\0';
    n->data.add_num.num = num;
    return n;
}

ASTNode* new_sub_num(const char *var_name, int num) {
    ASTNode *n = calloc(1, sizeof(ASTNode));
    n->type = NODE_SUB_NUM;
    strncpy(n->data.add_num.var_name, var_name, 63);
    n->data.add_num.var_name[63] = '\0';
    n->data.add_num.num = num;
    return n;
}

ASTNode* new_mul_num(const char *var_name, int num) {
    ASTNode *n = calloc(1, sizeof(ASTNode));
    n->type = NODE_MUL_NUM;
    strncpy(n->data.add_num.var_name, var_name, 63);
    n->data.add_num.var_name[63] = '\0';
    n->data.add_num.num = num;
    return n;
}

ASTNode* new_div_num(const char *var_name, int num) {
    ASTNode *n = calloc(1, sizeof(ASTNode));
    n->type = NODE_DIV_NUM;
    strncpy(n->data.add_num.var_name, var_name, 63);
    n->data.add_num.var_name[63] = '\0';
    n->data.add_num.num = num;
    return n;
}

ASTNode* new_add_stmt(ExprNode *val_expr, VarRef target, int has_giving, VarRef giving_target) {
    ASTNode *n = calloc(1, sizeof(ASTNode));
    n->type = NODE_ADD_STMT;
    n->data.arith_stmt.val_expr = val_expr;
    n->data.arith_stmt.target = target;
    n->data.arith_stmt.has_giving = has_giving;
    n->data.arith_stmt.giving_target = giving_target;
    return n;
}

ASTNode* new_sub_stmt(ExprNode *val_expr, VarRef target, int has_giving, VarRef giving_target) {
    ASTNode *n = calloc(1, sizeof(ASTNode));
    n->type = NODE_SUB_STMT;
    n->data.arith_stmt.val_expr = val_expr;
    n->data.arith_stmt.target = target;
    n->data.arith_stmt.has_giving = has_giving;
    n->data.arith_stmt.giving_target = giving_target;
    return n;
}

ASTNode* new_mul_stmt(ExprNode *val_expr, VarRef target, int has_giving, VarRef giving_target) {
    ASTNode *n = calloc(1, sizeof(ASTNode));
    n->type = NODE_MUL_STMT;
    n->data.arith_stmt.val_expr = val_expr;
    n->data.arith_stmt.target = target;
    n->data.arith_stmt.has_giving = has_giving;
    n->data.arith_stmt.giving_target = giving_target;
    return n;
}

ASTNode* new_div_stmt(ExprNode *val_expr, VarRef target, int has_giving, VarRef giving_target) {
    ASTNode *n = calloc(1, sizeof(ASTNode));
    n->type = NODE_DIV_STMT;
    n->data.arith_stmt.val_expr = val_expr;
    n->data.arith_stmt.target = target;
    n->data.arith_stmt.has_giving = has_giving;
    n->data.arith_stmt.giving_target = giving_target;
    return n;
}

ASTNode* new_if(Condition *cond, ASTNode *then_b, ASTNode *else_b) {
    ASTNode *n = calloc(1, sizeof(ASTNode));
    n->type = NODE_IF;
    n->data.if_stmt.cond = cond;
    n->data.if_stmt.then_branch = then_b;
    n->data.if_stmt.else_branch = else_b;
    return n;
}

ASTNode* new_perform_until(Condition *cond, ASTNode *body) {
    ASTNode *n = calloc(1, sizeof(ASTNode));
    n->type = NODE_PERFORM_UNTIL;
    n->data.perform_stmt.cond = cond;
    n->data.perform_stmt.body = body;
    return n;
}

ASTNode* new_perform_varying(const char *var, int from_num, const char *from_var, int by_num, Condition *cond, ASTNode *body) {
    ASTNode *n = calloc(1, sizeof(ASTNode));
    n->type = NODE_PERFORM_VARYING;
    strncpy(n->data.perform_varying.var_name, var, 63);
    n->data.perform_varying.var_name[63] = '\0';
    n->data.perform_varying.from_num = from_num;
    if (from_var) {
        strncpy(n->data.perform_varying.from_var, from_var, 63);
        n->data.perform_varying.from_var[63] = '\0';
    }
    n->data.perform_varying.by_num = by_num;
    n->data.perform_varying.until_cond = cond;
    n->data.perform_varying.body = body;
    return n;
}

ASTNode* new_stop_run(void) {
    ASTNode *n = calloc(1, sizeof(ASTNode));
    n->type = NODE_STOP_RUN;
    return n;
}

ASTNode* append_node(ASTNode *list, ASTNode *node) {
    if (!list) return node;
    ASTNode *curr = list;
    while (curr->next) curr = curr->next;
    curr->next = node;
    return list;
}

ASTNode* new_perform_para(const char *para_name) {
    ASTNode *n = calloc(1, sizeof(ASTNode));
    n->type = NODE_PERFORM_PARA;
    to_c_name(para_name, n->data.perform_para.para_name);
    return n;
}

ASTNode* new_paragraph(const char *name, ASTNode *body) {
    ASTNode *n = calloc(1, sizeof(ASTNode));
    n->type = NODE_PARAGRAPH;
    to_c_name(name, n->data.paragraph.name);
    n->data.paragraph.body = body;
    return n;
}

ASTNode* new_open_file(const char *file_name, const char *mode) {
    ASTNode *n = calloc(1, sizeof(ASTNode));
    n->type = NODE_OPEN_FILE;
    strncpy(n->data.open_file.file_name, file_name, 63);
    n->data.open_file.file_name[63] = '\0';
    strncpy(n->data.open_file.mode, mode, 7);
    n->data.open_file.mode[7] = '\0';
    return n;
}

ASTNode* new_write_record(const char *record_var) {
    ASTNode *n = calloc(1, sizeof(ASTNode));
    n->type = NODE_WRITE_RECORD;
    strncpy(n->data.write_record.record_var, record_var, 63);
    n->data.write_record.record_var[63] = '\0';
    return n;
}

ASTNode* new_read_file(const char *file_name, ASTNode *at_end, ASTNode *not_at_end) {
    ASTNode *n = calloc(1, sizeof(ASTNode));
    n->type = NODE_READ_FILE;
    strncpy(n->data.read_file.file_name, file_name, 63);
    n->data.read_file.file_name[63] = '\0';
    n->data.read_file.at_end_branch = at_end;
    n->data.read_file.not_at_end_branch = not_at_end;
    return n;
}

ASTNode* new_close_file(const char *file_name) {
    ASTNode *n = calloc(1, sizeof(ASTNode));
    n->type = NODE_CLOSE_FILE;
    strncpy(n->data.close_file.file_name, file_name, 63);
    n->data.close_file.file_name[63] = '\0';
    return n;
}

ExprNode* new_expr_num(int num) {
    ExprNode *e = calloc(1, sizeof(ExprNode));
    e->type = EXPR_NUM;
    e->data.num = num;
    return e;
}

ExprNode* new_expr_dec(char *dec_str) {
    ExprNode *e = calloc(1, sizeof(ExprNode));
    e->type = EXPR_DEC;
    e->data.dec_str = dec_str;
    return e;
}

ExprNode* new_expr_var(VarRef ref) {
    ExprNode *e = calloc(1, sizeof(ExprNode));
    e->type = EXPR_VAR;
    e->data.var_ref = ref;
    return e;
}

ExprNode* new_expr_binop(char op, ExprNode *left, ExprNode *right) {
    ExprNode *e = calloc(1, sizeof(ExprNode));
    e->type = EXPR_BINOP;
    e->data.binop.op = op;
    e->data.binop.left = left;
    e->data.binop.right = right;
    return e;
}

ASTNode* new_compute(VarRef target, ExprNode *expr) {
    ASTNode *n = calloc(1, sizeof(ASTNode));
    n->type = NODE_COMPUTE;
    n->data.compute_stmt.target = target;
    n->data.compute_stmt.expr = expr;
    return n;
}

static void get_status_c_expr(FileEntry *f, char *out_buf) {
    if (f->status_name[0] != '\0') {
        Symbol *st = find_symbol(f->status_name);
        if (st) {
            snprintf(out_buf, 128, "%s", st->c_name);
            return;
        }
    }
    char clean[64];
    to_c_name(f->file_name, clean);
    snprintf(out_buf, 128, "_dummy_status_%s", clean);
}

static void gen_status_branch(FILE *out, int indent, const char *status_expr, const char *err_code, ASTNode *err_b, ASTNode *ok_b) {
    if (!err_b && !ok_b) return;
    print_indent(out, indent);
    fprintf(out, "if (memcmp(%s, \"%s\", 2) == 0) {\n", status_expr, err_code);
    if (err_b) gen_nodes(err_b, out, indent + 1);
    print_indent(out, indent);
    if (ok_b) {
        fprintf(out, "} else {\n");
        gen_nodes(ok_b, out, indent + 1);
        print_indent(out, indent);
    }
    fprintf(out, "}\n");
}

static int get_expr_max_scale(ExprNode *e) {
    if (!e) return 0;
    switch (e->type) {
        case EXPR_NUM:
        case EXPR_FUNC_LEN:
            return 0;
        case EXPR_DEC: {
            char *dot = strchr(e->data.dec_str, '.');
            return dot ? (int)strlen(dot + 1) : 0;
        }
        case EXPR_VAR: {
            Symbol *s = find_symbol(e->data.var_ref.name);
            return s ? s->scale : 0;
        }
        case EXPR_FUNC_NUMVAL:
            return 2;
        case EXPR_BINOP: {
            int l = get_expr_max_scale(e->data.binop.left);
            int r = get_expr_max_scale(e->data.binop.right);
            return (l > r) ? l : r;
        }
    }
    return 0;
}

static void gen_display_symbol(Symbol *s, VarRef ref_override, int has_index, FILE *out, int indent) {
    if (s->is_group) {
        Symbol *fields[64];
        int n_fields = get_record_fields(s->cobol_name, fields, 64);
        for (int i = 0; i < n_fields; i++) {
            if (i > 0) print_indent(out, indent);
            VarRef empty = {0};
            gen_display_symbol(fields[i], empty, 0, out, indent);
        }
        return;
    }

    char ref[128];
    if (has_index) {
        format_var_ref(ref_override.name, ref_override.idx_var, ref_override.idx_num, ref);
    } else {
        format_var_ref(s->cobol_name, NULL, 0, ref);
    }

    if (s->type == TYPE_NUM) {
        if (s->is_edited) {
            int int_width = (s->length - s->scale) + (s->is_signed ? 1 : 0);
            if (int_width < 1) int_width = 1;
            if (s->scale > 0) {
                long long div = pow10_int(s->scale);
                fprintf(out, "{ char _num_buf[64]; snprintf(_num_buf, sizeof(_num_buf), \"%%s%%lld\", (%s < 0 ? \"-\" : \"\"), llabs(%s / %lldLL)); printf(\"%%%ds.%%0%dlld\", _num_buf, llabs(%s %% %lldLL)); }\n",
                        ref, ref, div, int_width, s->scale, ref, div);
            } else {
                fprintf(out, "{ char _num_buf[64]; snprintf(_num_buf, sizeof(_num_buf), \"%%s%%lld\", (%s < 0 ? \"-\" : \"\"), llabs(%s)); printf(\"%%%ds\", _num_buf); }\n",
                        ref, ref, int_width);
            }
        } else {
            if (s->scale > 0) {
                long long div = pow10_int(s->scale);
                int int_digits = s->length - s->scale;
                if (int_digits < 1) int_digits = 1;
                if (s->is_signed) {
                    fprintf(out, "printf(\"%%c%%0%dlld.%%0%dlld\", (%s < 0 ? '-' : '+'), llabs(%s / %lldLL), llabs(%s %% %lldLL));\n",
                            int_digits, s->scale, ref, ref, div, ref, div);
                } else {
                    fprintf(out, "printf(\"%%0%dlld.%%0%dlld\", %s / %lldLL, llabs(%s %% %lldLL));\n",
                            int_digits, s->scale, ref, div, ref, div);
                }
            } else {
                fprintf(out, "printf(\"%%0%dlld\", %s);\n", s->length, ref);
            }
        }
    } else {
        if (has_index && ref_override.has_refmod) {
            char sub_expr[512];
            format_str_source(ref_override, sub_expr, sizeof(sub_expr));
            fprintf(out, "printf(\"%%s\", %s);\n", sub_expr);
        } else if (s->length > 0) {
            fprintf(out, "printf(\"%%-%ds\", %s);\n", s->length, ref);
        } else {
            fprintf(out, "printf(\"%%s\", %s);\n", ref);
        }
    }
}

static void gen_expr(ExprNode *e, FILE *out, int target_scale) {
    if (!e) return;
    switch (e->type) {
        case EXPR_NUM: {
            long long val = (long long)e->data.num * pow10_int(target_scale);
            fprintf(out, "%lldLL", val);
            break;
        }
        case EXPR_DEC: {
            long long val = parse_scaled_decimal(e->data.dec_str, target_scale);
            fprintf(out, "%lldLL", val);
            break;
        }
        case EXPR_VAR: {
            Symbol *s = find_symbol(e->data.var_ref.name);
            char ref[128];
            format_var_ref(e->data.var_ref.name, e->data.var_ref.idx_var, e->data.var_ref.idx_num, ref);
            int diff = target_scale - s->scale;
            if (diff > 0) {
                fprintf(out, "(%s * %lldLL)", ref, pow10_int(diff));
            } else {
                fprintf(out, "%s", ref);
            }
            break;
        }
        case EXPR_FUNC_LEN: {
            if (e->data.func_arg.is_lit == 1) {
                long long len = (long long)strlen(e->data.func_arg.lit_str) - 2;
                if (len < 0) len = 0;
                fprintf(out, "%lldLL", len * pow10_int(target_scale));
            } else if (e->data.func_arg.is_lit == 2 && e->data.func_arg.inner_func != NULL) {
                char fexpr[512];
                format_func_call(*(e->data.func_arg.inner_func), fexpr, sizeof(fexpr));
                fprintf(out, "((long long)strlen(%s) * %lldLL)", fexpr, pow10_int(target_scale));
            } else {
                Symbol *s = find_symbol(e->data.func_arg.var_ref.name);
                if (!s) {
                    fprintf(stderr, "Fout: Onbekende variabele '%s' in FUNCTION LENGTH\n", e->data.func_arg.var_ref.name);
                    exit(1);
                }
                fprintf(out, "%lldLL", (long long)s->length * pow10_int(target_scale));
            }
            break;
        }
        case EXPR_FUNC_NUMVAL: {
            if (e->data.func_arg.is_lit == 1) {
                fprintf(out, "cob_func_numval(%s, %d)", e->data.func_arg.lit_str, target_scale);
            } else if (e->data.func_arg.is_lit == 2 && e->data.func_arg.inner_func != NULL) {
                char fexpr[512];
                format_func_call(*(e->data.func_arg.inner_func), fexpr, sizeof(fexpr));
                fprintf(out, "cob_func_numval(%s, %d)", fexpr, target_scale);
            } else {
                char sref[512];
                format_str_source(e->data.func_arg.var_ref, sref, sizeof(sref));
                fprintf(out, "cob_func_numval(%s, %d)", sref, target_scale);
            }
            break;
        }
        case EXPR_BINOP: {
            long long factor = pow10_int(target_scale);
            if (e->data.binop.op == '*' && target_scale > 0) {
                fprintf(out, "((");
                gen_expr(e->data.binop.left, out, target_scale);
                fprintf(out, " * ");
                gen_expr(e->data.binop.right, out, target_scale);
                fprintf(out, ") / %lldLL)", factor);
            } else if (e->data.binop.op == '/' && target_scale > 0) {
                fprintf(out, "((");
                gen_expr(e->data.binop.left, out, target_scale);
                fprintf(out, " * %lldLL) / ", factor);
                gen_expr(e->data.binop.right, out, target_scale);
                fprintf(out, ")");
            } else {
                fprintf(out, "(");
                gen_expr(e->data.binop.left, out, target_scale);
                fprintf(out, " %c ", e->data.binop.op);
                gen_expr(e->data.binop.right, out, target_scale);
                fprintf(out, ")");
            }
            break;
        }
    }
}

static void gen_nodes(ASTNode *node, FILE *out, int indent) {
    while (node) {
        print_indent(out, indent);
        switch (node->type) {
            case NODE_DISPLAY_LIST: {
                for (DisplayItem *it = node->data.display_list.items; it != NULL; it = it->next) {
                    if (it != node->data.display_list.items) {
                        print_indent(out, indent);
                    }
                    if (it->is_literal == 1) {
                        fprintf(out, "printf(\"%%s\", %s);\n", it->str_val);
                    } else if (it->is_literal == 2) {
                        char fexpr[512];
                        format_func_call(it->func_call, fexpr, sizeof(fexpr));
                        fprintf(out, "printf(\"%%s\", %s);\n", fexpr);
                    } else {
                        Symbol *s = find_symbol(it->var_ref.name);
                        if (!s) {
                            fprintf(stderr, "Fout: Onbekende variabele '%s'\n", it->var_ref.name);
                            exit(1);
                        }
                        int has_idx = (it->var_ref.idx_num > 0 ||
                                       it->var_ref.idx_var[0] != '\0' ||
                                       it->var_ref.has_refmod);
                        gen_display_symbol(s, it->var_ref, has_idx, out, indent);
                    }
                }
                if (!node->data.display_list.no_advancing) {
                    print_indent(out, indent);
                    fprintf(out, "printf(\"\\n\");\n");
                }
                break;
            }

            case NODE_DISPLAY_STR:
                fprintf(out, "printf(\"%%s\\n\", %s);\n", node->data.str_val);
                break;

            case NODE_DISPLAY_VAR: {
                Symbol *s = find_symbol(node->data.display_var.name);
                if (!s) {
                    fprintf(stderr, "Fout: Onbekende variabele '%s'\n", node->data.display_var.name);
                    exit(1);
                }
                char ref[128];
                format_var_ref(node->data.display_var.name, node->data.display_var.idx_var, node->data.display_var.idx_num, ref);

                if (s->type == TYPE_NUM) {
                    if (s->is_edited) {
                        int int_width = s->length - s->scale;
                        if (int_width < 1) int_width = 1;
                        if (s->scale > 0) {
                            long long div = pow10_int(s->scale);
                            fprintf(out, "printf(\"%%*lld.%%0%dlld\\n\", %d, %s / %lldLL, llabs(%s %% %lldLL));\n",
                                    s->scale, int_width, ref, div, ref, div);
                        } else {
                            fprintf(out, "printf(\"%%*lld\\n\", %d, %s);\n", int_width, ref);
                        }
                    } else {
                        if (s->scale > 0) {
                            long long div = pow10_int(s->scale);
                            int int_width = (s->length - s->scale) + (s->is_signed ? 1 : 0);
                            if (int_width < 1) int_width = 1;
                            fprintf(out, "{ char _num_buf[64]; snprintf(_num_buf, sizeof(_num_buf), \"%%s%%lld\", (%s < 0 ? \"-\" : \"\"), llabs(%s / %lldLL)); printf(\"%%%ds.%%0%dlld\\n\", _num_buf, llabs(%s %% %lldLL)); }\n",
                                    ref, ref, div, int_width, s->scale, ref, div);
                        } else {
                            fprintf(out, "printf(\"%%0%dlld\\n\", %s);\n", s->length, ref);
                        }
                    }
                } else {
                    if (s->length > 0) {
                        fprintf(out, "printf(\"%%-%ds\\n\", %s);\n", s->length, ref);
                    } else {
                        fprintf(out, "printf(\"%%s\\n\", %s);\n", ref);
                    }
                }
                break;
            }

            case NODE_DISPLAY_SCREEN: {
                ScreenEntry *scr = find_screen(node->data.screen_stmt.screen_name);
                if (!scr) {
                    fprintf(stderr, "Fout: Onbekend scherm '%s'\n", node->data.screen_stmt.screen_name);
                    exit(1);
                }
                fprintf(out, "cob_screen_display(%s, %d, %d);\n",
                        scr->c_name, scr->item_count, scr->blank_screen);
                break;
            }

            case NODE_ACCEPT_SCREEN: {
                ScreenEntry *scr = find_screen(node->data.screen_stmt.screen_name);
                if (!scr) {
                    fprintf(stderr, "Fout: Onbekend scherm '%s'\n", node->data.screen_stmt.screen_name);
                    exit(1);
                }
                fprintf(out, "cob_screen_accept(%s, %d);\n",
                        scr->c_name, scr->item_count);
                break;
            }

            case NODE_MOVE_FUNC: {
                Symbol *dst = find_symbol(node->data.move_func.dest.name);
                char ref[128], fexpr[512];
                format_var_ref(node->data.move_func.dest.name,
                               node->data.move_func.dest.idx_var,
                               node->data.move_func.dest.idx_num, ref);
                format_func_call(node->data.move_func.func, fexpr, sizeof(fexpr));

                if (node->data.move_func.dest.has_refmod) {
                    char start_e[128], len_e[128];
                    get_refmod_args(node->data.move_func.dest, start_e, sizeof(start_e), len_e, sizeof(len_e));
                    fprintf(out, "cob_substr_write(%s, %d, %s, %s, %s);\n",
                            ref, dst->length, start_e, len_e, fexpr);
                } else if (dst && dst->is_linkage) {
                    fprintf(out, "snprintf(%s, %d, \"%%.*s\", %d, %s);\n",
                            ref, dst->length + 1, dst->length, fexpr);
                } else {
                    fprintf(out, "snprintf(%s, sizeof(%s), \"%%.*s\", (int)(sizeof(%s) - 1), %s);\n",
                            ref, ref, ref, fexpr);
                }
                gen_sync_redefines(node->data.move_func.dest.name, out, indent);
                break;
            }

            case NODE_MOVE_VAR: {
                Symbol *src = find_symbol(node->data.move_var.src.name);
                Symbol *dest = find_symbol(node->data.move_var.dest.name);
                if (src->is_group && dest->is_group) {
                    char src_g[128], dest_g[128];
                    format_var_ref(node->data.move_var.src.name, node->data.move_var.src.idx_var, node->data.move_var.src.idx_num, src_g);
                    format_var_ref(node->data.move_var.dest.name, node->data.move_var.dest.idx_var, node->data.move_var.dest.idx_num, dest_g);
                    fprintf(out, "memcpy(&%s, &%s, sizeof(%s) < sizeof(%s) ? sizeof(%s) : sizeof(%s));\n",
                            dest_g, src_g, dest_g, src_g, dest_g, src_g);
                    break;
                }
                char src_ref[128], dest_ref[128];
                format_var_ref(node->data.move_var.src.name, node->data.move_var.src.idx_var, node->data.move_var.src.idx_num, src_ref);
                format_var_ref(node->data.move_var.dest.name, node->data.move_var.dest.idx_var, node->data.move_var.dest.idx_num, dest_ref);

                if (src->type == TYPE_NUM) {
                    if (src->scale == dest->scale) {
                        fprintf(out, "%s = %s;\n", dest_ref, src_ref);
                    } else if (dest->scale > src->scale) {
                        long long mult = pow10_int(dest->scale - src->scale);
                        fprintf(out, "%s = %s * %lldLL;\n", dest_ref, src_ref, mult);
                    } else {
                        long long div = pow10_int(src->scale - dest->scale);
                        fprintf(out, "%s = %s / %lldLL;\n", dest_ref, src_ref, div);
                    }
                } else {
                    char src_expr[512];
                    format_str_source(node->data.move_var.src, src_expr, sizeof(src_expr));

                    if (node->data.move_var.dest.has_refmod) {
                        char start_e[128], len_e[128];
                        get_refmod_args(node->data.move_var.dest, start_e, sizeof(start_e), len_e, sizeof(len_e));
                        fprintf(out, "cob_substr_write(%s, %d, %s, %s, %s);\n",
                                dest_ref, dest->length, start_e, len_e, src_expr);
                    } else if (dest->is_linkage) {
                        fprintf(out, "snprintf(%s, %d, \"%%s\", %s);\n",
                                dest_ref, dest->length + 1, src_expr);
                    } else {
                        fprintf(out, "snprintf(%s, sizeof(%s), \"%%s\", %s);\n",
                                dest_ref, dest_ref, src_expr);
                    }
                }
                gen_sync_redefines(node->data.move_var.dest.name, out, indent);
                break;
            }

            case NODE_MOVE_NUM: {
                Symbol *s = find_symbol(node->data.move_num.target.name);
                char ref[128];
                format_var_ref(node->data.move_num.target.name, node->data.move_num.target.idx_var, node->data.move_num.target.idx_num, ref);
                long long scaled_val = (long long)node->data.move_num.num * pow10_int(s->scale);
                fprintf(out, "%s = %lldLL;\n", ref, scaled_val);
                gen_sync_redefines(node->data.move_num.target.name, out, indent);
                break;
            }

            case NODE_MOVE_DEC: {
                Symbol *s = find_symbol(node->data.move_dec.target.name);
                char ref[128];
                format_var_ref(node->data.move_dec.target.name, node->data.move_dec.target.idx_var, node->data.move_dec.target.idx_num, ref);
                long long scaled_val = parse_scaled_decimal(node->data.move_dec.dec_str, s->scale);
                fprintf(out, "%s = %lldLL;\n", ref, scaled_val);
                gen_sync_redefines(node->data.move_dec.target.name, out, indent);
                break;
            }

            case NODE_MOVE_STR: {
                Symbol *dst = find_symbol(node->data.move_str.target.name);
                char ref[128];
                format_var_ref(node->data.move_str.target.name,
                               node->data.move_str.target.idx_var,
                               node->data.move_str.target.idx_num,
                               ref);

                if (node->data.move_str.target.has_refmod) {
                    char start_e[128], len_e[128];
                    get_refmod_args(node->data.move_str.target, start_e, sizeof(start_e), len_e, sizeof(len_e));
                    fprintf(out, "cob_substr_write(%s, %d, %s, %s, %s);\n",
                            ref, dst->length, start_e, len_e, node->data.move_str.str);
                } else if (dst && dst->is_linkage) {
                    fprintf(out, "snprintf(%s, %d, \"%%s\", %s);\n",
                            ref, dst->length + 1, node->data.move_str.str);
                } else {
                    fprintf(out, "snprintf(%s, sizeof(%s), \"%%s\", %s);\n",
                            ref, ref, node->data.move_str.str);
                }
                gen_sync_redefines(node->data.move_str.target.name, out, indent);
                break;
            }

            case NODE_MOVE_LOW_HIGH: {
                Symbol *dst = find_symbol(node->data.move_low_high.target.name);
                if (!dst) {
                    fprintf(stderr, "Fout: Onbekende variabele '%s' in MOVE\n", node->data.move_low_high.target.name);
                    exit(1);
                }
                char ref[128];
                format_var_ref(node->data.move_low_high.target.name,
                               node->data.move_low_high.target.idx_var,
                               node->data.move_low_high.target.idx_num,
                               ref);
                int fill_byte = node->data.move_low_high.is_high ? 0xFF : 0x00;

                if (dst->is_group) {
                    fprintf(out, "memset(&%s, 0x%02X, sizeof(%s));\n", ref, fill_byte, ref);
                } else if (dst->is_linkage) {
                    fprintf(out, "memset(%s, 0x%02X, %d); %s[%d] = '\\0';\n",
                            ref, fill_byte, dst->length, ref, dst->length);
                } else {
                    fprintf(out, "memset(%s, 0x%02X, %d); %s[%d] = '\\0';\n",
                            ref, fill_byte, dst->length, ref, dst->length);
                    gen_sync_redefines(node->data.move_low_high.target.name, out, indent);
                }
                break;
            }

            case NODE_ADD_NUM: {
                Symbol *s = find_symbol(node->data.add_num.var_name);
                long long scaled_val = (long long)node->data.add_num.num * pow10_int(s->scale);
                if (s->is_linkage) {
                    fprintf(out, "(*%s) += %lldLL;\n", s->c_name, scaled_val);
                } else {
                    fprintf(out, "%s += %lldLL;\n", s->c_name, scaled_val);
                }
                break;
            }            

            case NODE_SUB_NUM: {
                Symbol *s = find_symbol(node->data.add_num.var_name);
                long long scaled_val = (long long)node->data.add_num.num * pow10_int(s->scale);
                if (s->is_linkage) {
                    fprintf(out, "(*%s) -= %lldLL;\n", s->c_name, scaled_val);
                } else {
                    fprintf(out, "%s -= %lldLL;\n", s->c_name, scaled_val);
                }                
                break;
            }

            case NODE_MUL_NUM: {
                Symbol *s = find_symbol(node->data.add_num.var_name);
                if (s->is_linkage) {
                    fprintf(out, "(*%s) *= %dLL;\n", s->c_name, node->data.add_num.num);
                } else {
                    fprintf(out, "%s *= %dLL;\n", s->c_name, node->data.add_num.num);
                }                
                break;
            }

            case NODE_DIV_NUM: {
                Symbol *s = find_symbol(node->data.add_num.var_name);
                if (s->is_linkage) {
                    fprintf(out, "(*%s) /= %dLL;\n", s->c_name, node->data.add_num.num);
                } else {
                    fprintf(out, "%s /= %dLL;\n", s->c_name, node->data.add_num.num);
                }                
                break;
            }

            case NODE_ADD_STMT:
            case NODE_SUB_STMT: {
                char op = (node->type == NODE_ADD_STMT) ? '+' : '-';
                VarRef dest_ref_struct = node->data.arith_stmt.has_giving
                                         ? node->data.arith_stmt.giving_target
                                         : node->data.arith_stmt.target;
                Symbol *dest_sym = find_symbol(dest_ref_struct.name);
                Symbol *src_sym = find_symbol(node->data.arith_stmt.target.name);
                if (!dest_sym || !src_sym) {
                    fprintf(stderr, "Fout: Onbekende variabele in ADD/SUBTRACT\n");
                    exit(1);
                }

                char src_c[128], dest_c[128];
                format_var_ref(node->data.arith_stmt.target.name,
                               node->data.arith_stmt.target.idx_var,
                               node->data.arith_stmt.target.idx_num, src_c);
                format_var_ref(dest_ref_struct.name,
                               dest_ref_struct.idx_var,
                               dest_ref_struct.idx_num, dest_c);

                int expr_scale = get_expr_max_scale(node->data.arith_stmt.val_expr);
                int work_scale = dest_sym->scale;
                if (src_sym->scale > work_scale) work_scale = src_sym->scale;
                if (expr_scale > work_scale) work_scale = expr_scale;

                int src_diff = work_scale - src_sym->scale;
                fprintf(out, "%s = ", dest_c);
                if (work_scale > dest_sym->scale) {
                    fprintf(out, "(");
                }
                if (src_diff > 0) {
                    fprintf(out, "(%s * %lldLL)", src_c, pow10_int(src_diff));
                } else {
                    fprintf(out, "%s", src_c);
                }
                fprintf(out, " %c ", op);
                gen_expr(node->data.arith_stmt.val_expr, out, work_scale);
                if (work_scale > dest_sym->scale) {
                    fprintf(out, ") / %lldLL", pow10_int(work_scale - dest_sym->scale));
                }
                fprintf(out, ";\n");
                gen_sync_redefines(dest_ref_struct.name, out, indent);
                break;
            }

            case NODE_MUL_STMT: {
                VarRef dest_ref_struct = node->data.arith_stmt.has_giving
                                         ? node->data.arith_stmt.giving_target
                                         : node->data.arith_stmt.target;
                Symbol *dest_sym = find_symbol(dest_ref_struct.name);
                Symbol *src_sym = find_symbol(node->data.arith_stmt.target.name);
                if (!dest_sym || !src_sym) {
                    fprintf(stderr, "Fout: Onbekende variabele in MULTIPLY\n");
                    exit(1);
                }

                char src_c[128], dest_c[128];
                format_var_ref(node->data.arith_stmt.target.name,
                               node->data.arith_stmt.target.idx_var,
                               node->data.arith_stmt.target.idx_num, src_c);
                format_var_ref(dest_ref_struct.name,
                               dest_ref_struct.idx_var,
                               dest_ref_struct.idx_num, dest_c);

                int expr_scale = get_expr_max_scale(node->data.arith_stmt.val_expr);
                int total_scale = src_sym->scale + expr_scale;

                fprintf(out, "%s = ", dest_c);
                if (total_scale > dest_sym->scale) {
                    fprintf(out, "(%s * ", src_c);
                    gen_expr(node->data.arith_stmt.val_expr, out, expr_scale);
                    fprintf(out, ") / %lldLL;\n", pow10_int(total_scale - dest_sym->scale));
                } else if (total_scale < dest_sym->scale) {
                    fprintf(out, "(%s * ", src_c);
                    gen_expr(node->data.arith_stmt.val_expr, out, expr_scale);
                    fprintf(out, ") * %lldLL;\n", pow10_int(dest_sym->scale - total_scale));
                } else {
                    fprintf(out, "%s * ", src_c);
                    gen_expr(node->data.arith_stmt.val_expr, out, expr_scale);
                    fprintf(out, ";\n");
                }
                gen_sync_redefines(dest_ref_struct.name, out, indent);
                break;
            }

            case NODE_DIV_STMT: {
                VarRef dest_ref_struct = node->data.arith_stmt.has_giving
                                         ? node->data.arith_stmt.giving_target
                                         : node->data.arith_stmt.target;
                Symbol *dest_sym = find_symbol(dest_ref_struct.name);
                Symbol *src_sym = find_symbol(node->data.arith_stmt.target.name);
                if (!dest_sym || !src_sym) {
                    fprintf(stderr, "Fout: Onbekende variabele in DIVIDE\n");
                    exit(1);
                }

                char src_c[128], dest_c[128];
                format_var_ref(node->data.arith_stmt.target.name,
                               node->data.arith_stmt.target.idx_var,
                               node->data.arith_stmt.target.idx_num, src_c);
                format_var_ref(dest_ref_struct.name,
                               dest_ref_struct.idx_var,
                               dest_ref_struct.idx_num, dest_c);

                int expr_scale = get_expr_max_scale(node->data.arith_stmt.val_expr);
                int scale_shift = dest_sym->scale + expr_scale - src_sym->scale;

                fprintf(out, "%s = ", dest_c);
                if (scale_shift > 0) {
                    fprintf(out, "(%s * %lldLL) / ", src_c, pow10_int(scale_shift));
                    gen_expr(node->data.arith_stmt.val_expr, out, expr_scale);
                    fprintf(out, ";\n");
                } else if (scale_shift < 0) {
                    fprintf(out, "(%s / ", src_c);
                    gen_expr(node->data.arith_stmt.val_expr, out, expr_scale);
                    fprintf(out, ") / %lldLL;\n", pow10_int(-scale_shift));
                } else {
                    fprintf(out, "%s / ", src_c);
                    gen_expr(node->data.arith_stmt.val_expr, out, expr_scale);
                    fprintf(out, ";\n");
                }
                gen_sync_redefines(dest_ref_struct.name, out, indent);
                break;
            }

            case NODE_IF:
                fprintf(out, "if (");
                gen_condition(node->data.if_stmt.cond, out);
                fprintf(out, ") {\n");
                gen_nodes(node->data.if_stmt.then_branch, out, indent + 1);
                print_indent(out, indent);
                if (node->data.if_stmt.else_branch) {
                    fprintf(out, "} else {\n");
                    gen_nodes(node->data.if_stmt.else_branch, out, indent + 1);
                    print_indent(out, indent);
                }
                fprintf(out, "}\n");
                break;

            case NODE_EVALUATE: {
                WhenBranch *w = node->data.eval_stmt.branches;
                int first = 1;
                while (w) {
                    if (!first) print_indent(out, indent);
                    if (w->is_other) {
                        fprintf(out, "%s{\n", first ? "" : "else ");
                    } else {
                        fprintf(out, "%sif (", first ? "" : "else ");
                        if (node->data.eval_stmt.is_true) {
                            gen_condition(w->cond, out);
                        } else {
                            Condition tmp = {0};
                            tmp.type = COND_SIMPLE;
                            tmp.left_ref = node->data.eval_stmt.subject_ref;
                            strcpy(tmp.op, "==");
                            tmp.right_type = w->val_type;
                            tmp.right_num = w->num_val;
                            tmp.right_dec = w->dec_val;
                            tmp.right_str = w->str_val;
                            tmp.right_ref = w->var_ref;
                            gen_condition(&tmp, out);
                        }
                        fprintf(out, ") {\n");
                    }
                    gen_nodes(w->body, out, indent + 1);
                    print_indent(out, indent);
                    fprintf(out, "}\n");
                    first = 0;
                    w = w->next;
                }
                break;
            }

            case NODE_PERFORM_UNTIL:
                fprintf(out, "while (!(");
                gen_condition(node->data.perform_stmt.cond, out);
                fprintf(out, ")) {\n");
                gen_nodes(node->data.perform_stmt.body, out, indent + 1);
                print_indent(out, indent);
                fprintf(out, "}\n");
                break;

            case NODE_PERFORM_VARYING: {
                Symbol *v = find_symbol(node->data.perform_varying.var_name);
                if (!v) {
                    fprintf(stderr, "Fout: Onbekende teller '%s' in PERFORM VARYING\n", node->data.perform_varying.var_name);
                    exit(1);
                }
                if (node->data.perform_varying.from_var[0] != '\0') {
                    Symbol *fv = find_symbol(node->data.perform_varying.from_var);
                    fprintf(out, "for (%s = %s; !(", v->c_name, fv->c_name);
                } else {
                    fprintf(out, "for (%s = %dLL; !(", v->c_name, node->data.perform_varying.from_num);
                }
                gen_condition(node->data.perform_varying.until_cond, out);
                fprintf(out, "); %s += %dLL) {\n", v->c_name, node->data.perform_varying.by_num);
                gen_nodes(node->data.perform_varying.body, out, indent + 1);
                print_indent(out, indent);
                fprintf(out, "}\n");
                break;
            }

            case NODE_PERFORM_PARA:
                fprintf(out, "%s();\n", node->data.perform_para.para_name);
                break;

            case NODE_PARAGRAPH:
                break;

            case NODE_COMPUTE: {
                Symbol *target = find_symbol(node->data.compute_stmt.target.name);
                char ref[128];
                format_var_ref(node->data.compute_stmt.target.name, node->data.compute_stmt.target.idx_var, node->data.compute_stmt.target.idx_num, ref);
                int expr_scale = get_expr_max_scale(node->data.compute_stmt.expr);
                int work_scale = (target->scale > expr_scale) ? target->scale : expr_scale;

                fprintf(out, "%s = ", ref);
                if (work_scale > target->scale) {
                    long long div = pow10_int(work_scale - target->scale);
                    fprintf(out, "(");
                    gen_expr(node->data.compute_stmt.expr, out, work_scale);
                    fprintf(out, ") / %lldLL;\n", div);
                } else {
                    gen_expr(node->data.compute_stmt.expr, out, work_scale);
                    fprintf(out, ";\n");
                }
                gen_sync_redefines(node->data.compute_stmt.target.name, out, indent);
                break;
            }

            case NODE_OPEN_FILE: {
                FileEntry *f = find_file(node->data.open_file.file_name);
                if (!f) { fprintf(stderr, "Fout: Onbekend bestand '%s'\n", node->data.open_file.file_name); exit(1); }
                char fname_expr[256];
                if (f->filename_is_var) {
                    Symbol *fsym = find_symbol(f->filename_str);
                    if (!fsym) {
                        fprintf(stderr, "Fout: Onbekende variabele '%s' in ASSIGN TO\n", f->filename_str);
                        exit(1);
                    }
                    snprintf(fname_expr, sizeof(fname_expr), "%s", fsym->c_name);
                } else {
                    snprintf(fname_expr, sizeof(fname_expr), "%s", f->filename_str);
                }

                if (f->is_indexed) {
                    Symbol *rec = find_symbol(f->record_var);
                    Symbol *key = find_symbol(f->key_name);
                    char st_expr[128];
                    get_status_c_expr(f, st_expr);
                    int key_type_flag = (key && key->type == TYPE_NUM) ? 1 : 0;
                    if (rec->is_group) {
                        char key_field_c[64];
                        to_c_name(key->cobol_name, key_field_c);
                        fprintf(out, "cob_bt_open(&%s, %s, \"%s\", offsetof(typeof(%s), %s), sizeof(%s), sizeof(%s), %d, %s);\n",
                                f->c_fp_name, fname_expr, node->data.open_file.mode, rec->c_name, key_field_c, key->c_name, rec->c_name, key_type_flag, st_expr);
                        for (int i = 0; i < f->alt_key_count; i++) {
                            Symbol *ak = find_symbol(f->alt_keys[i].key_name);
                            if (ak) {
                                char ak_field_c[64];
                                to_c_name(ak->cobol_name, ak_field_c);
                                int ak_type = (ak->type == TYPE_NUM) ? 1 : 0;
                                print_indent(out, indent);
                                fprintf(out, "cob_bt_add_alt_key(&%s, offsetof(typeof(%s), %s), sizeof(%s), %d, %s);\n",
                                        f->c_fp_name, rec->c_name, ak_field_c, ak->c_name, ak_type,
                                        f->alt_keys[i].allow_duplicates ? "true" : "false");
                            }
                        }
                    } else {
                        fprintf(out, "cob_bt_open(&%s, %s, \"%s\", 0, sizeof(%s), sizeof(%s), %d, %s);\n",
                                f->c_fp_name, fname_expr, node->data.open_file.mode, key->c_name, rec->c_name, key_type_flag, st_expr);
                    }
                } else {
                    if (f->status_name[0] != '\0') {
                        char st_expr[128];
                        get_status_c_expr(f, st_expr);
                        fprintf(out, "if (%s != NULL) {\n", f->c_fp_name);
                        print_indent(out, indent + 1);
                        fprintf(out, "memcpy(%s, \"41\", 2);\n", st_expr);
                        print_indent(out, indent);
                        fprintf(out, "} else {\n");
                        print_indent(out, indent + 1);
                        fprintf(out, "%s = fopen(%s, \"%s\");\n", f->c_fp_name, fname_expr, node->data.open_file.mode);
                        print_indent(out, indent + 1);
                        fprintf(out, "if (!%s) {\n", f->c_fp_name);
                        print_indent(out, indent + 2);
                        fprintf(out, "memcpy(%s, \"%s\", 2);\n", st_expr,
                                (strcmp(node->data.open_file.mode, "r") == 0) ? "35" : "30");
                        print_indent(out, indent + 1);
                        fprintf(out, "} else {\n");
                        print_indent(out, indent + 2);
                        fprintf(out, "memcpy(%s, \"00\", 2);\n", st_expr);
                        print_indent(out, indent + 1);
                        fprintf(out, "}\n");
                        print_indent(out, indent);
                        fprintf(out, "}\n");
                    } else {
                        fprintf(out, "%s = fopen(%s, \"%s\");\n", f->c_fp_name, fname_expr, node->data.open_file.mode);
                        print_indent(out, indent);
                        fprintf(out, "if (!%s) { perror(\"Fout bij openen bestand\"); exit(1); }\n", f->c_fp_name);
                    }
                }
                break;
            }

            case NODE_WRITE_RECORD: {
                FileEntry *f = find_file_by_record(node->data.write_record.record_var);
                Symbol *s = find_symbol(node->data.write_record.record_var);
                if (!f || !s) { fprintf(stderr, "Fout: Onbekend record '%s'\n", node->data.write_record.record_var); exit(1); }
                if (f->is_indexed) {
                    fprintf(out, "cob_bt_write(&%s, (const char *)&%s);\n", f->c_fp_name, s->c_name);
                    break;
                }
                if (s->is_group) {
                    Symbol *fields[64];
                    int n_fields = get_record_fields(s->cobol_name, fields, 64);
                    for (int i = 0; i < n_fields; i++) {
                        print_indent(out, indent);
                        if (fields[i]->type == TYPE_NUM) {
                            if (fields[i]->sign_separate == 1) {
                                fprintf(out, "fprintf(%s, \"%%c%%0%dlld\", (%s < 0 ? '-' : '+'), llabs(%s));\n",
                                        f->c_fp_name, fields[i]->length, fields[i]->c_name, fields[i]->c_name);
                            } else if (fields[i]->sign_separate == 2) {
                                fprintf(out, "fprintf(%s, \"%%0%dlld%%c\", llabs(%s), (%s < 0 ? '-' : '+'));\n",
                                        f->c_fp_name, fields[i]->length, fields[i]->c_name, fields[i]->c_name);
                            } else {
                                fprintf(out, "fprintf(%s, \"%%0%dlld\", %s);\n",
                                        f->c_fp_name, fields[i]->length, fields[i]->c_name);
                            }
                        } else {
                            fprintf(out, "fprintf(%s, \"%%-%ds\", %s);\n",
                                    f->c_fp_name, fields[i]->length, fields[i]->c_name);
                        }
                    }
                    print_indent(out, indent);
                    fprintf(out, "fprintf(%s, \"\\n\");\n", f->c_fp_name);
                } else {
                    fprintf(out, "fprintf(%s, \"%%s\\n\", %s);\n", f->c_fp_name, s->c_name);
                }
                if (f->status_name[0] != '\0') {
                    char st_expr[128];
                    get_status_c_expr(f, st_expr);
                    print_indent(out, indent);
                    fprintf(out, "memcpy(%s, ferror(%s) ? \"30\" : \"00\", 2);\n", st_expr, f->c_fp_name);
                }
                break;
            }

            case NODE_READ_FILE: {
                FileEntry *f = find_file(node->data.read_file.file_name);
                if (!f) {
                    fprintf(stderr, "Fout: Onbekend bestand '%s' bij READ\n", node->data.read_file.file_name);
                    exit(1);
                }
                Symbol *rec = find_symbol(f->record_var);
                if (f->is_indexed) {
                    char st_expr[128];
                    get_status_c_expr(f, st_expr);
                    fprintf(out, "cob_bt_read_next(&%s, (char *)&%s);\n", f->c_fp_name, rec->c_name);
                    gen_status_branch(out, indent, st_expr, "10", node->data.read_file.at_end_branch, node->data.read_file.not_at_end_branch);
                    break;
                }
                fprintf(out, "{\n");
                print_indent(out, indent + 1);
                fprintf(out, "char _line_buf[1024];\n");
                print_indent(out, indent + 1);
                fprintf(out, "if (fgets(_line_buf, sizeof(_line_buf), %s) == NULL) {\n", f->c_fp_name);
                if (f->status_name[0] != '\0') {
                    char st_expr[128];
                    get_status_c_expr(f, st_expr);
                    print_indent(out, indent + 2);
                    fprintf(out, "memcpy(%s, \"10\", 2);\n", st_expr);
                }
                if (node->data.read_file.at_end_branch) {
                    gen_nodes(node->data.read_file.at_end_branch, out, indent + 2);
                }
                print_indent(out, indent + 1);
                fprintf(out, "} else {\n");
                if (f->status_name[0] != '\0') {
                    char st_expr[128];
                    get_status_c_expr(f, st_expr);
                    print_indent(out, indent + 2);
                    fprintf(out, "memcpy(%s, \"00\", 2);\n", st_expr);
                }
                print_indent(out, indent + 2);
                fprintf(out, "_line_buf[strcspn(_line_buf, \"\\r\\n\")] = '\\0';\n");

                if (rec->is_group) {
                    Symbol *fields[64];
                    int n_fields = get_record_fields(rec->cobol_name, fields, 64);
                    int offset = 0;
                    for (int i = 0; i < n_fields; i++) {
                        int has_sep_sign = (fields[i]->sign_separate > 0) ? 1 : 0;
                        int flen = fields[i]->length + has_sep_sign;
                        print_indent(out, indent + 2);
                        fprintf(out, "{\n");
                        print_indent(out, indent + 3);
                        fprintf(out, "char _tmp[%d] = \"\";\n", flen + 1);
                        print_indent(out, indent + 3);
                        fprintf(out, "if ((int)strlen(_line_buf) > %d) strncpy(_tmp, _line_buf + %d, %d);\n", offset, offset, flen);
                        print_indent(out, indent + 3);
                        if (fields[i]->type == TYPE_NUM) {
                            if (fields[i]->sign_separate == 2) {
                                fprintf(out, "int _tlen = (int)strlen(_tmp); int _neg = 0; if (_tlen > 0 && (_tmp[_tlen - 1] == '-' || _tmp[_tlen - 1] == '+')) { _neg = (_tmp[_tlen - 1] == '-'); _tmp[_tlen - 1] = '\\0'; } %s = _neg ? -llabs(atoll(_tmp)) : llabs(atoll(_tmp));\n",
                                        fields[i]->c_name);
                            } else {
                                fprintf(out, "%s = atoll(_tmp);\n", fields[i]->c_name);
                            }
                        } else {
                            fprintf(out, "int _end = strlen(_tmp) - 1; while (_end >= 0 && _tmp[_end] == ' ') _tmp[_end--] = '\\0';\n");
                            print_indent(out, indent + 3);
                            fprintf(out, "strcpy(%s, _tmp);\n", fields[i]->c_name);
                        }
                        print_indent(out, indent + 2);
                        fprintf(out, "}\n");
                        offset += flen;
                    }
                } else {
                    print_indent(out, indent + 2);
                    fprintf(out, "strncpy(%s, _line_buf, %d);\n", rec->c_name, rec->length);
                    print_indent(out, indent + 2);
                    fprintf(out, "%s[%d] = '\\0';\n", rec->c_name, rec->length);
                }

                if (node->data.read_file.not_at_end_branch) {
                    gen_nodes(node->data.read_file.not_at_end_branch, out, indent + 2);
                }
                print_indent(out, indent + 1);
                fprintf(out, "}\n");
                print_indent(out, indent);
                fprintf(out, "}\n");
                break;
            }

            case NODE_WRITE_INDEXED: {
                FileEntry *f = find_file_by_record(node->data.idx_io.target_name);
                Symbol *rec = find_symbol(node->data.idx_io.target_name);
                char st_expr[128];
                get_status_c_expr(f, st_expr);
                fprintf(out, "cob_bt_write(&%s, (const char *)&%s);\n", f->c_fp_name, rec->c_name);
                gen_status_branch(out, indent, st_expr, "22", node->data.idx_io.invalid_branch, node->data.idx_io.not_invalid_branch);
                break;
            }

            case NODE_REWRITE_INDEXED: {
                FileEntry *f = find_file_by_record(node->data.idx_io.target_name);
                Symbol *rec = find_symbol(node->data.idx_io.target_name);
                char st_expr[128];
                get_status_c_expr(f, st_expr);
                fprintf(out, "cob_bt_rewrite(&%s, (const char *)&%s);\n", f->c_fp_name, rec->c_name);
                gen_status_branch(out, indent, st_expr, "23", node->data.idx_io.invalid_branch, node->data.idx_io.not_invalid_branch);
                break;
            }

            case NODE_DELETE_INDEXED: {
                FileEntry *f = find_file(node->data.idx_io.target_name);
                Symbol *rec = find_symbol(f->record_var);
                char st_expr[128];
                get_status_c_expr(f, st_expr);
                fprintf(out, "cob_bt_delete(&%s, (const char *)&%s);\n", f->c_fp_name, rec->c_name);
                gen_status_branch(out, indent, st_expr, "23", node->data.idx_io.invalid_branch, node->data.idx_io.not_invalid_branch);
                break;
            }

            case NODE_READ_RANDOM: {
                FileEntry *f = find_file(node->data.idx_io.target_name);
                Symbol *rec = find_symbol(f->record_var);
                char st_expr[128];
                get_status_c_expr(f, st_expr);
                int alt_idx = find_file_alt_key_index(f, node->data.idx_io.key_name);
                if (alt_idx >= 0) {
                    fprintf(out, "cob_bt_read_random_alt(&%s, (char *)&%s, %d);\n", f->c_fp_name, rec->c_name, alt_idx);
                } else {
                    fprintf(out, "cob_bt_read_random(&%s, (char *)&%s);\n", f->c_fp_name, rec->c_name);
                }
                gen_status_branch(out, indent, st_expr, "23", node->data.idx_io.invalid_branch, node->data.idx_io.not_invalid_branch);
                break;
            }

            case NODE_READ_NEXT: {
                FileEntry *f = find_file(node->data.idx_io.target_name);
                Symbol *rec = find_symbol(f->record_var);
                char st_expr[128];
                get_status_c_expr(f, st_expr);
                fprintf(out, "cob_bt_read_next(&%s, (char *)&%s);\n", f->c_fp_name, rec->c_name);
                gen_status_branch(out, indent, st_expr, "10", node->data.idx_io.invalid_branch, node->data.idx_io.not_invalid_branch);
                break;
            }

            case NODE_READ_PREVIOUS: {
                FileEntry *f = find_file(node->data.idx_io.target_name);
                Symbol *rec = find_symbol(f->record_var);
                char st_expr[128];
                get_status_c_expr(f, st_expr);
                fprintf(out, "cob_bt_read_previous(&%s, (char *)&%s);\n", f->c_fp_name, rec->c_name);
                gen_status_branch(out, indent, st_expr, "10", node->data.idx_io.invalid_branch, node->data.idx_io.not_invalid_branch);
                break;
            }

            case NODE_START_INDEXED: {
                FileEntry *f = find_file(node->data.start_stmt.file_name);
                Symbol *rec = find_symbol(f->record_var);
                char st_expr[128];
                get_status_c_expr(f, st_expr);
                int alt_idx = find_file_alt_key_index(f, node->data.start_stmt.key_name);
                if (alt_idx >= 0) {
                    fprintf(out, "cob_bt_start_alt(&%s, (const char *)&%s, %d, %d);\n",
                            f->c_fp_name, rec->c_name, node->data.start_stmt.op, alt_idx);
                } else {
                    fprintf(out, "cob_bt_start(&%s, (const char *)&%s, %d);\n",
                            f->c_fp_name, rec->c_name, node->data.start_stmt.op);
                }
                gen_status_branch(out, indent, st_expr, "23", node->data.start_stmt.invalid_branch, node->data.start_stmt.not_invalid_branch);
                break;
            }

            case NODE_CLOSE_FILE: {
                FileEntry *f = find_file(node->data.close_file.file_name);
                if (!f) {
                    fprintf(stderr, "Fout: Onbekend bestand '%s' bij CLOSE\n", node->data.close_file.file_name);
                    exit(1);
                }
                if (f->is_indexed) {
                    fprintf(out, "cob_bt_close(&%s);\n", f->c_fp_name);
                } else {
                    if (f->status_name[0] != '\0') {
                        char st_expr[128];
                        get_status_c_expr(f, st_expr);
                        fprintf(out, "if (%s == NULL) {\n", f->c_fp_name);
                        print_indent(out, indent + 1);
                        fprintf(out, "memcpy(%s, \"42\", 2);\n", st_expr);
                        print_indent(out, indent);
                        fprintf(out, "} else {\n");
                        print_indent(out, indent + 1);
                        fprintf(out, "fclose(%s); %s = NULL;\n", f->c_fp_name, f->c_fp_name);
                        print_indent(out, indent + 1);
                        fprintf(out, "memcpy(%s, \"00\", 2);\n", st_expr);
                        print_indent(out, indent);
                        fprintf(out, "}\n");
                    } else {
                        fprintf(out, "fclose(%s); %s = NULL;\n", f->c_fp_name, f->c_fp_name);
                    }
                }
                break;
            }

            case NODE_STRING: {
                Symbol *dst = find_symbol(node->data.string_stmt.dest.name);
                char dest_ref[128];
                format_var_ref(node->data.string_stmt.dest.name,
                               node->data.string_stmt.dest.idx_var,
                               node->data.string_stmt.dest.idx_num, dest_ref);
                fprintf(out, "{\n");
                print_indent(out, indent + 1);
                fprintf(out, "StringSourceItem _str_items[] = {\n");
                int cnt = 0;
                for (StringPart *p = node->data.string_stmt.parts; p != NULL; p = p->next) {
                    print_indent(out, indent + 2);
                    const char *dtype = (p->delim_type == 1) ? "DELIM_SPACE" :
                                        (p->delim_type == 2) ? "DELIM_LITERAL" : "DELIM_SIZE";
                    const char *dstr = (p->delim_type == 2 && p->delim_str) ? p->delim_str : "NULL";
                    if (p->is_literal == 1) {
                        fprintf(out, "{ %s, %s, %s },\n", p->literal_str, dtype, dstr);
                    } else if (p->is_literal == 2) {
                        char fexpr[512];
                        format_func_call(p->func_call, fexpr, sizeof(fexpr));
                        fprintf(out, "{ %s, %s, %s },\n", fexpr, dtype, dstr);
                    } else {
                        Symbol *psym = find_symbol(p->var_ref.name);
                        if (!psym || psym->type != TYPE_STR) {
                            fprintf(stderr, "Error: Variable '%s' in STRING must be a textfield (PIC X)\n", p->var_ref.name);
                            exit(1);
                        }
                        char sref[512];
                        format_str_source(p->var_ref, sref, sizeof(sref));
                        fprintf(out, "{ %s, %s, %s },\n", sref, dtype, dstr);
                    }
                    cnt++;
                }
                print_indent(out, indent + 1);
                fprintf(out, "};\n");
                print_indent(out, indent + 1);
                if (dst && dst->is_linkage) {
                    fprintf(out, "cob_string_concat(%s, %d, _str_items, %d);\n", dest_ref, dst->length + 1, cnt);
                } else {
                    fprintf(out, "cob_string_concat(%s, sizeof(%s), _str_items, %d);\n", dest_ref, dest_ref, cnt);
                }
                print_indent(out, indent);
                fprintf(out, "}\n");
                gen_sync_redefines(node->data.string_stmt.dest.name, out, indent);
                break;
            }

            case NODE_UNSTRING: {
                char src_ref[128];
                format_var_ref(node->data.unstring_stmt.src.name,
                               node->data.unstring_stmt.src.idx_var,
                               node->data.unstring_stmt.src.idx_num, src_ref);
                const char *dstr = node->data.unstring_stmt.delim_is_space ? "\" \"" : node->data.unstring_stmt.delim_str;
                fprintf(out, "{\n");
                print_indent(out, indent + 1);
                fprintf(out, "char *_unstr_dests[] = { ");
                int cnt = 0;
                for (UnstringTarget *t = node->data.unstring_stmt.targets; t != NULL; t = t->next) {
                    char tref[128];
                    format_var_ref(t->var_ref.name, t->var_ref.idx_var, t->var_ref.idx_num, tref);
                    fprintf(out, "%s%s", (cnt > 0 ? ", " : ""), tref);
                    cnt++;
                }
                fprintf(out, " };\n");
                print_indent(out, indent + 1);
                fprintf(out, "size_t _unstr_sizes[] = { ");
                cnt = 0;
                for (UnstringTarget *t = node->data.unstring_stmt.targets; t != NULL; t = t->next) {
                    Symbol *tsym = find_symbol(t->var_ref.name);
                    char tref[128];
                    format_var_ref(t->var_ref.name, t->var_ref.idx_var, t->var_ref.idx_num, tref);
                    if (tsym && tsym->is_linkage) {
                        fprintf(out, "%s%d", (cnt > 0 ? ", " : ""), tsym->length + 1);
                    } else {
                        fprintf(out, "%ssizeof(%s)", (cnt > 0 ? ", " : ""), tref);
                    }
                    cnt++;
                }
                fprintf(out, " };\n");
                print_indent(out, indent + 1);
                fprintf(out, "cob_unstring_split(%s, %s, _unstr_dests, _unstr_sizes, %d);\n", src_ref, dstr, cnt);
                print_indent(out, indent);
                fprintf(out, "}\n");
                break;
            }

            case NODE_PERFORM_TIMES: {
                char limit_expr[128];
                if (node->data.perform_times.is_var) {
                    format_var_ref(node->data.perform_times.count_var.name,
                                   node->data.perform_times.count_var.idx_var,
                                   node->data.perform_times.count_var.idx_num, limit_expr);
                } else {
                    snprintf(limit_expr, sizeof(limit_expr), "%dLL", node->data.perform_times.count_num);
                }

                fprintf(out, "for (long long _pt_%d = 0; _pt_%d < %s; _pt_%d++) {\n",
                        indent, indent, limit_expr, indent);
                if (node->data.perform_times.para_name[0] != '\0') {
                    print_indent(out, indent + 1);
                    fprintf(out, "%s();\n", node->data.perform_times.para_name);
                } else {
                    gen_nodes(node->data.perform_times.body, out, indent + 1);
                }
                print_indent(out, indent);
                fprintf(out, "}\n");
                break;
            }

            case NODE_INSPECT_TALLY: {
                char tref[128], cref[128], pref[128];
                format_var_ref(node->data.inspect_tally.target.name,
                               node->data.inspect_tally.target.idx_var,
                               node->data.inspect_tally.target.idx_num, tref);
                format_var_ref(node->data.inspect_tally.counter.name,
                               node->data.inspect_tally.counter.idx_var,
                               node->data.inspect_tally.counter.idx_num, cref);

                const char *pat_expr = "NULL";
                if (node->data.inspect_tally.mode != 3) {
                    if (node->data.inspect_tally.pat_is_lit) {
                        pat_expr = node->data.inspect_tally.pat_str;
                    } else {
                        format_var_ref(node->data.inspect_tally.pat_var.name,
                                       node->data.inspect_tally.pat_var.idx_var,
                                       node->data.inspect_tally.pat_var.idx_num, pref);
                        pat_expr = pref;
                    }
                }
                fprintf(out, "cob_inspect_tallying(%s, &%s, %d, %s);\n",
                        tref, cref, node->data.inspect_tally.mode, pat_expr);
                break;
            }

            case NODE_INSPECT_REPLACE: {
                Symbol *tsym = find_symbol(node->data.inspect_replace.target.name);
                char tref[128], fref[128], toref[128];
                format_var_ref(node->data.inspect_replace.target.name,
                               node->data.inspect_replace.target.idx_var,
                               node->data.inspect_replace.target.idx_num, tref);

                const char *from_expr;
                if (node->data.inspect_replace.from_is_lit) {
                    from_expr = node->data.inspect_replace.from_str;
                } else {
                    format_var_ref(node->data.inspect_replace.from_var.name,
                                   node->data.inspect_replace.from_var.idx_var,
                                   node->data.inspect_replace.from_var.idx_num, fref);
                    from_expr = fref;
                }

                const char *to_expr;
                if (node->data.inspect_replace.to_is_lit) {
                    to_expr = node->data.inspect_replace.to_str;
                } else {
                    format_var_ref(node->data.inspect_replace.to_var.name,
                                   node->data.inspect_replace.to_var.idx_var,
                                   node->data.inspect_replace.to_var.idx_num, toref);
                    to_expr = toref;
                }

                if (tsym && tsym->is_linkage) {
                    fprintf(out, "cob_inspect_replacing(%s, %d, %d, %s, %s);\n",
                            tref, tsym->length + 1, node->data.inspect_replace.mode, from_expr, to_expr);
                } else {
                    fprintf(out, "cob_inspect_replacing(%s, sizeof(%s), %d, %s, %s);\n",
                            tref, tref, node->data.inspect_replace.mode, from_expr, to_expr);
                }
                break;
            }

            case NODE_CALL: {
                fprintf(out, "{\n");
                print_indent(out, indent + 1);
                fprintf(out, "extern void %s(", node->data.call_stmt.prog_name);
                int p_idx = 0;
                for (CallArg *a = node->data.call_stmt.args; a != NULL; a = a->next, p_idx++) {
                    if (p_idx > 0) fprintf(out, ", ");
                    if (a->is_literal) {
                        fprintf(out, "%s", a->str_val ? "char *" : "long long *");
                    } else {
                        Symbol *s = find_symbol(a->var_ref.name);
                        if (s->is_group) fprintf(out, "void *");
                        else if (s->type == TYPE_NUM) fprintf(out, "long long *");
                        else fprintf(out, "char *");
                    }
                }
                fprintf(out, ");\n");

                int idx = 0;
                for (CallArg *a = node->data.call_stmt.args; a != NULL; a = a->next, idx++) {
                    if (a->is_literal) {
                        print_indent(out, indent + 1);
                        if (a->str_val) {
                            fprintf(out, "char _call_tmp_%d[256]; snprintf(_call_tmp_%d, 256, \"%%s\", %s);\n", idx, idx, a->str_val);
                        } else {
                            fprintf(out, "long long _call_tmp_%d = %dLL;\n", idx, a->num_val);
                        }
                    } else if (a->by_content) {
                        Symbol *s = find_symbol(a->var_ref.name);
                        char ref[128];
                        format_var_ref(a->var_ref.name, a->var_ref.idx_var, a->var_ref.idx_num, ref);
                        print_indent(out, indent + 1);
                        if (s->type == TYPE_NUM) {
                            fprintf(out, "long long _call_tmp_%d = %s;\n", idx, ref);
                        } else {
                            fprintf(out, "char _call_tmp_%d[%d]; memcpy(_call_tmp_%d, %s, sizeof(_call_tmp_%d));\n",
                                    idx, s->length + 1, idx, ref, idx);
                        }
                    }
                }

                print_indent(out, indent + 1);
                fprintf(out, "%s(", node->data.call_stmt.prog_name);
                idx = 0;
                for (CallArg *a = node->data.call_stmt.args; a != NULL; a = a->next, idx++) {
                    if (idx > 0) fprintf(out, ", ");
                    if (a->is_literal || a->by_content) {
                        if (a->str_val || (!a->is_literal && find_symbol(a->var_ref.name)->type == TYPE_STR)) {
                            fprintf(out, "_call_tmp_%d", idx);
                        } else {
                            fprintf(out, "&_call_tmp_%d", idx);
                        }
                    } else {
                        Symbol *s = find_symbol(a->var_ref.name);
                        char ref[128];
                        format_var_ref(a->var_ref.name, a->var_ref.idx_var, a->var_ref.idx_num, ref);
                        if (s->is_group) {
                            fprintf(out, "%s&%s", s->is_linkage ? "" : "", s->c_name);
                        } else if (s->type == TYPE_NUM && s->occurs == 0) {
                            if (s->is_linkage && a->var_ref.idx_num == 0 && a->var_ref.idx_var[0] == '\0') {
                                fprintf(out, "%s", s->c_name);
                            } else {
                                fprintf(out, "&%s", ref);
                            }
                        } else {
                            fprintf(out, "%s", ref);
                        }
                    }
                }
                fprintf(out, ");\n");
                print_indent(out, indent);
                fprintf(out, "}\n");
                break;
            }

            case NODE_INITIALIZE: {
                Symbol *s = find_symbol(node->data.init_stmt.target.name);
                if (!s) {
                    fprintf(stderr, "Fout: Onbekende variabele '%s' in INITIALIZE\n", node->data.init_stmt.target.name);
                    exit(1);
                }
                int has_idx = (node->data.init_stmt.target.idx_num > 0 ||
                               node->data.init_stmt.target.idx_var[0] != '\0');
                gen_init_symbol(s, node->data.init_stmt.target, has_idx, out, indent);
                gen_sync_redefines(node->data.init_stmt.target.name, out, indent);
                break;
            }

            case NODE_ACCEPT_VAR: {
                Symbol *s = find_symbol(node->data.accept_var.name);
                if (!s) {
                    fprintf(stderr, "Fout: Onbekende variabele '%s' bij ACCEPT\n", node->data.accept_var.name);
                    exit(1);
                }
                char ref[128];
                format_var_ref(node->data.accept_var.name,
                               node->data.accept_var.idx_var,
                               node->data.accept_var.idx_num, ref);

                fprintf(out, "{\n");
                print_indent(out, indent + 1);
                fprintf(out, "char _in_buf[256] = \"\";\n");
                print_indent(out, indent + 1);
                fprintf(out, "if (fgets(_in_buf, sizeof(_in_buf), stdin) != NULL) {\n");
                print_indent(out, indent + 2);
                fprintf(out, "_in_buf[strcspn(_in_buf, \"\\r\\n\")] = '\\0';\n");
                print_indent(out, indent + 2);

                if (s->type == TYPE_NUM) {
                    if (s->scale > 0) {
                        fprintf(out, "%s = (long long)(strtod(_in_buf, NULL) * %lld.0 + (_in_buf[0] == '-' ? -0.5 : 0.5));\n",
                                ref, pow10_int(s->scale));
                    } else {
                        fprintf(out, "%s = atoll(_in_buf);\n", ref);
                    }
                } else if (s->is_linkage) {
                    fprintf(out, "snprintf(%s, %d, \"%%.*s\", %d, _in_buf);\n", ref, s->length + 1, s->length);
                } else {
                    fprintf(out, "snprintf(%s, sizeof(%s), \"%%.*s\", %d, _in_buf);\n", ref, ref, s->length);
                }

                print_indent(out, indent + 1);
                fprintf(out, "}\n");
                print_indent(out, indent);
                fprintf(out, "}\n");
                gen_sync_redefines(node->data.accept_var.name, out, indent);
                break;
            }

            case NODE_ACCEPT_DATETIME: {
                Symbol *s = find_symbol(node->data.accept_dt.target.name);
                if (!s) {
                    fprintf(stderr, "Fout: Onbekende variabele '%s' bij ACCEPT\n", node->data.accept_dt.target.name);
                    exit(1);
                }
                char ref[128];
                format_var_ref(node->data.accept_dt.target.name,
                               node->data.accept_dt.target.idx_var,
                               node->data.accept_dt.target.idx_num, ref);

                fprintf(out, "{\n");
                print_indent(out, indent + 1);
                fprintf(out, "char _dt_buf[128];\n");
                print_indent(out, indent + 1);

                switch (node->data.accept_dt.dt_type) {
                    case 1: /* DATE (YYMMDD) */
                    case 2: /* DATE YYYYMMDD */
                    case 3: /* TIME (HHMMSScc) */
                    case 4: { /* DAY-OF-WEEK (1=ma .. 7=zo) */
                        fprintf(out, "struct timeval _tv; gettimeofday(&_tv, NULL); struct tm *_tm = localtime(&_tv.tv_sec); ");
                        if (node->data.accept_dt.dt_type == 1) {
                            fprintf(out, "snprintf(_dt_buf, sizeof(_dt_buf), \"%%02d%%02d%%02d\", _tm->tm_year %% 100, _tm->tm_mon + 1, _tm->tm_mday);\n");
                        } else if (node->data.accept_dt.dt_type == 2) {
                            fprintf(out, "snprintf(_dt_buf, sizeof(_dt_buf), \"%%04d%%02d%%02d\", _tm->tm_year + 1900, _tm->tm_mon + 1, _tm->tm_mday);\n");
                        } else if (node->data.accept_dt.dt_type == 3) {
                            fprintf(out, "snprintf(_dt_buf, sizeof(_dt_buf), \"%%02d%%02d%%02d%%02d\", _tm->tm_hour, _tm->tm_min, _tm->tm_sec, (int)(_tv.tv_usec / 10000));\n");
                        } else {
                            fprintf(out, "snprintf(_dt_buf, sizeof(_dt_buf), \"%%d\", _tm->tm_wday == 0 ? 7 : _tm->tm_wday);\n");
                        }
                        break;
                    }
                    case 5: { /* COMMAND-LINE */
                        fprintf(out, "_dt_buf[0] = '\\0'; FILE *_cmdf = fopen(\"/proc/self/cmdline\", \"rb\"); if (_cmdf) { char _raw[512]; size_t _n = fread(_raw, 1, sizeof(_raw) - 1, _cmdf); fclose(_cmdf); size_t _p = 0; while (_p < _n && _raw[_p] != '\\0') _p++; _p++; size_t _out_i = 0; while (_p < _n && _out_i < sizeof(_dt_buf) - 1) { _dt_buf[_out_i++] = (_raw[_p] == '\\0') ? ' ' : _raw[_p]; _p++; } _dt_buf[_out_i] = '\\0'; }\n");
                        break;
                    }
                }

                print_indent(out, indent + 1);
                if (s->type == TYPE_NUM) {
                    fprintf(out, "%s = atoll(_dt_buf) * %lldLL;\n", ref, pow10_int(s->scale));
                } else if (s->is_linkage) {
                    fprintf(out, "snprintf(%s, %d, \"%%.*s\", %d, _dt_buf);\n", ref, s->length + 1, s->length);
                } else {
                    fprintf(out, "snprintf(%s, sizeof(%s), \"%%.*s\", %d, _dt_buf);\n", ref, ref, s->length);
                }
                print_indent(out, indent);
                fprintf(out, "}\n");
                gen_sync_redefines(node->data.accept_dt.target.name, out, indent);
                break;
            }

            case NODE_SEARCH: {
                Symbol *tbl = find_symbol(node->data.search_stmt.table_name);
                if (!tbl || tbl->occurs <= 0 || tbl->index_var[0] == '\0') {
                    fprintf(stderr, "Fout: '%s' is geen geïndexeerde tabel (OCCURS ... INDEXED BY)\n",
                            node->data.search_stmt.table_name);
                    exit(1);
                }
                Symbol *idx = find_symbol(tbl->index_var);
                if (!idx) {
                    fprintf(stderr, "Fout: Onbekende index '%s' bij SEARCH\n", tbl->index_var);
                    exit(1);
                }

                fprintf(out, "{\n");
                print_indent(out, indent + 1);
                fprintf(out, "int _found_%d = 0;\n", indent);
                print_indent(out, indent + 1);
                fprintf(out, "for (; %s >= 1 && %s <= %d; %s++) {\n",
                        idx->c_name, idx->c_name, tbl->occurs, idx->c_name);

                WhenBranch *w = node->data.search_stmt.when_branches;
                int first = 1;
                while (w) {
                    print_indent(out, indent + 2);
                    fprintf(out, "%sif (", first ? "" : "else ");
                    gen_condition(w->cond, out);
                    fprintf(out, ") {\n");
                    print_indent(out, indent + 3);
                    fprintf(out, "_found_%d = 1;\n", indent);
                    gen_nodes(w->body, out, indent + 3);
                    print_indent(out, indent + 3);
                    fprintf(out, "break;\n");
                    print_indent(out, indent + 2);
                    fprintf(out, "}\n");
                    first = 0;
                    w = w->next;
                }

                print_indent(out, indent + 1);
                fprintf(out, "}\n");
                if (node->data.search_stmt.at_end_branch) {
                    print_indent(out, indent + 1);
                    fprintf(out, "if (!_found_%d) {\n", indent);
                    gen_nodes(node->data.search_stmt.at_end_branch, out, indent + 2);
                    print_indent(out, indent + 1);
                    fprintf(out, "}\n");
                }
                print_indent(out, indent);
                fprintf(out, "}\n");
                break;
            }

            case NODE_EXIT_PROGRAM:
                fprintf(out, "return;\n");
                break;

            case NODE_STOP_RUN:
                fprintf(out, "cob_screen_close();\n");
                print_indent(out, indent);
                fprintf(out, "exit(0);\n");
                break;
        }
        node = node->next;
    }
}

void generate_c_code(ASTNode *root, FILE *out) {
    for (ASTNode *curr = root; curr != NULL; curr = curr->next) {
        if (curr->type == NODE_PARAGRAPH) {
            fprintf(out, "static void %s(void);\n", curr->data.paragraph.name);
        }
    }
    fprintf(out, "\n");

    int using_cnt = get_proc_using_count();
    if (using_cnt > 0) {
        fprintf(out, "void %s(", program_c_name);
        for (int i = 0; i < using_cnt; i++) {
            Symbol *s = get_proc_using_symbol(i);
            if (i > 0) fprintf(out, ", ");
            if (s->is_group) {
                fprintf(out, "void *%s", s->c_name);
            } else if (s->type == TYPE_NUM) {
                fprintf(out, "long long *%s", s->c_name);
            } else {
                fprintf(out, "char *%s", s->c_name);
            }
        }
        fprintf(out, ") {\n");
        if (root != NULL && root->type == NODE_PARAGRAPH) {
            fprintf(out, "    %s();\n", root->data.paragraph.name);
        } else {
            gen_nodes(root, out, 1);
        }
        fprintf(out, "}\n\n");
    } else {
        fprintf(out, "int main(void) {\n");
        if (root != NULL && root->type == NODE_PARAGRAPH) {
            fprintf(out, "    %s();\n", root->data.paragraph.name);
        } else {
            gen_nodes(root, out, 1);
        }
        fprintf(out, "    return 0;\n}\n\n");
    }

    for (ASTNode *curr = root; curr != NULL; curr = curr->next) {
        if (curr->type == NODE_PARAGRAPH) {
            fprintf(out, "static void %s(void) {\n", curr->data.paragraph.name);
            gen_nodes(curr->data.paragraph.body, out, 1);
            fprintf(out, "}\n\n");
        }
    }
}

static void gen_condition(Condition *cond, FILE *out) {
    if (!cond) return;

    if (cond->type == COND_AND) {
        fprintf(out, "(");
        gen_condition(cond->left, out);
        fprintf(out, " && ");
        gen_condition(cond->right, out);
        fprintf(out, ")");
        return;
    }
    if (cond->type == COND_OR) {
        fprintf(out, "(");
        gen_condition(cond->left, out);
        fprintf(out, " || ");
        gen_condition(cond->right, out);
        fprintf(out, ")");
        return;
    }
    if (cond->left_expr != NULL) {
        gen_expr(cond->left_expr, out, 0);
        fprintf(out, " %s %lldLL", cond->op, (long long)cond->right_num);
        return;
    }

    Symbol *left_sym = find_symbol(cond->left_ref.name);
    if (!left_sym) {
        fprintf(stderr, "Fout: Onbekende variabele '%s' in voorwaarde\n", cond->left_ref.name);
        exit(1);
    }
    char left_c[128];
    format_var_ref(cond->left_ref.name, cond->left_ref.idx_var, cond->left_ref.idx_num, left_c);

    if (left_sym->type == TYPE_NUM) {
        if (cond->right_type == OP_NUM) {
            long long right_scaled = (long long)cond->right_num * pow10_int(left_sym->scale);
            fprintf(out, "%s %s %lldLL", left_c, cond->op, right_scaled);
        } else if (cond->right_type == OP_DEC) {
            char *dot = strchr(cond->right_dec, '.');
            int dec_scale = dot ? (int)strlen(dot + 1) : 0;
            int max_scale = (left_sym->scale > dec_scale) ? left_sym->scale : dec_scale;

            long long right_scaled = parse_scaled_decimal(cond->right_dec, max_scale);
            int left_diff = max_scale - left_sym->scale;

            if (left_diff > 0) {
                fprintf(out, "(%s * %lldLL) %s %lldLL",
                        left_c, pow10_int(left_diff), cond->op, right_scaled);
            } else {
                fprintf(out, "%s %s %lldLL", left_c, cond->op, right_scaled);
            }
        } else if (cond->right_type == OP_VAR) {
            Symbol *right_sym = find_symbol(cond->right_ref.name);
            if (!right_sym || right_sym->type != TYPE_NUM) {
                fprintf(stderr, "Fout: Kan getal '%s' niet vergelijken met '%s'\n", cond->left_ref.name, cond->right_ref.name);
                exit(1);
            }
            char right_c[128];
            format_var_ref(cond->right_ref.name, cond->right_ref.idx_var, cond->right_ref.idx_num, right_c);

            if (left_sym->scale > right_sym->scale) {
                long long mult = pow10_int(left_sym->scale - right_sym->scale);
                fprintf(out, "%s %s (%s * %lldLL)", left_c, cond->op, right_c, mult);
            } else if (right_sym->scale > left_sym->scale) {
                long long mult = pow10_int(right_sym->scale - left_sym->scale);
                fprintf(out, "(%s * %lldLL) %s %s", left_c, mult, cond->op, right_c);
            } else {
                fprintf(out, "%s %s %s", left_c, cond->op, right_c);
            }
        } else {
            fprintf(stderr, "Fout: Kan getal '%s' niet vergelijken met tekst\n", cond->left_ref.name);
            exit(1);
        }
    } else {
char left_str_expr[512];
        format_str_source(cond->left_ref, left_str_expr, sizeof(left_str_expr));

        if (cond->right_type == OP_NUMERIC || cond->right_type == OP_NOT_NUMERIC) {
            fprintf(out, "({ const char *_s = %s; int _ok = (_s[0] != '\\0'); for (int _i = 0; _s[_i] != '\\0'; _i++) { if (_s[_i] < '0' || _s[_i] > '9') { _ok = 0; break; } } %s_ok; })",
                    left_str_expr, (cond->right_type == OP_NOT_NUMERIC) ? "!" : "");
        } else if (cond->right_type == OP_STR) {
            fprintf(out, "strcmp(%s, %s) %s 0", left_str_expr, cond->right_str, cond->op);
        } else if (cond->right_type == OP_VAR) {
            Symbol *right_sym = find_symbol(cond->right_ref.name);
            if (!right_sym || right_sym->type != TYPE_STR) {
                fprintf(stderr, "Fout: Kan tekst '%s' niet vergelijken met '%s'\n", cond->left_ref.name, cond->right_ref.name);
                exit(1);
            }
            char right_str_expr[512];
            format_str_source(cond->right_ref, right_str_expr, sizeof(right_str_expr));
            fprintf(out, "strcmp(%s, %s) %s 0", left_str_expr, right_str_expr, cond->op);
        } else {
            fprintf(stderr, "Fout: Kan tekst '%s' niet vergelijken met een getal\n", cond->left_ref.name);
            exit(1);
        }
    }
}

StringPart* new_string_part_lit(char *lit, int delim_type, char *delim_str) {
    StringPart *p = calloc(1, sizeof(StringPart));
    p->is_literal = 1;
    p->literal_str = lit;
    p->delim_type = delim_type;
    p->delim_str = delim_str;
    return p;
}

StringPart* new_string_part_var(VarRef ref, int delim_type, char *delim_str) {
    StringPart *p = calloc(1, sizeof(StringPart));
    p->is_literal = 0;
    p->var_ref = ref;
    p->delim_type = delim_type;
    p->delim_str = delim_str;
    return p;
}

StringPart* append_string_part(StringPart *list, StringPart *part) {
    if (!list) return part;
    StringPart *curr = list;
    while (curr->next) curr = curr->next;
    curr->next = part;
    return list;
}

StringPart* new_string_part_func(FuncCall func, int delim_type, char *delim_str) {
    StringPart *p = calloc(1, sizeof(StringPart));
    p->is_literal = 2;
    p->func_call = func;
    p->delim_type = delim_type;
    p->delim_str = delim_str;
    return p;
}

ASTNode* new_string_stmt(StringPart *parts, VarRef dest) {
    ASTNode *n = calloc(1, sizeof(ASTNode));
    n->type = NODE_STRING;
    n->data.string_stmt.parts = parts;
    n->data.string_stmt.dest = dest;
    return n;
}

UnstringTarget* new_unstring_target(VarRef ref) {
    UnstringTarget *t = calloc(1, sizeof(UnstringTarget));
    t->var_ref = ref;
    return t;
}

UnstringTarget* append_unstring_target(UnstringTarget *list, UnstringTarget *t) {
    if (!list) return t;
    UnstringTarget *curr = list;
    while (curr->next) curr = curr->next;
    curr->next = t;
    return list;
}

ASTNode* new_unstring_stmt(VarRef src, int delim_is_space, char *delim_str, UnstringTarget *targets) {
    ASTNode *n = calloc(1, sizeof(ASTNode));
    n->type = NODE_UNSTRING;
    n->data.unstring_stmt.src = src;
    n->data.unstring_stmt.delim_is_space = delim_is_space;
    n->data.unstring_stmt.delim_str = delim_str;
    n->data.unstring_stmt.targets = targets;
    return n;
}

void set_program_name(const char *name) {
    to_c_name(name, program_c_name);
}

CallArg* new_call_arg_var(VarRef ref, int by_content) {
    CallArg *a = calloc(1, sizeof(CallArg));
    a->by_content = by_content;
    a->is_literal = 0;
    a->var_ref = ref;
    return a;
}

CallArg* new_call_arg_lit(int is_num, int num, char *str) {
    (void)is_num;
    CallArg *a = calloc(1, sizeof(CallArg));
    a->by_content = 1;
    a->is_literal = 1;
    a->num_val = num;
    a->str_val = str;
    return a;
}

CallArg* append_call_arg(CallArg *list, CallArg *arg) {
    if (!list) return arg;
    CallArg *curr = list;
    while (curr->next) curr = curr->next;
    curr->next = arg;
    return list;
}

ASTNode* new_call_stmt(const char *prog_name, CallArg *args) {
    ASTNode *n = calloc(1, sizeof(ASTNode));
    n->type = NODE_CALL;
    char raw[64];
    /* Verwijder eventuele aanhalingstekens van STRING_LITERAL */
    if (prog_name[0] == '"') {
        strncpy(raw, prog_name + 1, 63);
        raw[63] = '\0';
        char *q = strchr(raw, '"');
        if (q) *q = '\0';
    } else {
        strncpy(raw, prog_name, 63);
        raw[63] = '\0';
    }
    to_c_name(raw, n->data.call_stmt.prog_name);
    n->data.call_stmt.args = args;
    return n;
}

ASTNode* new_exit_program(void) {
    ASTNode *n = calloc(1, sizeof(ASTNode));
    n->type = NODE_EXIT_PROGRAM;
    return n;
}

DisplayItem* new_display_item_str(char *str) {
    DisplayItem *item = calloc(1, sizeof(DisplayItem));
    item->is_literal = 1;
    item->str_val = str;
    return item;
}

DisplayItem* new_display_item_var(VarRef ref) {
    DisplayItem *item = calloc(1, sizeof(DisplayItem));
    item->is_literal = 0;
    item->var_ref = ref;
    return item;
}

DisplayItem* append_display_item(DisplayItem *list, DisplayItem *item) {
    if (!list) return item;
    DisplayItem *curr = list;
    while (curr->next) curr = curr->next;
    curr->next = item;
    return list;
}

ASTNode* new_display_list(DisplayItem *items, int no_advancing) {
    ASTNode *n = calloc(1, sizeof(ASTNode));
    n->type = NODE_DISPLAY_LIST;
    n->data.display_list.items = items;
    n->data.display_list.no_advancing = no_advancing;
    return n;
}

static void gen_init_symbol(Symbol *s, VarRef ref_override, int has_index, FILE *out, int indent) {
    /* Sla FILLER-velden over: in standaard COBOL laat INITIALIZE deze ongemoeid */
    if (strncmp(s->cobol_name, "FILLER-", 7) == 0) {
        return;
    }

    if (s->is_group) {
        if (s->occurs > 0 && has_index) {
            char gref[128];
            format_var_ref(ref_override.name, ref_override.idx_var, ref_override.idx_num, gref);
            fprintf(out, "memset(&%s, 0, sizeof(%s));\n", gref, gref);
            return;
        }
        if (s->occurs > 0 && !has_index) {
            fprintf(out, "memset(%s, 0, sizeof(%s));\n", s->c_name, s->c_name);
            return;
        }
        Symbol *fields[64];
        int n_fields = get_record_fields(s->cobol_name, fields, 64);
        int printed = 0;
        for (int i = 0; i < n_fields; i++) {
            if (strncmp(fields[i]->cobol_name, "FILLER-", 7) == 0) {
                continue;
            }
            if (printed > 0) print_indent(out, indent);
            VarRef empty = {0};
            gen_init_symbol(fields[i], empty, 0, out, indent);
            printed++;
        }
        return;
    }

    if (s->occurs > 0 && !has_index) {
        fprintf(out, "memset(%s, 0, sizeof(%s));\n", s->c_name, s->c_name);
        return;
    }

    char ref[128];
    if (has_index) {
        format_var_ref(ref_override.name, ref_override.idx_var, ref_override.idx_num, ref);
    } else {
        format_var_ref(s->cobol_name, NULL, 0, ref);
    }

    if (s->type == TYPE_NUM) {
        fprintf(out, "%s = 0LL;\n", ref);
    } else {
        if (s->is_linkage) {
            fprintf(out, "%s[0] = '\\0';\n", ref);
        } else {
            fprintf(out, "memset(%s, 0, sizeof(%s));\n", ref, ref);
        }
    }
}

ASTNode* new_initialize(VarRef target) {
    ASTNode *n = calloc(1, sizeof(ASTNode));
    n->type = NODE_INITIALIZE;
    n->data.init_stmt.target = target;
    return n;
}

ASTNode* new_inspect_tally(VarRef target, VarRef counter, int mode, int pat_is_lit, char *pat_str, VarRef pat_var) {
    ASTNode *n = calloc(1, sizeof(ASTNode));
    n->type = NODE_INSPECT_TALLY;
    n->data.inspect_tally.target = target;
    n->data.inspect_tally.counter = counter;
    n->data.inspect_tally.mode = mode;
    n->data.inspect_tally.pat_is_lit = pat_is_lit;
    n->data.inspect_tally.pat_str = pat_str;
    n->data.inspect_tally.pat_var = pat_var;
    return n;
}

ASTNode* new_inspect_replace(VarRef target, int mode, int from_is_lit, char *from_str, VarRef from_var, int to_is_lit, char *to_str, VarRef to_var) {
    ASTNode *n = calloc(1, sizeof(ASTNode));
    n->type = NODE_INSPECT_REPLACE;
    n->data.inspect_replace.target = target;
    n->data.inspect_replace.mode = mode;
    n->data.inspect_replace.from_is_lit = from_is_lit;
    n->data.inspect_replace.from_str = from_str;
    n->data.inspect_replace.from_var = from_var;
    n->data.inspect_replace.to_is_lit = to_is_lit;
    n->data.inspect_replace.to_str = to_str;
    n->data.inspect_replace.to_var = to_var;
    return n;
}

ASTNode* new_accept_datetime(VarRef target, int dt_type) {
    ASTNode *n = calloc(1, sizeof(ASTNode));
    n->type = NODE_ACCEPT_DATETIME;
    n->data.accept_dt.target = target;
    n->data.accept_dt.dt_type = dt_type;
    return n;
}

ASTNode* new_accept_var(VarRef target) {
    ASTNode *n = calloc(1, sizeof(ASTNode));
    n->type = NODE_ACCEPT_VAR;
    n->data.accept_var = target;
    return n;
}

ASTNode* new_perform_times_inline(int is_var, int count_num, VarRef count_var, ASTNode *body) {
    ASTNode *n = calloc(1, sizeof(ASTNode));
    n->type = NODE_PERFORM_TIMES;
    n->data.perform_times.is_var = is_var;
    n->data.perform_times.count_num = count_num;
    n->data.perform_times.count_var = count_var;
    n->data.perform_times.body = body;
    return n;
}

ASTNode* new_perform_times_para(const char *para_name, int is_var, int count_num, VarRef count_var) {
    ASTNode *n = calloc(1, sizeof(ASTNode));
    n->type = NODE_PERFORM_TIMES;
    to_c_name(para_name, n->data.perform_times.para_name);
    n->data.perform_times.is_var = is_var;
    n->data.perform_times.count_num = count_num;
    n->data.perform_times.count_var = count_var;
    return n;
}

static void gen_sync_redefines(const char *changed_var, FILE *out, int indent) {
    const char *root_name = get_redefine_root(changed_var);
    if (!root_name) return;

    Symbol *root = find_symbol(root_name);
    char grp_name[64];
    if (!root || !get_redefine_group(root_name, grp_name, sizeof(grp_name))) return;

    Symbol *grp = find_symbol(grp_name);
    if (!grp) return;

    Symbol *fields[64];
    int n_fields = get_record_fields(grp->cobol_name, fields, 64);

    /* Geval 1: Hoofdvariabele is gewijzigd -> splits uit naar de subvelden van het REDEFINES-record */
    if (strcasecmp(changed_var, root_name) == 0 && root->type == TYPE_STR) {
        int offset = 0;
        for (int i = 0; i < n_fields; i++) {
            int flen = fields[i]->length;
            print_indent(out, indent);
            fprintf(out, "{\n");
            print_indent(out, indent + 1);
            fprintf(out, "char _redef_tmp[%d] = \"\";\n", flen + 1);
            print_indent(out, indent + 1);
            fprintf(out, "if ((int)strlen(%s) > %d) strncpy(_redef_tmp, %s + %d, %d);\n",
                    root->c_name, offset, root->c_name, offset, flen);
            print_indent(out, indent + 1);
            if (fields[i]->type == TYPE_NUM) {
                fprintf(out, "%s = atoll(_redef_tmp);\n", fields[i]->c_name);
            } else {
                fprintf(out, "strcpy(%s, _redef_tmp);\n", fields[i]->c_name);
            }
            print_indent(out, indent);
            fprintf(out, "}\n");
            offset += flen;
        }
    }
    /* Geval 2: Een subveld van het REDEFINES-record is gewijzigd -> bouw hoofdvariabele opnieuw op */
    else if (root->type == TYPE_STR) {
        print_indent(out, indent);
        fprintf(out, "snprintf(%s, sizeof(%s), \"", root->c_name, root->c_name);
        for (int i = 0; i < n_fields; i++) {
            if (fields[i]->type == TYPE_NUM) fprintf(out, "%%0%dlld", fields[i]->length);
            else fprintf(out, "%%-%ds", fields[i]->length);
        }
        fprintf(out, "\"");
        for (int i = 0; i < n_fields; i++) {
            fprintf(out, ", %s", fields[i]->c_name);
        }
        fprintf(out, ");\n");
    }
}

ASTNode* new_search(const char *table_name, ASTNode *at_end_b, WhenBranch *when_branches) {
    ASTNode *n = calloc(1, sizeof(ASTNode));
    n->type = NODE_SEARCH;
    strncpy(n->data.search_stmt.table_name, table_name, 63);
    n->data.search_stmt.table_name[63] = '\0';
    n->data.search_stmt.at_end_branch = at_end_b;
    n->data.search_stmt.when_branches = when_branches;
    return n;
}

ExprNode* new_expr_func_len(int is_lit, char *lit_str, VarRef ref, FuncCall *inner) {
    ExprNode *e = calloc(1, sizeof(ExprNode));
    e->type = EXPR_FUNC_LEN;
    e->data.func_arg.is_lit = is_lit;
    e->data.func_arg.lit_str = lit_str;
    e->data.func_arg.var_ref = ref;
    e->data.func_arg.inner_func = inner;
    return e;
}

ExprNode* new_expr_func_numval(int is_lit, char *lit_str, VarRef ref, FuncCall *inner) {
    ExprNode *e = calloc(1, sizeof(ExprNode));
    e->type = EXPR_FUNC_NUMVAL;
    e->data.func_arg.is_lit = is_lit;
    e->data.func_arg.lit_str = lit_str;
    e->data.func_arg.var_ref = ref;
    e->data.func_arg.inner_func = inner;
    return e;
}

FuncCall make_func_call(const char *name, int has_arg, int arg_is_lit, char *arg_str, VarRef arg_ref, FuncCall *inner) {
    FuncCall fc;
    memset(&fc, 0, sizeof(FuncCall));
    strncpy(fc.func_name, name, 63);
    fc.func_name[63] = '\0';
    fc.has_arg = has_arg;
    fc.arg_is_lit = arg_is_lit;
    fc.arg_str = arg_str;
    fc.arg_ref = arg_ref;
    fc.inner_func = inner;
    return fc;
}

FuncCall* alloc_func_call(FuncCall fc) {
    FuncCall *p = calloc(1, sizeof(FuncCall));
    *p = fc;
    return p;
}

ASTNode* new_move_func(FuncCall func, VarRef dest) {
    ASTNode *n = calloc(1, sizeof(ASTNode));
    n->type = NODE_MOVE_FUNC;
    n->data.move_func.func = func;
    n->data.move_func.dest = dest;
    return n;
}

DisplayItem* new_display_item_func(FuncCall func) {
    DisplayItem *item = calloc(1, sizeof(DisplayItem));
    item->is_literal = 2;
    item->func_call = func;
    return item;
}
