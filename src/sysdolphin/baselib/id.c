/* 0x80155E18-0x801560B8. File name from an assert. */
#include "common.h"

extern void __assert(void *, int, void *);
extern void __assert(void *, int, void *);
extern void __assert(void *, int, void *);
void *HSD_ObjAlloc(void *);
void __assert(void *, int, void *);
typedef struct N155 { struct N155 *next; unsigned key; int val; } N155;
void HSD_ObjAllocInit(void *, int, int);
void HSD_ObjFree(void *, s32);
extern void HSD_IDInsertToTable(struct N155 **, unsigned, int);
void *HSD_IDGetDataFromTable(int, void *, int);
void HSD_IDRemoveByIDFromTable(int, void *);
void *HSD_ObjAlloc(void *a0);
void HSD_ObjFree(void *a0, s32 a1);
void HSD_ObjAllocInit(void *arg0, int arg1, int arg2);
void *HSD_IDGetAllocData(void) {
    extern char idAllocData[];
    return idAllocData;
}

void HSD_IDInitAllocData(void) {
    extern char idAllocData[];
    HSD_ObjAllocInit(idAllocData, 0xC, 4);
}

extern char idDefaultTable[];
extern M2C_UNK lbl_801FF288;
extern M2C_UNK lbl_801FF290;
void HSD_IDSetup(void) {
    memset(idDefaultTable, 0, 0x194);
}

static inline N155 *IDEntryAlloc(void) {
    extern char idAllocData[];
    N155 *entry = (N155 *)HSD_ObjAlloc(idAllocData);
    if (entry == NULL) {
        __assert(&lbl_801FF288, 0x43, &lbl_801FF290);
    }
    memset(entry, 0, 0xC);
    return entry;
}

static inline unsigned IDHash(unsigned key) {
    return key % 0x65;
}

void HSD_IDInsertToTable(N155 **tab, unsigned key, int val) {
    N155 *n;
    N155 *entry;
    unsigned hash;
    if (tab == NULL) {
        tab = (N155 **)idDefaultTable;
    }
    hash = IDHash(key);
    for (n = tab[hash]; n != NULL; n = n->next) {
        if (n->key == key) break;
    }
    if (n != NULL) {
        n->key = key;
        n->val = val;
        return;
    }
    entry = IDEntryAlloc();
    entry->key = key;
    entry->val = val;
    entry->next = tab[hash];
    tab[hash] = entry;
}

void HSD_IDRemoveByIDFromTable(int tabi, void *keyp) {
    extern char idAllocData[];
    N155 **tab = (N155 **)tabi;
    unsigned key = (unsigned)keyp;
    N155 **slot;
    N155 *n;
    N155 *prev;
    if (tab == NULL) {
        tab = (N155 **)idDefaultTable;
    }
    slot = &tab[key % 0x65];
    n = *slot;
    prev = NULL;
    while (n != NULL) {
        if (n->key == key) {
            if (prev != NULL) {
                prev->next = n->next;
            } else {
                *slot = n->next;
            }
            HSD_ObjFree(idAllocData, (s32)n);
            return;
        }
        prev = n;
        n = n->next;
    }
}

void *HSD_IDGetDataFromTable(int tabi, void *keyp, int found_) {
    N155 **tab = (N155 **)tabi;
    unsigned key = (unsigned)keyp;
    s32 *found = (s32 *)found_;
    N155 *n;
    if (tab == NULL) {
        tab = (N155 **)idDefaultTable;
    }
    n = tab[key % 0x65];
    while (n != NULL) {
        if (n->key == key) {
            if (found != NULL) {
                *found = 1;
            }
            return (void *)n->val;
        }
        n = n->next;
    }
    if (found != NULL) {
        *found = 0;
    }
    return 0;
}
