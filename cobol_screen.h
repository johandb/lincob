#ifndef COBOL_SCREEN_H
#define COBOL_SCREEN_H

typedef enum {
    SCR_LABEL,
    SCR_INPUT_STR,
    SCR_INPUT_NUM
} ScreenFieldType;

typedef struct {
    ScreenFieldType type;
    int line;
    int col;
    int len;
    int scale;
    const char *label_text;
    char *str_ptr;
    long long *num_ptr;
} ScreenField;

extern long long ws_crt_status;

void cob_screen_display(ScreenField *fields, int count, int blank_screen);
void cob_screen_accept(ScreenField *fields, int count);
void cob_screen_close(void);

#endif
