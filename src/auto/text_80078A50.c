/* 0x80078A50-0x8007C6D4. Original file name unknown; boundaries from constant pools. */
#include "common.h"

extern void *memcpy(void *, const void *, unsigned long);
extern void textPutPos(s16, s16);
extern void textPutSizeDepth(u8, u8, u8);
extern void textPutColor(u32);
extern void textPutStringPtr(u32);
extern void textPutNumber(s32, s32);
extern void spriteCurSetColor(s32);
extern void *memcpy(void *, const void *, u32);

static inline void cp8003F018(u32 n, void *src, void *dst) {
    memcpy(dst, src, n);
}

typedef struct D8A4_Sub { u8 pad0[0x28]; u32 unk28; } D8A4_Sub;
typedef struct D8A4_Obj { u8 pad0[4]; s32 unk4; u8 pad8[0x24]; D8A4_Sub *unk2C; u8 pad30[0x18]; u32 unk48; u8 pad4C[0x8C]; u32 unkD8; u8 padDC[4]; u32 unkE0, unkE4, unkE8, unkEC; u8 padF0[0x58]; void *unk148; } D8A4_Obj;
extern u32 *scrGetOperand(void *, void *, s32 **, u32 *);
void spriteBegin(s32, s32);
void spriteBeginCentered(s16 arg0, s32 arg1);
void spriteCurSetTex(s8 a, s8 b, s8 c);
void spriteCurSetPos(s16 arg0, s16 arg1);
void spriteCurSetSize(s16 arg0, s16 arg1);
void spriteCurClear(void);
void *memcpy(void *, const void *, unsigned long);
void *memcpy(void *, const void *, unsigned long);
void gameClear(s32 arg0);
s32 gameGetChr(s32 arg0);
s32 gameStartNameEntry(s32 arg0);
s32 fn_800240B4(void);
s32 fn_800240BC(void);
s32 gameGetContinueCount(void);
s32 gameSkipPressed(s32 arg0);
void gameSend(s32 arg0);
extern void gameUpdate();
extern void playerUpdate();
void fn_80025060(void);
s32 fn_80025064(void);
void gameUpdate(void);
extern void textPutPos(s16, s16);
extern void textPutSizeDepth(u8, u8, u8);
extern void textPutColor(u32);
extern void textPutStringPtr(u32);
extern s32 roundInit(u8 *, s32);
s32 roundInit(u8 *arg, s32 b);
void fightInit(u8 *arg0, s32 arg1);
s32 fightCheckRound(s32 *arg0);
void fn_8002FD90(u32 *arg0, u8 *arg1);
s32 fightJudge(u8 *arg0);
s32 fightScoreRound(u32 *arg0, s32 arg1);
s32 fightCancelTime(u32 *arg0);
s32 fightNextRound(s32 *arg0);
s32 fightEnd(u8 *arg0);
s32 fightLoserLeaves(s32 *arg0, s32 arg1);
void chrDrawCollision(u8 *arg0);
void playerInit(void *arg0, s32 arg1, s32 arg2);
void textPutFlagsOr(u32);
void textPutColor(u32);
void textPutSize(u8, u8);
void textPutPos(s16, s16);
void textPutFlagsAnd(u32);
void playerUpdate(u16 *arg);
void chrInitRound(u8 *p, s32 arg1);
void chrUpdateInput(u8 *arg0);
void chrUpdateAction(void *arg0);
void chrUpdateMotion(u32 *arg0);
void chrUpdateModel(void *p, s32 arg1);
void chrUpdateContact(u8 *a);
void fn_8003D618(void);
void chrDebugPrint(void *arg0);
void chrFree(D8A4_Obj *obj);
s32 chrFindOther(s32 a0, s32 arg1);
s32 chrFindAttacker(u32 arg0, s32 arg1);
void chrSetEnemy(void *arg0, void *arg1);

#define memcpy(d, s, n) cp8003F018(n, s, d)

#undef memcpy

void opponentsForPlayer(void *arg, s32 arg1);
s32 chrFindOther(s32, s32);
s32 dbgSelectInit(s32 *arg0);
s32 fn_8005082C(void);
s32 dbgSelectUpdate(s32 *arg0, s32 arg1);
s32 dbgSelectDraw(int *p, s32 arg1);
u32 *scrGetOperand(void *arg0, void *arg1, s32 **arg2, u32 *arg3);
u32 *scrGetTwoOperands(void *arg0, void *arg1, s32 **arg2, s32 **arg3, u32 *arg4);
extern u32 *scrGetOperand(void *, void *, s32 **, u32 *);
extern u32 *scrGetTwoOperands(void *, void *, s32 **, s32 **, u32 *);

/* Address of script data at an offset. */
static inline u32 *scriptPtr(void *vm, u32 offset) {
    return (u32 *)(*(s32 *)(*(u8 **)((u8 *)vm + 0x10) + 0x5C) + offset);
}

u32 *scrOpText(void *a0, u8 *a1, u32 *p) {
    extern u32 *scrGetOperand(void *, void *, s32 **, u32 *);
    extern u32 *scrGetTwoOperands(void *, void *, s32 **, s32 **, u32 *);
    extern void textPutStringPtr(u32);
    extern void textPutNumber(s32, s32);
    extern void textPutSizeDepth(s32, s32, s32);
    extern void textPutSize(s32, s32);
    extern void textPutDepth(s32);
    extern void textPutFontDef(s8, u32, u32, u32);
    extern void textPutColor(s32);
    extern void textPutRGB(s32, s32, s32);
    extern void textPutAlpha(s32);
    extern void textPutFont(s32);
    extern void textPutFontTex(s32, s32, s32);
    extern void textPutPos(s32, s32);
    extern void textPutMoveX(s32);
    extern void textPutMoveY(s32);
    extern void textPutRenderMode(s32);
    extern void textPutFlags(s32);
    extern void textPutFlagsAnd(s32);
    extern void textPutFlagsOr(s32);
    extern void textPutCamViewport(s32, s32, s32, s32);
    extern void textPutCamPos(s32, s16, s16);
    extern void textPutCamFlags(s32, s32);
    extern void textPutCamFlagsOr(s32, s32);
    extern void textPutCamFlagsAnd(s32, s32);
    extern void textPutViewport(s32, s32, s32, s32);
    extern void textPutScissor(s32, s32, s32, s32);
    extern void textPutPushPos(s32, s32);
    extern void textPutPopPos(void);
    extern void textPutSprite(s32, s32, s32, s32, s32, s32, s32);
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
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        textPutNumber(*a, *b);
        break;
    case 2:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        t = *(s32 **)(a1 + 0x5C);
        textPutSizeDepth((u8)*a, (u8)*b, (s8)*t);
        *(s32 **)(a1 + 0x5C) += 1;
        break;
    case 3:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        textPutSize((u8)*a, (u8)*b);
        break;
    case 4:
        p = scrGetOperand(a0, a1, &a, p);
        textPutDepth((s8)*a);
        break;
    case 5: {
        s32 *dst;
        s32 *src;
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        t = *(s32 **)(a1 + 0x5C);
        dst = a;
        src = b;
        textPutFontDef(t[1], (u32)dst, t[0], (u32)src);
        *(s32 **)(a1 + 0x5C) += 2;
        break;
    }
    case 6:
        p = scrGetOperand(a0, a1, &a, p);
        textPutColor(*a);
        break;
    case 7:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        t = *(s32 **)(a1 + 0x5C);
        textPutRGB((u8)*a, (u8)*b, (u8)*t);
        *(s32 **)(a1 + 0x5C) += 1;
        break;
    case 8:
        p = scrGetOperand(a0, a1, &a, p);
        textPutAlpha((u8)*a);
        break;
    case 9:
        p = scrGetOperand(a0, a1, &a, p);
        textPutFont((u8)*a);
        break;
    case 10:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        t = *(s32 **)(a1 + 0x5C);
        textPutFontTex((u8)*a, (u8)*b, (u8)*t);
        *(s32 **)(a1 + 0x5C) += 1;
        break;
    case 11:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        textPutPos((u16)*a, (u16)*b);
        break;
    case 12:
        p = scrGetOperand(a0, a1, &a, p);
        textPutMoveX((s8)*a);
        break;
    case 13:
        p = scrGetOperand(a0, a1, &a, p);
        textPutMoveY((s8)*a);
        break;
    case 14:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        textPutMoveX((s8)*a);
        textPutMoveY((s8)*b);
        break;
    case 15:
        p = scrGetOperand(a0, a1, &a, p);
        textPutRenderMode((u8)*a);
        break;
    case 16:
        p = scrGetOperand(a0, a1, &a, p);
        textPutFlags(*a);
        break;
    case 17:
        p = scrGetOperand(a0, a1, &a, p);
        textPutFlagsAnd(*a);
        break;
    case 18:
        p = scrGetOperand(a0, a1, &a, p);
        textPutFlagsAnd(~*a);
        break;
    case 19:
        p = scrGetOperand(a0, a1, &a, p);
        textPutFlagsOr(*a);
        break;
    case 20:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        t = *(s32 **)(a1 + 0x5C);
        textPutCamViewport((s16)*a, (s16)*b, (s16)t[1], (s16)t[0]);
        *(s32 **)(a1 + 0x5C) += 2;
        break;
    case 21:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        t = *(s32 **)(a1 + 0x5C);
        textPutCamPos(*t, *a, *b);
        *(s32 **)(a1 + 0x5C) += 1;
        break;
    case 22:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        textPutCamFlags(*a, *b);
        break;
    case 23:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        textPutCamFlagsOr(*a, *b);
        break;
    case 24:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        textPutCamFlagsAnd(*a, *b);
        break;
    case 25:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        t = *(s32 **)(a1 + 0x5C);
        textPutViewport((s16)*a, (s16)*b, (s16)t[1], (s16)t[0]);
        *(s32 **)(a1 + 0x5C) += 2;
        break;
    case 26:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        t = *(s32 **)(a1 + 0x5C);
        textPutScissor((s16)*a, (s16)*b, (s16)t[1], (s16)t[0]);
        *(s32 **)(a1 + 0x5C) += 2;
        break;
    case 27:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        textPutPushPos((u16)*a, (u16)*b);
        break;
    case 28:
        textPutPopPos();
        p++;
        break;
    case 29:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        t = *(s32 **)(a1 + 0x5C);
        textPutSprite((u16)*a, (s16)*b, (s16)t[4], t[3], (s16)t[2], (s16)t[1], t[0]);
        *(s32 **)(a1 + 0x5C) += 5;
        break;
    case 30: {
        s32 *q;
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        q = *(s32 **)((u8 *)a0 + 0x10);
        q = (s32 *)(*(u8 **)((u8 *)q + 0x5C) + *p);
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

static f32 lbl_801AC888[4][2];

/* Sets the whole draw state from a block in the script data. */
static inline void applyDrawState(u32 *d, u32 indexed) {
    extern void spriteBegin(u16, s32);
    extern void spriteBeginCentered(u16, s32);
    extern void spriteCurSetTex(u8, u8, u8);
    extern void spriteCurSetFlags(s32);
    extern void spriteCurSetPos(s16, s16);
    extern void spriteCurSetSize(s16, s16);
    extern void spriteCurSetColor(s32);
    extern void spriteCurSetScale(f32);
    extern void spriteCurSetRotZ(f32);
    extern void spriteCurSetUV(void *);
    extern void spriteCurClear(void);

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
        spriteCurSetUV(d + 13);
    }
    spriteCurClear();
}

u32 *scrOpSprite(void *a0, u8 *a1, u32 *p) {
    extern u32 *scrGetOperand(void *, void *, u32 **, u32 *);
    extern u32 *scrGetTwoOperands(void *, void *, u32 **, u32 **, u32 *);
    extern void spriteBegin(s32, s32);
    extern void spriteBeginCentered(s32, s32);
    extern void spriteCurSetTex(s32, s32, s32);
    extern void spriteCurSetTexFlags(s32);
    extern void spriteCurSetFlags(s32);
    extern void spriteCurFlagsOr(s32);
    extern void spriteCurFlagsAnd(s32);
    extern void spriteCurSetPos(s32, s32);
    extern void spriteCurSetZ(s32);
    extern void spriteCurSetSize(s32, s32);
    extern void spriteCurSetColor(s32);
    extern void spriteCurSetRGB(s32, s32, s32);
    extern void spriteCurSetAlpha(s32);
    extern void spriteCurSetScale(f32);
    extern void spriteCurSetRotZ(f32);
    extern void spriteCurSetRot(s32, f32);
    extern void spriteCurSetUV(void *);
    extern void spriteCurClear(void);
    extern void spriteClearLayer(s32);
    extern void spriteClearLayers(void);
    extern void spriteListCreate(s32, s32, u32, s32);
    extern void spriteListEnd(void);
    extern void spriteListBegin(s32);
    extern void spriteListBeginCentered(s32);
    extern void *memcpy(void *, const void *, u32);
    u32 *q;
    u32 *t;
    u32 *a;
    u32 *b;
    switch ((u8)(*p >> 16)) {
    case 0:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        spriteBegin((u16)a[0], b[0]);
        break;
    case 1:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        spriteBeginCentered((u16)a[0], b[0]);
        break;
    case 2:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        t = *(u32 **)(a1 + 0x5C);
        spriteCurSetTex((u8)a[0], (u8)b[0], (u8)t[0]);
        *(u32 **)(a1 + 0x5C) += 1;
        break;
    case 3:
        p = scrGetOperand(a0, a1, &a, p);
        spriteCurSetTexFlags((u8)a[0]);
        break;
    case 4:
        p = scrGetOperand(a0, a1, &a, p);
        spriteCurSetFlags(a[0]);
        break;
    case 5:
        p = scrGetOperand(a0, a1, &a, p);
        spriteCurFlagsOr(a[0]);
        break;
    case 6:
        p = scrGetOperand(a0, a1, &a, p);
        spriteCurFlagsAnd(a[0]);
        break;
    case 7:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        spriteCurSetPos((s16)a[0], (s16)b[0]);
        break;
    case 8:
        p = scrGetOperand(a0, a1, &a, p);
        spriteCurSetZ((s16)a[0]);
        break;
    case 9:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        spriteCurSetSize((s16)a[0], (s16)b[0]);
        break;
    case 10:
        p = scrGetOperand(a0, a1, &a, p);
        spriteCurSetColor(a[0]);
        break;
    case 11:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        t = *(u32 **)(a1 + 0x5C);
        spriteCurSetRGB((u8)a[0], (u8)b[0], (u8)t[0]);
        *(u32 **)(a1 + 0x5C) += 1;
        break;
    case 12:
        p = scrGetOperand(a0, a1, &a, p);
        spriteCurSetAlpha((u8)a[0]);
        break;
    case 13:
        p = scrGetOperand(a0, a1, &a, p);
        spriteCurSetScale(((f32 *)a)[0]);
        break;
    case 14:
        p = scrGetOperand(a0, a1, &a, p);
        spriteCurSetRotZ(((f32 *)a)[0]);
        break;
    case 15: {
        f32 fa;
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        fa = ((f32 *)a)[0];
        spriteCurSetRot(b[0], fa);
        break;
    }
    case 16:
        q = scrGetTwoOperands(a0, a1, &a, &b, p);
        lbl_801AC888[*q][0] = ((f32 *)a)[0];
        lbl_801AC888[*q][1] = ((f32 *)b)[0];
        spriteCurSetUV(lbl_801AC888);
        p = q + 1;
        break;
    case 17:
        p = scrGetOperand(a0, a1, &a, p);
        memcpy(lbl_801AC888, a, sizeof(lbl_801AC888));
        spriteCurSetUV(lbl_801AC888);
        break;
    case 18:
        spriteCurClear();
        p += 1;
        break;
    case 19:
        p = scrGetOperand(a0, a1, &a, p);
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
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        t = *(u32 **)(a1 + 0x5C);
        size = t[0];
        vtxFmt = a[0];
        count = b[0];
        spriteListCreate((u8)vtxFmt, (u8)count, t[1], size);
        *(u32 **)(a1 + 0x5C) += 2;
        break;
    }
    case 22:
        spriteListEnd();
        p += 1;
        break;
    case 23:
        p = scrGetOperand(a0, a1, &a, p);
        spriteListBegin((u16)a[0]);
        break;
    case 24:
        p = scrGetOperand(a0, a1, &a, p);
        spriteListBeginCentered((u16)a[0]);
        break;
    case 25:
        q = scrGetOperand(a0, a1, &a, p);
        applyDrawState(scriptPtr(a0, *q), a[0]);
        p = q + 1;
        break;
    }
    return p;
}

typedef struct PrimVec {
    f32 x, y, z;
} PrimVec;

extern char lbl_801A8760[];
extern u32 lbl_801FF5C0;
extern u32 lbl_801FF5C4;
extern PrimVec *lbl_801FF5C8;
extern u32 *lbl_801FF5CC;
extern u8 lbl_801FF5D0;
extern u8 lbl_801FF5D1;
extern f32 lbl_801FF5D4[2];
extern f32 lbl_801FF5DC;
extern f32 lbl_801FF5E0;
extern u16 lbl_801FF5E4;
extern u16 lbl_801FF5E6;

/* Sets the RGB part of a primitive colour and keeps its alpha. */
static inline void SetPrimColor(u32 i, u8 r, u8 g, u8 b) {
    lbl_801FF5CC[i] = (r << 24) | (g << 16) | (b << 8) | (lbl_801FF5CC[i] & 0xFF);
}

u32 *scrOpPrim(void *a0, u8 *a1, u32 *p) {
    extern u32 *scrGetOperand(void *, void *, u32 **, u32 *);
    extern u32 *scrGetTwoOperands(void *, void *, u32 **, u32 **, u32 *);
    extern void heapFree(void *, void *);
    extern void *heapAlloc(void *, s32);
    extern u32 primAddLine(PrimVec *, PrimVec *, u32, u32, u8, u16);
    extern u32 primAddLineStrip(PrimVec *, u32 *, u8, u8, u16);
    extern u32 primAddSprite(u16, PrimVec *, f32 *, u32, u32, u32, void *, f32, u16);
    extern u32 primAddTriStrip(PrimVec *, u32 *, void *, void *, void *, u8, u32, u32, u16);
    extern u32 primAddTriFan(PrimVec *, u32 *, void *, void *, void *, u8, u32, u32, u16);
    extern u32 primAddCircle(PrimVec *, u32, f32, u8, u8, u16);
    extern u32 primAddDisc(PrimVec *, u32 *, void *, f32, f32, u8, u32, u32, u16);
    extern void primFree(u32 *);
    extern void primClear(void);
    u32 *d;
    u32 *q;
    u32 *t;
    u32 *a;
    u32 *b;
    u32 size;

    switch ((u8)(*p >> 16)) {
    case 0:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        switch ((s32)*b) {
        case 0:
            if (lbl_801FF5C8 != NULL) {
                heapFree(lbl_801A8760, lbl_801FF5C8);
                lbl_801FF5C8 = NULL;
            }
            lbl_801FF5C8 = heapAlloc(lbl_801A8760, *a * sizeof(PrimVec));
            break;
        case 1:
            if (lbl_801FF5CC != NULL) {
                heapFree(lbl_801A8760, lbl_801FF5CC);
                lbl_801FF5CC = NULL;
            }
            lbl_801FF5CC = heapAlloc(lbl_801A8760, *a * sizeof(u32));
            break;
        }
        break;
    case 1:
        p = scrGetOperand(a0, a1, &a, p);
        switch ((s32)*a) {
        case 0:
            if (lbl_801FF5C8 != NULL) {
                heapFree(lbl_801A8760, lbl_801FF5C8);
                lbl_801FF5C8 = NULL;
            }
            break;
        case 1:
            if (lbl_801FF5CC != NULL) {
                heapFree(lbl_801A8760, lbl_801FF5CC);
                lbl_801FF5CC = NULL;
            }
            break;
        }
        break;
    case 2:
        p = scrGetOperand(a0, a1, &a, p);
        switch ((s32)*a) {
        case 0:
            lbl_801FF5C8 = NULL;
            break;
        case 1:
            lbl_801FF5CC = NULL;
            break;
        }
        break;
    case 3:
        p = scrGetOperand(a0, a1, &a, p);
        lbl_801FF5C0 = *a;
        break;
    case 4:
        p = scrGetOperand(a0, a1, &a, p);
        lbl_801FF5C4 = *a;
        break;
    case 5:
        p = scrGetOperand(a0, a1, &a, p);
        lbl_801FF5C8 = (PrimVec *)a;
        break;
    case 6:
        q = scrGetTwoOperands(a0, a1, &a, &b, p);
        t = *(u32 **)(a1 + 0x5C);
        lbl_801FF5C8[*q].x = *(f32 *)a;
        lbl_801FF5C8[*q].y = *(f32 *)b;
        lbl_801FF5C8[*q].z = *(f32 *)t;
        *(u32 **)(a1 + 0x5C) += 1;
        p = q + 1;
        break;
    case 7:
        p = scrGetOperand(a0, a1, &a, p);
        lbl_801FF5CC = a;
        break;
    case 8:
        q = scrGetOperand(a0, a1, &a, p);
        lbl_801FF5CC[*q] = *a;
        p = q + 1;
        break;
    case 9:
        q = scrGetTwoOperands(a0, a1, &a, &b, p);
        t = *(u32 **)(a1 + 0x5C);
        SetPrimColor(*q, *a, *b, *t);
        *(u32 **)(a1 + 0x5C) += 1;
        p = q + 1;
        break;
    case 10:
        q = scrGetOperand(a0, a1, &a, p);
        lbl_801FF5CC[*q] = (lbl_801FF5CC[*q] & 0xFFFFFF00) | (*a & 0xFF);
        p = q + 1;
        break;
    case 11:
        p = scrGetOperand(a0, a1, &a, p);
        lbl_801FF5D0 = *a;
        break;
    case 12:
        p = scrGetOperand(a0, a1, &a, p);
        lbl_801FF5D1 = *a;
        break;
    case 13:
        p = scrGetOperand(a0, a1, &a, p);
        memcpy(lbl_801FF5D4, a, sizeof(lbl_801FF5D4));
        break;
    case 14:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        lbl_801FF5D4[0] = *(f32 *)a;
        lbl_801FF5D4[1] = *(f32 *)b;
        break;
    case 15:
        p = scrGetOperand(a0, a1, &a, p);
        memcpy(lbl_801AC888, a, sizeof(lbl_801AC888));
        break;
    case 16:
        q = scrGetTwoOperands(a0, a1, &a, &b, p);
        lbl_801AC888[*q][0] = *(f32 *)a;
        lbl_801AC888[*q][1] = *(f32 *)b;
        p = q + 1;
        break;
    case 17:
        p = scrGetOperand(a0, a1, &a, p);
        lbl_801FF5DC = *(f32 *)a;
        break;
    case 18:
        p = scrGetOperand(a0, a1, &a, p);
        lbl_801FF5E0 = *(f32 *)a;
        break;
    case 19:
        p = scrGetOperand(a0, a1, &a, p);
        lbl_801FF5E4 = *a;
        break;
    case 20:
        p = scrGetOperand(a0, a1, &a, p);
        lbl_801FF5E6 = *a;
        break;
    case 21:
        *(u32 *)(a1 + 0x4C) = primAddLine(&lbl_801FF5C8[0], &lbl_801FF5C8[1], lbl_801FF5CC[0], lbl_801FF5CC[1], lbl_801FF5D1, lbl_801FF5E4);
        p++;
        break;
    case 22:
        *(u32 *)(a1 + 0x4C) = primAddLineStrip(lbl_801FF5C8, lbl_801FF5CC, lbl_801FF5D0, lbl_801FF5D1, lbl_801FF5E4);
        p++;
        break;
    case 23:
        *(u32 *)(a1 + 0x4C) = primAddSprite(lbl_801FF5E6, lbl_801FF5C8, lbl_801FF5D4, lbl_801FF5CC[0], lbl_801FF5C0, lbl_801FF5C4, lbl_801AC888, lbl_801FF5DC, lbl_801FF5E4);
        p++;
        break;
    case 24:
        *(u32 *)(a1 + 0x4C) = primAddTriStrip(lbl_801FF5C8, lbl_801FF5CC, lbl_801AC888, NULL, NULL, lbl_801FF5D0, lbl_801FF5C0, lbl_801FF5C4, lbl_801FF5E4);
        p++;
        break;
    case 25:
        *(u32 *)(a1 + 0x4C) = primAddTriFan(lbl_801FF5C8, lbl_801FF5CC, lbl_801AC888, NULL, NULL, lbl_801FF5D0, lbl_801FF5C0, lbl_801FF5C4, lbl_801FF5E4);
        p++;
        break;
    case 26:
        *(u32 *)(a1 + 0x4C) = primAddCircle(lbl_801FF5C8, lbl_801FF5CC[0], lbl_801FF5E0, lbl_801FF5D0, lbl_801FF5D1, lbl_801FF5E4);
        p++;
        break;
    case 27:
        *(u32 *)(a1 + 0x4C) = primAddDisc(lbl_801FF5C8, lbl_801FF5CC, lbl_801AC888, lbl_801FF5E0, lbl_801FF5DC, lbl_801FF5D0, lbl_801FF5C0, lbl_801FF5C4, lbl_801FF5E4);
        p++;
        break;
    case 28:
        p = scrGetOperand(a0, a1, &a, p);
        t = a;
        primFree(t);
        break;
    case 29:
        primClear();
        p++;
        break;
    case 30:
        p = scrGetOperand(a0, a1, &a, p);
        d = scriptPtr(a0, *p);
        switch (*a) {
        case 0:
            break;
        case 1:
            *(u32 *)(a1 + 0x4C) = primAddLine((PrimVec *)&d[0], (PrimVec *)&d[3], d[6], d[7], d[8], d[9]);
            break;
        case 2:
            lbl_801FF5D0 = d[0];
            lbl_801FF5C8 = (PrimVec *)&d[1];
            size = lbl_801FF5D0 * 3;
            lbl_801FF5CC = d + size + 1;
            lbl_801FF5D1 = *(d + size + lbl_801FF5D0 + 1);
            lbl_801FF5E4 = *(d + size + lbl_801FF5D0 + 2);
            *(u32 *)(a1 + 0x4C) = primAddLineStrip(lbl_801FF5C8, lbl_801FF5CC, lbl_801FF5D0, lbl_801FF5D1, lbl_801FF5E4);
            lbl_801FF5C8 = NULL;
            lbl_801FF5CC = NULL;
            break;
        case 3:
            lbl_801FF5C0 = d[0];
            lbl_801FF5C4 = d[1];
            lbl_801FF5C8 = (PrimVec *)&d[2];
            lbl_801FF5CC = &d[5];
            memcpy(lbl_801FF5D4, &d[6], sizeof(lbl_801FF5D4));
            memcpy(lbl_801AC888, &d[8], sizeof(lbl_801AC888));
            lbl_801FF5DC = *(f32 *)&d[16];
            lbl_801FF5E6 = d[17];
            lbl_801FF5E4 = d[18];
            *(u32 *)(a1 + 0x4C) = primAddSprite(lbl_801FF5E6, lbl_801FF5C8, lbl_801FF5D4, lbl_801FF5CC[0], lbl_801FF5C0, lbl_801FF5C4, lbl_801AC888, lbl_801FF5DC, lbl_801FF5E4);
            lbl_801FF5C8 = NULL;
            lbl_801FF5CC = NULL;
            break;
        case 4:
            lbl_801FF5C0 = d[0];
            lbl_801FF5C4 = d[1];
            lbl_801FF5D0 = d[2];
            lbl_801FF5C8 = (PrimVec *)&d[3];
            size = lbl_801FF5D0 * 3;
            d += size;
            lbl_801FF5CC = d + 3;
            memcpy(lbl_801AC888, d + lbl_801FF5D0 + 3, sizeof(lbl_801AC888));
            lbl_801FF5E4 = *(d + lbl_801FF5D0 + 11);
            *(u32 *)(a1 + 0x4C) = primAddTriStrip(lbl_801FF5C8, lbl_801FF5CC, lbl_801AC888, NULL, NULL, lbl_801FF5D0, lbl_801FF5C0, lbl_801FF5C4, lbl_801FF5E4);
            lbl_801FF5C8 = NULL;
            lbl_801FF5CC = NULL;
            break;
        case 5:
            lbl_801FF5C0 = d[0];
            lbl_801FF5C4 = d[1];
            lbl_801FF5D0 = d[2];
            lbl_801FF5C8 = (PrimVec *)&d[3];
            size = lbl_801FF5D0 * 3;
            d += size;
            lbl_801FF5CC = d + 3;
            memcpy(lbl_801AC888, d + lbl_801FF5D0 + 3, sizeof(lbl_801AC888));
            lbl_801FF5E4 = *(d + lbl_801FF5D0 + 11);
            *(u32 *)(a1 + 0x4C) = primAddTriFan(lbl_801FF5C8, lbl_801FF5CC, lbl_801AC888, NULL, NULL, lbl_801FF5D0, lbl_801FF5C0, lbl_801FF5C4, lbl_801FF5E4);
            lbl_801FF5C8 = NULL;
            lbl_801FF5CC = NULL;
            break;
        case 6:
            *(u32 *)(a1 + 0x4C) = primAddCircle((PrimVec *)&d[0], d[3], *(f32 *)&d[4], d[5], d[6], d[7]);
            break;
        case 7:
            lbl_801FF5C0 = d[0];
            lbl_801FF5C4 = d[1];
            lbl_801FF5D0 = d[2];
            lbl_801FF5E4 = d[3];
            lbl_801FF5C8 = (PrimVec *)&d[4];
            lbl_801FF5CC = &d[7];
            d += (lbl_801FF5E4 & 0x100) ? 1 : lbl_801FF5D0;
            memcpy(lbl_801AC888, &d[7], sizeof(lbl_801AC888[0]));
            lbl_801FF5E0 = *(f32 *)&d[9];
            lbl_801FF5DC = *(f32 *)&d[10];
            *(u32 *)(a1 + 0x4C) = primAddDisc(lbl_801FF5C8, lbl_801FF5CC, lbl_801AC888, lbl_801FF5E0, lbl_801FF5DC, lbl_801FF5D0, lbl_801FF5C0, lbl_801FF5C4, lbl_801FF5E4);
            break;
        }
        p++;
        break;
    }
    return p;
}

s32 *obj2dCreate(s32 *arg0, s32 arg1, s32 arg2, s32 arg3);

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

u32 *scrOpMenu2D(void *a0, u8 *a1, u32 *p) {
    extern u32 *scrGetOperand(void *, void *, s32 **, u32 *);
    extern u32 *scrGetTwoOperands(void *, void *, s32 **, u32 **, u32 *);
    extern void obj2dUpdate(void *);
    extern void drawInit(s32, s32);
    extern void drawExit(void);
    s32 *a;
    u32 *b;
    s32 r;
    u32 *q;
    s32 *t;
    u32 *e;
    u8 *e8;
    switch ((u8)(*p >> 16)) {
    case 0:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        t = (s32 *)scriptPtr(a0, *p);
        r = (s32)obj2dCreate(t, (s32)a0, (s32)a, *b);
        *a = r;
        *(s32 *)(a1 + 0x4C) = r;
        p++;
        break;
    case 1:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        t = (s32 *)*a;
        r = (s32)scriptPtr(a0, *p);
        t[5] = r;
        t[4] = r;
        t[6] = 0;
        if (*b != 0) {
            obj2dUpdate(t);
        }
        p++;
        break;
    case 2:
        p = scrGetOperand(a0, a1, &a, p);
        ((s32 *)*a)[5] = 0;
        break;
    case 3:
        p = scrGetOperand(a0, a1, &a, p);
        *(s32 *)*a = 0xF0;
        break;
    case 4:
        q = scrGetTwoOperands(a0, a1, &a, &b, p);
        e = (u32 *)*a;
        switch (*q) {
        case 0: e[1] = *b; break;
        case 1: e[18] = *b; break;
        case 2: e[2] = *b; break;
        }
        p = q + 1;
        break;
    case 5:
        q = scrGetTwoOperands(a0, a1, &a, &b, p);
        e = (u32 *)*a;
        switch (*q) {
        case 0: e[1] |= *b; break;
        case 1: e[18] |= *b; break;
        case 2: e[2] |= *b; break;
        }
        p = q + 1;
        break;
    case 6:
        q = scrGetTwoOperands(a0, a1, &a, &b, p);
        e = (u32 *)*a;
        switch (*q) {
        case 0: e[1] &= *b; break;
        case 1: e[18] &= *b; break;
        case 2: e[2] &= *b; break;
        }
        p = q + 1;
        break;
    case 7:
        q = scrGetTwoOperands(a0, a1, &a, &b, p);
        e = (u32 *)*a;
        switch (*q) {
        case 0: e[1] &= ~*b; break;
        case 1: e[18] &= ~*b; break;
        case 2: e[2] &= ~*b; break;
        }
        p = q + 1;
        break;
    case 8:
        q = scrGetOperand(a0, a1, &a, p);
        p = q + 3;
        e8 = (u8 *)*a;
        e8[0xE8] = q[0];
        e8[0xE9] = q[1];
        e8[0xEA] = q[2];
        break;
    case 9:
        p = scrGetOperand(a0, a1, &a, p);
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
        p = scrGetOperand(a0, a1, &a, p);
        drawInit((u16)*a, 0);
        break;
    case 11:
        drawExit();
        p++;
        break;
    }
    return p;
}

/* Texture group, column and row of a sprite's current pattern. */
static inline void setSpritePattern(u8 *obj, u8 group, u8 col, u8 row) {
    obj[0xE8] = group;
    obj[0xE9] = col;
    obj[0xEA] = row;
}

/* Show a two digit number on a pair of sprites. */
static inline void setTimeDigits(s32 **tens, s32 **ones, s32 value) {
    s32 lo;
    s32 hi;
    hi = value;
    lo = hi;
    hi /= 10;
    lo %= 10;
    setSpritePattern((u8 *)**tens, 8, hi, 0);
    setSpritePattern((u8 *)**ones, 8, lo, 0);
}

static inline void setSpriteDigit(u8 *obj, u8 digit, u8 row) {
    obj[0xE9] = digit;
    obj[0xEA] = row;
}

/* Load a texture group file and register it under a group number. */
static inline s32 loadTexGroup(char *name, s32 group) {
    extern s32 txgLoad(void *, s32);
    extern s32 texIdSet(s32, s32);
    s32 tex = txgLoad(name, 0x800);
    texIdSet(tex, group);
    return tex;
}

u32 *scrOpGameMenu(void *a0, u8 *a1, u32 *p) {
    extern u32 *scrGetOperand(void *, void *, s32 **, u32 *);
    extern u32 *scrGetTwoOperands(void *, void *, s32 **, s32 **, u32 *);
    extern s32 dbgPrintf(const char *, ...);
    extern s32 aramFileSetCacheFlags(s32);
    extern s32 packOpen(void *, s32);
    extern s32 packClose(s32);
    extern s32 txgLoad(void *, s32);
    extern s32 texIdSet(s32, s32);
    extern s32 fn_8003FFA8(s32);
    extern s32 hudCreate(s32, s32);
    extern void keyLogUpdate(s32);
    extern void attackLogUpdate(s32);
    extern void trainingInfoDraw(s32);
    extern s32 titleInit(s32, s32);
    extern s32 titleUpdateLogo(s32, s32);
    extern s32 titleUpdateStart(s32, s32);
    extern s32 titleUpdateMenu(s32, s32);
    extern s32 optionsUpdate(s32, s32);
    extern s32 moviePlayerUpdate(s32, s32);
    extern s32 cheatsUpdate(s32, s32);
    extern s32 titleDrawHelp(s32, s32);
    extern s32 titleEnd(s32, s32);
    extern s32 selectInit(s32, s32, s32);
    extern s32 selectUpdate(s32, s32, s32);
    extern s32 selectDrawHelp(s32, s32, s32);
    extern s32 fn_80053D18(s32, s32, s32);
    extern s32 rankViewInit(s32, s32);
    extern s32 rankViewUpdate(s32, s32);
    extern s32 fn_8006BEAC(s32, s32);
    extern s32 fn_8006BEB4(s32, s32);
    extern s32 nameEntryInit(s32, s32);
    extern s32 nameEntryUpdate(s32, s32);
    extern s32 nameEntryDrawHelp(s32, s32);
    extern s32 fn_8002EA94(s32, s32);
    extern s32 howToLoad(s32);
    extern s32 howToInit(s32, s32);
    extern s32 fn_8005A718(s32, s32);
    extern s32 fn_8005A720(s32, s32);
    extern s32 howToFree(s32, s32);
    extern s32 padConfigInit(s32, s32);
    extern s32 padConfigUpdate(s32, s32);
    extern s32 fn_80069380(s32, s32);
    extern s32 padConfigEnd(s32, s32);
    extern void fightSend(s32);
    s32 *a;
    s32 *b;
    s32 r;
    u32 *e;
    u8 *e8;
    u32 *q;
    s32 hi;
    s32 lo;
    s32 row;
    s32 *t;
    s32 op = (*p >> 16) & 0xFF;

    switch (op) {
    case 0:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        r = txgLoad(p, *a);
        texIdSet(r, (u16)*b);
        *(s32 *)(a1 + 0x4C) = r;
        for (;;) {
            if (!(*p & 0xFF000000) || !(*p & 0xFF0000) || !(*p & 0xFF00) || !(*p & 0xFF)) {
                break;
            }
            p++;
        }
        p++;
        break;
    case 1:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        if (fn_8003FFA8(-1) == 0) {
            s32 time = **(s32 **)(a1 + 0x5C);
            setTimeDigits(&a, &b, time / 60);
        }
        *(s32 **)(a1 + 0x5C) += 1;
        break;
    case 2:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        if (fn_8003FFA8(-1) == 0) {
            s32 time = **(s32 **)(a1 + 0x5C);
            setTimeDigits(&a, &b, 1.6666666f * (time % 60));
        }
        *(s32 **)(a1 + 0x5C) += 1;
        break;
    case 3:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        *(u32 *)(a1 + 0x4C) = *(u32 *)(a1 + 0x54) = (u32)*a % (u32)*b;
        break;
    case 4:
        q = scrGetTwoOperands(a0, a1, &a, &b, p);
        r = hudCreate(*b, *q);
        *a = r;
        *(s32 *)(a1 + 0x4C) = r;
        p = q + 1;
        break;
    case 5:
        q = scrGetTwoOperands(a0, a1, &a, &b, p);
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
        q = scrGetOperand(a0, a1, &a, p);
        e = (u32 *)*a;
        switch (q[1]) {
        case 0: e[16] = (u32)scriptPtr(a0, q[0]); break;
        case 1: e[17] = (u32)scriptPtr(a0, q[0]); break;
        case 2: e[18] = (u32)scriptPtr(a0, q[0]); break;
        case 3: e[19] = (u32)scriptPtr(a0, q[0]); break;
        case 4: e[20] = (u32)scriptPtr(a0, q[0]); break;
        case 5: e[21] = (u32)scriptPtr(a0, q[0]); break;
        case 6: e[22] = (u32)scriptPtr(a0, q[0]); break;
        case 7: e[23] = (u32)scriptPtr(a0, q[0]); break;
        case 8: e[24] = (u32)scriptPtr(a0, q[0]); break;
        case 9: e[25] = (u32)scriptPtr(a0, q[0]); break;
        case 10: e[26] = (u32)scriptPtr(a0, q[0]); break;
        case 11: e[27] = (u32)scriptPtr(a0, q[0]); break;
        case 12: e[28] = (u32)scriptPtr(a0, q[0]); break;
        case 18: e[49] = (u32)scriptPtr(a0, q[0]); break;
        case 19: e[50] = (u32)scriptPtr(a0, q[0]); break;
        case 20: e[51] = (u32)scriptPtr(a0, q[0]); break;
        case 21: e[52] = (u32)scriptPtr(a0, q[0]); break;
        case 30: e[33] = (u32)scriptPtr(a0, q[0]); break;
        case 31: e[34] = (u32)scriptPtr(a0, q[0]); break;
        case 32: e[35] = (u32)scriptPtr(a0, q[0]); break;
        case 33: e[36] = (u32)scriptPtr(a0, q[0]); break;
        case 34: e[37] = (u32)scriptPtr(a0, q[0]); break;
        case 35: e[38] = (u32)scriptPtr(a0, q[0]); break;
        case 36: e[39] = (u32)scriptPtr(a0, q[0]); break;
        case 37: e[40] = (u32)scriptPtr(a0, q[0]); break;
        case 38: e[41] = (u32)scriptPtr(a0, q[0]); break;
        case 39: e[42] = (u32)scriptPtr(a0, q[0]); break;
        case 40: e[43] = (u32)scriptPtr(a0, q[0]); break;
        case 41: e[44] = (u32)scriptPtr(a0, q[0]); break;
        case 42: e[45] = (u32)scriptPtr(a0, q[0]); break;
        case 48: e[66] = (u32)scriptPtr(a0, q[0]); break;
        case 49: e[67] = (u32)scriptPtr(a0, q[0]); break;
        case 50: e[68] = (u32)scriptPtr(a0, q[0]); break;
        case 51: e[69] = (u32)scriptPtr(a0, q[0]); break;
        }
        p = q + 2;
        break;
    case 7:
        q = scrGetTwoOperands(a0, a1, &a, &b, p);
        if (fn_8003FFA8(-1) == 0) {
            s32 time = **(s32 **)(a1 + 0x5C);
            f32 f = time;
            f /= 1280.0f;
            hi = (s32)f / 10;
            lo = (s32)f % 10;
            row = digitRow(*q);
            setSpriteDigit((u8 *)*a, hi, row);
            setSpriteDigit((u8 *)*b, lo, row);
        }
        *(s32 **)(a1 + 0x5C) += 1;
        p = q + 1;
        break;
    case 8:
        q = scrGetTwoOperands(a0, a1, &a, &b, p);
        if (fn_8003FFA8(-1) == 0) {
            s32 time = **(s32 **)(a1 + 0x5C);
            f32 f = time;
            f /= 1280.0f;
            hi = (s32)(10.0f * f) % 10;
            lo = (s32)(100.0f * f) % 10;
            row = digitRow(*q);
            setSpriteDigit((u8 *)*a, hi, row);
            setSpriteDigit((u8 *)*b, lo, row);
        }
        *(s32 **)(a1 + 0x5C) += 1;
        p = q + 1;
        break;
    case 9:
        p = scrGetOperand(a0, a1, &a, p);
        keyLogUpdate(*a);
        break;
    case 10:
        p = scrGetOperand(a0, a1, &a, p);
        attackLogUpdate(*a);
        break;
    case 11:
        p = scrGetOperand(a0, a1, &a, p);
        trainingInfoDraw(*a);
        break;
    case 20:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        *(s32 *)(a1 + 0x54) = *(s32 *)(a1 + 0x4C) = titleInit(*a, *b);
        break;
    case 21:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        *(s32 *)(a1 + 0x54) = *(s32 *)(a1 + 0x4C) = titleUpdateLogo(*a, *b);
        break;
    case 22:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        *(s32 *)(a1 + 0x54) = *(s32 *)(a1 + 0x4C) = titleUpdateStart(*a, *b);
        break;
    case 23:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        *(s32 *)(a1 + 0x54) = *(s32 *)(a1 + 0x4C) = titleUpdateMenu(*a, *b);
        break;
    case 24:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        *(s32 *)(a1 + 0x54) = *(s32 *)(a1 + 0x4C) = optionsUpdate(*a, *b);
        break;
    case 25:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        *(s32 *)(a1 + 0x54) = *(s32 *)(a1 + 0x4C) = moviePlayerUpdate(*a, *b);
        break;
    case 26:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        *(s32 *)(a1 + 0x54) = *(s32 *)(a1 + 0x4C) = cheatsUpdate(*a, *b);
        break;
    case 27:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        *(s32 *)(a1 + 0x54) = *(s32 *)(a1 + 0x4C) = titleDrawHelp(*a, *b);
        break;
    case 28:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        *(s32 *)(a1 + 0x54) = *(s32 *)(a1 + 0x4C) = titleEnd(*a, *b);
        break;
    case 30:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        t = *(s32 **)(a1 + 0x5C);
        *(s32 *)(a1 + 0x54) = *(s32 *)(a1 + 0x4C) = selectInit(*a, *b, *t);
        *(s32 **)(a1 + 0x5C) += 1;
        break;
    case 31:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        t = *(s32 **)(a1 + 0x5C);
        *(s32 *)(a1 + 0x54) = *(s32 *)(a1 + 0x4C) = selectUpdate(*a, *b, *t);
        *(s32 **)(a1 + 0x5C) += 1;
        break;
    case 32:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        t = *(s32 **)(a1 + 0x5C);
        *(s32 *)(a1 + 0x54) = *(s32 *)(a1 + 0x4C) = selectDrawHelp(*a, *b, *t);
        *(s32 **)(a1 + 0x5C) += 1;
        break;
    case 33:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        t = *(s32 **)(a1 + 0x5C);
        *(s32 *)(a1 + 0x54) = *(s32 *)(a1 + 0x4C) = fn_80053D18(*a, *b, *t);
        *(s32 **)(a1 + 0x5C) += 1;
        break;
    case 40:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        *(s32 *)(a1 + 0x54) = *(s32 *)(a1 + 0x4C) = rankViewInit(*a, *b);
        break;
    case 41:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        *(s32 *)(a1 + 0x54) = *(s32 *)(a1 + 0x4C) = rankViewUpdate(*a, *b);
        break;
    case 42:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        *(s32 *)(a1 + 0x54) = *(s32 *)(a1 + 0x4C) = fn_8006BEAC(*a, *b);
        break;
    case 43:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        *(s32 *)(a1 + 0x54) = *(s32 *)(a1 + 0x4C) = fn_8006BEB4(*a, *b);
        break;
    case 50:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        *(s32 *)(a1 + 0x54) = *(s32 *)(a1 + 0x4C) = nameEntryInit(*a, *b);
        break;
    case 51:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        *(s32 *)(a1 + 0x54) = *(s32 *)(a1 + 0x4C) = nameEntryUpdate(*a, *b);
        break;
    case 52:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        *(s32 *)(a1 + 0x54) = *(s32 *)(a1 + 0x4C) = nameEntryDrawHelp(*a, *b);
        break;
    case 53:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        *(s32 *)(a1 + 0x54) = *(s32 *)(a1 + 0x4C) = fn_8002EA94(*a, *b);
        break;
    case 60:
        p = scrGetOperand(a0, a1, &a, p);
        *(s32 *)(a1 + 0x54) = *(s32 *)(a1 + 0x4C) = howToLoad(*a);
        break;
    case 61:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        *(s32 *)(a1 + 0x54) = *(s32 *)(a1 + 0x4C) = howToInit(*a, *b);
        break;
    case 62:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        *(s32 *)(a1 + 0x54) = *(s32 *)(a1 + 0x4C) = fn_8005A718(*a, *b);
        break;
    case 63:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        *(s32 *)(a1 + 0x54) = *(s32 *)(a1 + 0x4C) = fn_8005A720(*a, *b);
        break;
    case 64:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        *(s32 *)(a1 + 0x54) = *(s32 *)(a1 + 0x4C) = howToFree(*a, *b);
        break;
    case 70:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        *(s32 *)(a1 + 0x54) = *(s32 *)(a1 + 0x4C) = padConfigInit(*a, *b);
        break;
    case 71:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        *(s32 *)(a1 + 0x54) = *(s32 *)(a1 + 0x4C) = padConfigUpdate(*a, *b);
        break;
    case 72:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        *(s32 *)(a1 + 0x54) = *(s32 *)(a1 + 0x4C) = fn_80069380(*a, *b);
        break;
    case 73:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        *(s32 *)(a1 + 0x54) = *(s32 *)(a1 + 0x4C) = padConfigEnd(*a, *b);
        break;
    case 90:
        p = scrGetOperand(a0, a1, &a, p);
        dbgPrintf("\n\nm_test1 ---- %08x\n", *a);
        break;
    case 91:
        p = scrGetOperand(a0, a1, &a, p);
        break;
    case 92:
        p = scrGetOperand(a0, a1, &a, p);
        dbgPrintf("\n\nm_test1 ---- %d\n", *a);
        break;
    case 93:
        p = scrGetOperand(a0, a1, &a, p);
        break;
    case 94:
        p = scrGetOperand(a0, a1, &a, p);
        break;
    case 95:
        p = scrGetOperand(a0, a1, &a, p);
        e8 = (u8 *)*a;
        dbgPrintf("tex_id :    %d\n", *(s32 *)(e8 + 0x124));
        dbgPrintf("txg :       %d\n", *(s32 *)(e8 + 0x128));
        dbgPrintf("pos[0] :    %f, %f, %f\n", *(f32 *)(e8 + 0xFC), *(f32 *)(e8 + 0x100), *(f32 *)(e8 + 0x104));
        dbgPrintf("pos[1] :    %f, %f, %f\n", *(f32 *)(e8 + 0x108), *(f32 *)(e8 + 0x10C), *(f32 *)(e8 + 0x110));
        dbgPrintf("size[0] :   %f, %f\n", *(f32 *)(e8 + 0x114), *(f32 *)(e8 + 0x118));
        dbgPrintf("size[1] :   %f, %f\n", *(f32 *)(e8 + 0x11C), *(f32 *)(e8 + 0x120));
        dbgPrintf("rgba[0] :   %08X\n", *(u32 *)(e8 + 0x5C));
        dbgPrintf("rgba[1] :   %08X\n", *(u32 *)(e8 + 0x60));
        dbgPrintf("rollz :      %f\n", *(f32 *)(e8 + 0x8C));
        dbgPrintf("dput_flag : %08X\n", *(u32 *)(e8 + 0x48));
        dbgPrintf("q_flag :    %08X\n", *(u16 *)(e8 + 0xF8));
        break;
    case 96:
        p = scrGetOperand(a0, a1, &a, p);
        fightSend(*a);
        break;
    case 97: {
        s32 pack;
        p = scrGetOperand(a0, a1, &a, p);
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
        q = scrGetOperand(a0, a1, &a, p);
        *a = (s32)scriptPtr(a0, *q);
        p = q + 1;
        break;
    case 99: {
        s32 *d;
        u8 *obj;
        A804_Table *tbl;
        s32 i;
        s32 j;
        q = scrGetTwoOperands(a0, a1, &a, &b, p);
        obj = (u8 *)*a;
        tbl = (A804_Table *)(obj + 0xAC);
        d = (s32 *)scriptPtr(a0, *q);
        for (i = 0; i < 18; i++) {
            for (j = 0; j < 18; j++) {
                tbl->unk148[i][j] = (s32)obj2dCreate(d, (s32)a0, tbl->unk148[i][j], *b);
            }
        }
        p = q + 1;
        break;
    }
    }
    return p;
}

s32 fn_8007BD7C(s32 arg0, s32 arg1, s32 arg2) {
    return arg2;
}

s32 fn_8007BD84(s32 arg0, s32 arg1, s32 arg2) {
    return arg2;
}

s32 fn_8007BD8C(s32 arg0, s32 arg1, s32 arg2) {
    return arg2;
}

s32 fn_8007BD94(s32 arg0, s32 arg1, s32 arg2) {
    return arg2;
}

s32 fn_8007BD9C(s32 arg0, s32 arg1, s32 arg2) {
    return arg2;
}

u32 *scrOpGame(void *a0, u8 *a1, u32 *p) {
    extern u32 *scrGetOperand(void *, void *, s32 **, u32 *);
    extern u32 *scrGetTwoOperands(void *, void *, s32 **, s32 **, u32 *);
    extern void gameClear(s32);
    extern void gameUpdate(s32);
    extern s32 gameGetChr(s32);
    extern void gameSend(s32);
    extern s32 fn_800240BC(s32);
    extern s32 gameStartNameEntry(s32);
    extern s32 fn_800240B4(s32);
    extern void fn_80025060(s32, s32);
    extern s32 fn_80025064(void);
    extern s32 gameGetContinueCount(s32);
    extern s32 gameSkipPressed(s32);
    extern s32 dbgSelectInit(s32, s32);
    extern s32 dbgSelectUpdate(s32, s32);
    extern s32 dbgSelectDraw(s32, s32);
    extern s32 fn_8005082C(s32, s32);
    s32 *a;
    s32 *b;
    s32 r;
    switch ((u8)(*p >> 16)) {
    case 0:
        p = scrGetOperand(a0, a1, &a, p);
        gameClear(*a);
        break;
    case 1:
        p = scrGetOperand(a0, a1, &a, p);
        gameUpdate(*a);
        break;
    case 2:
        p = scrGetOperand(a0, a1, &a, p);
        r = gameGetChr(*a);
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        break;
    case 3:
        p = scrGetOperand(a0, a1, &a, p);
        gameSend(*a);
        break;
    case 4:
        p = scrGetOperand(a0, a1, &a, p);
        r = fn_800240BC(*a);
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        break;
    case 5:
        p = scrGetOperand(a0, a1, &a, p);
        r = gameStartNameEntry(*a);
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        break;
    case 6:
        p = scrGetOperand(a0, a1, &a, p);
        r = fn_800240B4(*a);
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        break;
    case 7:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        fn_80025060(*a, *b);
        break;
    case 8:
        p++;
        r = fn_80025064();
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        break;
    case 9:
        p = scrGetOperand(a0, a1, &a, p);
        r = gameGetContinueCount(*a);
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        break;
    case 10:
        p = scrGetOperand(a0, a1, &a, p);
        r = gameSkipPressed(*a);
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        break;
    case 20:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        r = dbgSelectInit(*a, *b);
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        break;
    case 21:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        r = dbgSelectUpdate(*a, *b);
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        break;
    case 22:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        r = dbgSelectDraw(*a, *b);
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        break;
    case 23:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        r = fn_8005082C(*a, *b);
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        break;
    }
    return p;
}

u32 *scrOpPlayer(void *x, void *y, u32 *p) {
    extern u32 *scrGetTwoOperands(void *, void *, s32 **, s32 **, u32 *);
    extern void playerInit(s32, s32, s32);
    extern void playerUpdate(s32, s32);
    extern void opponentsForPlayer(s32, s32);
    s32 *a;
    s32 *b;
    switch ((u8)(*p >> 16)) {
    case 0:
        p = scrGetTwoOperands(x, y, &a, &b, p);
        playerInit(*a, *b, 0);
        break;
    case 1:
        p = scrGetTwoOperands(x, y, &a, &b, p);
        playerUpdate(*a, *b);
        break;
    case 2:
        p = scrGetTwoOperands(x, y, &a, &b, p);
        opponentsForPlayer(*a, *b);
        break;
    case 3:
        break;
    }
    return p;
}

u32 *scrOpFight(void *a0, u8 *a1, u32 *p) {
    extern u32 *scrGetTwoOperands(void *, void *, s32 **, s32 **, u32 *);
    extern void fightInit(s32, s32);
    extern s32 fightCheckRound(s32, s32);
    extern s32 fightEnd(s32, s32);
    extern s32 fightNextRound(s32, s32);
    extern s32 fightJudge(s32, s32);
    extern s32 fightScoreRound(s32, s32);
    extern s32 roundInit(s32, s32);
    extern s32 fightLoserLeaves(s32, s32);
    extern s32 fn_8002FD90(s32, s32);
    extern s32 fightCancelTime(s32, s32);
    s32 *a;
    s32 *b;
    s32 r;
    switch ((u8)(*p >> 16)) {
    case 0:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        fightInit(*a, *b);
        break;
    case 1:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        r = fightCheckRound(*a, *b);
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        break;
    case 2:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        r = fightEnd(*a, *b);
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        break;
    case 3:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        r = fightNextRound(*a, *b);
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        break;
    case 4:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        r = fightJudge(*a, *b);
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        break;
    case 5:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        r = fightScoreRound(*a, *b);
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        break;
    case 6:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        r = roundInit(*a, *b);
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        break;
    case 7:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        r = fightLoserLeaves(*a, *b);
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        if (*(s32 *)(a1 + 0x54) != 0) {
            p = 0;
        }
        break;
    case 8:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        r = fn_8002FD90(*a, *b);
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        break;
    case 9:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        r = fightCancelTime(*a, *b);
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        break;
    case 10:
        break;
    }
    return p;
}

u32 *scrOpChr(void *a0, u8 *a1, u32 *p) {
    extern u32 *scrGetTwoOperands(void *, void *, s32 **, s32 **, u32 *);
    extern u32 *scrGetOperand(void *, void *, s32 **, u32 *);
    extern void chrInitRound();
    extern void chrUpdateInput();
    extern void chrUpdateAction();
    extern void chrUpdateMotion();
    extern void chrUpdateModel();
    extern void chrUpdateContact();
    extern void fn_8003D618();
    extern void chrFree();
    extern void chrDebugPrint();
    extern s32 chrFindOther();
    extern s32 chrFindAttacker();
    extern void chrSetEnemy();
    extern void chrDrawCollision();
    s32 *a;
    s32 *b;
    s32 r;
    switch ((u8)(*p >> 16)) {
    case 0:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        chrInitRound(*a, *b);
        break;
    case 1:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        chrUpdateInput(*a, *b);
        break;
    case 2:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        chrUpdateAction(*a, *b);
        break;
    case 3:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        chrUpdateMotion(*a, *b);
        break;
    case 4:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        chrUpdateModel(*a, *b);
        break;
    case 5:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        chrUpdateContact(*a, *b);
        break;
    case 6:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        fn_8003D618(*a, *b);
        break;
    case 7:
        p = scrGetOperand(a0, a1, &a, p);
        chrFree(*a);
        break;
    case 8:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        chrDebugPrint(*a, *b);
        break;
    case 9:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        r = chrFindOther(*a, *b);
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        break;
    case 10:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        r = chrFindAttacker(*a, *b);
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        break;
    case 11:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        chrSetEnemy(*a, *b);
        break;
    case 12:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        chrDrawCollision(*a, *b);
        break;
    }
    return p;
}
