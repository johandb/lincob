#ifndef COBOL_SCREEN_H
#define COBOL_SCREEN_H

typedef enum {
    SCR_LABEL,
    SCR_INPUT_STR,
    SCR_INPUT_NUM,
    SCR_OUTPUT_STR,
    SCR_OUTPUT_NUM,
    SCR_BOX,
    SCR_HLINE
} ScreenFieldType;

typedef struct {
    ScreenFieldType type;
    int line;
    int col;
    int len;            /* Breedte bij SCR_BOX, veldlengte bij input/output */
    int height;         /* Hoogte bij SCR_BOX (anders 0) */
    int scale;
    int fg;             /* Voorgrondkleur (-1 = standaard, 0..7 = COBOL kleur) */
    int bg;             /* Achtergrondkleur (-1 = standaard, 0..7 = COBOL kleur) */
    int reverse;        /* 1 = vast REVERSE-VIDEO */
    long long *rev_ptr; /* Dynamische vlag uit COBOL (0 = normaal, 1 = reverse) */
    const char *label_text;
    char *str_ptr;
    long long *num_ptr;
} ScreenField;

extern long long ws_crt_status;

void cob_screen_display(ScreenField *fields, int count, int blank_screen);
void cob_screen_accept(ScreenField *fields, int count);
void cob_screen_close(void);

#endif
