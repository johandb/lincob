#include "ast.h"
#include "symtab.h"
#include <stdlib.h>
#include <string.h>

static void gen_condition(Condition *cond, FILE *out);
static void gen_nodes(ASTNode *node, FILE *out, int indent);

static void print_indent(FILE *out, int indent) {
    for (int i = 0; i < indent; i++) fprintf(out, "    ");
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
ASTNode* new_read_next(const char *file_name, ASTNode *at_end_b, ASTNode *not_at_end_b) {
    return make_idx_io(NODE_READ_NEXT, file_name, at_end_b, not_at_end_b);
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

/* Zet decimaal getal (bijv. "-19.95") om naar geschaalde integer (bijv. -1995 bij scale 2) */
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

ASTNode* new_display_str(char *str) {
    ASTNode *n = calloc(1, sizeof(ASTNode));
    n->type = NODE_DISPLAY_STR;
    n->data.str_val = str;
    return n;
}

ASTNode* new_display_var(const char *var_name) {
    ASTNode *n = calloc(1, sizeof(ASTNode));
    n->type = NODE_DISPLAY_VAR;
    strncpy(n->data.display_var.var_name, var_name, 63);
    n->data.display_var.var_name[63] = '\0';
    return n;
}

ASTNode* new_move_num(const char *var_name, int num) {
    ASTNode *n = calloc(1, sizeof(ASTNode));
    n->type = NODE_MOVE_NUM;
    strncpy(n->data.move_num.var_name, var_name, 63);
    n->data.move_num.var_name[63] = '\0';
    n->data.move_num.num = num;
    return n;
}

ASTNode* new_move_str(const char *var_name, char *str) {
    ASTNode *n = calloc(1, sizeof(ASTNode));
    n->type = NODE_MOVE_STR;
    strncpy(n->data.move_str.var_name, var_name, 63);
    n->data.move_str.var_name[63] = '\0';
    n->data.move_str.str = str;
    return n;
}

ASTNode* new_move_dec(const char *var_name, char *dec_str) {
    ASTNode *n = calloc(1, sizeof(ASTNode));
    n->type = NODE_MOVE_DEC;
    strncpy(n->data.move_dec.var_name, var_name, 63);
    n->data.move_dec.var_name[63] = '\0';
    n->data.move_dec.dec_str = dec_str;
    return n;
}

ASTNode* new_move_var(const char *src_var, const char *dest_var) {
    ASTNode *n = calloc(1, sizeof(ASTNode));
    n->type = NODE_MOVE_VAR;
    strncpy(n->data.move_var.src_var, src_var, 63);
    n->data.move_var.src_var[63] = '\0';
    strncpy(n->data.move_var.dest_var, dest_var, 63);
    n->data.move_var.dest_var[63] = '\0';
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

ASTNode* new_stop_run(void) {
    ASTNode *n = calloc(1, sizeof(ASTNode));
    n->type = NODE_STOP_RUN;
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

ExprNode* new_expr_var(const char *var_name) {
    ExprNode *e = calloc(1, sizeof(ExprNode));
    e->type = EXPR_VAR;
    strncpy(e->data.var_name, var_name, 63);
    e->data.var_name[63] = '\0';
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

ASTNode* new_compute(const char *target_var, ExprNode *expr) {
    ASTNode *n = calloc(1, sizeof(ASTNode));
    n->type = NODE_COMPUTE;
    strncpy(n->data.compute_stmt.target_var, target_var, 63);
    n->data.compute_stmt.target_var[63] = '\0';
    n->data.compute_stmt.expr = expr;
    return n;
}

WhenBranch* new_when_val(OperandType type, int num, char *dec_str, char *str, const char *var, ASTNode *body) {
    WhenBranch *w = calloc(1, sizeof(WhenBranch));
    w->val_type = type;
    w->num_val = num;
    w->dec_val = dec_str;
    w->str_val = str;
    if (var) {
        strncpy(w->var_val, var, 63);
        w->var_val[63] = '\0';
    }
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

ASTNode* new_evaluate(int is_true, const char *subject_var, WhenBranch *branches) {
    ASTNode *n = calloc(1, sizeof(ASTNode));
    n->type = NODE_EVALUATE;
    n->data.eval_stmt.is_true = is_true;
    if (subject_var) {
        strncpy(n->data.eval_stmt.subject_var, subject_var, 63);
        n->data.eval_stmt.subject_var[63] = '\0';
    }
    n->data.eval_stmt.branches = branches;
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
        case EXPR_NUM: return 0;
        case EXPR_DEC: {
            char *dot = strchr(e->data.dec_str, '.');
            return dot ? (int)strlen(dot + 1) : 0;
        }
        case EXPR_VAR: {
            Symbol *s = find_symbol(e->data.var_name);
            return s ? s->scale : 0;
        }
        case EXPR_BINOP: {
            int l = get_expr_max_scale(e->data.binop.left);
            int r = get_expr_max_scale(e->data.binop.right);
            return (l > r) ? l : r;
        }
    }
    return 0;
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
            Symbol *s = find_symbol(e->data.var_name);
            int diff = target_scale - s->scale;
            if (diff > 0) {
                fprintf(out, "(%s * %lldLL)", s->c_name, pow10_int(diff));
            } else {
                fprintf(out, "%s", s->c_name);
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
            case NODE_DISPLAY_STR:
                fprintf(out, "printf(\"%%s\\n\", %s);\n", node->data.str_val);
                break;

            case NODE_DISPLAY_VAR: {
                Symbol *s = find_symbol(node->data.display_var.var_name);
                if (!s) {
                    fprintf(stderr, "Fout: Onbekende variabele '%s'\n", node->data.display_var.var_name);
                    exit(1);
                }
                if (s->type == TYPE_NUM) {
                    if (s->is_edited) {
                        int int_width = s->length - s->scale;
                        if (int_width < 1) int_width = 1;
                        if (s->scale > 0) {
                            long long div = pow10_int(s->scale);
                            fprintf(out, "printf(\"%%*lld.%%0%dlld\\n\", %d, %s / %lldLL, llabs(%s %% %lldLL));\n",
                                    s->scale, int_width, s->c_name, div, s->c_name, div);
                        } else {
                            fprintf(out, "printf(\"%%*lld\\n\", %d, %s);\n", int_width, s->c_name);
                        }
                    } else {
                        if (s->scale > 0) {
                            long long div = pow10_int(s->scale);
                            fprintf(out, "printf(\"%%s%%lld.%%0%dlld\\n\", (%s < 0 ? \"-\" : \"\"), llabs(%s / %lldLL), llabs(%s %% %lldLL));\n",
                                    s->scale, s->c_name, s->c_name, div, s->c_name, div);
                        } else {
                            fprintf(out, "printf(\"%%lld\\n\", %s);\n", s->c_name);
                        }
                    }
                } else {
                    fprintf(out, "printf(\"%%s\\n\", %s);\n", s->c_name);
                }
                break;
            }

            case NODE_MOVE_VAR: {
                Symbol *src = find_symbol(node->data.move_var.src_var);
                Symbol *dest = find_symbol(node->data.move_var.dest_var);
                if (src->is_group && dest->is_group) {
                    fprintf(out, "memcpy(&%s, &%s, sizeof(%s) < sizeof(%s) ? sizeof(%s) : sizeof(%s));\n",
                            dest->c_name, src->c_name, dest->c_name, src->c_name, dest->c_name, src->c_name);
                    break;
                }
                if (src->type == TYPE_NUM) {
                    if (src->scale == dest->scale) {
                        fprintf(out, "%s = %s;\n", dest->c_name, src->c_name);
                    } else if (dest->scale > src->scale) {
                        long long mult = pow10_int(dest->scale - src->scale);
                        fprintf(out, "%s = %s * %lldLL;\n", dest->c_name, src->c_name, mult);
                    } else {
                        long long div = pow10_int(src->scale - dest->scale);
                        fprintf(out, "%s = %s / %lldLL;\n", dest->c_name, src->c_name, div);
                    }
                } else {
                    fprintf(out, "snprintf(%s, sizeof(%s), \"%%s\", %s);\n",
                            dest->c_name, dest->c_name, src->c_name);
                }
                break;
            }

            case NODE_MOVE_NUM: {
                Symbol *s = find_symbol(node->data.move_num.var_name);
                long long scaled_val = (long long)node->data.move_num.num * pow10_int(s->scale);
                fprintf(out, "%s = %lldLL;\n", s->c_name, scaled_val);
                break;
            }

            case NODE_MOVE_DEC: {
                Symbol *s = find_symbol(node->data.move_dec.var_name);
                long long scaled_val = parse_scaled_decimal(node->data.move_dec.dec_str, s->scale);
                fprintf(out, "%s = %lldLL;\n", s->c_name, scaled_val);
                break;
            }

            case NODE_MOVE_STR: {
                Symbol *s = find_symbol(node->data.move_str.var_name);
                fprintf(out, "snprintf(%s, sizeof(%s), \"%%s\", %s);\n",
                        s->c_name, s->c_name, node->data.move_str.str);
                break;
            }

            case NODE_ADD_NUM: {
                Symbol *s = find_symbol(node->data.add_num.var_name);
                long long scaled_val = (long long)node->data.add_num.num * pow10_int(s->scale);
                fprintf(out, "%s += %lldLL;\n", s->c_name, scaled_val);
                break;
            }

            case NODE_SUB_NUM: {
                Symbol *s = find_symbol(node->data.add_num.var_name);
                long long scaled_val = (long long)node->data.add_num.num * pow10_int(s->scale);
                fprintf(out, "%s -= %lldLL;\n", s->c_name, scaled_val);
                break;
            }

            case NODE_MUL_NUM: {
                Symbol *s = find_symbol(node->data.add_num.var_name);
                fprintf(out, "%s *= %dLL;\n", s->c_name, node->data.add_num.num);
                break;
            }

            case NODE_DIV_NUM: {
                Symbol *s = find_symbol(node->data.add_num.var_name);
                fprintf(out, "%s /= %dLL;\n", s->c_name, node->data.add_num.num);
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
                            strncpy(tmp.left_var, node->data.eval_stmt.subject_var, 63);
                            strcpy(tmp.op, "==");
                            tmp.right_type = w->val_type;
                            tmp.right_num = w->num_val;
                            tmp.right_dec = w->dec_val;
                            tmp.right_str = w->str_val;
                            strncpy(tmp.right_var, w->var_val, 63);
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

            case NODE_PERFORM_PARA:
                fprintf(out, "%s();\n", node->data.perform_para.para_name);
                break;

            case NODE_PARAGRAPH:
                break;

            case NODE_COMPUTE: {
                Symbol *target = find_symbol(node->data.compute_stmt.target_var);
                int expr_scale = get_expr_max_scale(node->data.compute_stmt.expr);
                int work_scale = (target->scale > expr_scale) ? target->scale : expr_scale;

                fprintf(out, "%s = ", target->c_name);
                if (work_scale > target->scale) {
                    long long div = pow10_int(work_scale - target->scale);
                    fprintf(out, "(");
                    gen_expr(node->data.compute_stmt.expr, out, work_scale);
                    fprintf(out, ") / %lldLL;\n", div);
                } else {
                    gen_expr(node->data.compute_stmt.expr, out, work_scale);
                    fprintf(out, ";\n");
                }
                break;
            }

            case NODE_OPEN_FILE: {
                FileEntry *f = find_file(node->data.open_file.file_name);
                if (!f) { fprintf(stderr, "Fout: Onbekend bestand '%s'\n", node->data.open_file.file_name); exit(1); }
                if (f->is_indexed) {
                    Symbol *rec = find_symbol(f->record_var);
                    Symbol *key = find_symbol(f->key_name);
                    char st_expr[128];
                    get_status_c_expr(f, st_expr);
                    int key_type_flag = (key && key->type == TYPE_NUM) ? 1 : 0; /* 1 = COB_KEY_NUM, 0 = COB_KEY_STR */
                    if (rec->is_group) {
                        char key_field_c[64];
                        to_c_name(key->cobol_name, key_field_c);
                        fprintf(out, "cob_bt_open(&%s, %s, \"%s\", offsetof(typeof(%s), %s), sizeof(%s), sizeof(%s), %d, %s);\n",
                                f->c_fp_name, f->filename_str, node->data.open_file.mode, rec->c_name, key_field_c, key->c_name, rec->c_name, key_type_flag, st_expr);
                    } else {
                        fprintf(out, "cob_bt_open(&%s, %s, \"%s\", 0, sizeof(%s), sizeof(%s), %d, %s);\n",
                                f->c_fp_name, f->filename_str, node->data.open_file.mode, key->c_name, rec->c_name, key_type_flag, st_expr);
                    }
                } else {
                    fprintf(out, "%s = fopen(%s, \"%s\");\n", f->c_fp_name, f->filename_str, node->data.open_file.mode);
                    print_indent(out, indent);
                    fprintf(out, "if (!%s) { perror(\"Fout bij openen bestand\"); exit(1); }\n", f->c_fp_name);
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
                            fprintf(out, "fprintf(%s, \"%%0%dlld\", %s);\n",
                                    f->c_fp_name, fields[i]->length, fields[i]->c_name);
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
                if (node->data.read_file.at_end_branch) {
                    gen_nodes(node->data.read_file.at_end_branch, out, indent + 2);
                }
                print_indent(out, indent + 1);
                fprintf(out, "} else {\n");
                print_indent(out, indent + 2);
                fprintf(out, "_line_buf[strcspn(_line_buf, \"\\r\\n\")] = '\\0';\n");

                if (rec->is_group) {
                    Symbol *fields[64];
                    int n_fields = get_record_fields(rec->cobol_name, fields, 64);
                    int offset = 0;
                    for (int i = 0; i < n_fields; i++) {
                        int flen = fields[i]->length;
                        print_indent(out, indent + 2);
                        fprintf(out, "{\n");
                        print_indent(out, indent + 3);
                        fprintf(out, "char _tmp[%d] = \"\";\n", flen + 1);
                        print_indent(out, indent + 3);
                        fprintf(out, "if ((int)strlen(_line_buf) > %d) strncpy(_tmp, _line_buf + %d, %d);\n", offset, offset, flen);
                        print_indent(out, indent + 3);
                        if (fields[i]->type == TYPE_NUM) {
                            fprintf(out, "%s = atoll(_tmp);\n", fields[i]->c_name);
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
                fprintf(out, "cob_bt_read_random(&%s, (char *)&%s);\n", f->c_fp_name, rec->c_name);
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

            case NODE_START_INDEXED: {
                FileEntry *f = find_file(node->data.start_stmt.file_name);
                Symbol *rec = find_symbol(f->record_var);
                char st_expr[128];
                get_status_c_expr(f, st_expr);
                fprintf(out, "cob_bt_start(&%s, (const char *)&%s, %d);\n", f->c_fp_name, rec->c_name, node->data.start_stmt.op);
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
                    fprintf(out, "fclose(%s);\n", f->c_fp_name);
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
            fprintf(out, "void %s(void);\n", curr->data.paragraph.name);
        }
    }
    fprintf(out, "\n");

    fprintf(out, "int main(void) {\n");
    if (root != NULL && root->type == NODE_PARAGRAPH) {
        fprintf(out, "    %s();\n", root->data.paragraph.name);
    } else {
        gen_nodes(root, out, 1);
    }
    fprintf(out, "    return 0;\n}\n\n");

    for (ASTNode *curr = root; curr != NULL; curr = curr->next) {
        if (curr->type == NODE_PARAGRAPH) {
            fprintf(out, "void %s(void) {\n", curr->data.paragraph.name);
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

    Symbol *left_sym = find_symbol(cond->left_var);
    if (!left_sym) {
        fprintf(stderr, "Fout: Onbekende variabele '%s' in voorwaarde\n", cond->left_var);
        exit(1);
    }

    if (left_sym->type == TYPE_NUM) {
        if (cond->right_type == OP_NUM) {
            long long right_scaled = (long long)cond->right_num * pow10_int(left_sym->scale);
            fprintf(out, "%s %s %lldLL", left_sym->c_name, cond->op, right_scaled);
        } else if (cond->right_type == OP_DEC) {
            char *dot = strchr(cond->right_dec, '.');
            int dec_scale = dot ? (int)strlen(dot + 1) : 0;
            int max_scale = (left_sym->scale > dec_scale) ? left_sym->scale : dec_scale;

            long long right_scaled = parse_scaled_decimal(cond->right_dec, max_scale);
            int left_diff = max_scale - left_sym->scale;

            if (left_diff > 0) {
                fprintf(out, "(%s * %lldLL) %s %lldLL",
                        left_sym->c_name, pow10_int(left_diff), cond->op, right_scaled);
            } else {
                fprintf(out, "%s %s %lldLL", left_sym->c_name, cond->op, right_scaled);
            }
        } else if (cond->right_type == OP_VAR) {
            Symbol *right_sym = find_symbol(cond->right_var);
            if (!right_sym || right_sym->type != TYPE_NUM) {
                fprintf(stderr, "Fout: Kan getal '%s' niet vergelijken met '%s'\n", cond->left_var, cond->right_var);
                exit(1);
            }
            if (left_sym->scale > right_sym->scale) {
                long long mult = pow10_int(left_sym->scale - right_sym->scale);
                fprintf(out, "%s %s (%s * %lldLL)", left_sym->c_name, cond->op, right_sym->c_name, mult);
            } else if (right_sym->scale > left_sym->scale) {
                long long mult = pow10_int(right_sym->scale - left_sym->scale);
                fprintf(out, "(%s * %lldLL) %s %s", left_sym->c_name, mult, cond->op, right_sym->c_name);
            } else {
                fprintf(out, "%s %s %s", left_sym->c_name, cond->op, right_sym->c_name);
            }
        } else {
            fprintf(stderr, "Fout: Kan getal '%s' niet vergelijken met tekst\n", cond->left_var);
            exit(1);
        }
    } else {
        if (cond->right_type == OP_STR) {
            fprintf(out, "strcmp(%s, %s) %s 0", left_sym->c_name, cond->right_str, cond->op);
        } else if (cond->right_type == OP_VAR) {
            Symbol *right_sym = find_symbol(cond->right_var);
            if (!right_sym || right_sym->type != TYPE_STR) {
                fprintf(stderr, "Fout: Kan tekst '%s' niet vergelijken met '%s'\n", cond->left_var, cond->right_var);
                exit(1);
            }
            fprintf(out, "strcmp(%s, %s) %s 0", left_sym->c_name, right_sym->c_name, cond->op);
        } else {
            fprintf(stderr, "Fout: Kan tekst '%s' niet vergelijken met een getal\n", cond->left_var);
            exit(1);
        }
    }
}

