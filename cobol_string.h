#ifndef COBOL_STRING_H
#define COBOL_STRING_H

#include <stddef.h>

typedef enum {
    DELIM_SIZE,
    DELIM_SPACE,
    DELIM_LITERAL
} StringDelimType;

typedef struct {
    const char *src;
    StringDelimType delim_type;
    const char *delim_str;
} StringSourceItem;


void cob_string_concat(char *dest, size_t dest_size, StringSourceItem *items, int count);
void cob_unstring_split(const char *src, const char *delim, char **dests, size_t *dest_sizes, int count);

/* Mode: 0 = ALL, 1 = LEADING, 2 = FIRST, 3 = CHARACTERS */
void cob_inspect_tallying(const char *str, long long *counter, int mode, const char *pattern);
void cob_inspect_replacing(char *str, size_t buf_size, int mode, const char *from_str, const char *to_str);

const char* cob_substr_read(const char *src, int max_len, long long start, long long len);
void cob_substr_write(char *dest, int max_len, long long start, long long len, const char *val);

#endif
