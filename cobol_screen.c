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
    mvhline(line -1, col -1 , ACS_HLINE, width );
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

    char fmt_buf[128];
    for (int i = 0; i < count; i++) {
        ScreenField *f = &fields[i];
        int disp_width = (f->scale > 0) ? f->len + 1 : f->len;
        attr_t attr = get_color_attr(f->fg, f->bg);

        if (f->reverse || (f->rev_ptr != NULL && *(f->rev_ptr) != 0)) {
            attr |= A_REVERSE;
        }

        if (attr) attron(attr);

        if (f->type == SCR_BOX) {
            draw_box(f->line, f->col, f->len, f->height);
        } else if (f->type == SCR_HLINE) {
            draw_hline(f->line, f->col, f->len);
        } else if (f->type == SCR_LABEL && f->label_text) {
            mvprintw(f->line - 1, f->col - 1, "%s", f->label_text);
        } else if ((f->type == SCR_INPUT_STR || f->type == SCR_OUTPUT_STR) && f->str_ptr) {
            mvprintw(f->line - 1, f->col - 1, "%-*s", disp_width, f->str_ptr);
        } else if ((f->type == SCR_INPUT_NUM || f->type == SCR_OUTPUT_NUM) && f->num_ptr) {
            format_scaled_num(*(f->num_ptr), f->len, f->scale, fmt_buf, sizeof(fmt_buf));
            mvprintw(f->line - 1, f->col - 1, "%*s", disp_width, fmt_buf);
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
            ws_crt_status = 0; /* ENTER of andere toets */
        }
        return;
    }
    curs_set(1);

    int cur = 0;
    char buf[256];
    
    while (1) {
        ScreenField *f = &fields[input_indices[cur]];
        attr_t col_attr = get_color_attr(f->fg, f->bg);
        memset(buf, 0, sizeof(buf));

        if (f->type == SCR_INPUT_STR) {
            strncpy(buf, f->str_ptr, (size_t)f->len);
        } else {
            format_scaled_num(*(f->num_ptr), f->len, f->scale, buf, sizeof(buf));
        }

        size_t len = strlen(buf);
        size_t pos = len;
        /* Bij decimale velden (scale > 0) is er 1 extra karakterruimte voor de '.' */
        size_t max_len = (size_t)((f->scale > 0) ? f->len + 1 : f->len);

        while (1) {
            attron(A_UNDERLINE | col_attr);
            mvprintw(f->line - 1, f->col - 1, "%-*s", (int)max_len, buf);
            attroff(A_UNDERLINE | col_attr);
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
            } else if (ch == '\t' || ch == KEY_DOWN) {
                save_field_value(f, buf);
                if (col_attr) attron(col_attr);
                mvprintw(f->line - 1, f->col - 1, "%-*s", (int)max_len, buf);
                if (col_attr) attroff(col_attr);
                cur = (cur + 1) % num_inputs;
                break;
            } else if (ch == KEY_UP) {
                save_field_value(f, buf);
                if (col_attr) attron(col_attr);
                mvprintw(f->line - 1, f->col - 1, "%-*s", (int)max_len, buf);
                if (col_attr) attroff(col_attr);
                cur = (cur - 1 + num_inputs) % num_inputs;
                break;
            } else if (ch == '\n' || ch == KEY_ENTER) {
                save_field_value(f, buf);
                if (col_attr) attron(col_attr);
                mvprintw(f->line - 1, f->col - 1, "%-*s", (int)max_len, buf);
                if (col_attr) attroff(col_attr);
                refresh();
                ws_crt_status = 0; /* Normale ENTER */
                return;
            } else if (ch == 27) {
                /* ESC-toets: sluit direct af met status 2005 */
                save_field_value(f, buf);
                ws_crt_status = 2005;
                return;
            } else if (ch >= KEY_F(1) && ch <= KEY_F(12)) {
                /* Functietoetsen F1..F12: sluit af met 1001..1012 */
                save_field_value(f, buf);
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
            }
        }
    }
}
