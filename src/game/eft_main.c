/* 0x800C9C24-0x800CA500. Original file name, from an assert; boundaries from constant pools. */
#include "common.h"
#include "auto/text_8000709C.h"
#include "game/eft_main.h"
#include "sysdolphin/baselib/debug.h"
#include "dolphin/dtk.h"
#include "dolphin/gx.h"
#include "dolphin/mtx.h"
#include "auto/text_80006680.h"
extern s32 fxAnimPool;
extern s32 fxHitPool;
extern s32 fxModelPool;
extern s32 fxScriptPool;
extern s32 fxSparkPool;

typedef struct Unk911F8 { struct Unk911F8 *prev; struct Unk911F8 *next; s32 a; u32 flags; s32 (*cb)(void); } Unk911F8;
s32 poolCreate(s32 arg0, s32 arg1);
void fxPoolInit(void) {
    s32 poolCreate(M2C_UNK, M2C_UNK);
    fxTaskPool = taskPoolCreate(0x3C, 0x70);
    fxTrailTaskPool = taskPoolCreate(0x18, 0x78);
    fxTrailMultiTaskPool = taskPoolCreate(0x10, 0x38);
    fxTrailClawTaskPool = taskPoolCreate(0x10, 0x11C);
    fxTrailGlowTaskPool = taskPoolCreate(0x10, 0x48);
    fxTrailBoltTaskPool = taskPoolCreate(0x18, 0x58);
    fxSparkTaskPool = taskPoolCreate(0x18, 0x70);
    fxBoltTaskPool = taskPoolCreate(0x28, 0x90);
    fxBoltEntryPool = poolCreate(0x320, 0x18);
    fxBoltPool = poolCreate(0x12C, 0x70);
    fxSparkPool = poolCreate(0x78, 0x44);
    fxScriptPool = poolCreate(0x8C, 0x70);
    fxModelPool = poolCreate(0x8C, 0x10);
    fxOpModelPool = poolCreate(0x78, 0xA4);
    fxAnimPool = poolCreate(0x190, 0x48);
    parFollowPool = poolCreate(4, 0x14);
    fxHitPool = poolCreate(0x20, 0x40);
}

void fxPoolFree(void) {
    heapFree((Blk **) mainHeap, (Blk *) fxTaskPool);
    heapFree((Blk **) mainHeap, (Blk *) fxTrailTaskPool);
    heapFree((Blk **) mainHeap, (Blk *) fxTrailMultiTaskPool);
    heapFree((Blk **) mainHeap, (Blk *) fxTrailClawTaskPool);
    heapFree((Blk **) mainHeap, (Blk *) fxTrailGlowTaskPool);
    heapFree((Blk **) mainHeap, (Blk *) fxTrailBoltTaskPool);
    heapFree((Blk **) mainHeap, (Blk *) fxSparkTaskPool);
    heapFree((Blk **) mainHeap, (Blk *) fxBoltTaskPool);
    heapFree((Blk **) mainHeap, (Blk *) fxBoltEntryPool);
    heapFree((Blk **) mainHeap, (Blk *) fxBoltPool);
    heapFree((Blk **) mainHeap, (Blk *) fxSparkPool);
    heapFree((Blk **) mainHeap, (Blk *) fxScriptPool);
    heapFree((Blk **) mainHeap, (Blk *) fxModelPool);
    heapFree((Blk **) mainHeap, (Blk *) fxOpModelPool);
    heapFree((Blk **) mainHeap, (Blk *) fxAnimPool);
    heapFree((Blk **) mainHeap, (Blk *) parFollowPool);
    heapFree((Blk **) mainHeap, (Blk *) fxHitPool);
}

void fn_800C9E48(void *unused0) {

}

extern char lbl_8019A930[];
extern char lbl_801FEE90[1];
void fxTexInitObj(void *arg0, S9E4C *arg1, s32 arg2, s32 arg3) {
    char sp20[16];
    u32 type = arg1->type;

    switch (type) {
    case 8:
    case 9: {
        s32 *p = &arg1->items[arg1->count];
        type = (type == 8) ? 0x10 : 0x100;
        GXInitTlutObj((GXTlutObj *) sp20, (void *) p[arg3], arg1->tlutFormat, (u16)type);
        GXLoadTlut((GXTlutObj *) sp20, 0);
        GXInitTexObjCI(arg0, (void *) arg1->items[arg2], (u16)arg1->unkC, (u16)arg1->unk10, arg1->type, 0, 0, 0, 0);
        break;
    }
    case 0: case 1: case 2: case 3: case 4: case 5: case 6: case 14:
        GXInitTexObj(arg0, (void *) arg1->items[arg2], (u16)arg1->unkC, (u16)arg1->unk10, arg1->type, 0, 0, 0);
        break;
    default:
        __assert(lbl_8019A930, 0x140, lbl_801FEE90);
        break;
    }
}

void fxTexLoad(S9E4C *arg0, s32 arg1, s32 arg2, s32 arg3) {
    char sp40[16];
    char sp20[32];
    u32 type = arg0->type;

    switch (type) {
    case 8:
    case 9: {
        s32 *p = &arg0->items[arg0->count];
        type = (type == 8) ? 0x10 : 0x100;
        GXInitTlutObj((GXTlutObj *) sp40, (void *) p[arg2], arg0->tlutFormat, (u16)type);
        GXLoadTlut((GXTlutObj *) sp40, 0);
        GXInitTexObjCI((GXTexObj *) sp20, (void *) arg0->items[arg1], (u16)arg0->unkC, (u16)arg0->unk10, arg0->type, 0, 0, 0, 0);
        break;
    }
    case 0: case 1: case 2: case 3: case 4: case 5: case 6: case 14:
        GXInitTexObj((GXTexObj *) sp20, (void *) arg0->items[arg1], (u16)arg0->unkC, (u16)arg0->unk10, arg0->type, 0, 0, 0);
        break;
    default:
        __assert(lbl_8019A930, 0x16C, lbl_801FEE90);
        break;
    }
    GXLoadTexObj((GXTexObj *) sp20, arg3);
}

void fxProject(char *a, char *b, f32 *c) {
    extern void GXProject(void *, void *, void *, void *, void *, void *, f32, f32, f32); /* used differently here than in its header */
    char sp94[0x30];
    char sp54[0x40];
    char sp34[0x20];
    char sp14[0x20];
    HSD_CObjGetViewingMtx(b, sp94);
    fxPackProjection((f32 *)sp34, (f32 *)sp54, fxMakeProjection(b, (s32)sp54));
    fxPackViewport(sp14, b);
    GXProject(sp94, sp34, sp14, a, a + 4, a + 8, c[0], c[1], c[2]);
}

s32 fxMakeProjection(char *p, s32 arg1) {
    s32 r;
    switch (*(u8 *)(p + 0x50)) {
    case 1:
        r = 0;
        C_MTXPerspective((f32 (*)[4]) arg1, *(f32 *)(p + 0x40), *(f32 *)(p + 0x44), *(f32 *)(p + 0x38), *(f32 *)(p + 0x3C));
        break;
    case 2:
        r = 0;
        C_MTXFrustum((f32 (*)[4]) arg1, *(f32 *)(p + 0x40), *(f32 *)(p + 0x44), *(f32 *)(p + 0x48), *(f32 *)(p + 0x4C), *(f32 *)(p + 0x38), *(f32 *)(p + 0x3C));
        break;
    case 3:
        r = 1;
        C_MTXOrtho((f32 (*)[4]) arg1, *(f32 *)(p + 0x40), *(f32 *)(p + 0x44), *(f32 *)(p + 0x48), *(f32 *)(p + 0x4C), *(f32 *)(p + 0x38), *(f32 *)(p + 0x3C));
        break;
    }
    return r;
}

void fxPackProjection(f32 *d, f32 *s, s32 n) {
    switch (n) {
    case 0:
        d[0] = 0.0f;
        d[1] = s[0];
        d[2] = s[2];
        d[3] = s[5];
        d[4] = s[6];
        d[5] = s[10];
        d[6] = s[11];
        break;
    case 1:
        d[0] = 1.0f;
        d[1] = s[0];
        d[2] = s[3];
        d[3] = s[5];
        d[4] = s[7];
        d[5] = s[10];
        d[6] = s[11];
        break;
    }
}

void fxPackViewport(void *arg0, void *arg1) {
    M2C_FIELD(arg0, f32 *, 0) = (f32) M2C_FIELD(arg1, f32 *, 0xC);
    M2C_FIELD(arg0, f32 *, 4) = (f32) M2C_FIELD(arg1, f32 *, 0x14);
    M2C_FIELD(arg0, f32 *, 8) = (f32) M2C_FIELD(arg1, f32 *, 0x10);
    M2C_FIELD(arg0, f32 *, 0xC) = (f32) M2C_FIELD(arg1, f32 *, 0x18);
    M2C_FIELD(arg0, f32 *, 0x10) = 0.0f;
    M2C_FIELD(arg0, f32 *, 0x14) = 1.0f;
}

s32 fxTestDepth(char *p, f32 *c, u32 arg2) {
    extern void GXPeekZ(u32, u32, u32 *); /* used differently here than in its header */
    extern void GXProject(void *, void *, void *, void *, void *, void *, f32, f32, f32); /* used differently here than in its header */
    char spB8[0x20];
    f32 sp98[8];
    char sp68[0x30];
    char sp28[0x40];
    f32 o[3];
    u32 sp18[2];
    s32 n;
    f32 t;
    s32 a, b, m;
    HSD_CObjGetViewingMtx((s32)p, sp68);
    switch (*(u8 *)(p + 0x50)) {
    case 1:
        n = 0;
        C_MTXPerspective((f32 (*)[4]) ((s32)sp28), *(f32 *)(p + 0x40), *(f32 *)(p + 0x44), *(f32 *)(p + 0x38), *(f32 *)(p + 0x3C));
        break;
    case 2:
        n = 0;
        C_MTXFrustum((f32 (*)[4]) ((s32)sp28), *(f32 *)(p + 0x40), *(f32 *)(p + 0x44), *(f32 *)(p + 0x48), *(f32 *)(p + 0x4C), *(f32 *)(p + 0x38), *(f32 *)(p + 0x3C));
        break;
    case 3:
        n = 1;
        C_MTXOrtho((f32 (*)[4]) ((s32)sp28), *(f32 *)(p + 0x40), *(f32 *)(p + 0x44), *(f32 *)(p + 0x48), *(f32 *)(p + 0x4C), *(f32 *)(p + 0x38), *(f32 *)(p + 0x3C));
        break;
    }
    fxPackProjection((f32 *)spB8, (f32 *)sp28, n);
    sp98[0] = *(f32 *)(p + 0xC);
    sp98[1] = *(f32 *)(p + 0x14);
    sp98[2] = *(f32 *)(p + 0x10);
    sp98[3] = *(f32 *)(p + 0x18);
    sp98[4] = 0.0f;
    sp98[5] = 1.0f;
    GXProject(sp68, spB8, sp98, &o[0], &o[1], &o[2], c[0], c[1], c[2]);
    if (o[0] < *(f32 *)(p + 0xC) || o[0] > *(f32 *)(p + 0x10)) {
        return 1;
    }
    if (o[1] < *(f32 *)(p + 0x14) || o[1] > *(f32 *)(p + 0x18)) {
        return 1;
    }
    GXPeekZ((s32)o[0], (s32)o[1], &sp18[1]);
    t = 16777215.0f * o[2];
    a = __cvt_fp2unsigned(t);
    if (sp18[1] < __cvt_fp2unsigned(t)) {
        b = sp18[1] - a;
        m = b >> 31;
        if ((u32)((m ^ b) - m) > arg2) {
            return 1;
        }
    }
    return 0;
}
