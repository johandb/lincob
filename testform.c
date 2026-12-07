/* Gegenereerd uit COBOL programma: PRIJS-INVOER */
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stddef.h>
#include "cobol_btree.h"
#include "cobol_screen.h"

char ws_artikel[16] = "Toetsenbord";
long long ws_prijs = 4995LL;
long long ws_aantal = 2LL;
long long ws_totaal = 0LL;
long long ws_saldo = 0LL;
char ws_naam[21] = "Johan den Boer";
ScreenField scr_klant_scherm[] = {
    { SCR_BOX, 2, 3, 48, 10, 0, 6, -1, NULL, NULL, NULL },
    { SCR_LABEL, 3, 5, 0, 0, 0, 7, 4, "KLANTBEHEER SYSTEEM", NULL, NULL },
    { SCR_LABEL, 5, 5, 0, 0, 0, 3, -1, "Klantnaam :", NULL, NULL },
    { SCR_INPUT_STR, 5, 18, 20, 0, 0, 7, 1, NULL, ws_naam, NULL },
    { SCR_LABEL, 6, 5, 0, 0, 0, 3, -1, "Saldo     :", NULL, NULL },
    { SCR_INPUT_NUM, 6, 18, 8, 0, 2, 2, 1, NULL, NULL, &ws_saldo },
    { SCR_LABEL, 10, 5, 0, 0, 0, 6, -1, "[F3] Opslaan   [ESC] Sluiten", NULL, NULL },
};

ScreenField scr_prijs_scherm[] = {
    { SCR_LABEL, 4, 5, 0, 0, 0, -1, -1, "Prijs   :", NULL, NULL },
    { SCR_INPUT_NUM, 4, 16, 6, 0, 2, -1, -1, NULL, NULL, &ws_prijs },
    { SCR_LABEL, 5, 5, 0, 0, 0, -1, -1, "Aantal  :", NULL, NULL },
    { SCR_INPUT_NUM, 5, 16, 3, 0, 0, -1, -1, NULL, NULL, &ws_aantal },
    { SCR_LABEL, 7, 5, 0, 0, 0, -1, -1, "Totaal  :", NULL, NULL },
    { SCR_OUTPUT_NUM, 7, 16, 8, 0, 2, -1, -1, NULL, NULL, &ws_totaal },
};

void verwerk_invoer(void);

int main(void) {
    cob_screen_display(scr_klant_scherm, 7, 1);
    cob_screen_accept(scr_klant_scherm, 7);
    while (!(ws_crt_status == 2005LL)) {
        cob_screen_display(scr_prijs_scherm, 6, 1);
        cob_screen_accept(scr_prijs_scherm, 6);
        if (ws_crt_status == 0LL) {
            verwerk_invoer();
        }
        else if (ws_crt_status == 1003LL) {
            ws_totaal = ((ws_prijs * (ws_aantal * 100LL)) / 100LL);
            cob_screen_display(scr_prijs_scherm, 6, 1);
        }
        else if (ws_crt_status == 2005LL) {
            printf("%s\n", "Geannuleerd door gebruiker");
        }
        else {
            printf("%s\n", "Onbekende toets");
        }
    }
    cob_screen_close();
    exit(0);
        return 0;
}

void verwerk_invoer(void) {
    printf("%s\n", "Einde verwerk invoer");
}

