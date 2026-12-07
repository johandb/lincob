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

#endif
