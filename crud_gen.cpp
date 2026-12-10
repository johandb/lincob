#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <algorithm>
#include <cctype>
#include <cstdio>

struct FieldDef {
    std::string cobol_name;
    std::string label;
    std::string pic;
    int length = 10;
    int scale = 0;
    bool is_num = false;
    bool is_key = false;
};

struct TableDef {
    std::string entity_name;
    std::string file_logical;
    std::string file_physical;
    std::string record_name;
    std::vector<FieldDef> fields;
};

static std::string to_upper(std::string s) {
    std::transform(s.begin(), s.end(), s.begin(), [](unsigned char c) { return std::toupper(c); });
    return s;
}

static std::string make_nice_label(const std::string &cobol_name) {
    std::string s = cobol_name;
    size_t dash = s.find('-');
    if (dash != std::string::npos && dash <= 5) {
        s = s.substr(dash + 1);
    }
    for (char &c : s) {
        if (c == '-') c = ' ';
    }
    bool cap = true;
    for (char &c : s) {
        if (std::isspace(static_cast<unsigned char>(c))) {
            cap = true;
        } else if (cap) {
            c = static_cast<char>(std::toupper(static_cast<unsigned char>(c)));
            cap = false;
        } else {
            c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
        }
    }
    return s;
}

static int calc_pic_disp_len(const std::string &pic, bool &is_num, int &scale) {
    is_num = false;
    scale = 0;
    int int_digits = 0;
    bool after_sep = false;
    bool has_dot = false;

    for (size_t i = 0; i < pic.size(); ++i) {
        char c = static_cast<char>(std::toupper(static_cast<unsigned char>(pic[i])));
        if (c == '9' || c == 'Z') is_num = true;
        if (c == 'V' || c == '.') {
            after_sep = true;
            has_dot = true;
        } else if (c == '9' || c == 'X' || c == 'Z') {
            int count = 1;
            if (i + 1 < pic.size() && pic[i + 1] == '(') {
                size_t close = pic.find(')', i + 2);
                if (close != std::string::npos) {
                    count = std::atoi(pic.substr(i + 2, close - (i + 2)).c_str());
                    i = close;
                }
            }
            if (after_sep) scale += count;
            else int_digits += count;
        }
    }
    int total = int_digits + scale + (has_dot ? 1 : 0);
    return std::max(1, total);
}

static std::string pad_right(const std::string &s, size_t width) {
    if (s.size() >= width) return s;
    return s + std::string(width - s.size(), ' ');
}

static bool parse_copybook(const std::string &path, TableDef &tbl) {
    std::ifstream in(path);
    if (!in) return false;

    std::string line;
    while (std::getline(in, line)) {
        if (line.size() > 6 && (line[6] == '*' || line[6] == '/')) continue;
        std::string clean = (line.size() > 7) ? line.substr(7) : line;
        for (char &c : clean) {
            if (c == '.') c = ' ';
        }
        std::istringstream iss(clean);
        std::vector<std::string> tokens;
        std::string tok;
        while (iss >> tok) {
            tokens.push_back(to_upper(tok));
        }
        if (tokens.size() < 2) continue;

        if (tokens[0] == "01" && tbl.record_name.empty()) {
            tbl.record_name = tokens[1];
        } else if ((tokens[0] == "05" || tokens[0] == "10") && tokens.size() >= 4 &&
                   (tokens[2] == "PIC" || tokens[2] == "PICTURE")) {
            if (tokens[1] == "FILLER") continue;
            FieldDef f;
            f.cobol_name = tokens[1];
            f.pic = tokens[3];
            f.length = calc_pic_disp_len(f.pic, f.is_num, f.scale);
            f.label = make_nice_label(f.cobol_name);
            f.is_key = tbl.fields.empty();
            tbl.fields.push_back(f);
        }
    }
    return !tbl.fields.empty();
}

static void generate_crud_program(const std::string &out_cob, const TableDef &tbl) {
    std::ofstream out(out_cob);
    if (!out) {
        std::cerr << "Kan uitvoerbestand niet openen: " << out_cob << "\n";
        return;
    }

    const FieldDef &key_fld = tbl.fields[0];
    std::string ent = to_upper(tbl.entity_name);

    std::vector<int> list_cols;
    std::vector<int> list_widths;
    int cur_col = 4;
    int max_list_fields = 0;
    for (size_t i = 0; i < tbl.fields.size(); ++i) {
        int col_w = std::max(tbl.fields[i].length, static_cast<int>(tbl.fields[i].label.size()));
        if (cur_col + col_w > 77 && i > 0) break;
        list_cols.push_back(cur_col);
        list_widths.push_back(col_w);
        cur_col += col_w + 2;
        max_list_fields++;
    }

    out << "      * Automatisch gegenereerd CRUD-programma door LinCob CRUD Generator\n";
    out << "       IDENTIFICATION DIVISION.\n";
    out << "       PROGRAM-ID. " << ent << "-CRUD.\n\n";

    out << "       ENVIRONMENT DIVISION.\n";
    out << "       INPUT-OUTPUT SECTION.\n";
    out << "       FILE-CONTROL.\n";
    out << "           SELECT " << tbl.file_logical << " ASSIGN TO \"" << tbl.file_physical << "\"\n";
    out << "               ORGANIZATION IS INDEXED\n";
    out << "               ACCESS MODE IS DYNAMIC\n";
    out << "               RECORD KEY IS " << key_fld.cobol_name << "\n";
    out << "               FILE STATUS IS WS-FILE-STATUS.\n\n";

    out << "       DATA DIVISION.\n";
    out << "       FILE SECTION.\n";
    out << "       FD " << tbl.file_logical << ".\n";
    out << "       01 " << tbl.record_name << ".\n";
    for (const auto &f : tbl.fields) {
        out << "          05 " << pad_right(f.cobol_name, 22) << "PIC " << f.pic << ".\n";
    }

    out << "\n       WORKING-STORAGE SECTION.\n";
    out << "       01 WS-FILE-STATUS        PIC X(2)  VALUE SPACES.\n";
    out << "       01 WS-MODUS              PIC X(10) VALUE \"OVERZICHT\".\n";
    out << "       01 WS-MELDING            PIC X(65) VALUE SPACES.\n";
    out << "       01 WS-BEVESTIG           PIC X(1)  VALUE \"N\".\n";
    out << "       01 WS-SEL-RIJ            PIC 9(2)  VALUE 1.\n";
    out << "       01 WS-AANTAL-OP-PAGINA   PIC 9(2)  VALUE 0.\n";
    out << "       01 WS-I                  PIC 9(2)  VALUE 0.\n";
    out << "       01 WS-EOF                PIC 9(1)  VALUE 0.\n";
    out << "       01 WS-STOP               PIC 9(1)  VALUE 0.\n";
    out << "       01 WS-DETAIL-STOP        PIC 9(1)  VALUE 0.\n";
    out << "       01 WS-HERLAAD-NODIG      PIC 9(1)  VALUE 0.\n\n";

    out << "      * Schermtabel voor overzicht (12 regels)\n";
    for (const auto &f : tbl.fields) {
        out << "       01 TBL-" << pad_right(f.cobol_name, 18) << "PIC " << pad_right(f.pic, 10) << " OCCURS 12 TIMES.\n";
    }
    out << "       01 TBL-SEL               PIC 9(1)  OCCURS 12 TIMES.\n\n";

    out << "      * Detailvelden voor Toevoegen / Wijzigen / Verwijderen\n";
    for (const auto &f : tbl.fields) {
        out << "       01 DET-" << pad_right(f.cobol_name, 18) << "PIC " << pad_right(f.pic, 10)
            << (f.is_num ? " VALUE ZEROS.\n" : " VALUE SPACES.\n");
    }

    out << "\n       SCREEN SECTION.\n";
    out << "       01 OVERZICHT-SCHERM.\n";
    out << "          05 BLANK SCREEN.\n";
    out << "          05 BOX LINE 1 COLUMN 2 WIDTH 78 HEIGHT 22 FOREGROUND-COLOR 6.\n";
    out << "          05 LINE 2 COLUMN 4 VALUE \"OVERZICHT " << ent << "\"\n";
    out << "             FOREGROUND-COLOR 2 HIGHLIGHT.\n";
    out << "          05 HLINE LINE 3 COLUMN 3 WIDTH 76 FOREGROUND-COLOR 6.\n";

    for (int i = 0; i < max_list_fields; ++i) {
        out << "          05 LINE 4 COLUMN " << list_cols[i] << " VALUE \""
            << to_upper(tbl.fields[i].label) << "\" FOREGROUND-COLOR 3.\n";
    }
    out << "          05 HLINE LINE 5 COLUMN 3 WIDTH 76 FOREGROUND-COLOR 6.\n";

    for (int i = 0; i < max_list_fields; ++i) {
        out << "          05 LINE 6 COLUMN " << list_cols[i]
            << " PIC " << tbl.fields[i].pic
            << " FROM TBL-" << tbl.fields[i].cobol_name << "\n";
        out << "             OCCURS 12";
        if (tbl.fields[i].is_num) {
            out << " BLANK WHEN ZERO";
        }
        out << " REVERSE-VIDEO USING TBL-SEL.\n";
    }

    out << "          05 HLINE LINE 18 COLUMN 3 WIDTH 76 FOREGROUND-COLOR 6.\n";
    out << "          05 LINE 19 COLUMN 4 PIC X(65) FROM WS-MELDING\n";
    out << "             FOREGROUND-COLOR 3 HIGHLIGHT.\n";
    out << "          05 HLINE LINE 20 COLUMN 3 WIDTH 76 FOREGROUND-COLOR 6.\n";
    out << "          05 LINE 21 COLUMN 4\n";
    out << "             VALUE \"F2:Nieuw  F3:Wijzig  F4:Verwijder  PgUp/PgDn:Blader  ESC:Stop\"\n";
    out << "             FOREGROUND-COLOR 7.\n\n";

    int box_h = static_cast<int>(tbl.fields.size()) * 2 + 8;
    out << "       01 DETAIL-SCHERM.\n";
    out << "          05 BLANK SCREEN.\n";
    out << "          05 BOX LINE 1 COLUMN 2 WIDTH 74 HEIGHT " << box_h << " FOREGROUND-COLOR 6.\n";
    out << "          05 LINE 2 COLUMN 4 VALUE \"" << ent << " - \"\n";
    out << "             FOREGROUND-COLOR 2 HIGHLIGHT.\n";
    out << "          05 LINE 2 COLUMN 16 PIC X(10) FROM WS-MODUS\n";
    out << "             FOREGROUND-COLOR 2 HIGHLIGHT.\n";
    out << "          05 HLINE LINE 3 COLUMN 3 WIDTH 72 FOREGROUND-COLOR 6.\n";

    int r = 5;
    for (size_t i = 0; i < tbl.fields.size(); ++i) {
        const auto &f = tbl.fields[i];
        out << "          05 LINE " << r << " COLUMN 4 VALUE \"" << pad_right(f.label + ":", 22)
            << "\" FOREGROUND-COLOR 3.\n";
        out << "          05 LINE " << r << " COLUMN 27 PIC " << f.pic << " USING DET-" << f.cobol_name << "\n";
        out << "             HIGHLIGHT.\n";
        r += 2;
    }

    out << "          05 HLINE LINE " << r << " COLUMN 3 WIDTH 72 FOREGROUND-COLOR 6.\n";
    out << "          05 LINE " << (r + 1) << " COLUMN 4 PIC X(65) FROM WS-MELDING\n";
    out << "             FOREGROUND-COLOR 4 HIGHLIGHT BLINK.\n";
    out << "          05 HLINE LINE " << (r + 2) << " COLUMN 3 WIDTH 72 FOREGROUND-COLOR 6.\n";
    out << "          05 LINE " << (r + 3) << " COLUMN 4 VALUE \"ENTER: Opslaan   ESC: Annuleren\"\n";
    out << "             FOREGROUND-COLOR 7.\n\n";

    int del_h = static_cast<int>(tbl.fields.size()) + 9;
    out << "       01 VERWIJDER-SCHERM.\n";
    out << "          05 BLANK SCREEN.\n";
    out << "          05 BOX LINE 1 COLUMN 2 WIDTH 74 HEIGHT " << del_h << " FOREGROUND-COLOR 4.\n";
    out << "          05 LINE 2 COLUMN 4 VALUE \"VERWIJDER " << ent << " BEVESTIGEN\"\n";
    out << "             FOREGROUND-COLOR 4 HIGHLIGHT.\n";
    out << "          05 HLINE LINE 3 COLUMN 3 WIDTH 72 FOREGROUND-COLOR 4.\n";

    r = 5;
    for (size_t i = 0; i < tbl.fields.size(); ++i) {
        const auto &f = tbl.fields[i];
        out << "          05 LINE " << r << " COLUMN 4 VALUE \"" << pad_right(f.label + ":", 22)
            << "\" FOREGROUND-COLOR 3.\n";
        out << "          05 LINE " << r << " COLUMN 27 PIC " << f.pic << " FROM DET-" << f.cobol_name << ".\n";
        r += 1;
    }

    out << "          05 HLINE LINE " << (r + 1) << " COLUMN 3 WIDTH 72 FOREGROUND-COLOR 4.\n";
    out << "          05 LINE " << (r + 2) << " COLUMN 4 VALUE \"Zeker verwijderen? (J/N):\"\n";
    out << "             FOREGROUND-COLOR 7 HIGHLIGHT.\n";
    out << "          05 LINE " << (r + 2) << " COLUMN 31 PIC X(1) USING WS-BEVESTIG AUTO HIGHLIGHT.\n";
    out << "          05 LINE " << (r + 3) << " COLUMN 4 VALUE \"ENTER: Bevestigen   ESC: Annuleren\"\n";
    out << "             FOREGROUND-COLOR 7.\n\n";

    out << "       PROCEDURE DIVISION.\n";
    out << "           OPEN I-O " << tbl.file_logical << ".\n";
    out << "           IF WS-FILE-STATUS <> \"00\"\n";
    out << "               OPEN OUTPUT " << tbl.file_logical << "\n";
    out << "               CLOSE " << tbl.file_logical << "\n";
    out << "               OPEN I-O " << tbl.file_logical << "\n";
    out << "           END-IF.\n\n";

    out << "           PERFORM LAAD-EERSTE-PAGINA.\n\n";

    out << "           PERFORM UNTIL WS-STOP = 1\n";
    out << "               PERFORM UPDATE-SELECTIE-VLAG\n";
    out << "               DISPLAY OVERZICHT-SCHERM\n";
    out << "               ACCEPT OVERZICHT-SCHERM\n\n";

    out << "               EVALUATE TRUE\n";
    out << "                   WHEN KEY-ESC\n";
    out << "                       MOVE 1 TO WS-STOP\n\n";

    out << "                   WHEN KEY-DOWN\n";
    out << "                       IF WS-SEL-RIJ < WS-AANTAL-OP-PAGINA\n";
    out << "                           ADD 1 TO WS-SEL-RIJ\n";
    out << "                       ELSE\n";
    out << "                           PERFORM LAAD-VOLGENDE-PAGINA\n";
    out << "                       END-IF\n\n";

    out << "                   WHEN KEY-UP\n";
    out << "                       IF WS-SEL-RIJ > 1\n";
    out << "                           SUBTRACT 1 FROM WS-SEL-RIJ\n";
    out << "                       ELSE\n";
    out << "                           PERFORM LAAD-VORIGE-PAGINA\n";
    out << "                       END-IF\n\n";

    out << "                   WHEN KEY-PAGEDOWN\n";
    out << "                       PERFORM LAAD-VOLGENDE-PAGINA\n\n";

    out << "                   WHEN KEY-PAGEUP\n";
    out << "                       PERFORM LAAD-VORIGE-PAGINA\n\n";

    out << "                   WHEN KEY-F2\n";
    out << "                       PERFORM ACTIE-TOEVOEGEN\n\n";

    out << "                   WHEN KEY-F3\n";
    out << "                       IF WS-AANTAL-OP-PAGINA > 0\n";
    out << "                           PERFORM ACTIE-WIJZIGEN\n";
    out << "                       END-IF\n\n";

    out << "                   WHEN KEY-F4\n";
    out << "                       IF WS-AANTAL-OP-PAGINA > 0\n";
    out << "                           PERFORM ACTIE-VERWIJDEREN\n";
    out << "                       END-IF\n";
    out << "               END-EVALUATE\n";
    out << "           END-PERFORM.\n\n";

    out << "           CLOSE " << tbl.file_logical << ".\n";
    out << "           STOP RUN.\n\n";

    out << "       LAAD-EERSTE-PAGINA.\n";
    for (const auto &f : tbl.fields) {
        out << "           INITIALIZE TBL-" << f.cobol_name << ".\n";
    }
    out << "           MOVE 0 TO WS-AANTAL-OP-PAGINA.\n";
    out << "           MOVE 1 TO WS-SEL-RIJ.\n";
    out << "           INITIALIZE " << tbl.record_name << ".\n";
    out << "           START " << tbl.file_logical << " KEY >= " << key_fld.cobol_name << "\n";
    out << "               INVALID KEY\n";
    out << "                   EXIT PARAGRAPH\n";
    out << "           END-START.\n";
    out << "           PERFORM VUL-PAGINA-VOORUIT.\n\n";

    out << "       LAAD-VOLGENDE-PAGINA.\n";
    out << "           IF WS-AANTAL-OP-PAGINA < 12\n";
    out << "               EXIT PARAGRAPH\n";
    out << "           END-IF.\n";
    out << "           MOVE TBL-" << key_fld.cobol_name << "(WS-AANTAL-OP-PAGINA) TO " << key_fld.cobol_name << ".\n";
    out << "           START " << tbl.file_logical << " KEY > " << key_fld.cobol_name << "\n";
    out << "               INVALID KEY\n";
    out << "                   EXIT PARAGRAPH\n";
    out << "           END-START.\n";
    out << "           MOVE 1 TO WS-SEL-RIJ.\n";
    out << "           PERFORM VUL-PAGINA-VOORUIT.\n\n";

    out << "       LAAD-VORIGE-PAGINA.\n";
    out << "           IF WS-AANTAL-OP-PAGINA = 0\n";
    out << "               EXIT PARAGRAPH\n";
    out << "           END-IF.\n";
    out << "           MOVE TBL-" << key_fld.cobol_name << "(1) TO " << key_fld.cobol_name << ".\n";
    out << "           START " << tbl.file_logical << " KEY < " << key_fld.cobol_name << "\n";
    out << "               INVALID KEY\n";
    out << "                   EXIT PARAGRAPH\n";
    out << "           END-START.\n";
    out << "           MOVE 0 TO WS-EOF.\n";
    out << "           MOVE 0 TO WS-I.\n";
    out << "           PERFORM UNTIL WS-EOF = 1 OR WS-I >= 12\n";
    out << "               READ " << tbl.file_logical << " PREVIOUS RECORD\n";
    out << "                   AT END MOVE 1 TO WS-EOF\n";
    out << "                   NOT AT END ADD 1 TO WS-I\n";
    out << "               END-READ\n";
    out << "           END-PERFORM.\n";
    out << "           IF WS-I > 0\n";
    out << "               START " << tbl.file_logical << " KEY >= " << key_fld.cobol_name << "\n";
    out << "                   INVALID KEY EXIT PARAGRAPH\n";
    out << "               END-START\n";
    out << "               MOVE 1 TO WS-SEL-RIJ\n";
    out << "               PERFORM VUL-PAGINA-VOORUIT\n";
    out << "           END-IF.\n\n";

    out << "       VUL-PAGINA-VOORUIT.\n";
    for (const auto &f : tbl.fields) {
        out << "           INITIALIZE TBL-" << f.cobol_name << ".\n";
    }
    out << "           MOVE 0 TO WS-AANTAL-OP-PAGINA.\n";
    out << "           MOVE 0 TO WS-EOF.\n";
    out << "           PERFORM UNTIL WS-EOF = 1 OR WS-AANTAL-OP-PAGINA >= 12\n";
    out << "               READ " << tbl.file_logical << " NEXT RECORD\n";
    out << "                   AT END\n";
    out << "                       MOVE 1 TO WS-EOF\n";
    out << "                   NOT AT END\n";
    out << "                       ADD 1 TO WS-AANTAL-OP-PAGINA\n";
    for (const auto &f : tbl.fields) {
        out << "                       MOVE " << f.cobol_name << " TO TBL-" << f.cobol_name << "(WS-AANTAL-OP-PAGINA)\n";
    }
    out << "               END-READ\n";
    out << "           END-PERFORM.\n\n";

    out << "       ACTIE-TOEVOEGEN.\n";
    out << "           MOVE \"TOEVOEGEN\" TO WS-MODUS.\n";
    out << "           MOVE SPACES TO WS-MELDING.\n";
    for (const auto &f : tbl.fields) {
        out << "           INITIALIZE DET-" << f.cobol_name << ".\n";
    }
    out << "           MOVE 0 TO WS-DETAIL-STOP.\n";
    out << "           MOVE 0 TO WS-HERLAAD-NODIG.\n";
    out << "           PERFORM UNTIL WS-DETAIL-STOP = 1\n";
    out << "               DISPLAY DETAIL-SCHERM\n";
    out << "               ACCEPT DETAIL-SCHERM\n";
    out << "               IF KEY-ESC\n";
    out << "                   MOVE \"Toevoegen geannuleerd.\" TO WS-MELDING\n";
    out << "                   MOVE 1 TO WS-DETAIL-STOP\n";
    out << "               ELSE\n";
    for (const auto &f : tbl.fields) {
        out << "                   MOVE DET-" << f.cobol_name << " TO " << f.cobol_name << "\n";
    }
    out << "                   WRITE " << tbl.record_name << "\n";
    out << "                       INVALID KEY\n";
    out << "                           MOVE \"Fout: Sleutel bestaat al!\" TO WS-MELDING\n";
    out << "                       NOT INVALID KEY\n";
    out << "                           MOVE \"Record succesvol toegevoegd.\" TO WS-MELDING\n";
    out << "                           MOVE 1 TO WS-DETAIL-STOP\n";
    out << "                           MOVE 1 TO WS-HERLAAD-NODIG\n";
    out << "                   END-WRITE\n";
    out << "               END-IF\n";
    out << "           END-PERFORM.\n";
    out << "           IF WS-HERLAAD-NODIG = 1\n";
    out << "               PERFORM LAAD-EERSTE-PAGINA\n";
    out << "           END-IF.\n\n";

    out << "       ACTIE-WIJZIGEN.\n";
    out << "           MOVE \"WIJZIGEN\" TO WS-MODUS.\n";
    out << "           MOVE SPACES TO WS-MELDING.\n";
    for (const auto &f : tbl.fields) {
        out << "           MOVE TBL-" << f.cobol_name << "(WS-SEL-RIJ) TO DET-" << f.cobol_name << ".\n";
    }
    out << "           MOVE 0 TO WS-DETAIL-STOP.\n";
    out << "           MOVE 0 TO WS-HERLAAD-NODIG.\n";
    out << "           PERFORM UNTIL WS-DETAIL-STOP = 1\n";
    out << "               DISPLAY DETAIL-SCHERM\n";
    out << "               ACCEPT DETAIL-SCHERM\n";
    out << "               IF KEY-ESC\n";
    out << "                   MOVE \"Wijzigen geannuleerd.\" TO WS-MELDING\n";
    out << "                   MOVE 1 TO WS-DETAIL-STOP\n";
    out << "               ELSE\n";
    for (const auto &f : tbl.fields) {
        out << "                   MOVE DET-" << f.cobol_name << " TO " << f.cobol_name << "\n";
    }
    out << "                   REWRITE " << tbl.record_name << "\n";
    out << "                       INVALID KEY\n";
    out << "                           MOVE \"Fout: Record niet gevonden.\" TO WS-MELDING\n";
    out << "                       NOT INVALID KEY\n";
    out << "                           MOVE \"Record succesvol gewijzigd.\" TO WS-MELDING\n";
    out << "                           MOVE 1 TO WS-DETAIL-STOP\n";
    out << "                           MOVE 1 TO WS-HERLAAD-NODIG\n";
    out << "                   END-REWRITE\n";
    out << "               END-IF\n";
    out << "           END-PERFORM.\n";
    out << "           IF WS-HERLAAD-NODIG = 1\n";
    out << "               PERFORM LAAD-EERSTE-PAGINA\n";
    out << "           END-IF.\n\n";

    out << "       ACTIE-VERWIJDEREN.\n";
    for (const auto &f : tbl.fields) {
        out << "           MOVE TBL-" << f.cobol_name << "(WS-SEL-RIJ) TO DET-" << f.cobol_name << ".\n";
    }
    out << "           MOVE \"N\" TO WS-BEVESTIG.\n";
    out << "           MOVE 0 TO WS-HERLAAD-NODIG.\n";
    out << "           DISPLAY VERWIJDER-SCHERM.\n";
    out << "           ACCEPT VERWIJDER-SCHERM.\n";
    out << "           IF NOT KEY-ESC AND (WS-BEVESTIG = \"J\" OR WS-BEVESTIG = \"j\")\n";
    out << "               MOVE DET-" << key_fld.cobol_name << " TO " << key_fld.cobol_name << "\n";
    out << "               DELETE " << tbl.file_logical << " RECORD\n";
    out << "                   INVALID KEY\n";
    out << "                       MOVE \"Fout bij verwijderen van record.\" TO WS-MELDING\n";
    out << "                   NOT INVALID KEY\n";
    out << "                       MOVE \"Record verwijderd.\" TO WS-MELDING\n";
    out << "                       MOVE 1 TO WS-HERLAAD-NODIG\n";
    out << "               END-DELETE\n";
    out << "           ELSE\n";
    out << "               MOVE \"Verwijderen geannuleerd.\" TO WS-MELDING\n";
    out << "           END-IF.\n";
    out << "           IF WS-HERLAAD-NODIG = 1\n";
    out << "               PERFORM LAAD-EERSTE-PAGINA\n";
    out << "           END-IF.\n\n";

    out << "       UPDATE-SELECTIE-VLAG.\n";
    out << "           PERFORM VARYING WS-I FROM 1 BY 1 UNTIL WS-I > 12\n";
    out << "               IF WS-I = WS-SEL-RIJ AND WS-AANTAL-OP-PAGINA > 0\n";
    out << "                   MOVE 1 TO TBL-SEL(WS-I)\n";
    out << "               ELSE\n";
    out << "                   MOVE 0 TO TBL-SEL(WS-I)\n";
    out << "               END-IF\n";
    out << "           END-PERFORM.\n";
}

int main(int argc, char **argv) {
    TableDef tbl;
    std::string out_file;

    std::cout << "=== LinCob CRUD Scherm & Programma Generator ===\n\n";

    if (argc > 1) {
        std::string cpy_file = argv[1];
        if (!parse_copybook(cpy_file, tbl)) {
            std::cerr << "Fout: Kan geen 01/05 recordvelden lezen uit '" << cpy_file << "'.\n";
            return 1;
        }
        std::cout << "Record '" << tbl.record_name << "' ingelezen met " << tbl.fields.size() << " velden.\n";
        std::cout << "Naam entiteit (bijv. KLANT): ";
        std::getline(std::cin, tbl.entity_name);
        if (tbl.entity_name.empty()) tbl.entity_name = "DATA";
    } else {
        std::cout << "Naam entiteit (bijv. KLANT): ";
        std::getline(std::cin, tbl.entity_name);
        if (tbl.entity_name.empty()) tbl.entity_name = "KLANT";

        tbl.record_name = to_upper(tbl.entity_name) + "-REC";
        int count = 0;
        std::cout << "Aantal velden in de tabelstructuur: ";
        std::cin >> count;
        std::cin.ignore();

        for (int i = 0; i < count; ++i) {
            FieldDef f;
            std::cout << "\nVeld #" << (i + 1) << (i == 0 ? " (Primary Key)" : "") << ":\n";
            std::cout << "  COBOL veldnaam (bijv. " << to_upper(tbl.entity_name) << "-ID): ";
            std::getline(std::cin, f.cobol_name);
            f.cobol_name = to_upper(f.cobol_name);

            std::cout << "  Scherm-label (bijv. Klantnummer): ";
            std::getline(std::cin, f.label);
            if (f.label.empty()) f.label = make_nice_label(f.cobol_name);

            std::cout << "  PIC patroon (bijv. 9(4) of X(25)): ";
            std::getline(std::cin, f.pic);
            f.pic = to_upper(f.pic);

            f.length = calc_pic_disp_len(f.pic, f.is_num, f.scale);
            f.is_key = (i == 0);
            tbl.fields.push_back(f);
        }
    }

    std::string ent_upper = to_upper(tbl.entity_name);
    std::string ent_lower = tbl.entity_name;
    std::transform(ent_lower.begin(), ent_lower.end(), ent_lower.begin(), [](unsigned char c) { return std::tolower(c); });

    tbl.file_logical = ent_upper + "-FILE";
    tbl.file_physical = ent_lower + ".dat";
    out_file = ent_lower + "_crud.cob";

    generate_crud_program(out_file, tbl);
    std::cout << "\nKlaar! Volledig CRUD-programma gegenereerd: " << out_file << "\n";
    std::cout << "Compileer met: ./lincob " << out_file << "\n";
    return 0;
}
