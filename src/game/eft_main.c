/* 0x800C9C24-0x800CA500. Original file name, from an assert; boundaries from constant pools. */
#include "common.h"
#include "auto/text_8000709C.h"
#include "game/eft_main.h"
#include "sysdolphin/baselib/debug.h"

typedef struct S9E4C {
    s32 count;
    s32 type;
    s32 tlutFormat;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    s32 items[1];
} S9E4C;
typedef struct S9E4C *A9E4C;
typedef struct Unk911F8 { struct Unk911F8 *prev; struct Unk911F8 *next; s32 a; u32 flags; s32 (*cb)(void); } Unk911F8;
extern char mainHeap[];
void heapFree();
s32 poolCreate(s32 arg0, s32 arg1);
extern void heapFree(void *, s32);
extern s32 DTKQueueTrack(s32 arg0, Unk911F8 *arg1, u32 arg2, s32 (*arg3)(void));
extern void GXInitTexObj(void *, s32, u16, u16, u16, s32, s32, s32);
extern void GXLoadTexObj(void *, s32);
void fxPoolInit(void) {
    s32 poolCreate(M2C_UNK, M2C_UNK);
    extern s32 fxHitPool;
    extern s32 parFollowPool;
    extern s32 fxAnimPool;
    extern s32 fxOpModelPool;
    extern s32 fxModelPool;
    extern s32 fxScriptPool;
    extern s32 fxSparkPool;
    extern s32 fxBoltPool;
    extern s32 fxBoltEntryPool;
    extern s32 fxBoltTaskPool;
    extern s32 fxSparkTaskPool;
    extern s32 fxTrailBoltTaskPool;
    extern s32 fxTrailGlowTaskPool;
    extern s32 fxTrailClawTaskPool;
    extern s32 fxTrailMultiTaskPool;
    extern s32 fxTrailTaskPool;
    extern s32 fxTaskPool;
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
    M2C_UNK heapFree(void *, s32);
    extern char mainHeap[];
    extern s32 fxHitPool;
    extern s32 parFollowPool;
    extern s32 fxAnimPool;
    extern s32 fxOpModelPool;
    extern s32 fxModelPool;
    extern s32 fxScriptPool;
    extern s32 fxSparkPool;
    extern s32 fxBoltPool;
    extern s32 fxBoltEntryPool;
    extern s32 fxBoltTaskPool;
    extern s32 fxSparkTaskPool;
    extern s32 fxTrailBoltTaskPool;
    extern s32 fxTrailGlowTaskPool;
    extern s32 fxTrailClawTaskPool;
    extern s32 fxTrailMultiTaskPool;
    extern s32 fxTrailTaskPool;
    extern s32 fxTaskPool;
    heapFree(mainHeap, fxTaskPool);
    heapFree(mainHeap, fxTrailTaskPool);
    heapFree(mainHeap, fxTrailMultiTaskPool);
    heapFree(mainHeap, fxTrailClawTaskPool);
    heapFree(mainHeap, fxTrailGlowTaskPool);
    heapFree(mainHeap, fxTrailBoltTaskPool);
    heapFree(mainHeap, fxSparkTaskPool);
    heapFree(mainHeap, fxBoltTaskPool);
    heapFree(mainHeap, fxBoltEntryPool);
    heapFree(mainHeap, fxBoltPool);
    heapFree(mainHeap, fxSparkPool);
    heapFree(mainHeap, fxScriptPool);
    heapFree(mainHeap, fxModelPool);
    heapFree(mainHeap, fxOpModelPool);
    heapFree(mainHeap, fxAnimPool);
    heapFree(mainHeap, parFollowPool);
    heapFree(mainHeap, fxHitPool);
}

void fn_800C9E48(void *unused0) {

}

extern void GXInitTexObjCI(void *, s32, u16, u16, s32, s32, s32, s32, s32);
extern void GXInitTlutObj(void *, s32, s32, u16);
extern void GXLoadTlut(void *, s32);
extern char lbl_8019A930[];
extern char lbl_801FEE90[1];
void fxTexInitObj(void *arg0, S9E4C *arg1, s32 arg2, s32 arg3) {
    extern void GXInitTexObj(void *, s32, u16, u16, s32, s32, s32, s32);
    char sp20[16];
    u32 type = arg1->type;

    switch (type) {
    case 8:
    case 9: {
        s32 *p = &arg1->items[arg1->count];
        type = (type == 8) ? 0x10 : 0x100;
        GXInitTlutObj(sp20, p[arg3], arg1->tlutFormat, (u16)type);
        GXLoadTlut(sp20, 0);
        GXInitTexObjCI(arg0, arg1->items[arg2], (u16)arg1->unkC, (u16)arg1->unk10, arg1->type, 0, 0, 0, 0);
        break;
    }
    case 0: case 1: case 2: case 3: case 4: case 5: case 6: case 14:
        GXInitTexObj(arg0, arg1->items[arg2], (u16)arg1->unkC, (u16)arg1->unk10, arg1->type, 0, 0, 0);
        break;
    default:
        __assert(lbl_8019A930, 0x140, lbl_801FEE90);
        break;
    }
}

void fxTexLoad(S9E4C *arg0, s32 arg1, s32 arg2, s32 arg3) {
    extern void GXInitTexObj(void *, s32, u16, u16, s32, s32, s32, s32);
    char sp40[16];
    char sp20[32];
    u32 type = arg0->type;

    switch (type) {
    case 8:
    case 9: {
        s32 *p = &arg0->items[arg0->count];
        type = (type == 8) ? 0x10 : 0x100;
        GXInitTlutObj(sp40, p[arg2], arg0->tlutFormat, (u16)type);
        GXLoadTlut(sp40, 0);
        GXInitTexObjCI(sp20, arg0->items[arg1], (u16)arg0->unkC, (u16)arg0->unk10, arg0->type, 0, 0, 0, 0);
        break;
    }
    case 0: case 1: case 2: case 3: case 4: case 5: case 6: case 14:
        GXInitTexObj(sp20, arg0->items[arg1], (u16)arg0->unkC, (u16)arg0->unk10, arg0->type, 0, 0, 0);
        break;
    default:
        __assert(lbl_8019A930, 0x16C, lbl_801FEE90);
        break;
    }
    GXLoadTexObj(sp20, arg3);
}

extern void GXProject(void *, void *, void *, void *, void *, void *, f32, f32, f32);
void fxProject(char *a, char *b, f32 *c) {
    char sp94[0x30];
    char sp54[0x40];
    char sp34[0x20];
    char sp14[0x20];
    HSD_CObjGetViewingMtx(b, sp94);
    fxPackProjection((f32 *)sp34, (f32 *)sp54, fxMakeProjection(b, (s32)sp54));
    fxPackViewport(sp14, b);
    GXProject(sp94, sp34, sp14, a, a + 4, a + 8, c[0], c[1], c[2]);
}

extern void C_MTXFrustum(s32, f32, f32, f32, f32, f32, f32);
extern void C_MTXPerspective(s32, f32, f32, f32, f32);
extern void C_MTXOrtho(s32, f32, f32, f32, f32, f32, f32);
s32 fxMakeProjection(char *p, s32 arg1) {
    s32 r;
    switch (*(u8 *)(p + 0x50)) {
    case 1:
        r = 0;
        C_MTXPerspective(arg1, *(f32 *)(p + 0x40), *(f32 *)(p + 0x44), *(f32 *)(p + 0x38), *(f32 *)(p + 0x3C));
        break;
    case 2:
        r = 0;
        C_MTXFrustum(arg1, *(f32 *)(p + 0x40), *(f32 *)(p + 0x44), *(f32 *)(p + 0x48), *(f32 *)(p + 0x4C), *(f32 *)(p + 0x38), *(f32 *)(p + 0x3C));
        break;
    case 3:
        r = 1;
        C_MTXOrtho(arg1, *(f32 *)(p + 0x40), *(f32 *)(p + 0x44), *(f32 *)(p + 0x48), *(f32 *)(p + 0x4C), *(f32 *)(p + 0x38), *(f32 *)(p + 0x3C));
        break;
    }
    return r;
}

extern void GXProject(void *, void *, void *, void *, void *, void *, f32, f32, f32);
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

extern void GXPeekZ(u32, u32, u32 *);
s32 fxTestDepth(char *p, f32 *c, u32 arg2) {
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
        C_MTXPerspective((s32)sp28, *(f32 *)(p + 0x40), *(f32 *)(p + 0x44), *(f32 *)(p + 0x38), *(f32 *)(p + 0x3C));
        break;
    case 2:
        n = 0;
        C_MTXFrustum((s32)sp28, *(f32 *)(p + 0x40), *(f32 *)(p + 0x44), *(f32 *)(p + 0x48), *(f32 *)(p + 0x4C), *(f32 *)(p + 0x38), *(f32 *)(p + 0x3C));
        break;
    case 3:
        n = 1;
        C_MTXOrtho((s32)sp28, *(f32 *)(p + 0x40), *(f32 *)(p + 0x44), *(f32 *)(p + 0x48), *(f32 *)(p + 0x4C), *(f32 *)(p + 0x38), *(f32 *)(p + 0x3C));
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
