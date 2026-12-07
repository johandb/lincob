/* Gegenereerd uit COBOL programma: KLANT-BEHEER */
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stddef.h>
#include "cobol_btree.h"
#include "cobol_screen.h"

CobolBTreeFile bt_klant_bestand;
struct {
    long long fd_klant_id;
    char fd_klant_naam[21];
    long long fd_klant_saldo;
} fd_klant_record;
char ws_file_status[3] = "00";
char ws_melding[41] = "Voer ID in en kies een actie";
struct {
    long long ws_klant_id;
    char ws_klant_naam[21];
    long long ws_klant_saldo;
} ws_klant = { 1001LL, "", 0LL };
ScreenField scr_hoofd_scherm[] = {
    { SCR_BOX, 2, 3, 54, 12, 0, 6, -1, NULL, NULL, NULL },
    { SCR_LABEL, 3, 5, 0, 0, 0, 7, 4, "KLANTBEHEER (B-TREE + NCURSES)", NULL, NULL },
    { SCR_LABEL, 5, 5, 0, 0, 0, 3, -1, "Klant ID :", NULL, NULL },
    { SCR_INPUT_NUM, 5, 17, 4, 0, 0, 7, 1, NULL, NULL, &ws_klant.ws_klant_id },
    { SCR_LABEL, 6, 5, 0, 0, 0, 3, -1, "Naam     :", NULL, NULL },
    { SCR_INPUT_STR, 6, 17, 20, 0, 0, 7, 1, NULL, ws_klant.ws_klant_naam, NULL },
    { SCR_LABEL, 7, 5, 0, 0, 0, 3, -1, "Saldo    :", NULL, NULL },
    { SCR_INPUT_NUM, 7, 17, 7, 0, 2, 2, 1, NULL, NULL, &ws_klant.ws_klant_saldo },
    { SCR_OUTPUT_STR, 9, 5, 40, 0, 0, 6, -1, NULL, ws_melding, NULL },
    { SCR_LABEL, 11, 5, 0, 0, 0, 3, -1, "[F2] Zoek [F3] Nieuw [F4] Wijzig [F5] Wis [ESC] Stop", NULL, NULL },
};

void zoek_klant(void);
void nieuwe_klant(void);
void wijzig_klant(void);
void verwijder_klant(void);

int main(void) {
    cob_bt_open(&bt_klant_bestand, "klanten.dat", "r+", offsetof(typeof(fd_klant_record), fd_klant_id), sizeof(fd_klant_record.fd_klant_id), sizeof(fd_klant_record), 1, ws_file_status);
    while (!(ws_crt_status == 2005LL)) {
        cob_screen_display(scr_hoofd_scherm, 10, 1);
        cob_screen_accept(scr_hoofd_scherm, 10);
        if (ws_crt_status == 1002LL) {
            zoek_klant();
        }
        else if (ws_crt_status == 1003LL) {
            nieuwe_klant();
        }
        else if (ws_crt_status == 1004LL) {
            wijzig_klant();
        }
        else if (ws_crt_status == 1005LL) {
            verwijder_klant();
        }
    }
    cob_bt_close(&bt_klant_bestand);
    cob_screen_close();
    exit(0);
                    return 0;
}

void zoek_klant(void) {
    fd_klant_record.fd_klant_id = ws_klant.ws_klant_id;
    cob_bt_read_random(&bt_klant_bestand, (char *)&fd_klant_record);
    if (memcmp(ws_file_status, "23", 2) == 0) {
        snprintf(ws_melding, sizeof(ws_melding), "%s", "Klant niet gevonden!");
    } else {
        memcpy(&ws_klant, &fd_klant_record, sizeof(ws_klant) < sizeof(fd_klant_record) ? sizeof(ws_klant) : sizeof(fd_klant_record));
        snprintf(ws_melding, sizeof(ws_melding), "%s", "Klant geladen.");
    }
}

void nieuwe_klant(void) {
    memcpy(&fd_klant_record, &ws_klant, sizeof(fd_klant_record) < sizeof(ws_klant) ? sizeof(fd_klant_record) : sizeof(ws_klant));
    cob_bt_write(&bt_klant_bestand, (const char *)&fd_klant_record);
    if (memcmp(ws_file_status, "22", 2) == 0) {
        snprintf(ws_melding, sizeof(ws_melding), "%s", "Fout: Klant ID bestaat al!");
    } else {
        snprintf(ws_melding, sizeof(ws_melding), "%s", "Nieuwe klant opgeslagen.");
    }
}

void wijzig_klant(void) {
    memcpy(&fd_klant_record, &ws_klant, sizeof(fd_klant_record) < sizeof(ws_klant) ? sizeof(fd_klant_record) : sizeof(ws_klant));
    cob_bt_rewrite(&bt_klant_bestand, (const char *)&fd_klant_record);
    if (memcmp(ws_file_status, "23", 2) == 0) {
        snprintf(ws_melding, sizeof(ws_melding), "%s", "Fout: Kan niet wijzigen (onbekend ID).");
    } else {
        snprintf(ws_melding, sizeof(ws_melding), "%s", "Klantgegevens bijgewerkt.");
    }
}

void verwijder_klant(void) {
    fd_klant_record.fd_klant_id = ws_klant.ws_klant_id;
    cob_bt_delete(&bt_klant_bestand, (const char *)&fd_klant_record);
    if (memcmp(ws_file_status, "23", 2) == 0) {
        snprintf(ws_melding, sizeof(ws_melding), "%s", "Fout: Klant niet gevonden.");
    } else {
        snprintf(ws_melding, sizeof(ws_melding), "%s", "Klant verwijderd.");
    }
}

