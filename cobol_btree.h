#ifndef COBOL_BTREE_H
#define COBOL_BTREE_H

#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>

#define PAGE_SIZE 4096
#define NODE_HEADER_SIZE 24
#define MAX_ALT_KEYS 8

#define COB_START_EQ 1
#define COB_START_GT 2
#define COB_START_GE 3
#define COB_START_LT 4
#define COB_START_LE 5

#define COB_KEY_STR 0
#define COB_KEY_NUM 1

typedef struct {
    uint64_t root_offset;
    uint64_t first_leaf_offset;
    uint32_t key_offset;
    uint32_t key_len;
    uint32_t rec_len;
    uint32_t key_type;
} BTreeHeader;

typedef struct CobolBTreeFile CobolBTreeFile;

typedef struct {
    CobolBTreeFile *idx_bt;
    uint32_t key_offset;
    uint32_t key_len;
    uint32_t key_type;
    bool allow_duplicates;
    char status[3];
} AltKeyDef;

struct CobolBTreeFile {
    FILE *fp;
    char filename[256];
    char open_mode[8];
    BTreeHeader hdr;
    uint16_t max_leaf_keys;
    uint16_t max_internal_keys;
    char *file_status;

    uint64_t cur_leaf_offset;
    uint16_t cur_key_index;
    int last_dir;

    int num_alt_keys;
    int active_key_idx; /* -1 = primaire sleutel, 0..MAX_ALT_KEYS-1 = alternate key */
    AltKeyDef alt_keys[MAX_ALT_KEYS];
};

void cob_bt_open(CobolBTreeFile *f, const char *filename, const char *mode,
                 uint32_t key_off, uint32_t key_len, uint32_t rec_len,
                 uint32_t key_type, char *status);
void cob_bt_add_alt_key(CobolBTreeFile *f, uint32_t key_off, uint32_t key_len,
                        uint32_t key_type, bool allow_duplicates);
void cob_bt_write(CobolBTreeFile *f, const char *record);
void cob_bt_rewrite(CobolBTreeFile *f, const char *record);
void cob_bt_delete(CobolBTreeFile *f, const char *record);
void cob_bt_read_random(CobolBTreeFile *f, char *record);
void cob_bt_read_random_alt(CobolBTreeFile *f, char *record, int alt_idx);
void cob_bt_read_next(CobolBTreeFile *f, char *record);
void cob_bt_read_previous(CobolBTreeFile *f, char *record);
void cob_bt_start(CobolBTreeFile *f, const char *record, int op);
void cob_bt_start_alt(CobolBTreeFile *f, const char *record, int op, int alt_idx);
void cob_bt_close(CobolBTreeFile *f);

#endif
