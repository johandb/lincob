#include "cobol_screen.h"
#include <ncurses.h>
#include <string.h>
#include <stdlib.h>

long long ws_crt_status = 0;
static int screen_initialized = 0;

static long long scr_pow10(int exp) {
    long long r = 1;
    for (int i = 0; i < exp; i++) r *= 10;
    return r;
}

static void format_scaled_num(long long val, int len, int scale, char *out, size_t out_sz) {
    (void)len;
    if (scale <= 0) {
        snprintf(out, out_sz, "%lld", val);
        return;
    }
    if (scale > 18) scale = 18;

    long long div = scr_pow10(scale);
    long long whole = llabs(val / div);
    long long frac = llabs(val % div);
    const char *sign = (val < 0) ? "-" : "";
    snprintf(out, out_sz, "%s%lld.%0*lld", sign, whole, scale, frac);
}

/* Zet ingetypte tekst (bijv. "19.95" of "19,95") om naar geschaalde long long */
static long long parse_scaled_input(const char *str, int scale) {
    if (scale <= 0) return atoll(str);

    char tmp[128];
    strncpy(tmp, str, sizeof(tmp) - 1);
    tmp[sizeof(tmp) - 1] = '\0';

    /* Vervang eventuele komma door een punt */
    for (char *p = tmp; *p; p++) {
        if (*p == ',') *p = '.';
    }

    char *dot = strchr(tmp, '.');
    long long whole = 0;
    long long frac = 0;
    int frac_digits = 0;

    if (dot) {
        *dot = '\0';
        whole = atoll(tmp);
        char *fpart = dot + 1;
        frac_digits = (int)strlen(fpart);
        if (frac_digits > scale) {
            fpart[scale] = '\0';
            frac_digits = scale;
        }
        frac = atoll(fpart);
    } else {
        whole = atoll(tmp);
    }

    while (frac_digits < scale) {
        frac *= 10;
        frac_digits++;
    }

    long long sign = (tmp[0] == '-') ? -1 : 1;
    return sign * (llabs(whole) * scr_pow10(scale) + frac);
}

static void save_field_value(ScreenField *f, const char *buf) {
    if (f->type == SCR_INPUT_STR) {
        strncpy(f->str_ptr, buf, (size_t)f->len);
        f->str_ptr[f->len] = '\0';
    } else {
        *(f->num_ptr) = parse_scaled_input(buf, f->scale);
    }
}

static int has_colors_enabled = 0;

static short map_cobol_color(int c) {
    switch (c) {
        case 0: return COLOR_BLACK;
        case 1: return COLOR_BLUE;
        case 2: return COLOR_GREEN;
        case 3: return COLOR_CYAN;
        case 4: return COLOR_RED;
        case 5: return COLOR_MAGENTA;
        case 6: return COLOR_YELLOW;
        case 7: return COLOR_WHITE;
        default: return COLOR_WHITE;
    }
}

static void ensure_screen_init(void) {
    if (!screen_initialized) {
        initscr();
        cbreak();
        noecho();
        keypad(stdscr, TRUE);
        set_escdelay(25);
        curs_set(1);

        if (has_colors()) {
            start_color();
            has_colors_enabled = 1;

            /* Initialiseer exact 64 kleurparen (8 voorgrond x 8 achtergrond) */
            for (int f = 0; f < 8; f++) {
                for (int b = 0; b < 8; b++) {
                    short pair_id = (short)(f * 8 + b + 1); /* 1..64 */
                    init_pair(pair_id, map_cobol_color(f), map_cobol_color(b));
                }
            }
        }
        screen_initialized = 1;
    }
}

static attr_t get_color_attr(int fg, int bg) {
    if (!has_colors_enabled || (fg < 0 && bg < 0)) return 0;
    int f = (fg >= 0 && fg <= 7) ? fg : 7; /* Standaard wit */
    int b = (bg >= 0 && bg <= 7) ? bg : 0; /* Standaard zwart */
    short pair_id = (short)(f * 8 + b + 1);
    return COLOR_PAIR(pair_id);
}

/* Kleur zonder achtergrond (voor niet-actieve velden met underline) */
static attr_t get_fg_only_attr(int fg, int bg) {
    if (!has_colors_enabled || (fg < 0 && bg < 0)) return 0;
    int f = (fg > 0 && fg <= 7) ? fg : ((bg > 0 && bg <= 7) ? bg : 7);
    short pair_id = (short)(f * 8 + 0 + 1); /* Voorgrond op zwarte achtergrond */
    return COLOR_PAIR(pair_id);
}

static void draw_reverse_row_bg(ScreenField *fields, int count, int target_line, attr_t attr) {
    int start_col = 1;
    int width = COLS;

    /* Zoek of deze regel binnen een SCR_BOX valt voor de exacte binnenbreedte */
    for (int i = 0; i < count; i++) {
        if (fields[i].type == SCR_BOX &&
            target_line > fields[i].line &&
            target_line < fields[i].line + fields[i].height - 1) {
            start_col = fields[i].col + 1;
            width = fields[i].len - 2;
            break;
        }
    }

    if (width > 0) {
        attron(attr);
        mvhline(target_line - 1, start_col - 1, ' ', width);
        attroff(attr);
    }
}

/* Tekent een strak kader met ncurses lijntekens */
static void draw_box(int line, int col, int width, int height) {
    if (width < 2 || height < 2) return;
    int r1 = line - 1;
    int c1 = col - 1;
    int r2 = r1 + height - 1;
    int c2 = c1 + width - 1;

    mvaddch(r1, c1, ACS_ULCORNER);
    mvhline(r1, c1 + 1, ACS_HLINE, width - 2);
    mvaddch(r1, c2, ACS_URCORNER);

    for (int r = r1 + 1; r < r2; r++) {
        mvaddch(r, c1, ACS_VLINE);
        mvaddch(r, c2, ACS_VLINE);
    }

    mvaddch(r2, c1, ACS_LLCORNER);
    mvhline(r2, c1 + 1, ACS_HLINE, width - 2);
    mvaddch(r2, c2, ACS_LRCORNER);
}

/* Draw a horizontal line */
static void draw_hline(int line, int col, int width) {
    mvhline(line - 1, col - 1, ACS_HLINE, width);
}

/* Combineert kleur, REVERSE-VIDEO, HIGHLIGHT en BLINK */
static attr_t get_field_attr(const ScreenField *f) {
    attr_t attr = get_color_attr(f->fg, f->bg);
    if (f->reverse || (f->rev_ptr != NULL && *(f->rev_ptr) != 0)) {
        attr |= A_REVERSE;
    }
    if (f->highlight) attr |= A_BOLD;
    if (f->blink)     attr |= A_BLINK;
    return attr;
}

/* Attribuut voor niet-actief invoerveld: alleen underline, geen gekleurde/reverse balk */
static attr_t get_inactive_input_attr(const ScreenField *f) {
    return get_fg_only_attr(f->fg, f->bg) | (f->highlight ? A_BOLD : 0) | (f->blink ? A_BLINK : 0) | A_UNDERLINE;
}

/* Attribuut voor actief invoerveld: als veld al achtergrondkleur heeft direct gebruiken, anders A_REVERSE */
static attr_t get_active_input_attr(const ScreenField *f) {
    attr_t base = get_color_attr(f->fg, f->bg) | (f->highlight ? A_BOLD : 0) | (f->blink ? A_BLINK : 0);
    if (has_colors_enabled && f->bg > 0) {
        return base;
    }
    return base | A_REVERSE;
}

void cob_screen_close(void) {
    if (screen_initialized) {
        endwin();
        screen_initialized = 0;
    }
}

void cob_screen_display(ScreenField *fields, int count, int blank_screen) {
    ensure_screen_init();
    if (blank_screen) erase();

    /* 1. Teken eerst kaders, horizontale lijnen en BLANK LINE */
    for (int i = 0; i < count; i++) {
        ScreenField *f = &fields[i];
        attr_t attr = get_field_attr(f);
        if (attr) attron(attr);

        if (f->type == SCR_BOX) {
            draw_box(f->line, f->col, f->len, f->height);
        } else if (f->type == SCR_HLINE) {
            draw_hline(f->line, f->col, f->len);
        } else if (f->type == SCR_BLANK_LINE) {
            int start_c = (f->col > 0) ? f->col - 1 : 0;
            int end_c = COLS;
            for (int j = 0; j < count; j++) {
                if (fields[j].type == SCR_BOX &&
                    f->line > fields[j].line &&
                    f->line < fields[j].line + fields[j].height - 1) {
                    int box_inner_start = fields[j].col;
                    int box_inner_end = fields[j].col + fields[j].len - 2;
                    if (start_c < box_inner_start) start_c = box_inner_start;
                    if (end_c > box_inner_end) end_c = box_inner_end;
                    break;
                }
            }
            if (end_c > start_c) {
                mvhline(f->line - 1, start_c, ' ', end_c - start_c);
            }
        }

        if (attr) attroff(attr);
    }

    /* 2. Vul alleen de volledige regelachtergrond voor output-regels met REVERSE-VIDEO */
    int done_lines[64] = {0};
    for (int i = 0; i < count; i++) {
        ScreenField *f = &fields[i];
        if (f->type == SCR_BOX || f->type == SCR_HLINE || f->type == SCR_BLANK_LINE ||
            f->type == SCR_INPUT_STR || f->type == SCR_INPUT_NUM) continue;

        int is_rev = (f->reverse || (f->rev_ptr != NULL && *(f->rev_ptr) != 0));
        if (is_rev && f->line >= 1 && f->line < 64 && !done_lines[f->line]) {
            attr_t attr = get_field_attr(f);
            draw_reverse_row_bg(fields, count, f->line, attr);
            done_lines[f->line] = 1;
        }
    }

    /* 3. Teken alle labels en datavelden over de achtergrond heen */
    char fmt_buf[128];
    for (int i = 0; i < count; i++) {
        ScreenField *f = &fields[i];
        if (f->type == SCR_BOX || f->type == SCR_HLINE || f->type == SCR_BLANK_LINE) continue;

        int disp_width = (f->scale > 0) ? f->len + 1 : f->len;
        attr_t attr = get_field_attr(f);

        if (f->type == SCR_INPUT_STR || f->type == SCR_INPUT_NUM) {
            attr = get_inactive_input_attr(f);
        }

        if (attr) attron(attr);

        if (f->type == SCR_LABEL && f->label_text) {
            mvprintw(f->line - 1, f->col - 1, "%s", f->label_text);
        } else if ((f->type == SCR_INPUT_STR || f->type == SCR_OUTPUT_STR) && f->str_ptr) {
            if (f->secure) {
                size_t slen = strlen(f->str_ptr);
                char masked[128] = {0};
                if (slen >= sizeof(masked)) slen = sizeof(masked) - 1;
                memset(masked, '*', slen);
                mvprintw(f->line - 1, f->col - 1, "%-*s", disp_width, masked);
            } else {
                mvprintw(f->line - 1, f->col - 1, "%-*s", disp_width, f->str_ptr);
            }
        } else if ((f->type == SCR_INPUT_NUM || f->type == SCR_OUTPUT_NUM) && f->num_ptr) {
            if (f->blank_zero && *(f->num_ptr) == 0) {
                mvprintw(f->line - 1, f->col - 1, "%*s", disp_width, "");
            } else {
                format_scaled_num(*(f->num_ptr), f->len, f->scale, fmt_buf, sizeof(fmt_buf));
                mvprintw(f->line - 1, f->col - 1, "%*s", disp_width, fmt_buf);
            }
        }

        if (attr) attroff(attr);
    }
    refresh();
}

void cob_screen_accept(ScreenField *fields, int count) {
    ensure_screen_init();
    int input_indices[64];
    int num_inputs = 0;

    for (int i = 0; i < count; i++) {
        if ((fields[i].type == SCR_INPUT_STR || fields[i].type == SCR_INPUT_NUM) && num_inputs < 64) {
            input_indices[num_inputs++] = i;
        }
    }
    if (num_inputs == 0) {
        curs_set(0);
        int ch = getch();
        if (ch == 27) {
            ws_crt_status = 2005;
        } else if (ch >= KEY_F(1) && ch <= KEY_F(12)) {
            ws_crt_status = 1000 + (ch - KEY_F(1) + 1);
        } else if (ch == KEY_PPAGE) {
            ws_crt_status = 2003;
        } else if (ch == KEY_NPAGE) {
            ws_crt_status = 2004;
        } else if (ch == KEY_UP) {
            ws_crt_status = 2001;
        } else if (ch == KEY_DOWN) {
            ws_crt_status = 2002;
        } else {
            ws_crt_status = 0;
        }
        return;
    }
    curs_set(1);

    /* Teken alle invoervelden bij start van ACCEPT als niet-actief (met A_UNDERLINE, zonder achtergrondbalk) */
    for (int k = 0; k < num_inputs; k++) {
        ScreenField *inp = &fields[input_indices[k]];
        char init_buf[256] = {0};
        size_t max_l = (size_t)((inp->scale > 0) ? inp->len + 1 : inp->len);
        if (inp->type == SCR_INPUT_STR && inp->str_ptr) {
            if (inp->secure) {
                size_t slen = strlen(inp->str_ptr);
                if (slen > max_l) slen = max_l;
                memset(init_buf, '*', slen);
            } else {
                strncpy(init_buf, inp->str_ptr, max_l);
            }
        } else if (inp->type == SCR_INPUT_NUM && inp->num_ptr) {
            if (!(inp->blank_zero && *(inp->num_ptr) == 0)) {
                format_scaled_num(*(inp->num_ptr), inp->len, inp->scale, init_buf, sizeof(init_buf));
            }
        }
        attr_t inact_attr = get_inactive_input_attr(inp);
        attron(inact_attr);
        mvprintw(inp->line - 1, inp->col - 1, "%-*s", (int)max_l, init_buf);
        attroff(inact_attr);
    }

    int cur = 0;
    char buf[256];

    while (1) {
        ScreenField *f = &fields[input_indices[cur]];
        memset(buf, 0, sizeof(buf));

        if (f->type == SCR_INPUT_STR) {
            strncpy(buf, f->str_ptr, (size_t)f->len);
        } else {
            if (f->blank_zero && *(f->num_ptr) == 0) {
                buf[0] = '\0';
            } else {
                format_scaled_num(*(f->num_ptr), f->len, f->scale, buf, sizeof(buf));
            }
        }

        size_t len = strlen(buf);
        size_t pos = len;
        size_t max_len = (size_t)((f->scale > 0) ? f->len + 1 : f->len);
        attr_t active_attr = get_active_input_attr(f);
        attr_t inactive_attr = get_inactive_input_attr(f);

        while (1) {
            char disp_buf[256];
            if (f->secure) {
                memset(disp_buf, '*', len);
                disp_buf[len] = '\0';
            } else {
                strcpy(disp_buf, buf);
            }

            /* Actief veld: gekleurde balk / REVERSE-VIDEO zonder underline */
            attron(active_attr);
            mvprintw(f->line - 1, f->col - 1, "%-*s", (int)max_len, disp_buf);
            attroff(active_attr);
            move(f->line - 1, f->col - 1 + (int)pos);
            refresh();

            int ch = getch();
            if (ch == KEY_LEFT) {
                if (pos > 0) pos--;
            } else if (ch == KEY_RIGHT) {
                if (pos < len) pos++;
            } else if (ch == KEY_HOME) {
                pos = 0;
            } else if (ch == KEY_END) {
                pos = len;
            } else if (ch == '\t') {
                save_field_value(f, buf);
                attron(inactive_attr);
                mvprintw(f->line - 1, f->col - 1, "%-*s", (int)max_len, disp_buf);
                attroff(inactive_attr);
                cur = (cur + 1) % num_inputs;
                break;
            } else if (ch == KEY_DOWN) {
                save_field_value(f, buf);
                attron(inactive_attr);
                mvprintw(f->line - 1, f->col - 1, "%-*s", (int)max_len, disp_buf);
                attroff(inactive_attr);
                if (num_inputs == 1) {
                    refresh();
                    ws_crt_status = 2002;
                    return;
                }
                cur = (cur + 1) % num_inputs;
                break;
            } else if (ch == KEY_UP) {
                save_field_value(f, buf);
                attron(inactive_attr);
                mvprintw(f->line - 1, f->col - 1, "%-*s", (int)max_len, disp_buf);
                attroff(inactive_attr);
                if (num_inputs == 1) {
                    refresh();
                    ws_crt_status = 2001;
                    return;
                }
                cur = (cur - 1 + num_inputs) % num_inputs;
                break;
            } else if (ch == '\n' || ch == KEY_ENTER) {
                save_field_value(f, buf);
                attron(inactive_attr);
                mvprintw(f->line - 1, f->col - 1, "%-*s", (int)max_len, disp_buf);
                attroff(inactive_attr);
                refresh();
                ws_crt_status = 0;
                return;
            } else if (ch == 27) {
                save_field_value(f, buf);
                attron(inactive_attr);
                mvprintw(f->line - 1, f->col - 1, "%-*s", (int)max_len, disp_buf);
                attroff(inactive_attr);
                ws_crt_status = 2005;
                return;
            } else if (ch >= KEY_F(1) && ch <= KEY_F(12)) {
                save_field_value(f, buf);
                attron(inactive_attr);
                mvprintw(f->line - 1, f->col - 1, "%-*s", (int)max_len, disp_buf);
                attroff(inactive_attr);
                ws_crt_status = 1000 + (ch - KEY_F(1) + 1);
                return;
            } else if (ch == KEY_BACKSPACE || ch == 127 || ch == 8) {
                if (pos > 0) {
                    memmove(&buf[pos - 1], &buf[pos], len - pos + 1);
                    pos--;
                    len--;
                }
            } else if (ch == KEY_DC) {
                if (pos < len) {
                    memmove(&buf[pos], &buf[pos + 1], len - pos);
                    len--;
                }
            } else if (ch >= 32 && ch <= 126 && len < max_len) {
                if (f->type == SCR_INPUT_NUM) {
                    int is_digit = (ch >= '0' && ch <= '9');
                    int is_dec_sep = (f->scale > 0 && (ch == '.' || ch == ',') &&
                                      strchr(buf, '.') == NULL && strchr(buf, ',') == NULL);
                    int is_minus = (ch == '-' && pos == 0 && strchr(buf, '-') == NULL);
                    if (!is_digit && !is_dec_sep && !is_minus) {
                        continue;
                    }
                }
                memmove(&buf[pos + 1], &buf[pos], len - pos + 1);
                buf[pos] = (char)ch;
                pos++;
                len++;

                if (f->auto_skip && len == max_len && num_inputs > 1) {
                    save_field_value(f, buf);
                    if (f->secure) {
                        memset(disp_buf, '*', len);
                        disp_buf[len] = '\0';
                    } else {
                        strcpy(disp_buf, buf);
                    }
                    attron(inactive_attr);
                    mvprintw(f->line - 1, f->col - 1, "%-*s", (int)max_len, disp_buf);
                    attroff(inactive_attr);
                    cur = (cur + 1) % num_inputs;
                    break;
                }
            }
        }
    }
}
