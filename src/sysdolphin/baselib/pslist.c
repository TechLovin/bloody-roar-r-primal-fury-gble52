/* 0x801708F0-0x801710F0. File name from an assert. */
#include "common.h"

extern void __assert(void *, int, void *);
extern void __assert(void *, int, void *);
extern void __assert(void *, int, void *);
extern s32 HSD_MemAlloc(s32);
extern char lbl_801A84F0[];
extern char lbl_801A8534[];
extern s32 lbl_801FCDC8[];
void __assert(void *, int, void *);
extern u16 lbl_80200058;
extern u16 lbl_8020005E;
extern void *lbl_802000E0;
s32 fn_80170C50(s32 arg0);
typedef struct PoolObj {
    struct PoolObj *next;
    s32 unk4;
    f32 unk8, unkC, unk10, unk14, unk18, unk1C, unk20, unk24, unk28, unk2C;
    u8 unk30;
    u8 unk31;
    s16 unk32;
    u8 pad34[0x68];
    s32 unk9C;
    s16 unkA0;
    u8 unkA2;
} PoolObj;
void HSD_Free(void *);
typedef struct PoolNode {
    char pad0[4];
    struct PoolNode *unk4;
    int unk8;
    int unkC;
} PoolNode;
void HSD_Free(void *);
void HSD_Free(void *arg0);
s32 HSD_MemAlloc(s32 arg0);
void __assert(void *a, int b, void *c);

extern void HSD_Free(void *);
extern void __assert(void *, int, void *);
extern void __assert(void *, int, void *);
extern u32 lbl_801FCD48[];
extern void *lbl_802000E0;
s32 fn_801708F0(s32 n) {
    s32 i;
    s32 j;
    void **p;
    s32 pad[2];
    u32 *a = lbl_801FCD48;
    u32 *c = a + 0x20;
    u32 *b = a + 0x10;
    for (i = 0; i < 2; i++) {
        c[0] = 0; a[0] = 0; b[0] = 0;
        c[1] = 0; a[1] = 0; b[1] = 0;
        c[2] = 0; a[2] = 0; b[2] = 0;
        c[3] = 0; a[3] = 0; b[3] = 0;
        c[4] = 0; a[4] = 0; b[4] = 0;
        c[5] = 0; a[5] = 0; b[5] = 0;
        c[6] = 0; a[6] = 0; b[6] = 0;
        c[7] = 0; a[7] = 0; b[7] = 0;
        c += 8; a += 8; b += 8;
    }
    lbl_802000E0 = NULL;
    for (j = n - 1; j >= 0; j--) {
        p = (void **)HSD_MemAlloc(0x98);
        memset(p, 0, 0x98);
        if (p == NULL) {
            return -1;
        }
        *p = lbl_802000E0;
        lbl_802000E0 = p;
    }
    return j;
}

extern u32 lbl_801FCD48[];
extern void *lbl_802000E0;
void fn_801709F8(void) {
    u32 *c;
    u32 *a = lbl_801FCD48;
    u32 *b;
    s32 i;
    PoolObj *p;
    p = lbl_802000E0;
    while (p != NULL) {
        PoolObj *next = p->next;
        HSD_Free(p);
        p = next;
    }
    lbl_802000E0 = NULL;
    c = a + 0x20;
    b = a + 0x10;
    for (i = 0; i < 0x10; i++) {
        p = (PoolObj *)*c;
        while (p != NULL) {
            PoolObj *next = p->next;
            HSD_Free(p);
            p = next;
        }
        *c = 0;
        *a = 0;
        *b = 0;
        c++;
        a++;
        b++;
    }
}

void **fn_80170A94(void **arg0, s32 arg1) {
    void **n;
    if (lbl_802000E0 == NULL) {
        lbl_802000E0 = (void *)HSD_MemAlloc(0x98);
        memset(lbl_802000E0, 0, 0x98);
    }
    n = lbl_802000E0;
    if (lbl_802000E0 == NULL) {
        return NULL;
    }
    lbl_8020005E += 1;
    if (lbl_8020005E > lbl_80200058) {
        lbl_80200058 = lbl_8020005E;
    }
    lbl_802000E0 = *n;
    if (arg0 == NULL) {
        *n = (void *)lbl_801FCDC8[arg1];
        lbl_801FCDC8[arg1] = (s32)n;
    } else {
        *n = *arg0;
        *arg0 = n;
    }
    lbl_801FCD48[arg1] = 1;
    return n;
}

extern u32 lbl_801FCD48[];
typedef struct SortNode { struct SortNode *next; u32 flags; } SortNode;
typedef struct SortBucket { SortNode *head; SortNode **tail; } SortBucket;
typedef struct SortLists {
    s32 dirty[16];
    SortNode *tail[16];
    SortNode *head[16];
} SortLists;
void fn_80170B7C(u32 *arg0, u32 *arg1) {
    u32 *t = lbl_801FCD48;
    char *s = lbl_801A84F0;
    u8 *b = (u8 *)arg0;
    t[b[0x1d]] = 1;
    if (arg1 == NULL) {
        if ((u32 *)t[32 + b[0x1d]] != arg0) {
            __assert(s, 0x8A, s + 0xC);
        }
        t[32 + b[0x1d]] = *arg0;
    } else {
        if ((u32 *)*arg1 != arg0) {
            __assert(s, 0x8D, s + 0x30);
        }
        *arg1 = *arg0;
    }
    *arg0 = (u32)lbl_802000E0;
    lbl_802000E0 = arg0;
    lbl_8020005E -= 1;
}

s32 fn_80170C50(s32 arg0) {
    s32 ok = 0;
    if (arg0 >= 0 && arg0 < 0x10) {
        ok = 1;
    }
    if (ok == 0) {
        __assert(lbl_801A84F0, 0x9A, lbl_801A8534);
    }
    return lbl_801FCDC8[arg0];
}

#pragma push
#pragma dont_inline on
SortNode *particleSort(s32 arg0, SortNode **arg1, SortNode **arg2) {
    s32 *t = (s32 *)lbl_801FCD48;
    SortNode **list = (SortNode **)&t[32 + arg0];
    SortBucket b[16];
    SortNode *cur;
    SortNode *nxt;
    SortNode *h0, *h1;
    SortNode **t0, **t1;
    SortNode *r;
    s32 i, k, key;
    SortBucket *p;
    cur = *list;
    if (t[arg0] == 0) {
        if (cur == NULL) {
            *arg1 = NULL;
            *arg2 = NULL;
            return NULL;
        }
        if (cur->flags & 8) {
            *arg1 = cur;
        } else {
            *arg1 = NULL;
        }
        *arg2 = (SortNode *)t[16 + arg0];
        return cur;
    }
    key = 0;
    t[arg0] = key;
    if (cur == NULL) {
        t[16 + arg0] = key;
        *arg1 = NULL;
        *arg2 = NULL;
        return NULL;
    }
    memset(b, 0, sizeof(b));
    if (cur->flags & 8) {
        key = 0;
    } else {
        key = 1;
    }
    k = ((cur->flags >> 25) & 7) + key * 8;
    b[k].head = cur;
    nxt = cur->next;
    while (nxt != NULL) {
        if ((cur->flags ^ nxt->flags) & 0x0E000008) {
            b[k].tail = (SortNode **)cur;
            k = ((nxt->flags >> 25) & 7) + ((nxt->flags & 8) ? 0 : 1) * 8;
            if (b[k].head == NULL) {
                b[k].head = nxt;
            } else {
                *(SortNode **)b[k].tail = nxt;
            }
        }
        cur = nxt;
        nxt = nxt->next;
    }
    b[k].tail = (SortNode **)cur;
    t0 = NULL; h0 = NULL; t1 = NULL; h1 = NULL;
    p = b;
    for (i = 0; i < 8; i++, p++) {
        if (p->head != NULL) {
            if (h0 == NULL) h0 = p->head; else *t0 = p->head;
            t0 = p->tail;
        }
    }
    p = &b[8];
    for (i = 0; i < 8; i++, p++) {
        if (p->head != NULL) {
            if (h1 == NULL) h1 = p->head; else *t1 = p->head;
            t1 = p->tail;
        }
    }
    r = NULL;
    if (t0 != NULL) {
        r = h0;
        *t0 = h1;
    }
    if (t1 != NULL) {
        if (r == NULL) r = h1;
        *t1 = NULL;
    }
    *list = r;
    t[16 + arg0] = (s32)h1;
    *arg1 = h0;
    *arg2 = h1;
    return r;
}
#pragma pop
