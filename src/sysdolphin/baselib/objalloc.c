/* 0x80153EAC-0x80154480. File name from an assert. */
#include "common.h"

typedef struct { u8 p0[4]; char *head; u8 p8[4]; s32 free; u8 p10[0x10]; u32 size; u32 align; } Pool3FC0;
extern void __assert(void *, int, void *);
extern void __assert(void *, int, void *);
extern void __assert(void *, int, void *);
void *HSD_ObjAlloc(void *);
typedef struct Pool80154220 {
    u32 limited : 1;
    u32 gated : 1;
    u32 pad : 30;
    u32 *head;
    u32 used;
    u32 free;
    u32 peak;
    u32 cap;
    u32 thresh;
    u32 limit;
} Pool80154220;
extern s32 HSD_MemAlloc(s32);
void __assert(void *, int, void *);
void HSD_ObjAllocInit(void *, int, int);
typedef struct PoolNode {
    char pad0[4];
    struct PoolNode *unk4;
    int unk8;
    int unkC;
} PoolNode;
typedef struct Pool {
    char pad0[0x14];
    int unk14;
    int unk18;
    int unk1C;
    int unk20;
    int unk24;
    struct Pool *unk28;
} Pool;
void HSD_ObjFree(void *, s32);
void HSD_ObjSetHeap(s32, s32);
s32 HSD_GetHeap(void);
void HSD_ObjSetHeap(s32 arg0, s32 arg1) {
    extern s32 lbl_801A6D48[];
    lbl_801A6D48[1] = arg1;
    lbl_801A6D48[0] = arg1;
    lbl_801A6D48[3] = arg0;
    lbl_801A6D48[2] = arg0;
}

void fn_80153EC8(s32 *arg0, s32 *arg1) {
    extern s32 lbl_801A6D48[];
    if (arg0 != NULL) {
        *arg0 = lbl_801A6D48[2];
    }
    if (arg1 != NULL) {
        *arg1 = lbl_801A6D48[0];
    }
}

extern char *lbl_801FFF88;
extern u32 lbl_801A6D48[];
s32 fn_80153EF8(void) {
    s32 sum = 0;
    char *n = lbl_801FFF88;
    while (n != NULL) {
        sum += *(s32 *)(n + 0x20) * (*(s32 *)(n + 8) + *(s32 *)(n + 0xC));
        n = *(char **)(n + 0x28);
    }
    return sum;
}

s32 fn_80153F2C(void) {
    if (lbl_801A6D48[0] != 0) {
        return lbl_801A6D48[3];
    }
    HSD_GetHeap();
    return OSCheckHeap();
}

s32 fn_80153F68(void) {
    s32 sum = 0;
    char *n = lbl_801FFF88;
    while (n != NULL) {
        sum += *(s32 *)(n + 0x20) * *(s32 *)(n + 8);
        n = *(char **)(n + 0x28);
    }
    return sum;
}

s32 fn_80153F94(void) {
    s32 sum = 0;
    char *n = lbl_801FFF88;
    while (n != NULL) {
        sum += *(s32 *)(n + 0x20) * *(s32 *)(n + 0xC);
        n = *(char **)(n + 0x28);
    }
    return sum;
}

static inline u32 alignUp(u32 addr, u32 align) {
    return (addr + align) & ~align;
}

u32 HSD_ObjAllocAddFree(void *p, u32 count) {
    extern char lbl_801FF250;
    Pool3FC0 *pool = p;
    u32 *g = lbl_801A6D48;
    u32 bytes;
    char *blk;
    s32 i;
    u32 end;
    if (pool == NULL) {
        __assert(&g[4], 0xED, &lbl_801FF250);
    }
    bytes = pool->size * count;
    if (g[0] != 0) {
        u32 *cur = &g[1];
        u32 *size = &g[2];
        end = g[0] + *size;
        blk = (char *)((*cur + pool->align) & ~pool->align);
        if ((u32)blk > end) {
            return 0;
        }
        if (end - (u32)blk < bytes) {
            bytes = end - (u32)blk - (end - (u32)blk) % pool->size;
        }
        count = bytes / pool->size;
        if (count == 0) {
            return 0;
        }
        *cur = (u32)blk + bytes;
        g[3] = end - *cur;
    } else {
        blk = (char *)HSD_MemAlloc(bytes);
        if (blk == NULL) {
            return 0;
        }
        g[3] = g[3] - bytes;
    }
    for (i = 0; i < count - 1; i++) {
        *(char **)(blk + pool->size * i) = blk + pool->size * (i + 1);
    }
    *(char **)(blk + pool->size * i) = pool->head;
    pool->head = blk;
    pool->free += count;
    return count;
}

extern u32 HSD_ObjAllocAddFree(void *, u32);
void *HSD_ObjAlloc(void *a0) {
    Pool80154220 *arg0 = a0;
    u32 *g = lbl_801A6D48;
    u32 *p;
    u32 v;
    if (arg0->limited && arg0->used >= arg0->cap) {
        return NULL;
    }
    if (arg0->gated) {
        if (arg0->limit == -1) {
            if (g[0] != 0) {
                v = g[3];
            } else {
                HSD_GetHeap();
                v = OSCheckHeap();
            }
            if (v <= arg0->thresh) {
                arg0->limit = arg0->used + arg0->free;
            }
        } else {
            if (g[0] != 0) {
                v = g[3];
            } else {
                HSD_GetHeap();
                v = OSCheckHeap();
            }
            if (v > arg0->thresh) {
                arg0->limit = -1;
            }
        }
        if (arg0->used >= arg0->limit) {
            return NULL;
        }
    }
    if (arg0->free == 0) {
        HSD_ObjAllocAddFree(arg0, 1);
        if (arg0->free == 0) {
            return NULL;
        }
    }
    p = arg0->head;
    arg0->head = (u32 *)*p;
    arg0->used++;
    arg0->free--;
    if (arg0->used > arg0->peak) {
        arg0->peak = arg0->used;
    }
    return p;
}

void HSD_ObjFree(void *a0, s32 a1) {
    PoolNode *arg0 = a0;
    PoolNode *arg1 = (PoolNode *)a1;
    *(PoolNode **)arg1 = arg0->unk4;
    arg0->unk4 = arg1;
    arg0->unkC = arg0->unkC + 1;
    arg0->unk8 = arg0->unk8 - 1;
}

void HSD_ObjAllocInit(void *arg0, int arg1, int arg2) {
    extern char lbl_801A6D58[];
    extern char lbl_801FF250;
    extern char *lbl_801FFF88;
    extern void __assert(void *, int, void *);
    Pool *q;
    if (arg0 == 0) {
        __assert(lbl_801A6D58, 0x184, &lbl_801FF250);
    }
    if (arg0 != 0) {
        Pool **p = (Pool **)&lbl_801FFF88;
        Pool *n;
        while ((n = *p) != 0) {
            if ((void *)n == arg0) {
                *p = n->unk28;
            } else {
                p = &n->unk28;
            }
        }
    } else {
        lbl_801FFF88 = 0;
    }
    memset((s32)arg0, 0, 0x2C);
    q = arg0;
    q->unk14 = -1;
    q->unk18 = 0;
    q->unk1C = -1;
    q->unk24 = arg2 - 1;
    q->unk20 = (arg1 + q->unk24) & ~q->unk24;
    q->unk28 = (Pool *)lbl_801FFF88;
    lbl_801FFF88 = (char *)q;
}
