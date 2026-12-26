#ifndef SYSDOLPHIN_BASELIB_ID_H
#define SYSDOLPHIN_BASELIB_ID_H

#include "common.h"
#include "sysdolphin/baselib/objalloc.h"

typedef struct HSD_IDEntry {
    /* 0x00 */ struct HSD_IDEntry *next;
    /* 0x04 */ u32 id;
    /* 0x08 */ void *data;
} HSD_IDEntry;

/* Finds the object that was made from a descriptor: the ID is the descriptor's address. */
typedef struct HSD_IDTable {
    /* 0x00 */ HSD_IDEntry *table[101];
} HSD_IDTable;

HSD_ObjAllocData *HSD_IDGetAllocData(void);
void HSD_IDInitAllocData(void);
void HSD_IDSetup(void);
void HSD_IDInsertToTable(HSD_IDTable *table, u32 id, void *data);
void HSD_IDRemoveByIDFromTable(HSD_IDTable *table, u32 id);
void *HSD_IDGetDataFromTable(HSD_IDTable *table, u32 id, BOOL *found);

static inline void HSD_IDRemoveByID(u32 id) {
    HSD_IDRemoveByIDFromTable(NULL, id);
}

/* GUESS: not in an assert, but its parameter explains 4 bytes of the frame of HSD_RvalueResolveRefsAll */
static inline void *HSD_IDGetData(u32 id, BOOL *found) {
    return HSD_IDGetDataFromTable(NULL, id, found);
}

#endif
