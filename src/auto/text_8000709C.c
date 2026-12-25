/* 0x8000709C-0x800086DC. Original file name unknown; boundaries from constant pools. */
#include "common.h"

extern void *memcpy(void *, const void *, unsigned long);
extern void *memcpy(void *, const void *, u32);
typedef struct Fn7BB0Node { struct Fn7BB0Node *next; s32 unk4; u32 unk8; s32 unkC; } Fn7BB0Node;
void GXBegin(u32, u32, u16);
typedef struct HeapBlk { struct HeapBlk *next; struct HeapBlk *prev; u32 size; s32 used; } HeapBlk;
typedef struct Heap { HeapBlk *cur; HeapBlk list; } Heap;
typedef struct AllocNode { struct AllocNode *next; struct AllocNode *prev; s32 unk8; s32 unkC; } AllocNode;
typedef struct Pool { void **head; void **first; s32 count; s32 size; } Pool;
s32 taskSendAll(s32 n);
typedef struct Node { struct Node *next; int unk4; u32 unk8; } Node;
typedef struct Blk { struct Blk *a; struct Blk *b; s32 size; s32 c; } Blk;
typedef struct Hdr { Blk *a; Blk *b; Blk *c; s32 d; s32 e; s32 f; } Hdr;
extern void dbgTextExit(void);
extern void perfGraphRemove(void *);
extern void *dbgInitMemGraph(void);
extern void perfGetGraph(void);
extern void **lbl_801FF470;
extern AllocNode lbl_801A8778[30];
extern char lbl_801A8760[];
extern int heapAlloc();
s32 *taskCreate(s32, void *, s32);
typedef struct ObjA3 {
    u8 pad0[2];
    u8 f2;
    u8 f3;
    u8 f4;
    u8 pad5;
    u8 f6;
    u8 f7;
    void (*f8)(void *, s32);
    u8 padC[4];
    void *f10;
} ObjA3;
extern u8 lbl_801A8D78[];
extern u8 lbl_801FF338, lbl_801FF33C;
extern u8 *lbl_801FF340;
extern s16 lbl_801AA188[];
extern u8 lbl_801FAEA0[];
void frameLoopBegin(void) {
    void padFlush();
    void HSD_VISetBlack();
    void HSD_VISetUserPostRetraceCallback(void *);
    extern char padRetraceCallback[];
    padFlush(0);
    HSD_VISetBlack(0);
    HSD_VISetUserPostRetraceCallback(padRetraceCallback);
    lbl_801FF340 = &lbl_801FF338;
}

void frameLoopEnd(void) {
    M2C_UNK HSD_VISetUserPostRetraceCallback(M2C_UNK);
    HSD_VISetBlack(1);
    HSD_VISetUserPostRetraceCallback(0);
}

u8 frameWait(void) {
    s32 HSD_PadGetRawQueueCount();
    void HSD_PerfInitStat();
    void HSD_PerfSetStartTime();
    void HSD_PerfSetTotalTime();
    extern s16 lbl_801AA188[];
    u8 r;

    if (lbl_801AA188[0] != 0) {
        HSD_PerfSetTotalTime();
    }
    if (lbl_801AA188[0] != 0) {
        HSD_PerfInitStat();
    }
    do {
        r = HSD_PadGetRawQueueCount();
    } while (r == 0);
    if (lbl_801AA188[0] != 0) {
        HSD_PerfSetStartTime();
    }
    return r;
}

void frameRender(void) {
    s32 t = *(s32 *)(lbl_801A8D78 + 0x38);
    s32 fn_80150484();
    void fn_80007624();
    void HSD_StartRender();
    void frameDrawScene();
    void hsdEndRender();
    void HSD_PerfSetDrawTime();
    void viCopyEFB();
    void taskRunLists();
    void drawFrameReset();
    *(s32 *)(lbl_801A8D78 + 0x38) = t + 1;
    fn_80007624(0, t, lbl_801A8D78);
    if (fn_80150484() != 0) {
        lbl_801FF340 = &lbl_801FF33C;
        if (*(u16 *)(lbl_801FAEA0 + 8) <= 0x108 || lbl_801FAEA0[0x19] == 0) {
            HSD_StartRender(0);
            frameDrawScene(0);
            hsdEndRender();
            if (lbl_801AA188[0] != 0) {
                HSD_PerfSetDrawTime();
            }
        } else {
            HSD_StartRender(1);
            frameDrawScene(0);
            hsdEndRender();
            viCopyEFB(1);
            HSD_StartRender(2);
            frameDrawScene(0);
            hsdEndRender();
            if (lbl_801AA188[0] != 0) {
                HSD_PerfSetDrawTime();
            }
        }
        taskRunLists(0x19, 0x1E);
        lbl_801FF340 = &lbl_801FF338;
    }
    drawFrameReset();
}

void framePresent(void) {
    void HSD_PerfSetCPUTime();
    s32 fn_80150484();
    void viDrawDoneSingle();
    void viCopyEFB();
    void viWaitDrawDone();
    extern s16 lbl_801AA188[];
    extern u8 lbl_801FAEA0[];
    if (lbl_801AA188[0] != 0) {
        HSD_PerfSetCPUTime();
    }
    if (fn_80150484() != 0) {
        if (*(u16 *)(lbl_801FAEA0 + 8) <= 0x108 || lbl_801FAEA0[0x19] == 0) {
            viDrawDoneSingle();
            viCopyEFB(0);
            viWaitDrawDone();
            return;
        }
        viDrawDoneSingle();
        viCopyEFB(2);
        viWaitDrawDone();
    }
}

void frameDraw(void) {
    void HSD_PerfSetCPUTime();
    s32 fn_80150484();
    void viDrawDoneSingle();
    void viCopyEFB();
    void viWaitDrawDone();
    void fn_80007624();
    void HSD_StartRender();
    void frameDrawScene();
    void hsdEndRender();
    void HSD_PerfSetDrawTime();
    void taskRunLists();
    void drawFrameReset();
    extern s16 lbl_801AA188[];
    extern u8 lbl_801FAEA0[];
    s32 *p = (s32 *)lbl_801A8D78;
    p[14]++;
    if (lbl_801AA188[0] != 0) {
        HSD_PerfSetCPUTime();
    }
    fn_80007624(0);
    if (fn_80150484() != 0) {
        lbl_801FF340 = &lbl_801FF33C;
        if (*(u16 *)(lbl_801FAEA0 + 8) <= 0x108 || lbl_801FAEA0[0x19] == 0) {
            HSD_StartRender(0);
            frameDrawScene(0);
            hsdEndRender();
            if (lbl_801AA188[0] != 0) {
                HSD_PerfSetDrawTime();
            }
            taskRunLists(0x19, 0x1E);
            viDrawDoneSingle();
            viCopyEFB(0);
            viWaitDrawDone();
        } else {
            HSD_StartRender(1);
            frameDrawScene(0);
            hsdEndRender();
            viCopyEFB(1);
            HSD_StartRender(2);
            frameDrawScene(0);
            hsdEndRender();
            if (lbl_801AA188[0] != 0) {
                HSD_PerfSetDrawTime();
            }
            taskRunLists(0x19, 0x1E);
            viDrawDoneSingle();
            viCopyEFB(2);
            viWaitDrawDone();
        }
        lbl_801FF340 = &lbl_801FF338;
    }
    drawFrameReset();
}

static inline f32 *setVec3(f32 *v, f32 x, f32 y, f32 z) {
    v[0] = x;
    v[1] = y;
    v[2] = z;
    return v;
}

static inline void createScreenCObj(void) {
    s32 HSD_CObjAlloc();
    void HSD_CObjSetFlags(s32, s32);
    void HSD_CObjSetProjectionType(s32, s32);
    void HSD_CObjGetViewportf(s32, void *);
    void HSD_CObjGetScissor(s32, void *);
    void HSD_CObjSetViewportfx4(s32, f32, f32, f32, f32);
    void HSD_CObjSetScissorx4(s32, s32, s32, s32, s32);
    void HSD_CObjSetEyePosition(s32, f32 *);
    void HSD_CObjSetInterest(s32, f32 *);
    void HSD_CObjSetRoll(s32, f32);
    void HSD_CObjSetNear(s32, f32);
    void HSD_CObjSetFar(s32, f32);
    void HSD_CObjSetOrtho(s32, f32, f32, f32, f32);
    u8 scissor[8];
    u8 viewport[16];
    f32 v[3];
    f32 *p;
    s32 o;

    o = HSD_CObjAlloc();
    HSD_CObjSetFlags(o, 0);
    HSD_CObjSetProjectionType(o, 3);
    HSD_CObjGetViewportf(o, viewport);
    HSD_CObjGetScissor(o, scissor);
    HSD_CObjSetViewportfx4(o, 0.0f, 640.0f, 0.0f, 480.0f);
    HSD_CObjSetScissorx4(o, 0, 0x280, 0, 0x1E0);
    p = setVec3(v, 0.0f, 0.0f, 5000.0f);
    HSD_CObjSetEyePosition(o, p);
    HSD_CObjSetInterest(o, setVec3(p, 0.0f, 0.0f, 0.0f));
    HSD_CObjSetRoll(o, 0.0f);
    HSD_CObjSetNear(o, 1.0f);
    HSD_CObjSetFar(o, 10000.0f);
    HSD_CObjSetOrtho(o, 0.0f, 480.0f, 0.0f, 640.0f);
    lbl_801FF470 = (void **)o;
}

void frameInit(void) {
    void perfSetGraph(s32, s32, s32);
    void perfGraphAdd(void *);
    void dbgTextInit(s32, s32);

    createScreenCObj();
    perfSetGraph(2, 1, 0);
    perfGraphAdd(&dbgInitMemGraph);
    perfGraphAdd(&perfGetGraph);
    dbgTextInit(0, 0x100);
}

extern void dbgTextExit(void);
extern void perfGraphRemove(void *);
extern void perfGetGraph(void);
extern void **lbl_801FF470;
void frameExit(void) {
    void **temp_r31;
    s32 var_r0;
    u16 temp_r4;
    void *temp_r4_2;
    void *temp_r4_3;

    dbgTextExit();
    perfGraphRemove(&dbgInitMemGraph);
    perfGraphRemove(&perfGetGraph);
    if ((temp_r31 = lbl_801FF470) != NULL) {
        temp_r4 = M2C_FIELD(temp_r31, u16 *, 4);
        var_r0 = temp_r4 == 0xFFFF;
        switch (var_r0) {
        case 0:
            M2C_FIELD(temp_r31, u16 *, 4) = (u16) (temp_r4 - 1);
            var_r0 = temp_r4 == 0;
            break;
        default:
            break;
        }
        if ((var_r0 != 0) && (temp_r31 != NULL)) {
            temp_r4_2 = M2C_FIELD(temp_r31, void **, 0);
            M2C_FIELD(temp_r4_2, M2C_UNK (**)(void **, void *), 0x30)(temp_r31, temp_r4_2);
            temp_r4_3 = M2C_FIELD(temp_r31, void **, 0);
            M2C_FIELD(temp_r4_3, M2C_UNK (**)(void **, void *), 0x34)(temp_r31, temp_r4_3);
        }
    }
}

void fn_80007624() {

}

void frameDrawDebug(s32);
void frameDrawScene(s32 arg0) {
    void discErrorDraw();
    void gobjRunCameras();
    if (*(u32 *)((u8 *)lbl_801A8D78 + 0x1370) & 1) {
        discErrorDraw();
    } else {
        gobjRunCameras();
    }
    frameDrawDebug(arg0);
}

void frameDrawDebug(s32 arg0) {
    M2C_UNK heapDrawMap(char *, s32, s32);
    M2C_UNK dbgTextDraw();
    M2C_UNK HSD_CObjEndCurrent();
    M2C_UNK HSD_CObjSetOrtho(void *, f32, f32, f32, f32);
    M2C_UNK perfGraphDraw();
    M2C_UNK perfUpdateMax();
    extern s16 lbl_801AA188[];
    s32 var_r31;

    var_r31 = arg0;
    if (!(M2C_FIELD(lbl_801AA188, s32 *, 4) & 0x40)) {
        var_r31 |= 3;
    }
    if (lbl_801AA188[0] == 0) {
        var_r31 |= 3;
    }
    if (lbl_801AA188[0] == 1) {
        var_r31 |= 2;
    }
    if (!(var_r31 & 1)) {
        HSD_CObjSetOrtho(lbl_801FF470, -445.0f, 35.0f, -20.0f, 620.0f);
        HSD_CObjSetCurrent(lbl_801FF470);
        perfUpdateMax();
        perfGraphDraw();
    }
    if (!(var_r31 & 2)) {
        HSD_CObjSetOrtho(lbl_801FF470, 0.0f, 480.0f, 0.0f, 640.0f);
        HSD_CObjSetCurrent(lbl_801FF470);
        heapDrawMap(lbl_801A8760, 0x14, 0x1C6);
    }
    if (!(var_r31 & 4)) {
        HSD_CObjSetOrtho(lbl_801FF470, 0.0f, 480.0f, 0.0f, 640.0f);
        HSD_CObjSetCurrent(lbl_801FF470);
        dbgTextDraw();
        HSD_CObjEndCurrent();
    }
}

void *memset(void *, int, unsigned long);
void heapInit(Hdr *arg0, Blk *arg1, s32 arg2) {
    memset(arg1, 0, arg2);
    arg0->e = 1;
    arg0->c = arg1;
    arg0->b = arg1;
    arg0->d = 0;
    arg1->c = 0;
    arg1->b = (Blk *)&arg0->b;
    arg1->a = (Blk *)&arg0->b;
    arg1->size = arg2;
    arg0->f = arg2;
    arg0->a = arg1;
}

void heapFree(arg0, arg1)
Blk **arg0;
Blk *arg1;
{
    Blk *blk = arg1 - 2;
    Blk *p = blk->a;
    Blk *next = blk->b;
    Blk *pa = p->a;
    blk->c = 0;
    *arg0 = blk;
    if (next->c == 0) {
        *arg0 = next;
        next->a = blk->a;
        next->size += blk->size;
        p->b = next;
        blk = next;
    }
    if (p->c == 0) {
        blk->a = p->a;
        blk->size += p->size;
        pa->b = blk;
    }
}

int heapAlloc(arg0, arg1)
Blk **arg0;
s32 arg1;
{
    Blk *start = *arg0;
    Blk *b = start;
    Blk *n;
    u32 avail;
    u32 want = (arg1 + 0x1F) & ~0x1F;
    int ret;
    for (;;) {
        if (b->c == 0) {
            avail = b->size - 0x20;
            if (avail >= want) {
                avail -= want;
                if (avail >= 0x60) {
                    n = (Blk *)((u8 *)b + want + 0x20);
                    n->c = 0;
                    n->b = b;
                    n->a = b->a;
                    n->size = avail;
                    b->a->b = n;
                    b->size = want + 0x20;
                    b->a = n;
                }
                b->c = 1;
                *arg0 = b->a;
                ret = (int)((u8 *)b + 0x20);
                break;
            }
        }
        b = b->a;
        if (b == start) {
            ret = 0;
            break;
        }
    }
    return ret;
}

void *heapAllocEnd(Heap *heap, s32 size) {
    HeapBlk *nb;
    HeapBlk *cur;
    u32 bestSize;
    HeapBlk *best;
    u32 asz;

    asz = (size + 0x1F) & ~0x1F;
    cur = &heap->list;
    bestSize = 0;
    best = NULL;
    do {
        if (cur->used == 0 && bestSize < cur->size) {
            bestSize = cur->size;
            best = cur;
        }
        cur = cur->next;
    } while (cur != &heap->list);
    if (best == NULL || bestSize < asz + 0x40) {
        return NULL;
    }
    nb = (HeapBlk *)((char *)best + bestSize - asz - 0x20);
    nb->used = 1;
    nb->prev = best;
    nb->next = best->next;
    nb->size = asz + 0x20;
    best->next->prev = nb;
    best->size = bestSize - asz - 0x20;
    best->next = nb;
    return (char *)nb + 0x20;
}

void *heapRealloc(void *arg0, void *arg1, int arg2) {
    extern void heapFree(void *, void *);
    extern void *heapAlloc(void *, u32);
    extern void *memcpy(void *, const void *, u32);
    void *r;
    u32 sz = (arg2 + 0x1F) & ~0x1F;
    if (arg1 == 0) {
        r = heapAlloc(arg0, sz);
    } else {
        heapFree(arg0, arg1);
        r = heapAlloc(arg0, sz);
        if (arg1 != r) {
            memcpy(r, arg1, sz);
        }
    }
    return r;
}

u32 heapGetLargestFree(Heap *heap) {
    HeapBlk *blk = &heap->list;
    u32 best = 0;
    do {
        if (blk->used == 0) {
            u32 size = blk->size - 0x40;
            if (best < size) {
                best = size;
            }
        }
        blk = blk->next;
    } while (blk != &heap->list);
    return best;
}

void heapReport(Heap *heap) {
    s32 freeCount = 0;
    s32 usedCount = 0;
    HeapBlk *blk = &heap->list;
    HeapBlk *next;
    do {
        next = blk->next;
        switch (blk->used) {
        case 0:
            freeCount++;
            break;
        case 1:
            usedCount++;
            break;
        default:
            break;
        }
        blk = next;
    } while (blk != &heap->list);
    heapGetLargestFree(heap);
    heapGetLargestFree(heap);
}

s32 heapCountFree(Heap *heap) {
    s32 freeCount = 0;
    s32 usedCount = 0;
    HeapBlk *blk = &heap->list;
    do {
        switch (blk->used) {
        case 0:
            freeCount++;
            break;
        case 1:
            usedCount++;
            break;
        default:
            *(s32 *)1 = 0;
            break;
        }
        blk = blk->next;
    } while (blk != &heap->list);
    return freeCount;
}

s32 heapCountUsed(Heap *heap) {
    s32 usedCount = 0;
    s32 freeCount = 0;
    HeapBlk *blk = &heap->list;
    do {
        switch (blk->used) {
        case 0:
            freeCount++;
            break;
        case 1:
            usedCount++;
            break;
        default:
            *(s32 *)1 = 0;
            break;
        }
        blk = blk->next;
    } while (blk != &heap->list);
    return usedCount;
}

void heapDrawMap(char *arg0, s32 arg1, s32 arg2) {
    void GXSetVtxDesc(s32, s32);
    void GXSetVtxAttrFmt(s32, s32, s32, s32, s32);
    void GXBegin(s32, s32, s32);
    void GXLoadPosMtxImm(void *, s32);
    void GXSetCurrentMtx(s32);
    void HSD_SetupRenderMode(s32);
    void HSD_StateSetLineWidth(s32, s32);
    void HSD_StateSetPointSize(s32, s32);
    void HSD_CObjGetViewingMtx(s32, void *);
    s32 HSD_CObjGetCurrent();
    void HSD_ClearVtxDesc();
    char sp14[0x30];
    u32 unit;
    Fn7BB0Node *n;
    char *base;
    u32 total;
    total = *(u32 *)(arg0 + 0x14);
    base = *(char **)(arg0 + 4);
    HSD_ClearVtxDesc();
    GXSetCurrentMtx(0);
    HSD_CObjGetViewingMtx(HSD_CObjGetCurrent(), sp14);
    GXLoadPosMtxImm(sp14, 0);
    HSD_SetupRenderMode(0x68000002);
    GXSetVtxAttrFmt(0, 9, 0, 4, 0);
    GXSetVtxAttrFmt(0, 0xB, 1, 5, 0);
    GXSetVtxDesc(9, 1);
    GXSetVtxDesc(0xB, 1);
    HSD_StateSetLineWidth(0x10, 5);
    HSD_StateSetPointSize(0x20, 5);
    unit = total / 600;
    n = (Fn7BB0Node *)(arg0 + 4);
    do {
        if (n->unkC == 0) {
            u32 w = n->unk8 / unit;
            u32 x;
            GXBegin(0xA8, 0, 2);
            x = arg1 + ((u32)((char *)n - base) / unit);
            *(volatile f32 *)0xCC008000 = (f32)x;
            *(volatile f32 *)0xCC008000 = (f32)arg2;
            *(volatile u8 *)0xCC008000 = 0xFF;
            *(volatile u8 *)0xCC008000 = 0xFF;
            *(volatile u8 *)0xCC008000 = 0;
            *(volatile u8 *)0xCC008000 = 0xFF;
            *(volatile f32 *)0xCC008000 = (f32)(w + x);
            *(volatile f32 *)0xCC008000 = (f32)arg2;
            *(volatile u8 *)0xCC008000 = 0xFF;
            *(volatile u8 *)0xCC008000 = 0xFF;
            *(volatile u8 *)0xCC008000 = 0;
            *(volatile u8 *)0xCC008000 = 0xFF;
        }
        n = n->next;
    } while (n != (Fn7BB0Node *)(arg0 + 4));
}

s32 fn_80007D6C(void *arg0, void *arg1, s32 arg2) {
    extern s32 fn_8000BB90();

    if (arg1 == NULL) {
        return 0;
    }
    return fn_8000BB90(arg2, arg1, M2C_FIELD(arg1, s32 *, -0x18) - 0x20);
}

s32 heapGetBlockSize(void *arg0, s32 arg1) {
    if ((u32)arg1 == 0U) {
        return 0;
    }
    return *(s32 *)(arg1 - 0x18) - 0x20;
}

void poolInit(Pool *arg0, u32 arg1, s32 arg2);
s32 poolCreate(s32 arg0, s32 arg1) {
    Pool *r = (Pool *)heapAlloc(lbl_801A8760, (((arg1 + 0x1F) & ~0x1F) + 4) * arg0 + 0x10);
    poolInit(r, arg0, arg1);
    return (s32)r;
}

void poolInit(Pool *arg0, u32 arg1, s32 arg2) {
    char *p;
    s32 size = (arg2 + 0x1F) & ~0x1F;
    s32 stride;
    s32 i;

    arg0->size = size;
    arg0->count = arg1;
    p = (char *)(arg0 + 1);
    arg0->first = (void **)p;
    arg0->head = arg0->first;
    stride = size + 4;
    for (i = 0; i < arg1 - 1; i++) {
        char *next = p + stride;
        *(char **)p = next;
        p = next;
    }
    *(void **)p = NULL;
}

s32 *taskCreateFirst(s32 arg0, void *arg1, s32 arg2) {
    AllocNode *n = (AllocNode *)heapAlloc(lbl_801A8760, arg2 + 0x10);
    AllocNode *next;
    AllocNode *head;
    if (n == NULL) {
        return NULL;
    }
    head = (AllocNode *)&lbl_801A8778 + arg0;
    next = head->next;
    n->next = next;
    n->prev = head;
    next->prev = n;
    head->next = n;
    n->unk8 = (s32)arg1;
    n->unkC = 0;
    return (s32 *)(n + 1);
}

s32 *taskCreate(s32 arg0, void *arg1, s32 arg2) {
    AllocNode *n = (AllocNode *)heapAlloc(lbl_801A8760, arg2 + 0x10);
    AllocNode *tail;
    AllocNode *next;
    AllocNode *base;
    if (n == NULL) {
        return NULL;
    }
    base = (AllocNode *)&lbl_801A8778;
    tail = base[(arg0 + 1) % 30].prev;
    next = tail->next;
    n->next = next;
    n->prev = tail;
    next->prev = n;
    tail->next = n;
    n->unk8 = (s32)arg1;
    n->unkC = 0;
    return (s32 *)(n + 1);
}

void taskPoolCreate(s32 arg0, s32 arg1) {
    void poolCreate(s32, s32);
    poolCreate(arg0, arg1 + 0x10);
}

s32 *taskCreateFromPool(s32 arg0, s32 arg1, AllocNode **arg2) {
    AllocNode *n;
    AllocNode *tail;
    AllocNode *next;
    AllocNode *head = *arg2;
    AllocNode *base;
    if (head == NULL) {
        n = NULL;
    } else {
        n = (AllocNode *)((char *)head + 4);
        *arg2 = *(AllocNode **)head;
    }
    if (n == NULL) {
        return NULL;
    }
    base = (AllocNode *)&lbl_801A8778;
    tail = (base + (arg0 + 1) % 30)->prev;
    next = tail->next;
    n->next = next;
    n->prev = tail;
    next->prev = n;
    tail->next = n;
    n->unk8 = arg1;
    n->unkC = 0;
    n->unkC = (s32)arg2;
    return (s32 *)(n + 1);
}

static inline void LinkNode(AllocNode *prev, AllocNode *n, AllocNode *next) {
    n->next = prev->next;
    n->prev = prev;
    next->prev = n;
    prev->next = n;
    n->unk8 = 0;
    n->unkC = 0;
}

static inline void InitNode(AllocNode *n) {
    n->next = n;
    n->prev = n;
    n->unk8 = 0;
    n->unkC = 0;
}

static inline void InitNodeLists(void) {
    int i;
    AllocNode *base = lbl_801A8778;
    AllocNode *head;
    InitNode(base);
    for (i = 0; i < 29; i++) {
        head = base + i;
        LinkNode(head, base + i + 1, head->next);
    }
}

void taskInit(void) {
    extern s32 lbl_801FF478;
    lbl_801FF478 = 0;
    InitNodeLists();
}

void taskRunAll(void) {
    Node *p = (Node *)&lbl_801A8778;
    Node *next;
    s32 pad[2];
    for (;;) {
        next = p->next;
        if (((ObjA3 *)p)->f8 != NULL) {
            ((ObjA3 *)p)->f8((char *)p + 0x10, 0);
        }
        if (next == (Node *)&lbl_801A8778) break;
        p = next;
    }
}

void taskRunLists(s32 a, s32 b) {
    Node *q;
    Node *p = (Node *)((char *)&lbl_801A8778 + a * 16);
    s32 i;
    s32 pad[2];
    for (i = a; i < b; i++) {
        q = p;
        for (;;) {
            q = q->next;
            if (((ObjA3 *)q)->f8 == NULL) break;
            ((ObjA3 *)q)->f8((char *)q + 0x10, 0);
        }
        p = (Node *)((char *)p + 0x10);
    }
}

void taskRun(void *arg0) {
    if (*(void (**)(void *, s32))((char *)arg0 - 8) != NULL) {
        (*(void (**)(void *, s32))((char *)arg0 - 8))(arg0, 0);
    }
}

s32 taskReply(void) {
    extern s32 lbl_801FF478;
    lbl_801FF478 += 1;
    return lbl_801FF478;
}

s32 taskSendAll(s32 arg0) {
    extern s32 lbl_801FF478;
    s32 r = -1;
    Node *next;
    Node *p = (Node *)&lbl_801A8778;
    s32 pad[2];
    lbl_801FF478 = 0;
    for (;;) {
        void *o;
        next = p->next;
        if (((ObjA3 *)p)->f8 != NULL) {
            o = (char *)p + 0x10;
            r = ((s32 (*)(void *, s32))((ObjA3 *)p)->f8)(o, arg0);
        }
        if (next == (Node *)&lbl_801A8778) break;
        p = next;
    }
    return r;
}

s32 taskSendAllMax(s32 arg0, s32 arg1) {
    extern s32 lbl_801FF478;
    Node *p;
    Node *next;
    s32 r;
    s32 pad[2];
    r = -1;
    lbl_801FF478 = 0;
    p = (Node *)&lbl_801A8778;
    for (;;) {
        void *o;
        next = p->next;
        if (((ObjA3 *)p)->f8 != NULL) {
            o = (char *)p + 0x10;
            r = ((s32 (*)(void *, s32))((ObjA3 *)p)->f8)(o, arg0);
            if (arg1 != 0 && lbl_801FF478 >= arg1) break;
        }
        if (next == (Node *)&lbl_801A8778) break;
        p = next;
    }
    return r;
}

s32 taskSend(void *arg0) {
    s32 r = -1;
    if (((s32 (**)(void *))arg0)[-2] != NULL) {
        r = ((s32 (**)(void *))arg0)[-2](arg0);
    }
    return r;
}

s32 taskSendList(s32 arg0, s32 arg1, s32 arg2) {
    extern s32 lbl_801FF478;
    Node *p;
    s32 r;
    s32 pad[2];
    lbl_801FF478 = 0;
    p = (Node *)((char *)&lbl_801A8778 + arg0 * 16);
    r = -1;
    for (;;) {
        void *o;
        p = p->next;
        if (((ObjA3 *)p)->f8 == NULL) break;
        o = (char *)p + 0x10;
        r = ((s32 (*)(void *, s32))((ObjA3 *)p)->f8)(o, arg1);
        if (arg2 != 0 && lbl_801FF478 >= arg2) break;
    }
    return r;
}

void taskDelete(arg0)
void *arg0;
{
    extern char lbl_801A8760[];
    extern void heapFree(void *, void *);
    char *p = (char *)arg0 - 0x10;
    void **owner;
    void **node;
    void **prev;
    void **next;
    next = *(void ***)p;
    prev = *(void ***)(p + 4);
    *prev = next;
    next[1] = prev;
    owner = ((void ***)arg0)[-1];
    if (owner != 0) {
        node = (void **)arg0 - 5;
        *node = *owner;
        *owner = node;
    } else {
        heapFree(lbl_801A8760, p);
    }
}

void *taskFind(u32 arg0) {
    Node *p = (Node *)&lbl_801A8778;
    for (;;) {
        p = p->next;
        if (p == (Node *)&lbl_801A8778) break;
        if (p->unk8 == arg0) return (char *)p + 0x10;
    }
    return NULL;
}

int taskGetCount(void) {
    Node *p = (Node *)&lbl_801A8778;
    int n = 0;
    for (;;) {
        p = p->next;
        if (p == (Node *)&lbl_801A8778) break;
        if (p->unk8 != 0) n++;
    }
    return n;
}

void taskReportList(Node *head) {
    Node *p = head;
    int n = 0;
    for (;;) {
        p = p->next;
        if (p->unk8 != 0) {
            n++;
            continue;
        }
        if (p == head) break;
    }
}

#pragma push
#pragma dont_inline on
void taskReport(void) {
    taskReportList((Node *)&lbl_801A8778);
}
#pragma pop
