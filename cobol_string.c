#include "cobol_string.h"
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <time.h>
#include <sys/time.h>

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

const char* cob_substr_read(const char *src, int max_len, long long start, long long len) {
    static char ring_buf[8][512];
    static int ring_idx = 0;
    char *buf = ring_buf[ring_idx];
    ring_idx = (ring_idx + 1) & 7;

    int s = (int)start - 1;
    if (s < 0) s = 0;
    if (s >= max_len) { buf[0] = '\0'; return buf; }

    int avail = max_len - s;
    int copy_len = (len < 0 || len > avail) ? avail : (int)len;
    if (copy_len > 511) copy_len = 511;

    int src_actual = (int)strlen(src);
    for (int i = 0; i < copy_len; i++) {
        buf[i] = (s + i < src_actual) ? src[s + i] : ' ';
    }
    buf[copy_len] = '\0';
    return buf;
}

void cob_substr_write(char *dest, int max_len, long long start, long long len, const char *val) {
    int s = (int)start - 1;
    if (s < 0 || s >= max_len) return;

    int cur_len = (int)strlen(dest);
    while (cur_len < s) {
        dest[cur_len++] = ' ';
    }

    int avail = max_len - s;
    int write_len = (len < 0 || len > avail) ? avail : (int)len;
    int val_len = (int)strlen(val);

    for (int i = 0; i < write_len; i++) {
        dest[s + i] = (i < val_len) ? val[i] : ' ';
    }
    if (s + write_len > cur_len) {
        dest[s + write_len] = '\0';
    }
}

const char* cob_func_current_date(void) {
    static char buf[128];
    struct timeval tv;
    gettimeofday(&tv, NULL);
    struct tm *tm_info = localtime(&tv.tv_sec);
    snprintf(buf, sizeof(buf), "%04d%02d%02d%02d%02d%02d%02d+0000",
             tm_info->tm_year + 1900, tm_info->tm_mon + 1, tm_info->tm_mday,
             tm_info->tm_hour, tm_info->tm_min, tm_info->tm_sec,
             (int)(tv.tv_usec / 10000));
    return buf;
}

const char* cob_func_upper_case(const char *src) {
    static char ring[8][512];
    static int idx = 0;
    char *buf = ring[idx];
    idx = (idx + 1) & 7;

    int i = 0;
    for (; src[i] != '\0' && i < 511; i++) {
        buf[i] = (char)toupper((unsigned char)src[i]);
    }
    buf[i] = '\0';
    return buf;
}

const char* cob_func_lower_case(const char *src) {
    static char ring[8][512];
    static int idx = 0;
    char *buf = ring[idx];
    idx = (idx + 1) & 7;

    int i = 0;
    for (; src[i] != '\0' && i < 511; i++) {
        buf[i] = (char)tolower((unsigned char)src[i]);
    }
    buf[i] = '\0';
    return buf;
}

const char* cob_func_trim(const char *src) {
    static char ring[8][512];
    static int idx = 0;
    char *buf = ring[idx];
    idx = (idx + 1) & 7;

    while (*src == ' ') src++;
    size_t len = strlen(src);
    while (len > 0 && src[len - 1] == ' ') len--;
    if (len > 511) len = 511;

    memcpy(buf, src, len);
    buf[len] = '\0';
    return buf;
}

long long cob_func_numval(const char *src, int target_scale) {
    while (*src == ' ') src++;
    char tmp[128];
    strncpy(tmp, src, sizeof(tmp) - 1);
    tmp[sizeof(tmp) - 1] = '\0';

    for (char *p = tmp; *p; p++) {
        if (*p == ',') *p = '.';
    }

    char *dot = strchr(tmp, '.');
    long long whole = 0, frac = 0;
    int frac_digits = 0;

    if (dot) {
        *dot = '\0';
        whole = atoll(tmp);
        char *fpart = dot + 1;
        while (fpart[frac_digits] >= '0' && fpart[frac_digits] <= '9') {
            frac_digits++;
        }
        fpart[frac_digits] = '\0';
        if (frac_digits > target_scale) {
            fpart[target_scale] = '\0';
            frac_digits = target_scale;
        }
        frac = atoll(fpart);
    } else {
        whole = atoll(tmp);
    }

    long long mult = 1;
    for (int i = 0; i < target_scale; i++) mult *= 10;
    while (frac_digits < target_scale) {
        frac *= 10;
        frac_digits++;
    }

    long long sign = (tmp[0] == '-') ? -1 : 1;
    return sign * (llabs(whole) * mult + frac);
}

void rename_crud(char *out_file) {
    char clean[64];
    int i = 0;
    while (i < 30 && out_file[i] != '\0' && out_file[i] != ' ') {
        clean[i] = out_file[i];
        i++;
    }
    clean[i] = '\0';
    if (clean[0] != '\0') {
        rename("CRUD_GEN.TMP", clean);
    }
}