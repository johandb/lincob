#include "cobol_string.h"
#include <string.h>
#include <stdio.h>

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

void cob_inspect_tallying(const char *str, long long *counter, int mode, const char *pattern) {
    if (!str || !counter) return;
    size_t slen = strlen(str);

    if (mode == 3) { /* CHARACTERS */
        *counter += (long long)slen;
        return;
    }

    if (!pattern || pattern[0] == '\0') return;
    size_t plen = strlen(pattern);
    if (plen > slen) return;

    size_t i = 0;
    while (i + plen <= slen) {
        if (strncmp(str + i, pattern, plen) == 0) {
            (*counter)++;
            if (mode == 2) break; /* FIRST: stop na eerste match */
            i += plen;
        } else {
            if (mode == 1) break; /* LEADING: stop zodra eerste niet-match optreedt */
            i++;
        }
    }
}

void cob_inspect_replacing(char *str, size_t buf_size, int mode, const char *from_str, const char *to_str) {
    if (!str || !from_str || !to_str || from_str[0] == '\0' || buf_size == 0) return;
    size_t slen = strlen(str);
    size_t flen = strlen(from_str);
    size_t tlen = strlen(to_str);
    if (flen > slen) return;

    char temp[1024];
    size_t out_idx = 0;
    size_t i = 0;
    int replaced_any = 0;

    while (i < slen && out_idx < sizeof(temp) - 1) {
        if ((!replaced_any || mode != 2) && i + flen <= slen && strncmp(str + i, from_str, flen) == 0) {
            for (size_t k = 0; k < tlen && out_idx < sizeof(temp) - 1; k++) {
                temp[out_idx++] = to_str[k];
            }
            i += flen;
            replaced_any = 1;
        } else {
            if (mode == 1 && !replaced_any) {
                /* LEADING: zodra het eerste teken niet matcht, kopieer de rest ongewijzigd */
                while (i < slen && out_idx < sizeof(temp) - 1) {
                    temp[out_idx++] = str[i++];
                }
                break;
            }
            if (mode == 1 && replaced_any) {
                /* LEADING: reeks voorlopers is voorbij, kopieer de rest ongewijzigd */
                while (i < slen && out_idx < sizeof(temp) - 1) {
                    temp[out_idx++] = str[i++];
                }
                break;
            }
            temp[out_idx++] = str[i++];
        }
    }
    temp[out_idx] = '\0';
    snprintf(str, buf_size, "%s", temp);
}
