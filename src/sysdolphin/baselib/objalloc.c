/* 0x80153EAC-0x80154480. File name from an assert. */
#include "common.h"

typedef struct { u8 p0[4]; char *freehead; u8 p8[4]; s32 free; u8 p10[0x10]; u32 size; u32 align; } Pool3FC0;
extern void __assert(void *, int, void *);
extern void __assert(void *, int, void *);
extern void __assert(void *, int, void *);
void *HSD_ObjAlloc(void *);
typedef struct Pool80154220 {
    u32 limited : 1;
    u32 gated : 1;
    u32 pad : 30;
    u32 *freehead;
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
    struct PoolNode *freehead;
    int used;
    int free;
} PoolNode;
typedef struct Pool {
    char pad0[0x14];
    int num_limit;
    int heap_limit_size;
    int heap_limit_num;
    int size;
    int align;
    struct Pool *next;
} Pool;
void HSD_ObjFree(void *, s32);
void HSD_ObjSetHeap(s32, s32);
s32 HSD_GetHeap(void);
typedef struct ObjHeap {
    u32 top;
    u32 curr;
    u32 size;
    u32 remain;
} ObjHeap;
static ObjHeap objHeap = { 0, 0, -1, -1 };
void HSD_ObjSetHeap(s32 arg0, s32 arg1) {
    objHeap.top = objHeap.curr = arg1;
    objHeap.size = objHeap.remain = arg0;
}

void objHeapGetInfo(s32 *arg0, s32 *arg1) {
    if (arg0 != NULL) {
        *arg0 = objHeap.size;
    }
    if (arg1 != NULL) {
        *arg1 = objHeap.top;
    }
}

extern char *objAllocList;
s32 objAllocGetTotal(void) {
    s32 sum = 0;
    char *n = objAllocList;
    while (n != NULL) {
        sum += *(s32 *)(n + 0x20) * (*(s32 *)(n + 8) + *(s32 *)(n + 0xC));
        n = *(char **)(n + 0x28);
    }
    return sum;
}

s32 objHeapGetFree(void) {
    if (objHeap.top != 0) {
        return objHeap.remain;
    }
    HSD_GetHeap();
    return OSCheckHeap();
}

s32 objAllocGetUsed(void) {
    s32 sum = 0;
    char *n = objAllocList;
    while (n != NULL) {
        sum += *(s32 *)(n + 0x20) * *(s32 *)(n + 8);
        n = *(char **)(n + 0x28);
    }
    return sum;
}

s32 objAllocGetFree(void) {
    s32 sum = 0;
    char *n = objAllocList;
    while (n != NULL) {
        sum += *(s32 *)(n + 0x20) * *(s32 *)(n + 0xC);
        n = *(char **)(n + 0x28);
    }
    return sum;
}

u32 HSD_ObjAllocAddFree(void *p, u32 count) {
    Pool3FC0 *pool = p;
    u32 bytes;
    char *blk;
    s32 i;
    u32 end, avail;
    if (pool == NULL) {
        __assert("objalloc.c", 0xED, "data");
    }
    bytes = pool->size * count;
    if (objHeap.top != 0) {
        end = objHeap.top + objHeap.size;
        blk = (char *)((objHeap.curr + pool->align) & ~pool->align);
        if ((u32)blk > end) {
            return 0;
        }
        avail = end - (u32)blk;
        if (avail < bytes) {
            bytes = avail - (avail % pool->size);
        }
        count = bytes / pool->size;
        if (count == 0) {
            return 0;
        }
        objHeap.curr = (u32)blk + bytes;
        objHeap.remain = end - objHeap.curr;
    } else {
        blk = (char *)HSD_MemAlloc(bytes);
        if (blk == NULL) {
            return 0;
        }
        objHeap.remain -= bytes;
    }
    for (i = 0; i < count - 1; i++) {
        *(char **)(blk + pool->size * i) = blk + pool->size * (i + 1);
    }
    *(char **)(blk + pool->size * i) = pool->freehead;
    pool->freehead = blk;
    pool->free += count;
    return count;
}

extern u32 HSD_ObjAllocAddFree(void *, u32);
void *HSD_ObjAlloc(void *a0) {
    Pool80154220 *arg0 = a0;
    u32 *g = &objHeap.top;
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
    p = arg0->freehead;
    arg0->freehead = (u32 *)*p;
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
    *(PoolNode **)arg1 = arg0->freehead;
    arg0->freehead = arg1;
    arg0->free = arg0->free + 1;
    arg0->used = arg0->used - 1;
}

void HSD_ObjAllocInit(void *arg0, int arg1, int arg2) {
    Pool *q;
    if (arg0 == 0) {
        __assert("objalloc.c", 0x184, "data");
    }
    if (arg0 != 0) {
        Pool **p = (Pool **)&objAllocList;
        Pool *n;
        while ((n = *p) != 0) {
            if ((void *)n == arg0) {
                *p = n->next;
            } else {
                p = &n->next;
            }
        }
    } else {
        objAllocList = 0;
    }
    memset((s32)arg0, 0, 0x2C);
    q = arg0;
    q->num_limit = -1;
    q->heap_limit_size = 0;
    q->heap_limit_num = -1;
    q->align = arg2 - 1;
    q->size = (arg1 + q->align) & ~q->align;
    q->next = (Pool *)objAllocList;
    objAllocList = (char *)q;
}
