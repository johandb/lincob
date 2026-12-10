#include <stdio.h>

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
