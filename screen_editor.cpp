#include <ncurses.h>
#include <vector>
#include <string>
#include <fstream>
#include <sstream>
#include <algorithm>
#include <set>
#include <cstdio>
#include <cstring>

enum class ElemType {
    BOX,
    HLINE,
    LABEL,
    INPUT,
    OUTPUT
};

struct ScreenElem {
    ElemType type;
    int line = 1;       // 1-gebaseerd (COBOL LINE)
    int col = 1;        // 1-gebaseerd (COBOL COLUMN)
    int width = 10;     // Breedte voor BOX / HLINE
    int height = 5;     // Hoogte voor BOX
    std::string text = "Label";
    std::string var_name = "WS-VELD";
    std::string pic = "X(15)";
    int occurs = 0;     // 0 = geen OCCURS, >0 = OCCURS n
    std::string rev_var = ""; // Optioneel: REVERSE-VIDEO USING var
    int fg = 7;         // COBOL kleur 0..7
    int bg = 0;         // COBOL kleur 0..7
    bool highlight = false;
    bool blink = false;
    bool reverse = false;
    bool secure = false;
    bool auto_skip = false;
    bool in_group = false; // Onderdeel van blokselectie
};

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

static attr_t get_attr(int fg, int bg, bool rev, bool hi, bool bl) {
    short pair_id = static_cast<short>((fg & 7) * 8 + (bg & 7) + 1);
    attr_t a = COLOR_PAIR(pair_id);
    if (rev) a |= A_REVERSE;
    if (hi)  a |= A_BOLD;
    if (bl)  a |= A_BLINK;
    return a;
}

static int calc_pic_len(const std::string &pic) {
    int total = 0;
    for (size_t i = 0; i < pic.size(); ++i) {
        char c = static_cast<char>(toupper(static_cast<unsigned char>(pic[i])));
        if (c == '9' || c == 'X' || c == 'Z') {
            int count = 1;
            if (i + 1 < pic.size() && pic[i + 1] == '(') {
                size_t close = pic.find(')', i + 2);
                if (close != std::string::npos) {
                    count = std::atoi(pic.substr(i + 2, close - (i + 2)).c_str());
                    i = close;
                }
            }
            total += count;
        } else if (c == '.') {
            total += 1;
        }
    }
    return std::max(1, total);
}

static bool is_numeric_pic(const std::string &pic) {
    for (char ch : pic) {
        char c = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
        if (c == '9' || c == 'Z') return true;
        if (c == 'X' || c == 'A') return false;
    }
    return false;
}

static std::string strip_subscript(const std::string &var_name) {
    size_t pos = var_name.find('(');
    if (pos != std::string::npos) {
        return var_name.substr(0, pos);
    }
    return var_name;
}

static std::string prompt_string(int row, const std::string &label, const std::string &initial) {
    echo();
    curs_set(1);
    attron(COLOR_PAIR(8)); // Zwart op wit balk
    mvhline(row, 0, ' ', COLS);
    mvprintw(row, 1, "%s [%s]: ", label.c_str(), initial.c_str());
    refresh();

    char buf[128] = {0};
    getnstr(buf, sizeof(buf) - 1);
    attroff(COLOR_PAIR(8));
    noecho();
    if (buf[0] == '\0') return initial;
    return std::string(buf);
}

static int prompt_int(int row, const std::string &label, int initial) {
    std::string res = prompt_string(row, label, std::to_string(initial));
    try {
        return std::stoi(res);
    } catch (...) {
        return initial;
    }
}

static void draw_elem(const ScreenElem &e, bool selected) {
    attr_t attr = get_attr(e.fg, e.bg, e.reverse, e.highlight, e.blink);
    if (selected || e.in_group) attr |= A_STANDOUT;
    attron(attr);

    if (e.type == ElemType::BOX) {
        int r1 = e.line - 1, c1 = e.col - 1;
        int r2 = r1 + e.height - 1, c2 = c1 + e.width - 1;
        if (e.width >= 2 && e.height >= 2) {
            mvaddch(r1, c1, ACS_ULCORNER);
            mvhline(r1, c1 + 1, ACS_HLINE, e.width - 2);
            mvaddch(r1, c2, ACS_URCORNER);
            for (int r = r1 + 1; r < r2; ++r) {
                mvaddch(r, c1, ACS_VLINE);
                mvaddch(r, c2, ACS_VLINE);
            }
            mvaddch(r2, c1, ACS_LLCORNER);
            mvhline(r2, c1 + 1, ACS_HLINE, e.width - 2);
            mvaddch(r2, c2, ACS_LRCORNER);
        }
    } else if (e.type == ElemType::HLINE) {
        mvhline(e.line - 1, e.col - 1, ACS_HLINE, e.width);
    } else if (e.type == ElemType::LABEL) {
        mvprintw(e.line - 1, e.col - 1, "%s", e.text.c_str());
    } else {
        int len = calc_pic_len(e.pic);
        int rows = (e.occurs > 0) ? e.occurs : 1;
        char fill = (e.type == ElemType::INPUT) ? '_' : '#';
        if (e.secure) fill = '*';
        std::string preview(len, fill);
        for (int r = 0; r < rows; ++r) {
            mvprintw(e.line - 1 + r, e.col - 1, "%s", preview.c_str());
        }
    }

    attroff(attr);
}

static std::string to_upper(std::string s) {
    std::transform(s.begin(), s.end(), s.begin(), [](unsigned char c) { return std::toupper(c); });
    return s;
}

static bool has_group_selection(const std::vector<ScreenElem> &elems) {
    for (const auto &e : elems) {
        if (e.in_group) return true;
    }
    return false;
}

static void clear_group_selection(std::vector<ScreenElem> &elems) {
    for (auto &e : elems) {
        e.in_group = false;
    }
}

static void move_selection(std::vector<ScreenElem> &elems, int selected, int d_line, int d_col, int max_line) {
    if (has_group_selection(elems)) {
        for (const auto &e : elems) {
            if (e.in_group) {
                if (e.line + d_line < 1 || e.line + d_line > max_line) return;
                if (e.col + d_col < 1 || e.col + d_col > COLS) return;
            }
        }
        for (auto &e : elems) {
            if (e.in_group) {
                e.line += d_line;
                e.col += d_col;
            }
        }
    } else if (selected >= 0 && selected < static_cast<int>(elems.size())) {
        elems[selected].line = std::clamp(elems[selected].line + d_line, 1, max_line);
        elems[selected].col = std::clamp(elems[selected].col + d_col, 1, COLS);
    }
}

static void export_cobol(const std::string &filename, const std::string &screen_name,
                         bool blank_screen, const std::vector<ScreenElem> &elems) {
    std::ofstream out(filename);
    if (!out) return;

    out << "      * Gegenereerd door LinCob Screen Editor\n";
    out << "       WORKING-STORAGE SECTION.\n";

    std::set<std::string> declared_vars;
    for (const auto &e : elems) {
        if (e.type == ElemType::INPUT || e.type == ElemType::OUTPUT) {
            std::string base_var = to_upper(strip_subscript(e.var_name));
            if (!base_var.empty() && declared_vars.insert(base_var).second) {
                std::string upper_pic = to_upper(e.pic);
                std::ostringstream ws_line;
                ws_line << "       01  " << base_var;
                if (ws_line.str().size() < 32) {
                    ws_line << std::string(32 - ws_line.str().size(), ' ');
                } else {
                    ws_line << " ";
                }
                ws_line << "PIC " << upper_pic;
                if (e.occurs > 0) {
                    ws_line << " OCCURS " << e.occurs << " TIMES";
                } else {
                    ws_line << (is_numeric_pic(upper_pic) ? " VALUE ZEROS" : " VALUE SPACES");
                }
                ws_line << ".";
                out << ws_line.str() << "\n";
            }
        }

        if (!e.rev_var.empty()) {
            std::string base_rev = to_upper(strip_subscript(e.rev_var));
            if (!base_rev.empty() && declared_vars.insert(base_rev).second) {
                std::ostringstream ws_line;
                ws_line << "       01  " << base_rev;
                if (ws_line.str().size() < 32) {
                    ws_line << std::string(32 - ws_line.str().size(), ' ');
                } else {
                    ws_line << " ";
                }
                ws_line << "PIC 9(1)";
                if (e.occurs > 0) {
                    ws_line << " OCCURS " << e.occurs << " TIMES";
                } else {
                    ws_line << " VALUE 0";
                }
                ws_line << ".";
                out << ws_line.str() << "\n";
            }
        }
    }

    out << "\n";
    out << "       SCREEN SECTION.\n";
    out << "       01  " << to_upper(screen_name) << ".\n";
    if (blank_screen) {
        out << "           05  BLANK SCREEN.\n";
    }

    for (const auto &e : elems) {
        std::ostringstream line;
        line << "           05  ";

        if (e.type == ElemType::BOX) {
            line << "BOX LINE " << e.line << " COLUMN " << e.col
                 << " WIDTH " << e.width << " HEIGHT " << e.height;
        } else if (e.type == ElemType::HLINE) {
            line << "HLINE LINE " << e.line << " COLUMN " << e.col
                 << " WIDTH " << e.width;
        } else if (e.type == ElemType::LABEL) {
            line << "LINE " << e.line << " COLUMN " << e.col
                 << " VALUE \"" << e.text << "\"";
        } else if (e.type == ElemType::INPUT) {
            line << "LINE " << e.line << " COLUMN " << e.col
                 << " PIC " << to_upper(e.pic) << " USING " << to_upper(e.var_name);
            if (e.occurs > 0) line << " OCCURS " << e.occurs;
        } else if (e.type == ElemType::OUTPUT) {
            line << "LINE " << e.line << " COLUMN " << e.col
                 << " PIC " << to_upper(e.pic) << " FROM " << to_upper(e.var_name);
            if (e.occurs > 0) line << " OCCURS " << e.occurs;
        }

        if (e.fg != 7) line << " FOREGROUND-COLOR " << e.fg;
        if (e.bg != 0) line << " BACKGROUND-COLOR " << e.bg;
        if (!e.rev_var.empty()) {
            line << " REVERSE-VIDEO USING " << to_upper(e.rev_var);
        } else if (e.reverse) {
            line << " REVERSE-VIDEO";
        }
        if (e.highlight) line << " HIGHLIGHT";
        if (e.blink)     line << " BLINK";
        if (e.secure)    line << " SECURE";
        if (e.auto_skip) line << " AUTO";

        line << ".";
        out << line.str() << "\n";
    }
}

int main(int argc, char **argv) {
    std::string out_file = (argc > 1) ? argv[1] : "scherm.cpy";
    std::string screen_name = "MIJN-SCHERM";
    bool blank_screen = true;

    initscr();
    cbreak();
    noecho();
    keypad(stdscr, TRUE);
    start_color();

    for (int f = 0; f < 8; ++f) {
        for (int b = 0; b < 8; ++b) {
            init_pair(static_cast<short>(f * 8 + b + 1), map_cobol_color(f), map_cobol_color(b));
        }
    }

    std::vector<ScreenElem> elems;
    int selected = -1;
    int cur_line = 2; // 1-gebaseerd
    int cur_col = 4;  // 1-gebaseerd
    bool marking_block = false;
    int block_start_line = 1;
    int block_start_col = 1;
    std::string status_msg = "Klaar. Voeg elementen toe met B/H/L/I/O.";

    while (true) {
        erase();
        int canvas_max_line = LINES - 2;

        // Teken alle elementen op het canvas
        for (int i = 0; i < static_cast<int>(elems.size()); ++i) {
            draw_elem(elems[i], i == selected);
        }

        // Teken het blokselectie-kader tijdens het slepen (M)
        if (marking_block) {
            int r1 = std::min(block_start_line, cur_line) - 1;
            int r2 = std::max(block_start_line, cur_line) - 1;
            int c1 = std::min(block_start_col, cur_col) - 1;
            int c2 = std::max(block_start_col, cur_col) - 1;
            attron(COLOR_PAIR(4) | A_BOLD); // Rood selectiekader
            for (int r = r1; r <= r2; ++r) {
                for (int c = c1; c <= c2; ++c) {
                    if (r == r1 || r == r2 || c == c1 || c == c2) {
                        mvaddch(r, c, '.');
                    }
                }
            }
            attroff(COLOR_PAIR(4) | A_BOLD);
        }

        // Statusbalk onderaan (2 regels)
        attron(COLOR_PAIR(8));
        mvhline(LINES - 2, 0, ' ', COLS);
        mvhline(LINES - 1, 0, ' ', COLS);
        mvprintw(LINES - 2, 1, "Pos: L%02d C%02d | Screen: %s | Bestand: %s | %s",
                 cur_line, cur_col, screen_name.c_str(), out_file.c_str(), status_msg.c_str());
        mvprintw(LINES - 1, 1, "[B]ox [H]line [L]abel [I]nput [O]utput [Tab]Sel [Space]ToggleGrp [M]Blok [E]dit [C]ol [R]ev [S]ave [Q]uit");
        attroff(COLOR_PAIR(8));

        // Zet cursor op actieve positie
        if (!marking_block && !has_group_selection(elems) &&
            selected >= 0 && selected < static_cast<int>(elems.size())) {
            cur_line = elems[selected].line;
            cur_col = elems[selected].col;
        }
        move(cur_line - 1, cur_col - 1);
        curs_set(1);
        refresh();

        int ch = getch();
        if (ch == 'q' || ch == 'Q') {
            break;
        } else if (ch == KEY_UP) {
            if (!marking_block && (has_group_selection(elems) || selected >= 0)) {
                move_selection(elems, selected, -1, 0, canvas_max_line);
            } else {
                cur_line = std::max(1, cur_line - 1);
            }
        } else if (ch == KEY_DOWN) {
            if (!marking_block && (has_group_selection(elems) || selected >= 0)) {
                move_selection(elems, selected, 1, 0, canvas_max_line);
            } else {
                cur_line = std::min(canvas_max_line, cur_line + 1);
            }
        } else if (ch == KEY_LEFT) {
            if (!marking_block && (has_group_selection(elems) || selected >= 0)) {
                move_selection(elems, selected, 0, -1, canvas_max_line);
            } else {
                cur_col = std::max(1, cur_col - 1);
            }
        } else if (ch == KEY_RIGHT) {
            if (!marking_block && (has_group_selection(elems) || selected >= 0)) {
                move_selection(elems, selected, 0, 1, canvas_max_line);
            } else {
                cur_col = std::min(COLS, cur_col + 1);
            }
        } else if (ch == ' ') {
            if (selected >= 0 && selected < static_cast<int>(elems.size())) {
                elems[selected].in_group = !elems[selected].in_group;
                int cnt = 0;
                for (const auto &e : elems) if (e.in_group) cnt++;
                status_msg = "Blokselectie: " + std::to_string(cnt) + " element(en) (pijltjes = verplaats blok)";
            }
        } else if (ch == 'm' || ch == 'M' || (marking_block && (ch == '\n' || ch == KEY_ENTER))) {
            if (!marking_block) {
                clear_group_selection(elems);
                selected = -1;
                marking_block = true;
                block_start_line = cur_line;
                block_start_col = cur_col;
                status_msg = "Trek blok met pijltjestoetsen en druk op M of Enter om te bevestigen";
            } else {
                marking_block = false;
                int l_min = std::min(block_start_line, cur_line);
                int l_max = std::max(block_start_line, cur_line);
                int c_min = std::min(block_start_col, cur_col);
                int c_max = std::max(block_start_col, cur_col);
                int cnt = 0;
                for (auto &e : elems) {
                    if (e.line >= l_min && e.line <= l_max && e.col >= c_min && e.col <= c_max) {
                        e.in_group = true;
                        cnt++;
                    }
                }
                status_msg = "Blok van " + std::to_string(cnt) + " element(en) geselecteerd (pijltjes = verplaats, Esc = loslaten)";
            }
        } else if (ch == '\t') {
            if (!elems.empty()) {
                marking_block = false;
                selected = (selected + 1) % static_cast<int>(elems.size());
                status_msg = "Element #" + std::to_string(selected + 1) + " geselecteerd (Space = voeg toe aan blok, Esc = loslaten)";
            }
        } else if (ch == 27) { // ESC
            marking_block = false;
            selected = -1;
            clear_group_selection(elems);
            status_msg = "Selectie opgeheven (vrije cursor)";
        } else if (ch == 'b' || ch == 'B') {
            clear_group_selection(elems);
            ScreenElem e;
            e.type = ElemType::BOX;
            e.line = cur_line; e.col = cur_col;
            e.width = prompt_int(LINES - 1, "Box breedte", 40);
            e.height = prompt_int(LINES - 1, "Box hoogte", 10);
            e.fg = 6;
            elems.push_back(e);
            selected = static_cast<int>(elems.size()) - 1;
            status_msg = "BOX toegevoegd";
        } else if (ch == 'h' || ch == 'H') {
            clear_group_selection(elems);
            ScreenElem e;
            e.type = ElemType::HLINE;
            e.line = cur_line; e.col = cur_col;
            e.width = prompt_int(LINES - 1, "Lijn breedte", 38);
            e.fg = 6;
            elems.push_back(e);
            selected = static_cast<int>(elems.size()) - 1;
            status_msg = "HLINE toegevoegd";
        } else if (ch == 'l' || ch == 'L') {
            clear_group_selection(elems);
            ScreenElem e;
            e.type = ElemType::LABEL;
            e.line = cur_line; e.col = cur_col;
            e.text = prompt_string(LINES - 1, "Label tekst", "Titel");
            e.fg = 3;
            elems.push_back(e);
            selected = static_cast<int>(elems.size()) - 1;
            status_msg = "LABEL toegevoegd";
        } else if (ch == 'i' || ch == 'I' || ch == 'o' || ch == 'O') {
            clear_group_selection(elems);
            ScreenElem e;
            e.type = (ch == 'i' || ch == 'I') ? ElemType::INPUT : ElemType::OUTPUT;
            e.line = cur_line; e.col = cur_col;
            e.var_name = prompt_string(LINES - 1, "COBOL variabele", "WS-VELD");
            e.pic = prompt_string(LINES - 1, "PIC patroon", "X(15)");
            e.occurs = prompt_int(LINES - 1, "OCCURS (0 = geen)", 0);
            if (e.occurs > 0) {
                e.rev_var = prompt_string(LINES - 1, "REVERSE-VIDEO USING var (leeg = geen)", "");
            }
            e.fg = 7;
            elems.push_back(e);
            selected = static_cast<int>(elems.size()) - 1;
            status_msg = (e.type == ElemType::INPUT) ? "INPUT veld toegevoegd" : "OUTPUT veld toegevoegd";
        } else if ((ch == 'e' || ch == 'E') && selected >= 0) {
            auto &e = elems[selected];
            if (e.type == ElemType::LABEL) {
                e.text = prompt_string(LINES - 1, "Label tekst", e.text);
            } else if (e.type == ElemType::BOX) {
                e.width = prompt_int(LINES - 1, "Breedte", e.width);
                e.height = prompt_int(LINES - 1, "Hoogte", e.height);
            } else if (e.type == ElemType::HLINE) {
                e.width = prompt_int(LINES - 1, "Breedte", e.width);
            } else {
                e.var_name = prompt_string(LINES - 1, "COBOL variabele", e.var_name);
                e.pic = prompt_string(LINES - 1, "PIC patroon", e.pic);
                e.occurs = prompt_int(LINES - 1, "OCCURS", e.occurs);
                e.rev_var = prompt_string(LINES - 1, "REVERSE-VIDEO USING var", e.rev_var);
            }
            status_msg = "Element bijgewerkt";
        } else if (ch == '+' && selected >= 0) {
            elems[selected].width++;
        } else if (ch == '-' && selected >= 0) {
            elems[selected].width = std::max(1, elems[selected].width - 1);
        } else if ((ch == 'c' || ch == 'C') && selected >= 0) {
            elems[selected].fg = (elems[selected].fg + 1) % 8;
            status_msg = "Voorgrondkleur: " + std::to_string(elems[selected].fg);
        } else if ((ch == 'k' || ch == 'K') && selected >= 0) {
            elems[selected].bg = (elems[selected].bg + 1) % 8;
            status_msg = "Achtergrondkleur: " + std::to_string(elems[selected].bg);
        } else if ((ch == 'r' || ch == 'R') && selected >= 0) {
            elems[selected].reverse = !elems[selected].reverse;
        } else if ((ch == 'g' || ch == 'G') && selected >= 0) {
            elems[selected].highlight = !elems[selected].highlight;
        } else if ((ch == 'p' || ch == 'P') && selected >= 0) {
            elems[selected].secure = !elems[selected].secure;
            status_msg = elems[selected].secure ? "SECURE aan" : "SECURE uit";
        } else if ((ch == 'a' || ch == 'A') && selected >= 0) {
            elems[selected].auto_skip = !elems[selected].auto_skip;
            status_msg = elems[selected].auto_skip ? "AUTO aan" : "AUTO uit";
        } else if ((ch == KEY_DC || ch == 'x' || ch == 'X')) {
            if (has_group_selection(elems)) {
                elems.erase(std::remove_if(elems.begin(), elems.end(),
                            [](const ScreenElem &e) { return e.in_group; }), elems.end());
                selected = -1;
                status_msg = "Blok verwijderd";
            } else if (selected >= 0) {
                elems.erase(elems.begin() + selected);
                selected = elems.empty() ? -1 : std::min(selected, static_cast<int>(elems.size()) - 1);
                status_msg = "Element verwijderd";
            }
        } else if (ch == 's' || ch == 'S') {
            screen_name = prompt_string(LINES - 1, "SCREEN naam", screen_name);
            out_file = prompt_string(LINES - 1, "Bestandsnaam", out_file);
            export_cobol(out_file, screen_name, blank_screen, elems);
            status_msg = "Opgeslagen naar " + out_file + "!";
        }
    }

    endwin();
    return 0;
}
