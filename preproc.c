#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include <ctype.h>

#define MAX_REPLACE_PAIRS 16

typedef struct
{
    char old_str[128];
    char new_str[128];
} ReplacePair;

/* Zet tabs om naar spaties zodat kolomposities altijd kloppen */
void expand_tabs(const char *src, char *dest, int max_len)
{
    int col = 0;
    for (int i = 0; src[i] != '\0' && src[i] != '\n' && src[i] != '\r'; i++)
    {
        if (src[i] == '\t')
        {
            int spaces = 8 - (col % 8);
            for (int s = 0; s < spaces && col < max_len - 1; s++)
            {
                dest[col++] = ' ';
            }
        }
        else
        {
            if (col < max_len - 1)
            {
                dest[col++] = src[i];
            }
        }
    }
    dest[col] = '\0';
}

/* Controleert of een COBOL-statement een afsluitende punt heeft buiten quotes */
static int has_terminating_dot(const char *str)
{
    char in_quote = 0;
    for (const char *p = str; *p != '\0'; p++)
    {
        if (in_quote)
        {
            if (*p == in_quote)
                in_quote = 0;
        }
        else
        {
            if (*p == '"' || *p == '\'')
            {
                in_quote = *p;
            }
            else if (*p == '.')
            {
                return 1;
            }
        }
    }
    return 0;
}

/* Veilige string-vervanging op buffer */
static void apply_single_replace(char *target, size_t max_len, const char *old_sub, const char *new_sub)
{
    if (!old_sub || old_sub[0] == '\0')
        return;
    char result[1024] = {0};
    const char *p = target;
    size_t old_len = strlen(old_sub);
    size_t new_len = strlen(new_sub);

    while (*p)
    {
        const char *match = strstr(p, old_sub);
        if (!match)
        {
            strncat(result, p, sizeof(result) - strlen(result) - 1);
            break;
        }
        size_t chunk = (size_t)(match - p);
        if (strlen(result) + chunk + new_len >= sizeof(result) - 1)
            break;
        strncat(result, p, chunk);
        strcat(result, new_sub);
        p = match + old_len;
    }
    strncpy(target, result, max_len - 1);
    target[max_len - 1] = '\0';
}

/* Past alle actieve REPLACING-paren toe op één regel */
static void apply_all_replacements(char *target, size_t max_len, const ReplacePair *pairs, int pair_count)
{
    for (int i = 0; i < pair_count; i++)
    {
        apply_single_replace(target, max_len, pairs[i].old_str, pairs[i].new_str);
    }
}

/* Hulpfunctie om een bestand te testen (met of zonder .cpy / .CPY extensie) */
static FILE* try_open_with_ext(const char *base_path, char *resolved_path, size_t res_size) {
    FILE *fp = fopen(base_path, "r");
    if (fp) {
        snprintf(resolved_path, res_size, "%s", base_path);
        return fp;
    }

    if (strchr(base_path, '.') == NULL) {
        char path[512];
        snprintf(path, sizeof(path), "%s.cpy", base_path);
        if ((fp = fopen(path, "r")) != NULL) {
            snprintf(resolved_path, res_size, "%s", path);
            return fp;
        }
        snprintf(path, sizeof(path), "%s.CPY", base_path);
        if ((fp = fopen(path, "r")) != NULL) {
            snprintf(resolved_path, res_size, "%s", path);
            return fp;
        }
    }
    return NULL;
}

/* Zoekt het bestand in parent-map, COBOL_CPY_PATH en fallback-mappen */
static FILE* open_copybook(const char *parent_file, const char *cpy_name, char *resolved_path, size_t res_size) {
    FILE *fp = NULL;
    char path[512];

    /* 1. Direct pad of huidige map */
    if ((fp = try_open_with_ext(cpy_name, resolved_path, res_size)) != NULL) {
        return fp;
    }

    /* 2. Dezelfde map als het aanroepende bestand */
    const char *slash = strrchr(parent_file, '/');
    if (!slash) slash = strrchr(parent_file, '\\');
    if (slash) {
        size_t dir_len = (size_t)(slash - parent_file + 1);
        if (dir_len + strlen(cpy_name) + 5 < sizeof(path)) {
            strncpy(path, parent_file, dir_len);
            path[dir_len] = '\0';
            strcat(path, cpy_name);
            if ((fp = try_open_with_ext(path, resolved_path, res_size)) != NULL) {
                return fp;
            }
        }
    }

    /* 3. Zoekpaden uit COBOL_CPY_PATH (ingesloten via -I in ./cobolc) */
    const char *env_paths = getenv("COBOL_CPY_PATH");
    if (env_paths && env_paths[0] != '\0') {
        char paths_copy[1024];
        strncpy(paths_copy, env_paths, sizeof(paths_copy) - 1);
        paths_copy[sizeof(paths_copy) - 1] = '\0';

        char *dir = strtok(paths_copy, ":");
        while (dir != NULL) {
            snprintf(path, sizeof(path), "%s/%s", dir, cpy_name);
            if ((fp = try_open_with_ext(path, resolved_path, res_size)) != NULL) {
                return fp;
            }
            dir = strtok(NULL, ":");
        }
    }

    /* 4. Fallback als cobolc-bin direct (zonder bash-script) wordt aangeroepen */
    const char *fallback_dirs[] = { "cpy", "copybooks" };
    for (int d = 0; d < 2; d++) {
        snprintf(path, sizeof(path), "%s/%s", fallback_dirs[d], cpy_name);
        if ((fp = try_open_with_ext(path, resolved_path, res_size)) != NULL) {
            return fp;
        }
    }

    return NULL;
}

/* Parseert een volledig (eventueel meerregelig) COPY-statement inclusief REPLACING */
static int parse_full_copy_stmt(const char *stmt, char *cpy_name, ReplacePair *pairs, int *pair_count)
{
    *pair_count = 0;
    const char *p = stmt;
    while (isspace((unsigned char)*p))
        p++;

    if (strncasecmp(p, "COPY", 4) != 0 || !isspace((unsigned char)p[4]))
    {
        return 0;
    }

    p += 4;
    while (isspace((unsigned char)*p))
        p++;

    int i = 0;
    if (*p == '"' || *p == '\'')
    {
        char quote = *p++;
        while (*p && *p != quote && i < 254)
        {
            cpy_name[i++] = *p++;
        }
        if (*p == quote)
            p++;
    }
    else
    {
        while (*p && !isspace((unsigned char)*p) && *p != '.' && i < 254)
        {
            cpy_name[i++] = *p++;
        }
    }
    cpy_name[i] = '\0';
    if (i == 0)
        return 0;

    while (isspace((unsigned char)*p))
        p++;
    if (strncasecmp(p, "REPLACING", 9) == 0 && isspace((unsigned char)p[9]))
    {
        p += 9;
        while (*p && *pair_count < MAX_REPLACE_PAIRS)
        {
            const char *o1 = strstr(p, "==");
            if (!o1)
                break;
            const char *o2 = strstr(o1 + 2, "==");
            if (!o2)
                break;

            const char *after_o2 = o2 + 2;
            while (isspace((unsigned char)*after_o2))
                after_o2++;
            if (strncasecmp(after_o2, "BY", 2) != 0 || !isspace((unsigned char)after_o2[2]))
                break;

            const char *n1 = strstr(after_o2 + 2, "==");
            if (!n1)
                break;
            const char *n2 = strstr(n1 + 2, "==");
            if (!n2)
                break;

            size_t olen = (size_t)(o2 - (o1 + 2));
            size_t nlen = (size_t)(n2 - (n1 + 2));
            if (olen < 127 && nlen < 127)
            {
                strncpy(pairs[*pair_count].old_str, o1 + 2, olen);
                pairs[*pair_count].old_str[olen] = '\0';
                strncpy(pairs[*pair_count].new_str, n1 + 2, nlen);
                pairs[*pair_count].new_str[nlen] = '\0';
                (*pair_count)++;
            }
            p = n2 + 2;
        }
    }

    return 1;
}

/* Verwerkt een COBOL- of copybook-bestand en schrijft de schone code naar temp */
static int process_file_into_temp(const char *filename, FILE *temp, int depth,
                                  const ReplacePair *active_pairs, int active_count)
{
    if (depth > 16)
    {
        fprintf(stderr, "Fout: Te diep geneste COPY-bestanden (max 16) bij '%s'\n", filename);
        return 0;
    }

    FILE *in = fopen(filename, "r");
    if (!in)
    {
        fprintf(stderr, "Fout: Kan bestand '%s' niet openen\n", filename);
        return 0;
    }

    char raw_line[1024];
    char line[512];
    char copy_buf[2048] = {0};
    int collecting_copy = 0;

    while (fgets(raw_line, sizeof(raw_line), in))
    {
        expand_tabs(raw_line, line, sizeof(line));
        int len = (int)strlen(line);

        if (len < 7)
        {
            fputc('\n', temp);
            continue;
        }

        char indicator = line[6];
        if (indicator == '*' || indicator == '/' || indicator == 'D' || indicator == 'd')
        {
            fputc('\n', temp);
            continue;
        }

        if (len > 120)
        {
            line[120] = '\0';
        }

        /* Pas actieve REPLACING van een bovenliggend bestand toe */
        if (active_count > 0)
        {
            apply_all_replacements(&line[7], sizeof(line) - 7, active_pairs, active_count);
        }

        const char *code = &line[7];
        while (*code == ' ' || *code == '\t')
            code++;

        /* Start of vervolg van een (meerregelig) COPY-statement */
        if (!collecting_copy && strncasecmp(code, "COPY", 4) == 0 &&
            (code[4] == ' ' || code[4] == '\t' || code[4] == '\0'))
        {
            collecting_copy = 1;
            copy_buf[0] = '\0';
        }

        if (collecting_copy)
        {
            /* Behoud lege regel zodat regelnummers in Flex blijven kloppen */
            fputc('\n', temp);

            if (copy_buf[0] != '\0')
            {
                strncat(copy_buf, " ", sizeof(copy_buf) - strlen(copy_buf) - 1);
            }
            strncat(copy_buf, code, sizeof(copy_buf) - strlen(copy_buf) - 1);

            if (has_terminating_dot(code))
            {
                collecting_copy = 0;
                char cpy_name[256];
                ReplacePair new_pairs[MAX_REPLACE_PAIRS];
                int new_count = 0;

                if (parse_full_copy_stmt(copy_buf, cpy_name, new_pairs, &new_count))
                {
                    char resolved_path[512];
                    FILE *sub = open_copybook(filename, cpy_name, resolved_path, sizeof(resolved_path));
                    if (!sub)
                    {
                        fprintf(stderr, "Fout: Kan copybook '%s' (aangeroepen vanuit '%s') niet openen\n", cpy_name, filename);
                        fclose(in);
                        return 0;
                    }
                    fclose(sub);

                    /* Combineer bovenliggende en nieuwe REPLACING-paren */
                    ReplacePair merged_pairs[MAX_REPLACE_PAIRS];
                    int merged_count = 0;
                    for (int i = 0; i < active_count && merged_count < MAX_REPLACE_PAIRS; i++)
                    {
                        merged_pairs[merged_count++] = active_pairs[i];
                    }
                    for (int i = 0; i < new_count && merged_count < MAX_REPLACE_PAIRS; i++)
                    {
                        merged_pairs[merged_count++] = new_pairs[i];
                    }

                    if (!process_file_into_temp(resolved_path, temp, depth + 1, merged_pairs, merged_count))
                    {
                        fclose(in);
                        return 0;
                    }
                }
            }
            continue;
        }
        fprintf(temp, "%s\n", &line[7]);
    }
    if (collecting_copy)
    {
        fprintf(stderr, "Fout: Onvolledig COPY-statement (ontbrekende punt) in '%s'\n", filename);
        fclose(in);
        return 0;
    }
    fclose(in);
    return 1;
}

/* Maakt een COBOL-85 bestand (inclusief COPY-bestanden) klaar voor Flex */
FILE *preprocess_cobol(const char *input_filename)
{
    FILE *temp = tmpfile();
    if (!temp)
    {
        perror("Kan tijdelijk bestand niet maken");
        return NULL;
    }
    if (!process_file_into_temp(input_filename, temp, 0, NULL, 0))
    {
        fclose(temp);
        return NULL;
    }
    rewind(temp);
    return temp;
}
