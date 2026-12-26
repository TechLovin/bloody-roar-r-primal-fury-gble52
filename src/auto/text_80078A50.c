/* 0x80078A50-0x8007C6D4. Original file name unknown; boundaries from constant pools. */
#include "common.h"
#include "auto/text_80006680.h"
#include "auto/text_800086DC.h"
#include "auto/text_8000C85C.h"
#include "auto/text_8000DDBC.h"
#include "auto/text_80017E34.h"
#include "auto/text_80022F58.h"
#include "auto/text_8002BAB4.h"
#include "auto/text_8002E124.h"
#include "auto/text_8002FD08.h"
#include "auto/text_800315DC.h"
#include "auto/text_8003A81C.h"
#include "auto/text_8003B800.h"
#include "auto/text_8003CC08.h"
#include "auto/text_8003DD68.h"
#include "auto/text_8004FA64.h"
#include "auto/text_80051E30.h"
#include "auto/text_8005A654.h"
#include "auto/text_8005C244.h"
#include "auto/text_8006BDA8.h"
#include "auto/text_8006BEF8.h"
#include "auto/text_80089318.h"
#include "game/d_put.h"
#include "string.h"

static inline void cp8003F018(u32 n, void *src, void *dst) {
    memcpy(dst, src, n);
}


#define memcpy(d, s, n) cp8003F018(n, s, d)

#undef memcpy


/* Address of script data at an offset. */
static inline u32 *scriptPtr(Script *vm, u32 offset) {
    return (u32 *)(SCR_MAIN(vm)->script.code + offset);
}

u32 *scrOpText(Script *script, ScrThread *thread, u32 *p) {
    s32 *a;
    s32 *b;
    s32 *t;
    s32 pad[3];
    switch ((*p >> 16) & 0xFF) {
    case 0:
        p++;
        textPutStringPtr((u32)p);
        for (;;) {
            if (!(*p & 0xFF000000) || !(*p & 0xFF0000) || !(*p & 0xFF00) || !(*p & 0xFF)) {
                break;
            }
            p++;
        }
        p++;
        break;
    case 1:
        p = scrGetTwoOperands(script, thread, &a, &b, p);
        textPutNumber(*a, *b);
        break;
    case 2:
        p = scrGetTwoOperands(script, thread, &a, &b, p);
        t = thread->sp;
        textPutSizeDepth((u8)*a, (u8)*b, (s8)*t);
        thread->sp += 1;
        break;
    case 3:
        p = scrGetTwoOperands(script, thread, &a, &b, p);
        textPutSize((u8)*a, (u8)*b);
        break;
    case 4:
        p = scrGetOperand(script, thread, &a, p);
        textPutDepth((s8)*a);
        break;
    case 5: {
        s32 *dst;
        s32 *src;
        p = scrGetTwoOperands(script, thread, &a, &b, p);
        t = thread->sp;
        dst = a;
        src = b;
        textPutFontDef(t[1], (u32)dst, t[0], (u32)src);
        thread->sp += 2;
        break;
    }
    case 6:
        p = scrGetOperand(script, thread, &a, p);
        textPutColor(*a);
        break;
    case 7:
        p = scrGetTwoOperands(script, thread, &a, &b, p);
        t = thread->sp;
        textPutRGB((u8)*a, (u8)*b, (u8)*t);
        thread->sp += 1;
        break;
    case 8:
        p = scrGetOperand(script, thread, &a, p);
        textPutAlpha((u8)*a);
        break;
    case 9:
        p = scrGetOperand(script, thread, &a, p);
        textPutFont((u8)*a);
        break;
    case 10:
        p = scrGetTwoOperands(script, thread, &a, &b, p);
        t = thread->sp;
        textPutFontTex((u8)*a, (u8)*b, (u8)*t);
        thread->sp += 1;
        break;
    case 11:
        p = scrGetTwoOperands(script, thread, &a, &b, p);
        textPutPos((u16)*a, (u16)*b);
        break;
    case 12:
        p = scrGetOperand(script, thread, &a, p);
        textPutMoveX((s8)*a);
        break;
    case 13:
        p = scrGetOperand(script, thread, &a, p);
        textPutMoveY((s8)*a);
        break;
    case 14:
        p = scrGetTwoOperands(script, thread, &a, &b, p);
        textPutMoveX((s8)*a);
        textPutMoveY((s8)*b);
        break;
    case 15:
        p = scrGetOperand(script, thread, &a, p);
        textPutRenderMode((u8)*a);
        break;
    case 16:
        p = scrGetOperand(script, thread, &a, p);
        textPutFlags(*a);
        break;
    case 17:
        p = scrGetOperand(script, thread, &a, p);
        textPutFlagsAnd(*a);
        break;
    case 18:
        p = scrGetOperand(script, thread, &a, p);
        textPutFlagsAnd(~*a);
        break;
    case 19:
        p = scrGetOperand(script, thread, &a, p);
        textPutFlagsOr(*a);
        break;
    case 20:
        p = scrGetTwoOperands(script, thread, &a, &b, p);
        t = thread->sp;
        textPutCamViewport((s16)*a, (s16)*b, (s16)t[1], (s16)t[0]);
        thread->sp += 2;
        break;
    case 21:
        p = scrGetTwoOperands(script, thread, &a, &b, p);
        t = thread->sp;
        textPutCamPos(*t, *a, *b);
        thread->sp += 1;
        break;
    case 22:
        p = scrGetTwoOperands(script, thread, &a, &b, p);
        textPutCamFlags(*a, *b);
        break;
    case 23:
        p = scrGetTwoOperands(script, thread, &a, &b, p);
        textPutCamFlagsOr(*a, *b);
        break;
    case 24:
        p = scrGetTwoOperands(script, thread, &a, &b, p);
        textPutCamFlagsAnd(*a, *b);
        break;
    case 25:
        p = scrGetTwoOperands(script, thread, &a, &b, p);
        t = thread->sp;
        textPutViewport((s16)*a, (s16)*b, (s16)t[1], (s16)t[0]);
        thread->sp += 2;
        break;
    case 26:
        p = scrGetTwoOperands(script, thread, &a, &b, p);
        t = thread->sp;
        textPutScissor((s16)*a, (s16)*b, (s16)t[1], (s16)t[0]);
        thread->sp += 2;
        break;
    case 27:
        p = scrGetTwoOperands(script, thread, &a, &b, p);
        textPutPushPos((u16)*a, (u16)*b);
        break;
    case 28:
        textPutPopPos();
        p++;
        break;
    case 29:
        p = scrGetTwoOperands(script, thread, &a, &b, p);
        t = thread->sp;
        textPutSprite((u16)*a, (s16)*b, (s16)t[4], t[3], (s16)t[2], (s16)t[1], t[0]);
        thread->sp += 5;
        break;
    case 30: {
        s32 *q;
        p = scrGetTwoOperands(script, thread, &a, &b, p);
        q = (s32 *)(SCR_MAIN(script)->script.code + *p);
        if ((u32)*b != 0) {
            textPutMoveX((s8)q[0]);
            textPutMoveY((s8)q[1]);
        } else {
            textPutPos((u16)q[0], (u16)q[1]);
        }
        textPutSizeDepth((u8)q[2], (u8)q[3], (s8)q[4]);
        textPutColor(q[5]);
        textPutFlagsOr(q[6]);
        if ((u32)*a != 0) {
            textPutNumber(q[7], q[8]);
        } else {
            textPutStringPtr((u32)&q[7]);
        }
        textPutFlagsAnd(~q[6]);
        p++;
        break;
    }
    }
    return p;
}

static f32 scrPrimUV[4][2];

/* Sets the whole draw state from a block in the script data. */
static inline void applyDrawState(u32 *d, u32 indexed) {
    extern void spriteCurSetTex(u8, u8, u8);

    if (indexed != 0) {
        spriteBeginCentered(d[0], d[1]);
    } else {
        spriteBegin(d[0], d[1]);
    }
    spriteCurSetTex(d[2], d[3], d[4]);
    spriteCurSetPos(d[5], d[6]);
    spriteCurSetSize(d[7], d[8]);
    spriteCurSetColor(d[9]);
    spriteCurSetScale(((f32 *)d)[10]);
    spriteCurSetRotZ(((f32 *)d)[11]);
    spriteCurSetFlags(d[12]);
    if (d[12] & 0x1000) {
        spriteCurSetUV((f32 *) (d + 13));
    }
    spriteCurClear();
}

u32 *scrOpSprite(Script *script, ScrThread *thread, u32 *p) {
    extern void spriteCurSetTex(s32, s32, s32);
    u32 *q;
    u32 *t;
    u32 *a;
    u32 *b;
    switch ((u8)(*p >> 16)) {
    case 0:
        p = scrGetTwoOperands(script, thread, (s32 **) &a, (s32 **) &b, p);
        spriteBegin((u16)a[0], b[0]);
        break;
    case 1:
        p = scrGetTwoOperands(script, thread, (s32 **) &a, (s32 **) &b, p);
        spriteBeginCentered((u16)a[0], b[0]);
        break;
    case 2:
        p = scrGetTwoOperands(script, thread, (s32 **) &a, (s32 **) &b, p);
        t = (u32 *)thread->sp;
        spriteCurSetTex((u8)a[0], (u8)b[0], (u8)t[0]);
        thread->sp += 1;
        break;
    case 3:
        p = scrGetOperand(script, thread, (s32 **) &a, p);
        spriteCurSetTexFlags((u8)a[0]);
        break;
    case 4:
        p = scrGetOperand(script, thread, (s32 **) &a, p);
        spriteCurSetFlags(a[0]);
        break;
    case 5:
        p = scrGetOperand(script, thread, (s32 **) &a, p);
        spriteCurFlagsOr(a[0]);
        break;
    case 6:
        p = scrGetOperand(script, thread, (s32 **) &a, p);
        spriteCurFlagsAnd(a[0]);
        break;
    case 7:
        p = scrGetTwoOperands(script, thread, (s32 **) &a, (s32 **) &b, p);
        spriteCurSetPos((s16)a[0], (s16)b[0]);
        break;
    case 8:
        p = scrGetOperand(script, thread, (s32 **) &a, p);
        spriteCurSetZ((s16)a[0]);
        break;
    case 9:
        p = scrGetTwoOperands(script, thread, (s32 **) &a, (s32 **) &b, p);
        spriteCurSetSize((s16)a[0], (s16)b[0]);
        break;
    case 10:
        p = scrGetOperand(script, thread, (s32 **) &a, p);
        spriteCurSetColor(a[0]);
        break;
    case 11:
        p = scrGetTwoOperands(script, thread, (s32 **) &a, (s32 **) &b, p);
        t = (u32 *)thread->sp;
        spriteCurSetRGB((u8)a[0], (u8)b[0], (u8)t[0]);
        thread->sp += 1;
        break;
    case 12:
        p = scrGetOperand(script, thread, (s32 **) &a, p);
        spriteCurSetAlpha((u8)a[0]);
        break;
    case 13:
        p = scrGetOperand(script, thread, (s32 **) &a, p);
        spriteCurSetScale(((f32 *)a)[0]);
        break;
    case 14:
        p = scrGetOperand(script, thread, (s32 **) &a, p);
        spriteCurSetRotZ(((f32 *)a)[0]);
        break;
    case 15: {
        f32 fa;
        p = scrGetTwoOperands(script, thread, (s32 **) &a, (s32 **) &b, p);
        fa = ((f32 *)a)[0];
        spriteCurSetRot(b[0], fa);
        break;
    }
    case 16:
        q = scrGetTwoOperands(script, thread, (s32 **) &a, (s32 **) &b, p);
        scrPrimUV[*q][0] = ((f32 *)a)[0];
        scrPrimUV[*q][1] = ((f32 *)b)[0];
        spriteCurSetUV((f32 *) scrPrimUV);
        p = q + 1;
        break;
    case 17:
        p = scrGetOperand(script, thread, (s32 **) &a, p);
        memcpy(scrPrimUV, a, sizeof(scrPrimUV));
        spriteCurSetUV((f32 *) scrPrimUV);
        break;
    case 18:
        spriteCurClear();
        p += 1;
        break;
    case 19:
        p = scrGetOperand(script, thread, (s32 **) &a, p);
        spriteClearLayer(a[0]);
        break;
    case 20:
        spriteClearLayers();
        p += 1;
        break;
    case 21: {
        u16 size;
        u32 count;
        u32 vtxFmt;
        p = scrGetTwoOperands(script, thread, (s32 **) &a, (s32 **) &b, p);
        t = (u32 *)thread->sp;
        size = t[0];
        vtxFmt = a[0];
        count = b[0];
        spriteListCreate((u8)vtxFmt, (u8)count, t[1], size);
        thread->sp += 2;
        break;
    }
    case 22:
        spriteListEnd();
        p += 1;
        break;
    case 23:
        p = scrGetOperand(script, thread, (s32 **) &a, p);
        spriteListBegin((u16)a[0]);
        break;
    case 24:
        p = scrGetOperand(script, thread, (s32 **) &a, p);
        spriteListBeginCentered((u16)a[0]);
        break;
    case 25:
        q = scrGetOperand(script, thread, (s32 **) &a, p);
        applyDrawState(scriptPtr(script, *q), a[0]);
        p = q + 1;
        break;
    }
    return p;
}

typedef struct PrimVec {
    f32 x, y, z;
} PrimVec;

/* the primitive being built by scrOpPrim */
static u32 scrPrimTex;
static u32 scrPrimTexFlags;
static PrimVec *scrPrimPos;
static u32 *scrPrimColors;
static u8 scrPrimCount;
static u8 scrPrimWidth;
static f32 scrPrimSize[2];
static f32 scrPrimAngle;
static f32 scrPrimRadius;
static u16 scrPrimFlags;
static u16 scrPrimType;

/* Sets the RGB part of a primitive colour and keeps its alpha. */
static inline void SetPrimColor(u32 i, u8 r, u8 g, u8 b) {
    scrPrimColors[i] = (r << 24) | (g << 16) | (b << 8) | (scrPrimColors[i] & 0xFF);
}

u32 *scrOpPrim(Script *script, ScrThread *thread, u32 *p) {
    extern void heapFree(void *, void *);
    extern void *heapAlloc(void *, s32);
    extern u32 primAddLine(PrimVec *, PrimVec *, u32, u32, u8, u16);
    extern u32 primAddSprite(u16, PrimVec *, f32 *, u32, u32, u32, void *, f32, u16);
    extern u32 primAddTriStrip(PrimVec *, u32 *, void *, void *, void *, u8, u32, u32, u16);
    extern u32 primAddCircle(PrimVec *, u32, f32, u8, u8, u16);
    extern u32 primAddDisc(PrimVec *, u32 *, void *, f32, f32, u8, u32, u32, u16);
    u32 *d;
    u32 *q;
    u32 *t;
    u32 *a;
    u32 *b;
    u32 size;

    switch ((u8)(*p >> 16)) {
    case 0:
        p = scrGetTwoOperands(script, thread, (s32 **) &a, (s32 **) &b, p);
        switch ((s32)*b) {
        case 0:
            if (scrPrimPos != NULL) {
                heapFree(mainHeap, scrPrimPos);
                scrPrimPos = NULL;
            }
            scrPrimPos = heapAlloc(mainHeap, *a * sizeof(PrimVec));
            break;
        case 1:
            if (scrPrimColors != NULL) {
                heapFree(mainHeap, scrPrimColors);
                scrPrimColors = NULL;
            }
            scrPrimColors = heapAlloc(mainHeap, *a * sizeof(u32));
            break;
        }
        break;
    case 1:
        p = scrGetOperand(script, thread, (s32 **) &a, p);
        switch ((s32)*a) {
        case 0:
            if (scrPrimPos != NULL) {
                heapFree(mainHeap, scrPrimPos);
                scrPrimPos = NULL;
            }
            break;
        case 1:
            if (scrPrimColors != NULL) {
                heapFree(mainHeap, scrPrimColors);
                scrPrimColors = NULL;
            }
            break;
        }
        break;
    case 2:
        p = scrGetOperand(script, thread, (s32 **) &a, p);
        switch ((s32)*a) {
        case 0:
            scrPrimPos = NULL;
            break;
        case 1:
            scrPrimColors = NULL;
            break;
        }
        break;
    case 3:
        p = scrGetOperand(script, thread, (s32 **) &a, p);
        scrPrimTex = *a;
        break;
    case 4:
        p = scrGetOperand(script, thread, (s32 **) &a, p);
        scrPrimTexFlags = *a;
        break;
    case 5:
        p = scrGetOperand(script, thread, (s32 **) &a, p);
        scrPrimPos = (PrimVec *)a;
        break;
    case 6:
        q = scrGetTwoOperands(script, thread, (s32 **) &a, (s32 **) &b, p);
        t = (u32 *)thread->sp;
        scrPrimPos[*q].x = *(f32 *)a;
        scrPrimPos[*q].y = *(f32 *)b;
        scrPrimPos[*q].z = *(f32 *)t;
        thread->sp += 1;
        p = q + 1;
        break;
    case 7:
        p = scrGetOperand(script, thread, (s32 **) &a, p);
        scrPrimColors = a;
        break;
    case 8:
        q = scrGetOperand(script, thread, (s32 **) &a, p);
        scrPrimColors[*q] = *a;
        p = q + 1;
        break;
    case 9:
        q = scrGetTwoOperands(script, thread, (s32 **) &a, (s32 **) &b, p);
        t = (u32 *)thread->sp;
        SetPrimColor(*q, *a, *b, *t);
        thread->sp += 1;
        p = q + 1;
        break;
    case 10:
        q = scrGetOperand(script, thread, (s32 **) &a, p);
        scrPrimColors[*q] = (scrPrimColors[*q] & 0xFFFFFF00) | (*a & 0xFF);
        p = q + 1;
        break;
    case 11:
        p = scrGetOperand(script, thread, (s32 **) &a, p);
        scrPrimCount = *a;
        break;
    case 12:
        p = scrGetOperand(script, thread, (s32 **) &a, p);
        scrPrimWidth = *a;
        break;
    case 13:
        p = scrGetOperand(script, thread, (s32 **) &a, p);
        memcpy(scrPrimSize, a, sizeof(scrPrimSize));
        break;
    case 14:
        p = scrGetTwoOperands(script, thread, (s32 **) &a, (s32 **) &b, p);
        scrPrimSize[0] = *(f32 *)a;
        scrPrimSize[1] = *(f32 *)b;
        break;
    case 15:
        p = scrGetOperand(script, thread, (s32 **) &a, p);
        memcpy(scrPrimUV, a, sizeof(scrPrimUV));
        break;
    case 16:
        q = scrGetTwoOperands(script, thread, (s32 **) &a, (s32 **) &b, p);
        scrPrimUV[*q][0] = *(f32 *)a;
        scrPrimUV[*q][1] = *(f32 *)b;
        p = q + 1;
        break;
    case 17:
        p = scrGetOperand(script, thread, (s32 **) &a, p);
        scrPrimAngle = *(f32 *)a;
        break;
    case 18:
        p = scrGetOperand(script, thread, (s32 **) &a, p);
        scrPrimRadius = *(f32 *)a;
        break;
    case 19:
        p = scrGetOperand(script, thread, (s32 **) &a, p);
        scrPrimFlags = *a;
        break;
    case 20:
        p = scrGetOperand(script, thread, (s32 **) &a, p);
        scrPrimType = *a;
        break;
    case 21:
        thread->result = primAddLine(&scrPrimPos[0], &scrPrimPos[1], scrPrimColors[0], scrPrimColors[1], scrPrimWidth, scrPrimFlags);
        p++;
        break;
    case 22:
        thread->result = primAddLineStrip((f32 *) scrPrimPos, scrPrimColors, scrPrimCount, scrPrimWidth, scrPrimFlags);
        p++;
        break;
    case 23:
        thread->result = primAddSprite(scrPrimType, scrPrimPos, scrPrimSize, scrPrimColors[0], scrPrimTex, scrPrimTexFlags, scrPrimUV, scrPrimAngle, scrPrimFlags);
        p++;
        break;
    case 24:
        thread->result = primAddTriStrip(scrPrimPos, scrPrimColors, scrPrimUV, NULL, NULL, scrPrimCount, scrPrimTex, scrPrimTexFlags, scrPrimFlags);
        p++;
        break;
    case 25:
        thread->result = primAddTriFan(scrPrimPos, scrPrimColors, scrPrimUV, NULL, NULL, scrPrimCount, scrPrimTex, scrPrimTexFlags, scrPrimFlags);
        p++;
        break;
    case 26:
        thread->result = primAddCircle(scrPrimPos, scrPrimColors[0], scrPrimRadius, scrPrimCount, scrPrimWidth, scrPrimFlags);
        p++;
        break;
    case 27:
        thread->result = primAddDisc(scrPrimPos, scrPrimColors, scrPrimUV, scrPrimRadius, scrPrimAngle, scrPrimCount, scrPrimTex, scrPrimTexFlags, scrPrimFlags);
        p++;
        break;
    case 28:
        p = scrGetOperand(script, thread, (s32 **) &a, p);
        t = a;
        primFree((void *) t);
        break;
    case 29:
        primClear();
        p++;
        break;
    case 30:
        p = scrGetOperand(script, thread, (s32 **) &a, p);
        d = scriptPtr(script, *p);
        switch (*a) {
        case 0:
            break;
        case 1:
            thread->result = primAddLine((PrimVec *)&d[0], (PrimVec *)&d[3], d[6], d[7], d[8], d[9]);
            break;
        case 2:
            scrPrimCount = d[0];
            scrPrimPos = (PrimVec *)&d[1];
            size = scrPrimCount * 3;
            scrPrimColors = d + size + 1;
            scrPrimWidth = *(d + size + scrPrimCount + 1);
            scrPrimFlags = *(d + size + scrPrimCount + 2);
            thread->result = primAddLineStrip((f32 *) scrPrimPos, scrPrimColors, scrPrimCount, scrPrimWidth, scrPrimFlags);
            scrPrimPos = NULL;
            scrPrimColors = NULL;
            break;
        case 3:
            scrPrimTex = d[0];
            scrPrimTexFlags = d[1];
            scrPrimPos = (PrimVec *)&d[2];
            scrPrimColors = &d[5];
            memcpy(scrPrimSize, &d[6], sizeof(scrPrimSize));
            memcpy(scrPrimUV, &d[8], sizeof(scrPrimUV));
            scrPrimAngle = *(f32 *)&d[16];
            scrPrimType = d[17];
            scrPrimFlags = d[18];
            thread->result = primAddSprite(scrPrimType, scrPrimPos, scrPrimSize, scrPrimColors[0], scrPrimTex, scrPrimTexFlags, scrPrimUV, scrPrimAngle, scrPrimFlags);
            scrPrimPos = NULL;
            scrPrimColors = NULL;
            break;
        case 4:
            scrPrimTex = d[0];
            scrPrimTexFlags = d[1];
            scrPrimCount = d[2];
            scrPrimPos = (PrimVec *)&d[3];
            size = scrPrimCount * 3;
            d += size;
            scrPrimColors = d + 3;
            memcpy(scrPrimUV, d + scrPrimCount + 3, sizeof(scrPrimUV));
            scrPrimFlags = *(d + scrPrimCount + 11);
            thread->result = primAddTriStrip(scrPrimPos, scrPrimColors, scrPrimUV, NULL, NULL, scrPrimCount, scrPrimTex, scrPrimTexFlags, scrPrimFlags);
            scrPrimPos = NULL;
            scrPrimColors = NULL;
            break;
        case 5:
            scrPrimTex = d[0];
            scrPrimTexFlags = d[1];
            scrPrimCount = d[2];
            scrPrimPos = (PrimVec *)&d[3];
            size = scrPrimCount * 3;
            d += size;
            scrPrimColors = d + 3;
            memcpy(scrPrimUV, d + scrPrimCount + 3, sizeof(scrPrimUV));
            scrPrimFlags = *(d + scrPrimCount + 11);
            thread->result = primAddTriFan(scrPrimPos, scrPrimColors, scrPrimUV, NULL, NULL, scrPrimCount, scrPrimTex, scrPrimTexFlags, scrPrimFlags);
            scrPrimPos = NULL;
            scrPrimColors = NULL;
            break;
        case 6:
            thread->result = primAddCircle((PrimVec *)&d[0], d[3], *(f32 *)&d[4], d[5], d[6], d[7]);
            break;
        case 7:
            scrPrimTex = d[0];
            scrPrimTexFlags = d[1];
            scrPrimCount = d[2];
            scrPrimFlags = d[3];
            scrPrimPos = (PrimVec *)&d[4];
            scrPrimColors = &d[7];
            d += (scrPrimFlags & 0x100) ? 1 : scrPrimCount;
            memcpy(scrPrimUV, &d[7], sizeof(scrPrimUV[0]));
            scrPrimRadius = *(f32 *)&d[9];
            scrPrimAngle = *(f32 *)&d[10];
            thread->result = primAddDisc(scrPrimPos, scrPrimColors, scrPrimUV, scrPrimRadius, scrPrimAngle, scrPrimCount, scrPrimTex, scrPrimTexFlags, scrPrimFlags);
            break;
        }
        p++;
        break;
    }
    return p;
}


typedef struct A804_Table { u8 pad0[0x148]; s32 unk148[18][18]; } A804_Table;

/* Digit sprite row for a script argument (left unset for other values, like the original). */
static inline s32 digitRow(u32 kind) {
    s32 row;
    if (kind == 0) {
        row = 1;
    } else if (kind == 1) {
        row = 2;
    }
    return row;
}

u32 *scrOpMenu2D(Script *script, ScrThread *thread, u32 *p) {
    extern void obj2dUpdate(void *);
    s32 *a;
    u32 *b;
    s32 r;
    u32 *q;
    s32 *t;
    u32 *e;
    u8 *e8;
    switch ((u8)(*p >> 16)) {
    case 0:
        p = scrGetTwoOperands(script, thread, &a, (s32 **) &b, p);
        t = (s32 *)scriptPtr(script, *p);
        r = (s32)obj2dCreate(t, (s32)script, (s32)a, *b);
        *a = r;
        thread->result = r;
        p++;
        break;
    case 1:
        p = scrGetTwoOperands(script, thread, &a, (s32 **) &b, p);
        t = (s32 *)*a;
        r = (s32)scriptPtr(script, *p);
        t[5] = r;
        t[4] = r;
        t[6] = 0;
        if (*b != 0) {
            obj2dUpdate(t);
        }
        p++;
        break;
    case 2:
        p = scrGetOperand(script, thread, &a, p);
        ((s32 *)*a)[5] = 0;
        break;
    case 3:
        p = scrGetOperand(script, thread, &a, p);
        *(s32 *)*a = 0xF0;
        break;
    case 4:
        q = scrGetTwoOperands(script, thread, &a, (s32 **) &b, p);
        e = (u32 *)*a;
        switch (*q) {
        case 0: e[1] = *b; break;
        case 1: e[18] = *b; break;
        case 2: e[2] = *b; break;
        }
        p = q + 1;
        break;
    case 5:
        q = scrGetTwoOperands(script, thread, &a, (s32 **) &b, p);
        e = (u32 *)*a;
        switch (*q) {
        case 0: e[1] |= *b; break;
        case 1: e[18] |= *b; break;
        case 2: e[2] |= *b; break;
        }
        p = q + 1;
        break;
    case 6:
        q = scrGetTwoOperands(script, thread, &a, (s32 **) &b, p);
        e = (u32 *)*a;
        switch (*q) {
        case 0: e[1] &= *b; break;
        case 1: e[18] &= *b; break;
        case 2: e[2] &= *b; break;
        }
        p = q + 1;
        break;
    case 7:
        q = scrGetTwoOperands(script, thread, &a, (s32 **) &b, p);
        e = (u32 *)*a;
        switch (*q) {
        case 0: e[1] &= ~*b; break;
        case 1: e[18] &= ~*b; break;
        case 2: e[2] &= ~*b; break;
        }
        p = q + 1;
        break;
    case 8:
        q = scrGetOperand(script, thread, &a, p);
        p = q + 3;
        e8 = (u8 *)*a;
        e8[0xE8] = q[0];
        e8[0xE9] = q[1];
        e8[0xEA] = q[2];
        break;
    case 9:
        p = scrGetOperand(script, thread, &a, p);
        *(u32 **)((u8 *)*a + 0xDC) = p;
        for (;;) {
            if (!(*p & 0xFF000000) || !(*p & 0xFF0000) || !(*p & 0xFF00) || !(*p & 0xFF)) {
                break;
            }
            p++;
        }
        p++;
        break;
    case 10:
        p = scrGetOperand(script, thread, &a, p);
        drawInit(*a, 0);
        break;
    case 11:
        drawExit();
        p++;
        break;
    }
    return p;
}

/* Texture group, column and row of a sprite's current pattern. */
static inline void setSpritePattern(Obj2d *obj, u8 group, u8 col, u8 row) {
    obj->tex = group;
    obj->image = col;
    obj->palette = row;
}

/* Show a two digit number on a pair of sprites. */
static inline void setTimeDigits(s32 **tens, s32 **ones, s32 value) {
    s32 lo;
    s32 hi;
    hi = value;
    lo = hi;
    hi /= 10;
    lo %= 10;
    setSpritePattern((Obj2d *) **tens, 8, hi, 0);
    setSpritePattern((Obj2d *) **ones, 8, lo, 0);
}

static inline void setSpriteDigit(Obj2d *obj, u8 digit, u8 row) {
    obj->image = digit;
    obj->palette = row;
}

/* Load a texture group file and register it under a group number. */
static inline s32 loadTexGroup(char *name, s32 group) {
    s32 tex = txgLoad((s32) name, 0x800);
    texIdSet(tex, group);
    return tex;
}

u32 *scrOpGameMenu(Script *script, ScrThread *thread, u32 *p) {
    extern s32 padConfigUpdate(s32, s32);
    s32 *a;
    s32 *b;
    s32 r;
    u32 *e;
    Obj2d *e8;
    u32 *q;
    s32 hi;
    s32 lo;
    s32 row;
    s32 *t;
    s32 op = (*p >> 16) & 0xFF;

    switch (op) {
    case 0:
        p = scrGetTwoOperands(script, thread, &a, &b, p);
        r = txgLoad((s32) p, *a);
        texIdSet(r, (u16)*b);
        thread->result = r;
        for (;;) {
            if (!(*p & 0xFF000000) || !(*p & 0xFF0000) || !(*p & 0xFF00) || !(*p & 0xFF)) {
                break;
            }
            p++;
        }
        p++;
        break;
    case 1:
        p = scrGetTwoOperands(script, thread, &a, &b, p);
        if (fn_8003FFA8(-1) == 0) {
            s32 time = *thread->sp;
            setTimeDigits(&a, &b, time / 60);
        }
        thread->sp += 1;
        break;
    case 2:
        p = scrGetTwoOperands(script, thread, &a, &b, p);
        if (fn_8003FFA8(-1) == 0) {
            s32 time = *thread->sp;
            setTimeDigits(&a, &b, 1.6666666f * (time % 60));
        }
        thread->sp += 1;
        break;
    case 3:
        p = scrGetTwoOperands(script, thread, &a, &b, p);
        thread->result = thread->cond = (u32)*a % (u32)*b;
        break;
    case 4:
        q = scrGetTwoOperands(script, thread, &a, &b, p);
        r = (s32) hudCreate(*b, *q);
        *a = r;
        thread->result = r;
        p = q + 1;
        break;
    case 5:
        q = scrGetTwoOperands(script, thread, &a, &b, p);
        e = (u32 *)*a;
        switch (*q) {
        case 0: e[4] = *b; break;
        case 1: e[5] = *b; break;
        case 2: e[6] = *b; break;
        case 3: e[12] = *b; break;
        case 4: e[13] = *b; break;
        case 5: e[14] = *b; break;
        case 6: e[15] = *b; break;
        case 12: e[46] = *b; break;
        case 13: e[47] = *b; break;
        case 14: e[48] = *b; break;
        case 20: e[8] = *b; break;
        case 21: e[9] = *b; break;
        case 22: e[10] = *b; break;
        case 23: e[29] = *b; break;
        case 24: e[30] = *b; break;
        case 25: e[31] = *b; break;
        case 26: e[32] = *b; break;
        case 32: e[63] = *b; break;
        case 33: e[64] = *b; break;
        case 34: e[65] = *b; break;
        }
        p = q + 1;
        break;
    case 6:
        q = scrGetOperand(script, thread, &a, p);
        e = (u32 *)*a;
        switch (q[1]) {
        case 0: e[16] = (u32)scriptPtr(script, q[0]); break;
        case 1: e[17] = (u32)scriptPtr(script, q[0]); break;
        case 2: e[18] = (u32)scriptPtr(script, q[0]); break;
        case 3: e[19] = (u32)scriptPtr(script, q[0]); break;
        case 4: e[20] = (u32)scriptPtr(script, q[0]); break;
        case 5: e[21] = (u32)scriptPtr(script, q[0]); break;
        case 6: e[22] = (u32)scriptPtr(script, q[0]); break;
        case 7: e[23] = (u32)scriptPtr(script, q[0]); break;
        case 8: e[24] = (u32)scriptPtr(script, q[0]); break;
        case 9: e[25] = (u32)scriptPtr(script, q[0]); break;
        case 10: e[26] = (u32)scriptPtr(script, q[0]); break;
        case 11: e[27] = (u32)scriptPtr(script, q[0]); break;
        case 12: e[28] = (u32)scriptPtr(script, q[0]); break;
        case 18: e[49] = (u32)scriptPtr(script, q[0]); break;
        case 19: e[50] = (u32)scriptPtr(script, q[0]); break;
        case 20: e[51] = (u32)scriptPtr(script, q[0]); break;
        case 21: e[52] = (u32)scriptPtr(script, q[0]); break;
        case 30: e[33] = (u32)scriptPtr(script, q[0]); break;
        case 31: e[34] = (u32)scriptPtr(script, q[0]); break;
        case 32: e[35] = (u32)scriptPtr(script, q[0]); break;
        case 33: e[36] = (u32)scriptPtr(script, q[0]); break;
        case 34: e[37] = (u32)scriptPtr(script, q[0]); break;
        case 35: e[38] = (u32)scriptPtr(script, q[0]); break;
        case 36: e[39] = (u32)scriptPtr(script, q[0]); break;
        case 37: e[40] = (u32)scriptPtr(script, q[0]); break;
        case 38: e[41] = (u32)scriptPtr(script, q[0]); break;
        case 39: e[42] = (u32)scriptPtr(script, q[0]); break;
        case 40: e[43] = (u32)scriptPtr(script, q[0]); break;
        case 41: e[44] = (u32)scriptPtr(script, q[0]); break;
        case 42: e[45] = (u32)scriptPtr(script, q[0]); break;
        case 48: e[66] = (u32)scriptPtr(script, q[0]); break;
        case 49: e[67] = (u32)scriptPtr(script, q[0]); break;
        case 50: e[68] = (u32)scriptPtr(script, q[0]); break;
        case 51: e[69] = (u32)scriptPtr(script, q[0]); break;
        }
        p = q + 2;
        break;
    case 7:
        q = scrGetTwoOperands(script, thread, &a, &b, p);
        if (fn_8003FFA8(-1) == 0) {
            s32 time = *thread->sp;
            f32 f = time;
            f /= 1280.0f;
            hi = (s32)f / 10;
            lo = (s32)f % 10;
            row = digitRow(*q);
            setSpriteDigit((Obj2d *) *a, hi, row);
            setSpriteDigit((Obj2d *) *b, lo, row);
        }
        thread->sp += 1;
        p = q + 1;
        break;
    case 8:
        q = scrGetTwoOperands(script, thread, &a, &b, p);
        if (fn_8003FFA8(-1) == 0) {
            s32 time = *thread->sp;
            f32 f = time;
            f /= 1280.0f;
            hi = (s32)(10.0f * f) % 10;
            lo = (s32)(100.0f * f) % 10;
            row = digitRow(*q);
            setSpriteDigit((Obj2d *) *a, hi, row);
            setSpriteDigit((Obj2d *) *b, lo, row);
        }
        thread->sp += 1;
        p = q + 1;
        break;
    case 9:
        p = scrGetOperand(script, thread, &a, p);
        keyLogUpdate((u8 *) *a);
        break;
    case 10:
        p = scrGetOperand(script, thread, &a, p);
        attackLogUpdate((void *) *a);
        break;
    case 11:
        p = scrGetOperand(script, thread, &a, p);
        trainingInfoDraw((u8 *) *a);
        break;
    case 20:
        p = scrGetTwoOperands(script, thread, &a, &b, p);
        thread->cond = thread->result = titleInit((u8 *) *a, *b);
        break;
    case 21:
        p = scrGetTwoOperands(script, thread, &a, &b, p);
        thread->cond = thread->result = titleUpdateLogo((u8 *) *a, *b);
        break;
    case 22:
        p = scrGetTwoOperands(script, thread, &a, &b, p);
        thread->cond = thread->result = titleUpdateStart((u8 *) *a, *b);
        break;
    case 23:
        p = scrGetTwoOperands(script, thread, &a, &b, p);
        thread->cond = thread->result = titleUpdateMenu((s32 *) *a, *b);
        break;
    case 24:
        p = scrGetTwoOperands(script, thread, &a, &b, p);
        thread->cond = thread->result = optionsUpdate((u8 *) *a, (void *) *b);
        break;
    case 25:
        p = scrGetTwoOperands(script, thread, &a, &b, p);
        thread->cond = thread->result = moviePlayerUpdate((u8 *) *a, (void *) *b);
        break;
    case 26:
        p = scrGetTwoOperands(script, thread, &a, &b, p);
        thread->cond = thread->result = cheatsUpdate((u8 *) *a, (void *) *b);
        break;
    case 27:
        p = scrGetTwoOperands(script, thread, &a, &b, p);
        thread->cond = thread->result = titleDrawHelp(*a, *b);
        break;
    case 28:
        p = scrGetTwoOperands(script, thread, &a, &b, p);
        thread->cond = thread->result = titleEnd(*a, *b);
        break;
    case 30:
        p = scrGetTwoOperands(script, thread, &a, &b, p);
        t = thread->sp;
        thread->cond = thread->result = selectInit((SelectWork *) *a, (SelectView *) *b, *t);
        thread->sp += 1;
        break;
    case 31:
        p = scrGetTwoOperands(script, thread, &a, &b, p);
        t = thread->sp;
        thread->cond = thread->result = selectUpdate((SelectWork *) *a, (SelectView *) *b, *t);
        thread->sp += 1;
        break;
    case 32:
        p = scrGetTwoOperands(script, thread, &a, &b, p);
        t = thread->sp;
        thread->cond = thread->result = selectDrawHelp((SelectWork *) *a, (SelectView *) *b, *t);
        thread->sp += 1;
        break;
    case 33:
        p = scrGetTwoOperands(script, thread, &a, &b, p);
        t = thread->sp;
        thread->cond = thread->result = fn_80053D18(*a, *b, *t);
        thread->sp += 1;
        break;
    case 40:
        p = scrGetTwoOperands(script, thread, &a, &b, p);
        thread->cond = thread->result = rankViewInit(*a, *b);
        break;
    case 41:
        p = scrGetTwoOperands(script, thread, &a, &b, p);
        thread->cond = thread->result = rankViewUpdate(*a, *b);
        break;
    case 42:
        p = scrGetTwoOperands(script, thread, &a, &b, p);
        thread->cond = thread->result = fn_8006BEAC(*a, *b);
        break;
    case 43:
        p = scrGetTwoOperands(script, thread, &a, &b, p);
        thread->cond = thread->result = fn_8006BEB4(*a, *b);
        break;
    case 50:
        p = scrGetTwoOperands(script, thread, &a, &b, p);
        thread->cond = thread->result = nameEntryInit((u8 *) *a, *b);
        break;
    case 51:
        p = scrGetTwoOperands(script, thread, &a, &b, p);
        thread->cond = thread->result = nameEntryUpdate((u8 *) *a, *b);
        break;
    case 52:
        p = scrGetTwoOperands(script, thread, &a, &b, p);
        thread->cond = thread->result = nameEntryDrawHelp(*a, *b);
        break;
    case 53:
        p = scrGetTwoOperands(script, thread, &a, &b, p);
        thread->cond = thread->result = fn_8002EA94(*a, *b);
        break;
    case 60:
        p = scrGetOperand(script, thread, &a, p);
        thread->cond = thread->result = howToLoad(*a);
        break;
    case 61:
        p = scrGetTwoOperands(script, thread, &a, &b, p);
        thread->cond = thread->result = howToInit(*a, *b);
        break;
    case 62:
        p = scrGetTwoOperands(script, thread, &a, &b, p);
        thread->cond = thread->result = fn_8005A718(*a, *b);
        break;
    case 63:
        p = scrGetTwoOperands(script, thread, &a, &b, p);
        thread->cond = thread->result = fn_8005A720(*a, *b);
        break;
    case 64:
        p = scrGetTwoOperands(script, thread, &a, &b, p);
        thread->cond = thread->result = howToFree(*a, *b);
        break;
    case 70:
        p = scrGetTwoOperands(script, thread, &a, &b, p);
        thread->cond = thread->result = padConfigInit((u8 *) *a, *b);
        break;
    case 71:
        p = scrGetTwoOperands(script, thread, &a, &b, p);
        thread->cond = thread->result = padConfigUpdate(*a, *b);
        break;
    case 72:
        p = scrGetTwoOperands(script, thread, &a, &b, p);
        thread->cond = thread->result = fn_80069380(*a, *b);
        break;
    case 73:
        p = scrGetTwoOperands(script, thread, &a, &b, p);
        thread->cond = thread->result = padConfigEnd(*a, *b);
        break;
    case 90:
        p = scrGetOperand(script, thread, &a, p);
        dbgPrintf("\n\nm_test1 ---- %08x\n", *a);
        break;
    case 91:
        p = scrGetOperand(script, thread, &a, p);
        break;
    case 92:
        p = scrGetOperand(script, thread, &a, p);
        dbgPrintf("\n\nm_test1 ---- %d\n", *a);
        break;
    case 93:
        p = scrGetOperand(script, thread, &a, p);
        break;
    case 94:
        p = scrGetOperand(script, thread, &a, p);
        break;
    case 95:
        p = scrGetOperand(script, thread, &a, p);
        e8 = (Obj2d *) *a;
        dbgPrintf("tex_id :    %d\n", e8->primTex);
        dbgPrintf("txg :       %d\n", e8->primImage);
        dbgPrintf("pos[0] :    %f, %f, %f\n", e8->pos3d[0], e8->pos3d[1], e8->pos3d[2]);
        dbgPrintf("pos[1] :    %f, %f, %f\n", e8->destPos3d[0], e8->destPos3d[1], e8->destPos3d[2]);
        dbgPrintf("size[0] :   %f, %f\n", e8->size3d[0], e8->size3d[1]);
        dbgPrintf("size[1] :   %f, %f\n", e8->destSize3d[0], e8->destSize3d[1]);
        dbgPrintf("rgba[0] :   %08X\n", e8->color);
        dbgPrintf("rgba[1] :   %08X\n", e8->destColor);
        dbgPrintf("rollz :      %f\n", e8->rotZ);
        dbgPrintf("dput_flag : %08X\n", e8->drawFlags);
        dbgPrintf("q_flag :    %08X\n", e8->primFlags);
        break;
    case 96:
        p = scrGetOperand(script, thread, &a, p);
        fightSend(*a);
        break;
    case 97: {
        s32 pack;
        p = scrGetOperand(script, thread, &a, p);
        switch (*a) {
        case 0:
            aramFileSetCacheFlags(0x2000);
            pack = packOpen("fpack/game0003.fpk", 0);
            loadTexGroup("game/0060.txg", 0x65);
            loadTexGroup("game/0100.txg", 0x66);
            loadTexGroup("game/0110.txg", 0x67);
            loadTexGroup("game/0120.txg", 0x68);
            packClose(pack);
            aramFileSetCacheFlags(0);
            break;
        case 1:
            aramFileSetCacheFlags(0x2000);
            pack = packOpen("fpack/game0003.fpk", 0);
            loadTexGroup("game/0100.txg", 0x66);
            loadTexGroup("game/0110.txg", 0x67);
            loadTexGroup("game/0120.txg", 0x68);
            packClose(pack);
            aramFileSetCacheFlags(0);
            break;
        }
        break;
    }
    case 98:
        q = scrGetOperand(script, thread, &a, p);
        *a = (s32)scriptPtr(script, *q);
        p = q + 1;
        break;
    case 99: {
        s32 *d;
        u8 *obj;
        A804_Table *tbl;
        s32 i;
        s32 j;
        q = scrGetTwoOperands(script, thread, &a, &b, p);
        obj = (u8 *)*a;
        tbl = (A804_Table *)(obj + 0xAC);
        d = (s32 *)scriptPtr(script, *q);
        for (i = 0; i < 18; i++) {
            for (j = 0; j < 18; j++) {
                tbl->unk148[i][j] = (s32)obj2dCreate(d, (s32)script, tbl->unk148[i][j], *b);
            }
        }
        p = q + 1;
        break;
    }
    }
    return p;
}

u32 *fn_8007BD7C(Script *script, ScrThread *thread, u32 *pc) {
    return pc;
}

u32 *fn_8007BD84(Script *script, ScrThread *thread, u32 *pc) {
    return pc;
}

u32 *fn_8007BD8C(Script *script, ScrThread *thread, u32 *pc) {
    return pc;
}

u32 *fn_8007BD94(Script *script, ScrThread *thread, u32 *pc) {
    return pc;
}

u32 *fn_8007BD9C(Script *script, ScrThread *thread, u32 *pc) {
    return pc;
}

u32 *scrOpGame(Script *script, ScrThread *thread, u32 *p) {
    s32 *a;
    s32 *b;
    s32 r;
    switch ((u8)(*p >> 16)) {
    case 0:
        p = scrGetOperand(script, thread, &a, p);
        gameClear(*a);
        break;
    case 1:
        p = scrGetOperand(script, thread, &a, p);
        gameUpdate(*a);
        break;
    case 2:
        p = scrGetOperand(script, thread, &a, p);
        r = (s32) gameGetChr(*a);
        thread->result = r;
        thread->cond = r;
        break;
    case 3:
        p = scrGetOperand(script, thread, &a, p);
        gameSend(*a);
        break;
    case 4:
        p = scrGetOperand(script, thread, &a, p);
        r = fn_800240BC(*a);
        thread->result = r;
        thread->cond = r;
        break;
    case 5:
        p = scrGetOperand(script, thread, &a, p);
        r = gameStartNameEntry(*a);
        thread->result = r;
        thread->cond = r;
        break;
    case 6:
        p = scrGetOperand(script, thread, &a, p);
        r = fn_800240B4(*a);
        thread->result = r;
        thread->cond = r;
        break;
    case 7:
        p = scrGetTwoOperands(script, thread, &a, &b, p);
        fn_80025060(*a, *b);
        break;
    case 8:
        p++;
        r = fn_80025064();
        thread->result = r;
        thread->cond = r;
        break;
    case 9:
        p = scrGetOperand(script, thread, &a, p);
        r = gameGetContinueCount(*a);
        thread->result = r;
        thread->cond = r;
        break;
    case 10:
        p = scrGetOperand(script, thread, &a, p);
        r = gameSkipPressed(*a);
        thread->result = r;
        thread->cond = r;
        break;
    case 20:
        p = scrGetTwoOperands(script, thread, &a, &b, p);
        r = dbgSelectInit((SelectWork *) *a, *b);
        thread->result = r;
        thread->cond = r;
        break;
    case 21:
        p = scrGetTwoOperands(script, thread, &a, &b, p);
        r = dbgSelectUpdate((SelectWork *) *a, *b);
        thread->result = r;
        thread->cond = r;
        break;
    case 22:
        p = scrGetTwoOperands(script, thread, &a, &b, p);
        r = dbgSelectDraw((SelectWork *) *a, *b);
        thread->result = r;
        thread->cond = r;
        break;
    case 23:
        p = scrGetTwoOperands(script, thread, &a, &b, p);
        r = fn_8005082C(*a, *b);
        thread->result = r;
        thread->cond = r;
        break;
    }
    return p;
}

u32 *scrOpPlayer(Script *script, ScrThread *thread, u32 *p) {
    s32 *a;
    s32 *b;
    switch ((u8)(*p >> 16)) {
    case 0:
        p = scrGetTwoOperands(script, thread, &a, &b, p);
        playerInit((Player *) *a, *b, 0);
        break;
    case 1:
        p = scrGetTwoOperands(script, thread, &a, &b, p);
        playerUpdate((Player *) *a, *b);
        break;
    case 2:
        p = scrGetTwoOperands(script, thread, &a, &b, p);
        opponentsForPlayer((Player *) *a, *b);
        break;
    case 3:
        break;
    }
    return p;
}

u32 *scrOpFight(Script *script, ScrThread *thread, u32 *p) {
    s32 *a;
    s32 *b;
    s32 r;
    switch ((u8)(*p >> 16)) {
    case 0:
        p = scrGetTwoOperands(script, thread, &a, &b, p);
        fightInit((u8 *) *a, *b);
        break;
    case 1:
        p = scrGetTwoOperands(script, thread, &a, &b, p);
        r = fightCheckRound((s32 *) *a, *b);
        thread->result = r;
        thread->cond = r;
        break;
    case 2:
        p = scrGetTwoOperands(script, thread, &a, &b, p);
        r = fightEnd(*a, *b);
        thread->result = r;
        thread->cond = r;
        break;
    case 3:
        p = scrGetTwoOperands(script, thread, &a, &b, p);
        r = fightNextRound((s32 *) *a, *b);
        thread->result = r;
        thread->cond = r;
        break;
    case 4:
        p = scrGetTwoOperands(script, thread, &a, &b, p);
        r = fightJudge(*a, *b);
        thread->result = r;
        thread->cond = r;
        break;
    case 5:
        p = scrGetTwoOperands(script, thread, &a, &b, p);
        r = fightScoreRound((u32 *) *a, *b);
        thread->result = r;
        thread->cond = r;
        break;
    case 6:
        p = scrGetTwoOperands(script, thread, &a, &b, p);
        r = roundInit((u8 *) *a, *b);
        thread->result = r;
        thread->cond = r;
        break;
    case 7:
        p = scrGetTwoOperands(script, thread, &a, &b, p);
        r = fightLoserLeaves((s32 *) *a, *b);
        thread->result = r;
        thread->cond = r;
        if (thread->cond != 0) {
            p = 0;
        }
        break;
    case 8:
        p = scrGetTwoOperands(script, thread, &a, &b, p);
        r = fn_8002FD90((u32 *) *a, *b);
        thread->result = r;
        thread->cond = r;
        break;
    case 9:
        p = scrGetTwoOperands(script, thread, &a, &b, p);
        r = fightCancelTime((u32 *) *a, *b);
        thread->result = r;
        thread->cond = r;
        break;
    case 10:
        break;
    }
    return p;
}

u32 *scrOpChr(Script *script, ScrThread *thread, u32 *p) {
    extern void chrFree();
    s32 *a;
    s32 *b;
    s32 r;
    switch ((u8)(*p >> 16)) {
    case 0:
        p = scrGetTwoOperands(script, thread, &a, &b, p);
        chrInitRound((Chr *) *a, *b);
        break;
    case 1:
        p = scrGetTwoOperands(script, thread, &a, &b, p);
        chrUpdateInput((Chr *) *a, *b);
        break;
    case 2:
        p = scrGetTwoOperands(script, thread, &a, &b, p);
        chrUpdateAction((Chr *) *a, *b);
        break;
    case 3:
        p = scrGetTwoOperands(script, thread, &a, &b, p);
        chrUpdateMotion((Chr *) *a, *b);
        break;
    case 4:
        p = scrGetTwoOperands(script, thread, &a, &b, p);
        chrUpdateModel((void *) *a, *b);
        break;
    case 5:
        p = scrGetTwoOperands(script, thread, &a, &b, p);
        chrUpdateContact((Chr *) *a, *b);
        break;
    case 6:
        p = scrGetTwoOperands(script, thread, &a, &b, p);
        fn_8003D618(*a, *b);
        break;
    case 7:
        p = scrGetOperand(script, thread, &a, p);
        chrFree((Chr *) *a);
        break;
    case 8:
        p = scrGetTwoOperands(script, thread, &a, &b, p);
        chrDebugPrint((Chr *) *a, *b);
        break;
    case 9:
        p = scrGetTwoOperands(script, thread, &a, &b, p);
        r = chrFindOther((Chr *) *a, *b);
        thread->result = r;
        thread->cond = r;
        break;
    case 10:
        p = scrGetTwoOperands(script, thread, &a, &b, p);
        r = chrFindAttacker((Chr *) *a, *b);
        thread->result = r;
        thread->cond = r;
        break;
    case 11:
        p = scrGetTwoOperands(script, thread, &a, &b, p);
        chrSetEnemy((void *) *a, (void *) *b);
        break;
    case 12:
        p = scrGetTwoOperands(script, thread, &a, &b, p);
        chrDrawCollision((Chr *) *a, *b);
        break;
    }
    return p;
}
