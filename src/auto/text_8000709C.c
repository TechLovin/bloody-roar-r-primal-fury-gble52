/* 0x8000709C-0x800086DC. Original file name unknown; boundaries from constant pools. */
#include "common.h"

extern void *memcpy(void *, const void *, unsigned long);
extern void *memcpy(void *, const void *, u32);
typedef struct Fn7BB0Node { struct Fn7BB0Node *next; s32 unk4; u32 unk8; s32 unkC; } Fn7BB0Node;
void GXBegin(u32, u32, u16);
typedef struct HeapBlk { struct HeapBlk *next; struct HeapBlk *prev; u32 size; s32 used; } HeapBlk;
typedef struct AllocNode { struct AllocNode *next; struct AllocNode *prev; s32 unk8; s32 unkC; } AllocNode;
typedef struct Pool { void **head; void **first; s32 count; s32 size; } Pool;
s32 fn_800083E8(s32 n);
typedef struct Node { struct Node *next; int unk4; u32 unk8; } Node;
typedef struct Blk { struct Blk *a; struct Blk *b; s32 size; s32 c; } Blk;
typedef struct Hdr { Blk *a; Blk *b; Blk *c; s32 d; s32 e; s32 f; } Hdr;
extern void fn_8000878C(void);
extern void fn_80164820(void *);
extern void *fn_8000B380(void);
extern void fn_80164D98(void);
extern void **lbl_801FF470;
extern Node lbl_801A8778;
extern char lbl_801A8760[];
extern int fn_80007870();
s32 *fn_80007F88(s32, void *, s32);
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
void fn_8000709C(void) {
    void fn_80009A48();
    void HSD_VISetBlack();
    void HSD_VISetUserPostRetraceCallback(void *);
    extern char fn_800098EC[];
    fn_80009A48(0);
    HSD_VISetBlack(0);
    HSD_VISetUserPostRetraceCallback(fn_800098EC);
    lbl_801FF340 = &lbl_801FF338;
}

void fn_800070DC(void) {
    M2C_UNK HSD_VISetUserPostRetraceCallback(M2C_UNK);
    HSD_VISetBlack(1);
    HSD_VISetUserPostRetraceCallback(0);
}

u8 fn_80007108(void) {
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

void fn_80007178(void) {
    s32 t = *(s32 *)(lbl_801A8D78 + 0x38);
    s32 fn_80150484();
    void fn_80007624();
    void HSD_StartRender();
    void fn_80007628();
    void fn_8014F6A8();
    void HSD_PerfSetDrawTime();
    void fn_80150234();
    void fn_80008310();
    void fn_800A3E4C();
    *(s32 *)(lbl_801A8D78 + 0x38) = t + 1;
    fn_80007624(0, t, lbl_801A8D78);
    if (fn_80150484() != 0) {
        lbl_801FF340 = &lbl_801FF33C;
        if (*(u16 *)(lbl_801FAEA0 + 8) <= 0x108 || lbl_801FAEA0[0x19] == 0) {
            HSD_StartRender(0);
            fn_80007628(0);
            fn_8014F6A8();
            if (lbl_801AA188[0] != 0) {
                HSD_PerfSetDrawTime();
            }
        } else {
            HSD_StartRender(1);
            fn_80007628(0);
            fn_8014F6A8();
            fn_80150234(1);
            HSD_StartRender(2);
            fn_80007628(0);
            fn_8014F6A8();
            if (lbl_801AA188[0] != 0) {
                HSD_PerfSetDrawTime();
            }
        }
        fn_80008310(0x19, 0x1E);
        lbl_801FF340 = &lbl_801FF338;
    }
    fn_800A3E4C();
}

void fn_8000726C(void) {
    void HSD_PerfSetCPUTime();
    s32 fn_80150484();
    void fn_801504D4();
    void fn_80150234();
    void fn_801502DC();
    extern s16 lbl_801AA188[];
    extern u8 lbl_801FAEA0[];
    if (lbl_801AA188[0] != 0) {
        HSD_PerfSetCPUTime();
    }
    if (fn_80150484() != 0) {
        if (*(u16 *)(lbl_801FAEA0 + 8) <= 0x108 || lbl_801FAEA0[0x19] == 0) {
            fn_801504D4();
            fn_80150234(0);
            fn_801502DC();
            return;
        }
        fn_801504D4();
        fn_80150234(2);
        fn_801502DC();
    }
}

void fn_800072EC(void) {
    void HSD_PerfSetCPUTime();
    s32 fn_80150484();
    void fn_801504D4();
    void fn_80150234();
    void fn_801502DC();
    void fn_80007624();
    void HSD_StartRender();
    void fn_80007628();
    void fn_8014F6A8();
    void HSD_PerfSetDrawTime();
    void fn_80008310();
    void fn_800A3E4C();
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
            fn_80007628(0);
            fn_8014F6A8();
            if (lbl_801AA188[0] != 0) {
                HSD_PerfSetDrawTime();
            }
            fn_80008310(0x19, 0x1E);
            fn_801504D4();
            fn_80150234(0);
            fn_801502DC();
        } else {
            HSD_StartRender(1);
            fn_80007628(0);
            fn_8014F6A8();
            fn_80150234(1);
            HSD_StartRender(2);
            fn_80007628(0);
            fn_8014F6A8();
            if (lbl_801AA188[0] != 0) {
                HSD_PerfSetDrawTime();
            }
            fn_80008310(0x19, 0x1E);
            fn_801504D4();
            fn_80150234(2);
            fn_801502DC();
        }
        lbl_801FF340 = &lbl_801FF338;
    }
    fn_800A3E4C();
}

void fn_80007420(void) {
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
    void fn_80164D64(s32, s32, s32);
    void fn_801647FC(void *);
    void fn_800086DC(s32, s32);
    extern f32 lbl_80200150;
    extern f32 lbl_80200154;
    extern f32 lbl_80200158;
    extern f32 lbl_8020015C;
    extern f32 lbl_80200160;
    extern f32 lbl_80200164;
    f32 v[3];
    u8 sp1c[16];
    u8 sp14[8];
    u8 sp8[12];
    s32 o;
    f32 *p;

    o = HSD_CObjAlloc();
    HSD_CObjSetFlags(o, 0);
    HSD_CObjSetProjectionType(o, 3);
    HSD_CObjGetViewportf(o, sp1c);
    HSD_CObjGetScissor(o, sp14);
    HSD_CObjSetViewportfx4(o, lbl_80200150, lbl_80200154, lbl_80200150, lbl_80200158);
    HSD_CObjSetScissorx4(o, 0, 0x280, 0, 0x1E0);
    p = v;
    p[0] = lbl_80200150;
    p[1] = lbl_80200150;
    p[2] = lbl_8020015C;
    HSD_CObjSetEyePosition(o, p);
    p[0] = lbl_80200150;
    p[1] = lbl_80200150;
    p[2] = lbl_80200150;
    HSD_CObjSetInterest(o, p);
    HSD_CObjSetRoll(o, lbl_80200150);
    HSD_CObjSetNear(o, lbl_80200160);
    HSD_CObjSetFar(o, lbl_80200164);
    HSD_CObjSetOrtho(o, lbl_80200150, lbl_80200158, lbl_80200150, lbl_80200154);
    lbl_801FF470 = (void **)o;
    fn_80164D64(2, 1, 0);
    fn_801647FC(&fn_8000B380);
    fn_801647FC(&fn_80164D98);
    fn_800086DC(0, 0x100);
}

extern void fn_8000878C(void);
extern void fn_80164820(void *);
extern void fn_80164D98(void);
extern void **lbl_801FF470;
void fn_80007564(void) {
    void **temp_r31;
    s32 var_r0;
    u16 temp_r4;
    void *temp_r4_2;
    void *temp_r4_3;

    fn_8000878C();
    fn_80164820(&fn_8000B380);
    fn_80164820(&fn_80164D98);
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

void fn_80007678(s32);
void fn_80007628(s32 arg0) {
    void fn_8000E9FC();
    void fn_8016360C();
    if (*(u32 *)((u8 *)lbl_801A8D78 + 0x1370) & 1) {
        fn_8000E9FC();
    } else {
        fn_8016360C();
    }
    fn_80007678(arg0);
}

void fn_80007678(s32 arg0) {
    M2C_UNK fn_80007BB0(char *, s32, s32);
    M2C_UNK fn_80008EC4();
    M2C_UNK HSD_CObjEndCurrent();
    M2C_UNK HSD_CObjSetOrtho(void *, f32, f32, f32, f32);
    M2C_UNK fn_801648A8();
    M2C_UNK fn_80164C90();
    extern s16 lbl_801AA188[];
    extern f32 lbl_80200150;
    extern f32 lbl_80200154;
    extern f32 lbl_80200158;
    extern f32 lbl_80200168;
    extern f32 lbl_8020016C;
    extern f32 lbl_80200170;
    extern f32 lbl_80200174;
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
        HSD_CObjSetOrtho(lbl_801FF470, lbl_80200168, lbl_8020016C, lbl_80200170, lbl_80200174);
        HSD_CObjSetCurrent(lbl_801FF470);
        fn_80164C90();
        fn_801648A8();
    }
    if (!(var_r31 & 2)) {
        HSD_CObjSetOrtho(lbl_801FF470, lbl_80200150, lbl_80200158, lbl_80200150, lbl_80200154);
        HSD_CObjSetCurrent(lbl_801FF470);
        fn_80007BB0(lbl_801A8760, 0x14, 0x1C6);
    }
    if (!(var_r31 & 4)) {
        HSD_CObjSetOrtho(lbl_801FF470, lbl_80200150, lbl_80200158, lbl_80200150, lbl_80200154);
        HSD_CObjSetCurrent(lbl_801FF470);
        fn_80008EC4();
        HSD_CObjEndCurrent();
    }
}

void *memset(void *, int, unsigned long);
void fn_80007778(Hdr *arg0, Blk *arg1, s32 arg2) {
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

void fn_800077F8(arg0, arg1)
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

int fn_80007870(arg0, arg1)
Blk **arg0;
s32 arg1;
{
    Blk *start = *arg0;
    Blk *b = start;
    Blk *n;
    u32 rest;
    u32 avail;
    u32 want = (arg1 + 0x1F) & ~0x1F;
    int ret;
    for (;;) {
        if (b->c == 0) {
            avail = b->size - 0x20;
            if (avail >= want) {
                rest = avail - want;
                if (rest >= 0x60) {
                    n = (Blk *)((u8 *)b + want + 0x20);
                    n->c = 0;
                    n->b = b;
                    n->a = b->a;
                    n->size = rest;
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

void *fn_8000790C(char *heap, s32 size) {
    HeapBlk *nb;
    u32 bestSize = 0;
    HeapBlk *best = NULL;
    HeapBlk *head;
    HeapBlk *cur;
    s32 asz = (size + 0x1F) & ~0x1F;
    cur = (HeapBlk *)(heap + 4);
    head = cur;
    do {
        if (cur->used == 0 && bestSize < cur->size) {
            bestSize = cur->size;
            best = cur;
        }
        cur = cur->next;
    } while (cur != head);
    if (best == NULL || bestSize < (u32)(asz + 0x40)) {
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

void *fn_800079B4(void *arg0, void *arg1, int arg2) {
    extern void fn_800077F8(void *, void *);
    extern void *fn_80007870(void *, u32);
    extern void *memcpy(void *, const void *, u32);
    void *r;
    u32 sz = (arg2 + 0x1F) & ~0x1F;
    if (arg1 == 0) {
        r = fn_80007870(arg0, sz);
    } else {
        fn_800077F8(arg0, arg1);
        r = fn_80007870(arg0, sz);
        if (arg1 != r) {
            memcpy(r, arg1, sz);
        }
    }
    return r;
}

u32 fn_80007A48(char *arg0) {
    char *p = arg0 + 4;
    char *start = p;
    u32 best = 0;
    do {
        if (*(int *)(p + 0xC) == 0) {
            u32 t = *(u32 *)(p + 8) - 0x40;
            if (best < t) best = t;
        }
        p = *(char **)p;
    } while (p != start);
    return best;
}

void fn_80007A84(void *arg0) {
    s32 cnt = 0;
    AllocNode *next;
    AllocNode *head = (AllocNode *)((char *)arg0 + 4);
    AllocNode *n = head;
    do {
        next = n->next;
        switch (n->unkC) {
        case 0:
            cnt++;
            break;
        case 1:
            break;
        default:
            break;
        }
        n = next;
    } while (n != head);
    fn_80007A48(arg0);
    fn_80007A48(arg0);
}

s32 fn_80007B18(void *arg0) {
    AllocNode *n = (AllocNode *)((char *)arg0 + 4);
    AllocNode *head = n;
    s32 cnt = 0;
    do {
        switch (n->unkC) {
        case 0:
            cnt++;
            break;
        case 1:
            break;
        default:
            *(s32 *)1 = 0;
            break;
        }
        n = n->next;
    } while (n != head);
    return cnt;
}

s32 fn_80007B64(s32 arg0) {
    Node *head = (Node *)(arg0 + 4);
    Node *p = head;
    s32 a = 0;
    s32 z = 0;
    do {
        switch (*(s32 *)((char *)p + 0xC)) {
        case 1:
            a++;
            break;
        case 0:
            break;
        default:
            *(s32 *)1 = z;
            break;
        }
        p = p->next;
    } while (p != head);
    return a;
}

void fn_80007BB0(char *arg0, s32 arg1, s32 arg2) {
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

s32 fn_80007DA8(void *arg0, s32 arg1) {
    if ((u32)arg1 == 0U) {
        return 0;
    }
    return *(s32 *)(arg1 - 0x18) - 0x20;
}

void fn_80007E34(Pool *arg0, s32 arg1, s32 arg2);
s32 fn_80007DC4(s32 arg0, s32 arg1) {
    Pool *r = (Pool *)fn_80007870(lbl_801A8760, (((arg1 + 0x1F) & ~0x1F) + 4) * arg0 + 0x10);
    fn_80007E34(r, arg0, arg1);
    return (s32)r;
}

void fn_80007E34(Pool *arg0, s32 arg1, s32 arg2) {
    s32 size = (arg2 + 0x1F) & ~0x1F;
    char *p;
    s32 stride;
    u32 n;
    arg0->size = size;
    n = arg1 - 1;
    p = (char *)arg0 + 0x10;
    arg0->count = arg1;
    stride = size + 4;
    arg0->first = (void **)p;
    arg0->head = arg0->first;
    while (n > 0) {
        char *next = p + stride;
        *(char **)p = next;
        p = next;
        n--;
    }
    *(void **)p = NULL;
}

s32 *fn_80007EFC(s32 arg0, void *arg1, s32 arg2) {
    AllocNode *n = (AllocNode *)fn_80007870(lbl_801A8760, arg2 + 0x10);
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

s32 *fn_80007F88(s32 arg0, void *arg1, s32 arg2) {
    AllocNode *n = (AllocNode *)fn_80007870(lbl_801A8760, arg2 + 0x10);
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

void fn_80008040(s32 arg0, s32 arg1) {
    void fn_80007DC4(s32, s32);
    fn_80007DC4(arg0, arg1 + 0x10);
}

s32 *fn_80008064(s32 arg0, s32 arg1, AllocNode **arg2) {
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

void fn_800080FC(void) {
    extern s32 lbl_801FF478;
    AllocNode *p = (AllocNode *)&lbl_801A8778;
    s32 i;
    lbl_801FF478 = 0;
    p->next = p;
    p->prev = p;
    p->unk8 = 0;
    p->unkC = 0;
    for (i = 0; i < 29; i++) {
        AllocNode *n = p + 1;
        AllocNode *next = p->next;
        n->next = next;
        n->prev = p;
        next->prev = n;
        p->next = n;
        n->unk8 = 0;
        n->unkC = 0;
        p = n;
    }
}

void fn_800082A8(void) {
    Node *p = &lbl_801A8778;
    Node *next;
    s32 pad[2];
    for (;;) {
        next = p->next;
        if (((ObjA3 *)p)->f8 != NULL) {
            ((ObjA3 *)p)->f8((char *)p + 0x10, 0);
        }
        if (next == &lbl_801A8778) break;
        p = next;
    }
}

void fn_80008310(s32 a, s32 b) {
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

void fn_800083A0(void *arg0) {
    if (*(void (**)(void *, s32))((char *)arg0 - 8) != NULL) {
        (*(void (**)(void *, s32))((char *)arg0 - 8))(arg0, 0);
    }
}

s32 fn_800083D4(void) {
    extern s32 lbl_801FF478;
    lbl_801FF478 += 1;
    return lbl_801FF478;
}

s32 fn_800083E8(s32 arg0) {
    extern s32 lbl_801FF478;
    s32 r = -1;
    Node *next;
    Node *p = (Node *)&lbl_801A8778;
    s32 pad[2];
    lbl_801FF478 = 0;
    for (;;) {
        next = p->next;
        if (((ObjA3 *)p)->f8 != NULL) {
            r = ((s32 (*)(void *, s32))((ObjA3 *)p)->f8)((char *)p + 0x10, arg0);
        }
        if (next == (Node *)&lbl_801A8778) break;
        p = next;
    }
    return r;
}

s32 fn_80008468(s32 arg0, s32 arg1) {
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

s32 fn_80008508(void *arg0) {
    s32 r = -1;
    if (((s32 (**)(void *))arg0)[-2] != NULL) {
        r = ((s32 (**)(void *))arg0)[-2](arg0);
    }
    return r;
}

s32 fn_80008544(s32 arg0, s32 arg1, s32 arg2) {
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

void fn_800085D0(arg0)
void *arg0;
{
    extern char lbl_801A8760[];
    extern void fn_800077F8(void *);
    char *p = (char *)arg0 - 0x10;
    void **next = *(void ***)p;
    void **prev = *(void ***)(p + 4);
    void **owner;
    void **node;
    *prev = next;
    next[1] = prev;
    owner = ((void ***)arg0)[-1];
    if (owner != 0) {
        node = (void **)arg0 - 5;
        *node = *owner;
        *owner = node;
    } else {
        fn_800077F8(lbl_801A8760);
    }
}

void *fn_80008628(u32 arg0) {
    Node *p = &lbl_801A8778;
    for (;;) {
        p = p->next;
        if (p == &lbl_801A8778) break;
        if (p->unk8 == arg0) return (char *)p + 0x10;
    }
    return NULL;
}

int fn_8000865C(void) {
    Node *p = &lbl_801A8778;
    int n = 0;
    for (;;) {
        p = p->next;
        if (p == &lbl_801A8778) break;
        if (p->unk8 != 0) n++;
    }
    return n;
}

void fn_80008690(Node *head) {
    Node *p = head;
    do {
        p = p->next;
    } while (p->unk8 != 0 || p != head);
}

#pragma push
#pragma dont_inline on
void fn_800086B4(void) {
    fn_80008690(&lbl_801A8778);
}
#pragma pop
