#include "cobol_string.h"
#include <string.h>

void cob_string_concat(char *dest, size_t dest_size, StringSourceItem *items, int count) {
    if (!dest || dest_size == 0) return;
    size_t pos = 0;
    dest[0] = '\0';

    for (int i = 0; i < count; i++) {
        const char *s = items[i].src;
        if (!s) continue;

        size_t copy_len = strlen(s);
        if (items[i].delim_type == DELIM_SPACE) {
            const char *sp = strchr(s, ' ');
            if (sp) copy_len = (size_t)(sp - s);
        } else if (items[i].delim_type == DELIM_LITERAL && items[i].delim_str) {
            const char *found = strstr(s, items[i].delim_str);
            if (found) copy_len = (size_t)(found - s);
        }

        for (size_t j = 0; j < copy_len && pos < dest_size - 1; j++) {
            dest[pos++] = s[j];
        }
    }
    dest[pos] = '\0';
}

void cob_unstring_split(const char *src, const char *delim, char **dests, size_t *dest_sizes, int count) {
    if (!src || !delim || count <= 0) return;
    size_t dlen = strlen(delim);
    const char *p = src;

    for (int i = 0; i < count; i++) {
        dests[i][0] = '\0';
    }

    for (int i = 0; i < count && *p != '\0'; i++) {
        const char *found = (dlen > 0) ? strstr(p, delim) : NULL;
        size_t part_len = found ? (size_t)(found - p) : strlen(p);

        if (part_len >= dest_sizes[i]) {
            part_len = dest_sizes[i] - 1;
        }
        memcpy(dests[i], p, part_len);
        dests[i][part_len] = '\0';

        if (!found) break;
        p = found + dlen;
    }
}
