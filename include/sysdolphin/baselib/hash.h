#ifndef SYSDOLPHIN_BASELIB_HASH_H
#define SYSDOLPHIN_BASELIB_HASH_H

#include "common.h"
#include "sysdolphin/baselib/object.h"

typedef struct HSD_HashEntry {
    /* 0x0 */ struct HSD_HashEntry *next;
    /* 0x4 */ void *key;
    /* 0x8 */ void *data;
} HSD_HashEntry;

typedef struct HSD_Hash {
    /* 0x0 */ struct HSD_HashInfo *info;
    /* 0x4 */ HSD_HashEntry **table;
    /* 0x8 */ u32 table_size;
} HSD_Hash;

/* The class. Of its own methods only the two that are used are known. */
typedef struct HSD_HashInfo {
    /* 0x00 */ HSD_ObjInfo parent;
    /* 0x3C */ u32 (*hash)(HSD_Hash *hash, void *key);
    /* 0x40 */ s32 (*compare)(HSD_Hash *hash, void *key1, void *key2); /* 0: equal */
} HSD_HashInfo;

void *HSD_HashSearch(HSD_Hash *hash, void *key, s32 *found);

#endif
