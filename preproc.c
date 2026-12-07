#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Zet tabs om naar spaties zodat kolomposities altijd kloppen */
void expand_tabs(const char *src, char *dest, int max_len) {
    int col = 0;
    for (int i = 0; src[i] != '\0' && src[i] != '\n' && src[i] != '\r'; i++) {
        if (src[i] == '\t') {
            int spaces = 8 - (col % 8);
            for (int s = 0; s < spaces && col < max_len - 1; s++) {
                dest[col++] = ' ';
            }
        } else {
            if (col < max_len - 1) {
                dest[col++] = src[i];
            }
        }
    }
    dest[col] = '\0';
}

/* Maakt een COBOL-85 bestand klaar voor Flex */
FILE* preprocess_cobol(const char *input_filename) {
    FILE *in = fopen(input_filename, "r");
    if (!in) {
        perror("Kan invoerbestand niet openen");
        return NULL;
    }

    /* Gebruik een tijdelijk bestand dat automatisch wordt gewist na sluiten */
    FILE *temp = tmpfile();
    if (!temp) {
        perror("Kan tijdelijk bestand niet maken");
        fclose(in);
        return NULL;
    }

    char raw_line[1024];
    char line[256];

    while (fgets(raw_line, sizeof(raw_line), in)) {
        expand_tabs(raw_line, line, sizeof(line));
        int len = strlen(line);

        /* Regels korter dan 7 tekens bevatten geen code */
        if (len < 7) {
            fputc('\n', temp);
            continue;
        }

        /* Kolom 7 (index 6) controleren op commentaar of debug */
        char indicator = line[6];
        if (indicator == '*' || indicator == '/' || indicator == 'D' || indicator == 'd') {
            fputc('\n', temp); /* Behoud lege regel zodat regelnummers in foutmeldingen kloppen */
            continue;
        }

        /* Alles na kolom 120 (index 120) afkappen */
        if (len > 120) {
            line[120] = '\0';
        }

        /* Schrijf alleen kolom 8 t/m 80 (vanaf index 7) naar het tijdelijke bestand */
        fprintf(temp, "%s\n", &line[7]);
    }

    fclose(in);
    rewind(temp); /* Zet leeswijzer terug naar het begin voor Flex */
    return temp;
}

