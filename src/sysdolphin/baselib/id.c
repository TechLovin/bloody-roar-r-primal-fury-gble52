/* 0x80155E18-0x801560B8. File name from an assert. */
#include "common.h"

extern void fn_801615F4(void *, int, void *);
extern void fn_801615F4(void *, int, void *);
extern void fn_801615F4(void *, int, void *);
void *fn_80154220(void *);
void fn_801615F4(void *, int, void *);
typedef struct N155 { struct N155 *next; unsigned key; int val; } N155;
void fn_801543A0(void *, int, int);
void fn_80154378(void *, s32);
extern void fn_80155E84(struct N155 **, unsigned, int);
void *fn_80156030(int, void *, int);
void fn_80155F80(int, void *);
void *fn_80154220(void *a0);
void fn_80154378(void *a0, s32 a1);
void fn_801543A0(void *arg0, int arg1, int arg2);
void *fn_80155E18(void) {
    extern char lbl_801FB3D0[];
    return lbl_801FB3D0;
}

void fn_80155E24(void) {
    extern char lbl_801FB3D0[];
    fn_801543A0(lbl_801FB3D0, 0xC, 4);
}

extern char lbl_801FB3FC[];
extern M2C_UNK lbl_801FF288;
extern M2C_UNK lbl_801FF290;
void fn_80155E54(void) {
    memset(lbl_801FB3FC, 0, 0x194);
}

void fn_80155E84(N155 **tab, unsigned key, int val) {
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
    nn = (N155 *)fn_80154220(lbl_801FB3D0);
    if (nn == NULL) {
        fn_801615F4(&lbl_801FF288, 0x43, &lbl_801FF290);
    }
    memset(nn, 0, 0xC);
    nn->key = key;
    nn->val = val;
    nn->next = *slot;
    *slot = nn;
}

void fn_80155F80(int tabi, void *keyp) {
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
            fn_80154378(lbl_801FB3D0, (s32)n);
            return;
        }
        prev = n;
        n = n->next;
    }
}

void *fn_80156030(int tabi, void *keyp, int found_) {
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
