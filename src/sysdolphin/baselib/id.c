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
    extern char lbl_801FB3D0[];
    return lbl_801FB3D0;
}

void HSD_IDInitAllocData(void) {
    extern char lbl_801FB3D0[];
    HSD_ObjAllocInit(lbl_801FB3D0, 0xC, 4);
}

extern char lbl_801FB3FC[];
extern M2C_UNK lbl_801FF288;
extern M2C_UNK lbl_801FF290;
void HSD_IDSetup(void) {
    memset(lbl_801FB3FC, 0, 0x194);
}

static inline N155 *IDEntryAlloc(void) {
    extern char lbl_801FB3D0[];
    N155 *entry = (N155 *)HSD_ObjAlloc(lbl_801FB3D0);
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
    extern char lbl_801FB3D0[];
    N155 *n;
    N155 **slot;
    N155 *nn;
    s32 pad[4];
    if (tab == NULL) {
        tab = (N155 **)lbl_801FB3FC;
    }
    slot = &tab[key % 0x65];
    for (n = *slot; n != NULL; n = n->next) {
        if (n->key == key) break;
    }
    if (n != NULL) {
        n->key = key;
        n->val = val;
        return;
    }
    nn = (N155 *)HSD_ObjAlloc(lbl_801FB3D0);
    if (nn == NULL) {
        __assert(&lbl_801FF288, 0x43, &lbl_801FF290);
    }
    memset(nn, 0, 0xC);
    nn->key = key;
    nn->val = val;
    nn->next = *slot;
    *slot = nn;
}

void HSD_IDRemoveByIDFromTable(int tabi, void *keyp) {
    extern char lbl_801FB3D0[];
    N155 **tab = (N155 **)tabi;
    unsigned key = (unsigned)keyp;
    N155 **slot;
    N155 *n;
    N155 *prev;
    if (tab == NULL) {
        tab = (N155 **)lbl_801FB3FC;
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
            HSD_ObjFree(lbl_801FB3D0, (s32)n);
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
        tab = (N155 **)lbl_801FB3FC;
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
