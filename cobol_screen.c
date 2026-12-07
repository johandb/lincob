#include "cobol_screen.h"
#include <ncurses.h>
#include <string.h>
#include <stdlib.h>

static int screen_initialized = 0;

static void ensure_screen_init(void) {
    if (!screen_initialized) {
        initscr();
        cbreak();
        noecho();
        keypad(stdscr, TRUE);
        curs_set(1);
        screen_initialized = 1;
    }
}

void cob_screen_close(void) {
    if (screen_initialized) {
        endwin();
        screen_initialized = 0;
    }
}

void cob_screen_display(ScreenField *fields, int count, int blank_screen) {
    ensure_screen_init();
    if (blank_screen) clear();

    for (int i = 0; i < count; i++) {
        ScreenField *f = &fields[i];
        if (f->type == SCR_LABEL && f->label_text) {
            mvprintw(f->line - 1, f->col - 1, "%s", f->label_text);
        } else if (f->type == SCR_INPUT_STR && f->str_ptr) {
            mvprintw(f->line - 1, f->col - 1, "%-*s", f->len, f->str_ptr);
        } else if (f->type == SCR_INPUT_NUM && f->num_ptr) {
            mvprintw(f->line - 1, f->col - 1, "%-*lld", f->len, *(f->num_ptr));
        }
    }
    refresh();
}

void cob_screen_accept(ScreenField *fields, int count) {
    ensure_screen_init();
    int input_indices[64];
    int num_inputs = 0;

    for (int i = 0; i < count; i++) {
        if (fields[i].type != SCR_LABEL && num_inputs < 64) {
            input_indices[num_inputs++] = i;
        }
    }
    if (num_inputs == 0) return;

    int cur = 0;
    char buf[256];

    while (1) {
        ScreenField *f = &fields[input_indices[cur]];
        memset(buf, 0, sizeof(buf));

        if (f->type == SCR_INPUT_STR) {
            strncpy(buf, f->str_ptr, (size_t)f->len);
        } else {
            snprintf(buf, sizeof(buf), "%lld", *(f->num_ptr));
        }

        size_t len = strlen(buf);
        size_t pos = len;
        size_t max_len = (size_t)f->len;

        while (1) {
            attron(A_UNDERLINE);
            mvprintw(f->line - 1, f->col - 1, "%-*s", f->len, buf);
            attroff(A_UNDERLINE);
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
                if (f->type == SCR_INPUT_STR) {
                    strncpy(f->str_ptr, buf, max_len);
                    f->str_ptr[max_len] = '\0';
                } else {
                    *(f->num_ptr) = atoll(buf);
                }
                mvprintw(f->line - 1, f->col - 1, "%-*s", f->len, buf);
                cur = (cur + 1) % num_inputs;
                break;
            } else if (ch == KEY_UP) {
                if (f->type == SCR_INPUT_STR) {
                    strncpy(f->str_ptr, buf, max_len);
                    f->str_ptr[max_len] = '\0';
                } else {
                    *(f->num_ptr) = atoll(buf);
                }
                mvprintw(f->line - 1, f->col - 1, "%-*s", f->len, buf);
                cur = (cur - 1 + num_inputs) % num_inputs;
                break;
            } else if (ch == '\n' || ch == KEY_ENTER) {
                if (f->type == SCR_INPUT_STR) {
                    strncpy(f->str_ptr, buf, max_len);
                    f->str_ptr[max_len] = '\0';
                } else {
                    *(f->num_ptr) = atoll(buf);
                }
                mvprintw(f->line - 1, f->col - 1, "%-*s", f->len, buf);
                refresh();
                return;
            } else if (ch == KEY_BACKSPACE || ch == 127 || ch == 8) {
                /* Verwijder teken links van cursor en schuif rest naar links */
                if (pos > 0) {
                    memmove(&buf[pos - 1], &buf[pos], len - pos + 1);
                    pos--;
                    len--;
                }
            } else if (ch == KEY_DC) {
                /* Delete-toets: verwijder teken OP de cursor */
                if (pos < len) {
                    memmove(&buf[pos], &buf[pos + 1], len - pos);
                    len--;
                }
            } else if (ch >= 32 && ch <= 126 && len < max_len) {
                /* Alleen cijfers toestaan bij numerieke velden */
                if (f->type == SCR_INPUT_NUM && (ch < '0' || ch > '9')) {
                    continue;
                }
                /* Schuif bestaande tekst naar rechts en voeg nieuw teken in */
                memmove(&buf[pos + 1], &buf[pos], len - pos + 1);
                buf[pos] = (char)ch;
                pos++;
                len++;
            }
        }
    }
}
