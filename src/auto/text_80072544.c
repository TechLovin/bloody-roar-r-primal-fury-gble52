/* 0x80072544-0x80076B40. Original file name unknown; boundaries from constant pools. */
#include "common.h"

extern u8 lbl_80200009;
extern void *memcpy(void *, const void *, unsigned long);
extern void *memcpy(void *, const void *, u32);

static inline void cp8003F018(u32 n, void *src, void *dst) {
    memcpy(dst, src, n);
}

s32 sndBankUnload(void);
extern u32 *scrGetOperand(void *, void *, s32 **, u32 *);
s32 sndRequest(s32, s32, s32, s32);
extern u8 lbl_8020000A;
extern void lightGXProc(void *, u32);
extern s32 lightLoad(void *, s32, s32);
extern s32 GObj_Create(s32, s32, s32);
extern void gobjSetObj(s32, s32, s32);
extern void GObj_SetupGXLink(s32, void *, s32, s32);
extern s32 txgLoad(s32, s32);
extern s32 aramFileSetCacheFlags(s32);
extern s32 packOpen(void *, s32);
extern s32 packClose(s32);
extern void *assetLoad(s32, s32);
typedef struct ZSub { u8 pad[8]; u16 flags; u8 padA[2]; struct ZSub *next; } ZSub;
extern void strcpy(void *, u32 *);
extern u32 assetFree(u32 *);
extern char lbl_801A8760[];
extern int heapAlloc();
extern s32 dbgPrintf(const char *, ...);
void *memset(void *, int, unsigned long);
void heapFree();
int heapAlloc();
void *heapAllocEnd(char *heap, s32 size);
void *heapRealloc(void *arg0, void *arg1, int arg2);
u32 heapGetLargestFree(char *arg0);
void heapReport(void *arg0);
s32 fn_80007D6C(void *arg0, void *arg1, s32 arg2);
void dbgMoveTo(s32 arg0, s32 arg1);
void dbgSetPos(s32 arg0, s32 arg1, s32 arg2);
void dbgSetColor(u8 a, u8 b, u8 c, u8 d);
void dbgSetCharSize(f32 a, f32 b);
s32 dbgPrintf(const char *fmt, ...);
s32 dbgPrintfColor(s32 arg0, const char *fmt, ...);
s32 dbgPrintfSize(const char *fmt, f32 x, f32 y, ...);
s32 dbgPrintfColorSize(s32 arg0, const char *fmt, f32 x, f32 y, ...);
u8 *padSetConfig(u8 *arg0);
u8 *padSetConfig(u8 *arg0);
void padFlush();
void pauseHold(s32 arg0);
void pauseInit(s32 arg0);
void pauseExit(void);
s32 bgmPause(void);
s32 bgmResume(void);
s32 pauseUpdate(void *arg);
void dbgPanic(void *fmt, ...);
u32 F_Load(s32 arg0, s32 arg1);
s32 fn_8000BB90(void);
s32 fileLoadAlloc(s32 arg0);
s32 fileLoadAllocEnd(s32 arg0);
s32 F_IsFile(s32 arg0);
extern s32 fileLoadAlloc(s32);
extern void heapFree(void *, s32);
s32 aramFileLoad(s32 arg0, s32 arg1);
s32 aramFileSetCacheFlags(s32 arg0);
int fileReqGetCount();
s32 fileReqLoadAram(s32 arg0, s32 arg1);
void fileReqFreeAll(void);
s32 packOpen(void *arg0, s32 flags);
s32 packClose(s32 arg0);
s32 assetFreeByName(s32 arg0, u32 arg1, u32 arg2);
s32 assetFreeByFlags(u32 arg0, u32 arg1);
u32 assetFree(u32 *arg0);
s32 assetSetDefaultFlags(s32 arg0);
void *assetLoad(s32 arg0, s32 flags);
void modelGXProc(void *arg0, u32 arg1);
s32 camLoad(s32 arg0, s32 arg1);
s32 fn_80013258(void);
s32 camFreeAll(void);
void camGXProc(u8 *arg0);
s32 lightLoad(void *arg0, s32 arg1, s32 arg2);
s32 fn_80013564(void);
s32 lightFreeAll(void);
void lightGXProc(void *arg0, u32 arg1);
void HSD_LObjSetPosition(void *, s32 *);
s32 lightCreateAmbient(void);
void *lightCreateInfinite(void);
s32 lightCreatePoint(s32 arg0, s32 arg1);
s32 lightCreateSpot(void);
void *fogLoad(s32 arg0, s32 arg1);
s32 fn_80013AC4(void);
s32 fogFreeAll(void);
void fogGXProc(u8 *arg0);
s32 modelCountAnims(void *arg0);
s32 modelAddAnim(void *a0, s32 arg1);
void modelReqAnim(void *arg0);
s32 txgLoad(s32 arg0, s32 arg1);
void modelAddShadow(u8 *arg0, s32 arg1, s32 arg2, s32 arg3);
void modelUpdateShadows(u8 *arg0, s32 arg1);

ZSub *lightGetNth(s32 arg0);
void modelSetShadowActive(u8 *arg0, s32 arg1);
void modelEnableShadow(char *arg0);
void modelDisableShadow(char *arg0);
void modelEnableJointShadow(char *arg0, int arg1);
void modelDisableJointShadow(char *arg0, int arg1);
void modelEnablePartShadow(void *arg0, s32 arg1);
void modelDisablePartShadow(void *arg0, int arg1);
void *memcpy(void *, const void *, unsigned long);
void *memcpy(void *, const void *, unsigned long);
void packMakePath(char *, int, int, int, int, char *);
extern void *memset(void *, int, u32);
void assetMakePath(char *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, char *arg5);
void packMakePath(char *buf, int mode, int idx, int a, int b, char *name);

#define memcpy(d, s, n) cp8003F018(n, s, d)

#undef memcpy

void *fightLightSet(s32 arg0, u32 arg1, s32 arg2);
extern s32 aramFileSetCacheFlags(s32);
extern s32 packOpen(void *, s32);
extern void *assetLoad(s32, s32);
u32 *scrGetOperand(void *arg0, void *arg1, s32 **arg2, u32 *arg3);
u32 *scrGetTwoOperands(void *arg0, void *arg1, s32 **arg2, s32 **arg3, u32 *arg4);
u32 *scrOpHeap(void *a0, u8 *a1, u32 *p) {
    extern u32 *scrGetOperand(void *, void *, s32 **, u32 *);
    extern u32 *scrGetTwoOperands(void *, void *, s32 **, s32 **, u32 *);
    extern s32 heapAlloc(void *, s32);
    extern s32 heapAllocEnd(void *, s32);
    extern s32 heapGetLargestFree(void *);
    extern s32 heapRealloc(void *, s32, s32);
    extern void heapFree(void *, s32);
    extern s32 fn_80007D6C(void *, s32, u32 *);
    extern void heapReport(void *);
    s32 *a;
    s32 *b;
    s32 *sp;
    s32 r;
    switch ((u8)(*p >> 16)) {
    case 0:
        p = scrGetOperand(a0, a1, &a, p);
        r = heapAlloc(lbl_801A8760, *a);
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        break;
    case 1:
        p = scrGetOperand(a0, a1, &a, p);
        r = heapAllocEnd(lbl_801A8760, *a);
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        break;
    case 2:
        p = scrGetOperand(a0, a1, &a, p);
        r = heapAlloc(lbl_801A8760, heapGetLargestFree(lbl_801A8760));
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        break;
    case 3:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        r = heapRealloc(lbl_801A8760, *a, *b);
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        break;
    case 4:
        p = scrGetOperand(a0, a1, &a, p);
        if (*a != 0) {
            heapFree(lbl_801A8760, *a);
        }
        break;
    case 5:
        sp = *(s32 **)(a1 + 0x5C);
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        memcpy((void *)*a, (void *)*b, *sp);
        *(s32 **)(a1 + 0x5C) += 1;
        break;
    case 6:
        sp = *(s32 **)(a1 + 0x5C);
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        memset((void *)*a, *b, *sp);
        *(s32 **)(a1 + 0x5C) += 1;
        break;
    case 7:
        p = scrGetOperand(a0, a1, &a, p);
        r = fn_80007D6C(lbl_801A8760, *a, p);
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        for (;; p++) {
            if ((*p & 0xFF000000) == 0 || (*p & 0xFF0000) == 0 || (*p & 0xFF00) == 0 || (*p & 0xFF) == 0) {
                break;
            }
        }
        p++;
        break;
    case 8:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        r = fn_80007D6C(lbl_801A8760, *a, (u32 *)*b);
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        break;
    case 9:
        heapReport(lbl_801A8760);
        p++;
        break;
    case 10:
        break;
    }
    return p;
}

u32 *scrOpFile(void *a0, u8 *a1, u32 *p) {
    extern u32 *scrGetOperand(void *, void *, s32 **, u32 *);
    extern u32 *scrGetTwoOperands(void *, void *, s32 **, s32 **, u32 *);
    extern s32 F_Load(s32, s32);
    extern s32 fn_8000BB90(s32, s32, s32);
    extern s32 fileLoadAlloc(s32);
    extern s32 fileLoadAllocEnd(s32);
    extern s32 F_IsFile(s32);
    extern void assetMakePath(s32, s32, s32, s32, s32, void *);
    extern void packMakePath(s32, s32, s32, s32, s32, s32);
    extern void aramFileLoad(s32, s32);
    extern s32 aramFileSetCacheFlags(s32);
    extern s32 packOpen(s32, s32);
    extern s32 packClose(s32);
    extern s32 fileReqGetCount(void);
    extern void fileReqFreeAll(void);
    extern s32 fileReqLoadAram(s32, s32);
    extern u8 lbl_801FE6B8;
    s32 *a;
    s32 *b;
    s32 *q;
    s32 r;
    switch ((u8)(*p >> 16)) {
    case 0:
        p = scrGetOperand(a0, a1, &a, p);
        r = F_Load((s32)p, *a);
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        for (;;) {
            if ((*p & 0xFF000000) && (*p & 0xFF0000) && (*p & 0xFF00) && (*p & 0xFF)) {
                p++;
                continue;
            }
            p++;
            break;
        }
        break;
    case 1:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        r = fn_8000BB90((s32)p, *a, *b);
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        for (;;) {
            if ((*p & 0xFF000000) && (*p & 0xFF0000) && (*p & 0xFF00) && (*p & 0xFF)) {
                p++;
                continue;
            }
            p++;
            break;
        }
        break;
    case 2:
        r = fileLoadAlloc((s32)p);
        *(s32 *)(a1 + 0x4C) = r;
        p++;
        *(s32 *)(a1 + 0x54) = r;
        for (;;) {
            if ((*p & 0xFF000000) && (*p & 0xFF0000) && (*p & 0xFF00) && (*p & 0xFF)) {
                p++;
                continue;
            }
            p++;
            break;
        }
        break;
    case 3:
        r = fileLoadAllocEnd((s32)p);
        *(s32 *)(a1 + 0x4C) = r;
        p++;
        *(s32 *)(a1 + 0x54) = r;
        for (;;) {
            if ((*p & 0xFF000000) && (*p & 0xFF0000) && (*p & 0xFF00) && (*p & 0xFF)) {
                p++;
                continue;
            }
            p++;
            break;
        }
        break;
    case 4:
        r = F_IsFile((s32)p);
        *(s32 *)(a1 + 0x4C) = r;
        p++;
        *(s32 *)(a1 + 0x54) = r;
        for (;;) {
            if ((*p & 0xFF000000) && (*p & 0xFF0000) && (*p & 0xFF00) && (*p & 0xFF)) {
                p++;
                continue;
            }
            p++;
            break;
        }
        break;
    case 5:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        r = F_Load(*b, *a);
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        break;
    case 6:
        q = *(s32 **)(a1 + 0x5C);
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        r = fn_8000BB90(*q, *a, *b);
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        *(s32 *)(a1 + 0x5C) += 4;
        break;
    case 7:
        p = scrGetOperand(a0, a1, &a, p);
        r = fileLoadAlloc(*a);
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        break;
    case 8:
        p = scrGetOperand(a0, a1, &a, p);
        r = fileLoadAllocEnd(*a);
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        break;
    case 9:
        p = scrGetOperand(a0, a1, &a, p);
        r = F_IsFile(*a);
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        break;
    case 10:
        q = *(s32 **)(a1 + 0x5C);
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        assetMakePath(*a, *b, q[2], q[1], q[0], &lbl_801FE6B8);
        *(s32 *)(a1 + 0x5C) += 0xC;
        break;
    case 11:
        p = scrGetOperand(a0, a1, &a, p);
        aramFileLoad((s32)p, *a);
        for (;;) {
            if ((*p & 0xFF000000) && (*p & 0xFF0000) && (*p & 0xFF00) && (*p & 0xFF)) {
                p++;
                continue;
            }
            p++;
            break;
        }
        break;
    case 12:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        aramFileLoad(*a, *b);
        break;
    case 13:
        p = scrGetOperand(a0, a1, &a, p);
        r = aramFileSetCacheFlags(*a);
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        break;
    case 14:
        p = scrGetOperand(a0, a1, &a, p);
        r = packOpen((s32)p, *a);
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        for (;;) {
            if ((*p & 0xFF000000) && (*p & 0xFF0000) && (*p & 0xFF00) && (*p & 0xFF)) {
                p++;
                continue;
            }
            p++;
            break;
        }
        break;
    case 15:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        r = packOpen(*a, *b);
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        break;
    case 16:
        p = scrGetOperand(a0, a1, &a, p);
        r = packClose(*a);
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        break;
    case 17:
        q = *(s32 **)(a1 + 0x5C);
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        packMakePath(*a, *b, q[2], q[1], q[0], 0);
        *(s32 *)(a1 + 0x5C) += 0xC;
        break;
    case 18:
        r = fileReqGetCount();
        *(s32 *)(a1 + 0x4C) = r;
        p++;
        *(s32 *)(a1 + 0x54) = r;
        break;
    case 19:
        fileReqFreeAll();
        p++;
        break;
    case 20:
        p = scrGetOperand(a0, a1, &a, p);
        r = fileReqLoadAram((s32)p, *a);
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        for (;;) {
            if ((*p & 0xFF000000) && (*p & 0xFF0000) && (*p & 0xFF00) && (*p & 0xFF)) {
                p++;
                continue;
            }
            p++;
            break;
        }
        break;
    case 21:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        r = fileReqLoadAram(*a, *b);
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        break;
    }
    return p;
}

void *gobjGetGXProc(u8 *arg0) {
    extern u8 lbl_80200008;
    extern u8 lbl_80200009;
    extern u8 lbl_8020000A;
    extern u8 lbl_8020000B;
    extern void camGXProc(u8 *);
    extern void fogGXProc(u8 *);
    extern void modelGXProc(void *, u32);
    extern void lightGXProc(void *, u32);
    s32 t = arg0[6];
    if (t == lbl_8020000B) {
        return camGXProc;
    }
    if (t == lbl_80200008) {
        return fogGXProc;
    }
    if (t == lbl_80200009) {
        return modelGXProc;
    }
    if (t == lbl_8020000A) {
        return lightGXProc;
    }
    return 0;
}

/* Operands packed in a script command word. */
static inline s32 getCommandArg(u32 *p) {
    return (s8)(*p >> 8);
}

static inline s16 getOperandLo(u32 word) {
    return word;
}

u32 *scrOpGObj(void *a0, u8 *a1, u32 *p) {
    extern u32 *scrGetOperand(void *, void *, s32 **, u32 *);
    extern u32 *scrGetTwoOperands(void *, void *, s32 **, s32 **, u32 *);
    extern s32 GObj_Create(u16, u8, u8);
    extern s32 gobjCreateFirst(u16, u8, u8);
    extern s32 gobjCreateBefore(u16, s32);
    extern s32 gobjCreateAfter(u16, s32);
    extern void HSD_GObjFree(s32);
    extern void gobjSetObj(s32, u8, s32);
    extern s32 gobjGetGXProc(s32, s32);
    extern void GObj_SetupGXLinkMax(s32, s32, u8);
    extern void GObj_SetupGXLinkMaxSorted(s32, s32, u8);
    extern void gobjSetupGXLinkMaxBefore(s32, s32, s32);
    extern void gobjSetupGXLinkMaxAfter(s32, s32, s32);
    extern void GObj_SetupGXLink(s32, s32, u8, u8);
    extern void gobjSetupGXLinkFirst(s32, s32, u8, u8);
    extern void gobjSetupGXLinkBefore(s32, s32, s32);
    extern void gobjSetupGXLinkAfter(s32, s32, s32);
    extern void gobjMoveGXLinkMax(s32, u8);
    extern void gobjMoveGXLinkMaxFirst(s32, u8);
    extern void gobjMoveGXLinkMaxBefore(s32, s32);
    extern void gobjMoveGXLinkMaxAfter(s32, s32);
    extern void gobjMoveGXLink(s32, u8, u8);
    extern void gobjMoveGXLinkFirst(s32, u8, u8);
    extern void gobjMoveGXLinkBefore(s32, s32);
    extern void gobjMoveGXLinkAfter(s32, s32);
    extern void gobjRemoveGXLink(s32);
    extern u8 lbl_80200008, lbl_80200009, lbl_8020000A, lbl_8020000B;
    s32 *a;
    s32 *b;
    s32 r;
    s32 c;
    u32 w;
    switch ((*p >> 16) & 0xFF) {
    case 0:
        p = scrGetOperand(a0, a1, &a, p);
        w = *p;
        r = GObj_Create(*a, (s16)(w >> 16), (s16)w);
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        p++;
        break;
    case 1:
        p = scrGetOperand(a0, a1, &a, p);
        w = *p;
        r = gobjCreateFirst(*a, (s16)(w >> 16), (s16)w);
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        p++;
        break;
    case 2:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        r = gobjCreateBefore(*a, *b);
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        break;
    case 3:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        r = gobjCreateAfter(*a, *b);
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        break;
    case 4:
        p = scrGetOperand(a0, a1, &a, p);
        HSD_GObjFree(*a);
        break;
    case 5:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        gobjSetObj(*a, lbl_8020000B, *b);
        break;
    case 6:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        gobjSetObj(*a, lbl_80200008, *b);
        break;
    case 7:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        gobjSetObj(*a, lbl_80200009, *b);
        break;
    case 8:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        gobjSetObj(*a, lbl_8020000A, *b);
        break;
    case 9:
        p = scrGetOperand(a0, a1, &a, p);
        w = *p;
        GObj_SetupGXLinkMax(*a, gobjGetGXProc(*a, (s16)(w >> 16)), (s16)w);
        p++;
        break;
    case 10:
        p = scrGetOperand(a0, a1, &a, p);
        w = *p;
        GObj_SetupGXLinkMaxSorted(*a, gobjGetGXProc(*a, (s16)(w >> 16)), (s16)w);
        p++;
        break;
    case 11:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        gobjSetupGXLinkMaxBefore(*a, gobjGetGXProc(*a, (s16)(*p >> 16)), *b);
        p++;
        break;
    case 12:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        gobjSetupGXLinkMaxAfter(*a, gobjGetGXProc(*a, (s16)(*p >> 16)), *b);
        p++;
        break;
    case 13:
        c = getCommandArg(p);
        p = scrGetOperand(a0, a1, &a, p);
        w = *p;
        GObj_SetupGXLink(*a, gobjGetGXProc(*a, c), (s16)(w >> 16), (s16)w);
        p++;
        break;
    case 14:
        c = getCommandArg(p);
        p = scrGetOperand(a0, a1, &a, p);
        w = *p;
        gobjSetupGXLinkFirst(*a, gobjGetGXProc(*a, c), (s16)(w >> 16), (s16)w);
        p++;
        break;
    case 15:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        gobjSetupGXLinkBefore(*a, gobjGetGXProc(*a, (s16)(*p >> 16)), *b);
        break;
    case 16:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        gobjSetupGXLinkAfter(*a, gobjGetGXProc(*a, (s16)(*p >> 16)), *b);
        break;
    case 17:
        c = getCommandArg(p);
        p = scrGetOperand(a0, a1, &a, p);
        gobjMoveGXLinkMax(*a, c);
        break;
    case 18:
        c = getCommandArg(p);
        p = scrGetOperand(a0, a1, &a, p);
        gobjMoveGXLinkMaxFirst(*a, c);
        break;
    case 19:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        gobjMoveGXLinkMaxBefore(*a, *b);
        break;
    case 20:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        gobjMoveGXLinkMaxAfter(*a, *b);
        break;
    case 21:
        p = scrGetOperand(a0, a1, &a, p);
        w = *p;
        gobjMoveGXLink(*a, (s16)(w >> 16), (s16)w);
        p++;
        break;
    case 22:
        p = scrGetOperand(a0, a1, &a, p);
        w = *p;
        gobjMoveGXLinkFirst(*a, (s16)(w >> 16), (s16)w);
        p++;
        break;
    case 23:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        gobjMoveGXLinkBefore(*a, *b);
        break;
    case 24:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        gobjMoveGXLinkAfter(*a, *b);
        break;
    case 25:
        p = scrGetOperand(a0, a1, &a, p);
        gobjRemoveGXLink(*a);
        break;
    case 26:
        p = scrGetOperand(a0, a1, &a, p);
        *(u64 *)(*a + 0x20) = *(u64 *)p;
        p += 2;
        break;
    case 30:
        break;
    }
    return p;
}

u32 *scrOpAsset(void *a0, u8 *a1, u32 *p) {
    extern u32 *scrGetOperand(void *, void *, s32 **, u32 *);
    extern u32 *scrGetTwoOperands(void *, void *, s32 **, s32 **, u32 *);
    extern u8 *assetLoad(u32 *, u32);
    extern s32 assetFreeByName(u32 *, s32, s32);
    extern s32 assetFreeByFlags(s32, s32);
    extern s32 assetFree(s32);
    extern s32 assetSetDefaultFlags(s32);
    s32 *a;
    s32 *b;
    s32 *q;
    s32 r;
    switch ((u8)(*p >> 16)) {
    case 0:
        p = scrGetOperand(a0, a1, &a, p);
        r = (s32)assetLoad(p, *a);
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        for (;;) {
            if ((*p & 0xFF000000) && (*p & 0xFF0000) && (*p & 0xFF00) && (*p & 0xFF)) {
                p++;
                continue;
            }
            p++;
            break;
        }
        break;
    case 1:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        r = (s32)assetLoad((u32 *)*a, *b);
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        break;
    case 2:
        assetFreeByFlags(0xFF, 0x10000);
        p++;
        break;
    case 3:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        r = assetFreeByName(p, *a, *b);
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        for (;;) {
            if ((*p & 0xFF000000) && (*p & 0xFF0000) && (*p & 0xFF00) && (*p & 0xFF)) {
                p++;
                continue;
            }
            p++;
            break;
        }
        break;
    case 4:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        q = *(s32 **)(a1 + 0x5C);
        r = assetFreeByName((u32 *)*a, *b, *q);
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        *(s32 *)(a1 + 0x5C) += 4;
        break;
    case 5:
        p = scrGetOperand(a0, a1, &a, p);
        r = assetFree(*a);
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        break;
    case 6:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        r = assetFreeByFlags(*a, *b);
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        break;
    case 7:
        p = scrGetOperand(a0, a1, &a, p);
        r = assetSetDefaultFlags(*a);
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        break;
    }
    return p;
}

typedef struct ModelJoint {
    u8 pad0[0xA8];
    u8 *jobj;
    u8 padAC[4];
    s32 unkB0;
} ModelJoint;

typedef struct Model {
    u8 pad0[0x1C];
    u8 *archive;
    u8 pad20[4];
    s16 *jointTable;
    u8 pad28[8];
    void *root;
    s32 jointCount;
    ModelJoint *joints;
} Model;

/* index = -1 when the model doesn't have that joint */
#define MODEL_CHECK_JOINT(model, index) { \
    if ((model)->jointTable == NULL) { \
        index = -1; \
    } else if (*(model)->jointTable <= 0) { \
        index = -1; \
    } else if (index >= *(model)->jointTable) { \
        index = -1; \
    } \
}

/* a model's animation; jointMap/jointMapFlip renumber the joints (flag 4 picks the second) */
typedef struct ModelAnim {
    u32 flags;
    u8 pad4[4];
    ModelJoint *joints;
    f32 time;
    f32 speed;
    f32 endTime;
    u8 pad18[0xC];
    s16 *jointMap;
    s16 *jointMapFlip;
    u8 pad2C[0x10];
    Model *model;
} ModelAnim;

/* the script task the opcodes run in: extra operands are popped from sp */
typedef struct ScriptTask {
    u8 pad0[0x4C];
    s32 result;
    u8 pad50[4];
    s32 value;
    u8 pad58[4];
    s32 *sp;
} ScriptTask;

/* Opcodes: the result is joint b of model a (its matrix, jobj, unkB0), or 0 when the model doesn't have it. */
static inline void opGetJoint(ScriptTask *task, s32 *a, s32 *b) {
    Model *model = (Model *)*a;
    s32 index = *b;
    MODEL_CHECK_JOINT(model, index);
    if (index >= 0) {
        task->value = task->result = (s32)&model->joints[index];
    } else {
        task->value = task->result = 0;
    }
}

static inline void opGetJointMtx(ScriptTask *task, s32 *a, s32 *b) {
    Model *model = (Model *)*a;
    s32 index = *b;
    MODEL_CHECK_JOINT(model, index);
    if (index >= 0) {
        task->value = task->result = (s32)(model->joints[index].jobj + 0x44);
    } else {
        task->value = task->result = 0;
    }
}

static inline void opGetJointJObj(ScriptTask *task, s32 *a, s32 *b) {
    Model *model = (Model *)*a;
    s32 index = *b;
    MODEL_CHECK_JOINT(model, index);
    if (index >= 0) {
        task->value = task->result = (s32)model->joints[index].jobj;
    } else {
        task->value = task->result = 0;
    }
}

static inline void opGetJointB0(ScriptTask *task, s32 *a, s32 *b) {
    Model *model = (Model *)*a;
    s32 index = *b;
    MODEL_CHECK_JOINT(model, index);
    if (index >= 0) {
        task->value = task->result = model->joints[index].unkB0;
    } else {
        task->value = task->result = 0;
    }
}

/* dst = number, or -1 when the model doesn't have that joint */
#define MODEL_JOINT_INDEX(dst, model, number) { \
    s16 *table_ = (model)->jointTable; \
    if (table_ == NULL) { \
        dst = -1; \
    } else if (*table_ <= 0) { \
        dst = -1; \
    } else if ((number) >= *table_) { \
        dst = -1; \
    } else { \
        dst = (number); \
    } \
}

/* dst = the model's joint number for the animation's */
#define MAP_ANIM_JOINT(dst, anim, number) { \
    s16 *map_; \
    if ((anim)->flags & 4) { \
        map_ = (anim)->jointMapFlip; \
    } else { \
        map_ = (anim)->jointMap; \
    } \
    if ((number) < *map_) { \
        dst = map_[(number) + 1]; \
    } else { \
        dst = (number); \
    } \
}

/* number, or -1 when the model doesn't have that joint */
static inline s32 modelFindJoint(Model *model, s32 number) {
    s16 *table = model->jointTable;
    s32 result;
    if (table == NULL) {
        result = -1;
    } else if (*table <= 0) {
        result = -1;
    } else if (number >= *table) {
        result = -1;
    } else {
        result = number;
    }
    return result;
}

/* the model's joint number for the animation's */
static inline s32 animMapJoint(ModelAnim *anim, int number) {
    s16 *map;
    if (anim->flags & 4) {
        map = anim->jointMapFlip;
    } else {
        map = anim->jointMap;
    }
    if (number < *map) {
        return map[number + 1];
    }
    return number;
}

/* number, or -1 when the animation's model doesn't have that joint */
static inline s32 animFindJoint(ModelAnim *anim, int number) {
    s16 *table = anim->model->jointTable;
    if (table == NULL) {
        return -1;
    }
    if (*table <= 0) {
        return -1;
    }
    if (number >= *table) {
        return -1;
    }
    return number;
}

u32 *scrOpModel(void *a0, u8 *a1, u32 *p) {
    extern u32 *scrGetOperand(void *, void *, s32 **, u32 *);
    extern u32 *scrGetTwoOperands(void *, void *, s32 **, s32 **, u32 *);
    extern s32 modelCreate(void *, s32, s32);
    extern s32 assetFree(s32);
    extern s32 assetFreeByFlags(s32, s32);
    extern void modelFreeTree(u32);
    extern void modelUpdate(s32);
    extern void modelUpdateRootMtx(s32, s32);
    extern void modelShiftJoints(s32);
    extern void modelCopyPose(s32, s32, s32);
    extern void modelSetPos(s32, s32 *);
    extern void modelSetAngle(s32, s32);
    extern void modelGetPos(s32, s32 *);
    extern s32 modelGetAngle(s32);
    extern void modelMove(s32, s32 *);
    extern void modelRotate(s32, s32);
    extern void HSD_JObjSetFlagsAll(void *, u32);
    extern void HSD_JObjClearFlagsAll(void *, u32);
    extern s32 lightCreate(s32, s32, s32);
    extern s32 lightCountList(s32);
    extern s32 fogCreate(s32, s32);
    extern s32 camCreate(s32, s32);
    extern void modelSetGObjData(s32, s32);
    extern void modelHookJoints(s32, s32);
    extern s32 modelAddChildren(s32, s32, s32);
    extern s32 modelGetChild(s32, s32);
    ScriptTask *task = (ScriptTask *)a1;
    s32 *a;
    s32 *b;
    s32 *sp;
    u32 w = *p;
    switch ((w >> 16) & 0xFF) {
    case 0:
        p = scrGetTwoOperands(a0, task, &a, &b, p);
        task->value = task->result = modelCreate(p, *a, *b | 1);
        for (;;) {
            if ((*p & 0xFF000000) && (*p & 0xFF0000) && (*p & 0xFF00) && (*p & 0xFF)) {
                p++;
                continue;
            }
            p++;
            break;
        }
        break;
    case 1:
        p = scrGetTwoOperands(a0, task, &a, &b, p);
        sp = task->sp;
        task->value = task->result = modelCreate((void *)*a, *b, *sp | 1);
        task->sp++;
        break;
    case 2:
        p = scrGetOperand(a0, task, &a, p);
        task->value = task->result = assetFree((s32)((Model *)*a)->archive);
        break;
    case 3:
        p = scrGetTwoOperands(a0, task, &a, &b, p);
        task->value = task->result = assetFreeByFlags(*a | 1, *b);
        break;
    case 4:
        p = scrGetOperand(a0, task, &a, p);
        if ((u32)*a != 0) {
            modelFreeTree(*a);
        }
        break;
    case 5:
        p = scrGetOperand(a0, task, &a, p);
        switch ((s8)(w >> 8)) {
        case 0:
            modelUpdate(*a);
            break;
        case 1:
            modelUpdateRootMtx(*a, 0);
            break;
        case 2:
            modelShiftJoints(*a);
            break;
        }
        break;
    case 6:
        p = scrGetOperand(a0, task, &a, p);
        break;
    case 7:
        p = scrGetOperand(a0, task, &a, p);
        break;
    case 8:
        p = scrGetTwoOperands(a0, task, &a, &b, p);
        modelCopyPose(*a, *b, (s16)(*p >> 16));
        p++;
        break;
    case 9:
        p = scrGetTwoOperands(a0, task, &a, &b, p);
        modelSetPos(*a, b);
        break;
    case 10:
        p = scrGetTwoOperands(a0, task, &a, &b, p);
        modelSetAngle(*a, *b);
        break;
    case 11:
        p = scrGetTwoOperands(a0, task, &a, &b, p);
        modelGetPos(*a, b);
        break;
    case 12:
        p = scrGetTwoOperands(a0, task, &a, &b, p);
        *b = modelGetAngle(*a);
        break;
    case 13:
        p = scrGetTwoOperands(a0, task, &a, &b, p);
        modelMove(*a, b);
        break;
    case 14:
        p = scrGetTwoOperands(a0, task, &a, &b, p);
        modelRotate(*a, *b);
        break;
    case 15:
        p = scrGetTwoOperands(a0, task, &a, &b, p);
        opGetJoint(task, a, b);
        break;
    case 16:
        p = scrGetTwoOperands(a0, task, &a, &b, p);
        opGetJointMtx(task, a, b);
        break;
    case 17:
        p = scrGetTwoOperands(a0, task, &a, &b, p);
        opGetJointJObj(task, a, b);
        break;
    case 18:
        p = scrGetTwoOperands(a0, task, &a, &b, p);
        opGetJointB0(task, a, b);
        break;
    case 19:
        p = scrGetTwoOperands(a0, task, &a, &b, p);
        HSD_JObjSetFlagsAll(((Model *)*a)->root, *b);
        break;
    case 20:
        p = scrGetTwoOperands(a0, task, &a, &b, p);
        HSD_JObjClearFlagsAll(((Model *)*a)->root, *b);
        break;
    case 21:
        p = scrGetTwoOperands(a0, task, &a, &b, p);
        sp = task->sp;
        task->value = task->result = lightCreate(*a, *b, *sp);
        task->sp++;
        break;
    case 22:
        p = scrGetOperand(a0, task, &a, p);
        task->value = task->result = lightCountList(*(s32 *)(((Model *)*a)->archive + 0x28));
        break;
    case 23:
        p = scrGetTwoOperands(a0, task, &a, &b, p);
        task->value = task->result = fogCreate(*a, *b);
        break;
    case 24:
        p = scrGetTwoOperands(a0, task, &a, &b, p);
        task->value = task->result = camCreate(*a, *b);
        break;
    case 25:
        p = scrGetTwoOperands(a0, task, &a, &b, p);
        modelSetGObjData(*a, *b);
        break;
    case 26:
        p = scrGetTwoOperands(a0, task, &a, &b, p);
        modelHookJoints(*a, *b);
        break;
    case 27:
        p = scrGetTwoOperands(a0, task, &a, &b, p);
        sp = task->sp;
        task->value = task->result = modelAddChildren(*a, *b, *sp);
        task->sp++;
        break;
    case 28:
        p = scrGetTwoOperands(a0, task, &a, &b, p);
        task->value = task->result = modelGetChild(*a, *b);
        break;
    }
    return p;
}

u32 *scrOpMot(void *a0, u8 *a1, u32 *p) {
    extern u32 *scrGetOperand(void *, void *, s32 **, u32 *);
    extern u32 *scrGetTwoOperands(void *, void *, s32 **, s32 **, u32 *);
    extern s32 motCreate(s32, s32, s32);
    extern void motFree(s32);
    extern u8 *assetLoad(u32 *, u32);
    extern s32 motUpdate(s32);
    extern s32 motStart(s32, s32, f32);
    extern s32 motBindTracks(s32);
    extern void motDebugPrint(s32);
    extern void motCopy(s32, s32, s32, s32, s32);
    extern s32 motExists(s32, s32);
    extern s32 motStartFrom(s32, s32, s32, f32);
    extern s32 motApplyFlip(s32);
    extern s32 assetFreeByData(s32, s32);
    extern s32 assetFreeByFlags(s32, s32);
    extern s32 motFindBank(s32, s32);
    extern s32 motFindBankOf(s32, s32, s32);
    ScriptTask *task = (ScriptTask *)a1;
    s32 *a;
    s32 *b;
    s32 *q;
    s32 r;
    u32 w;
    Model *model;
    s32 op = (*p >> 16) & 0xFF;
    switch (op) {
    case 0:
        p = scrGetOperand(a0, task, &a, p);
        w = *p;
        r = motCreate(*a, (s16)(w >> 16), (s16)w);
        task->result = r;
        task->value = r;
        p++;
        break;
    case 1:
        p = scrGetOperand(a0, task, &a, p);
        if ((u32)*a != 0) {
            motFree(*a);
        }
        break;
    case 2:
        p = scrGetTwoOperands(a0, task, &a, &b, p);
        *a = *(s32 *)(assetLoad(p, *b | 2) + 0x30);
        for (;;) {
            if ((*p & 0xFF000000) && (*p & 0xFF0000) && (*p & 0xFF00) && (*p & 0xFF)) {
                p++;
                continue;
            }
            p++;
            break;
        }
        break;
    case 3:
        p = scrGetTwoOperands(a0, task, &a, &b, p);
        q = task->sp;
        *a = *(s32 *)(assetLoad((u32 *)*b, *q | 2) + 0x30);
        task->sp++;
        break;
    case 4:
        p = scrGetOperand(a0, task, &a, p);
        motUpdate(*a);
        break;
    case 5:
        p = scrGetTwoOperands(a0, task, &a, &b, p);
        r = motStart(*a, *b, *(f32 *)p);
        task->result = r;
        task->value = r;
        p++;
        break;
    case 6:
        p = scrGetOperand(a0, task, &a, p);
        if (!(((ModelAnim *)*a)->flags & 2)) {
            p = NULL;
        }
        break;
    case 7:
        p = scrGetOperand(a0, task, &a, p);
        motBindTracks(*a);
        break;
    case 8:
        p = scrGetOperand(a0, task, &a, p);
        motDebugPrint(*a);
        break;
    case 9:
        p = scrGetTwoOperands(a0, task, &a, &b, p);
        w = p[0];
        motCopy(*a, *b, (s16)(w >> 16), (s16)w, (s16)(p[1] >> 16));
        p += 2;
        break;
    case 10:
        p = scrGetTwoOperands(a0, task, &a, &b, p);
        task->value = motExists(*a, *b);
        break;
    case 11: {
        ModelAnim *anim;
        s32 joint;
        s32 i;
        p = scrGetTwoOperands(a0, task, &a, &b, p);
        anim = (ModelAnim *)*a;
        joint = *b;
        model = anim->model;
        MODEL_JOINT_INDEX(i, model, joint);
        if (i >= 0) {
            r = (s32)&anim->joints[i];
            task->result = r;
            task->value = r;
        } else {
            task->result = 0;
            task->value = 0;
        }
        break;
    }
    case 12: {
        ModelAnim *anim;
        f32 time;
        p = scrGetTwoOperands(a0, task, &a, &b, p);
        anim = (ModelAnim *)*a;
        time = (f32)(u32)*b / 60.0f;
        if (!(anim->flags & 2)) {
            if (anim->speed >= 0.0f) {
                if (anim->time + anim->speed < time - 0.0001f) {
                    p = NULL;
                }
            } else {
                if (anim->time + anim->speed > 0.0001f + time) {
                    p = NULL;
                }
            }
        }
        break;
    }
    case 13:
        p = scrGetTwoOperands(a0, task, &a, &b, p);
        ((ModelAnim *)*a)->endTime = (f32)(u32)*b / 60.0f;
        break;
    case 14:
        p = scrGetTwoOperands(a0, task, &a, &b, p);
        q = task->sp;
        r = motStartFrom(*a, *b, *q, *(f32 *)p);
        task->result = r;
        task->value = r;
        p++;
        task->sp++;
        break;
    case 15:
        p = scrGetOperand(a0, task, &a, p);
        task->value = motApplyFlip(*a);
        break;
    case 16:
        p = scrGetOperand(a0, task, &a, p);
        r = assetFreeByData(*a, 2);
        task->result = r;
        task->value = r;
        break;
    case 17:
        p = scrGetTwoOperands(a0, task, &a, &b, p);
        r = assetFreeByFlags(*a | 2, *b);
        task->result = r;
        task->value = r;
        break;
    case 18: {
        ModelAnim *anim;
        s32 number;
        s32 joint;
        s32 i;
        p = scrGetTwoOperands(a0, task, &a, &b, p);
        anim = (ModelAnim *)*a;
        number = *b;
        MAP_ANIM_JOINT(joint, anim, number);
        model = anim->model;
        MODEL_JOINT_INDEX(i, model, joint);
        if (i >= 0) {
            r = (s32)&anim->joints[i];
            task->result = r;
            task->value = r;
        } else {
            task->result = 0;
            task->value = 0;
        }
        break;
    }
    case 19: {
        ModelAnim *anim;
        s32 number;
        s32 joint;
        s32 i;
        p = scrGetTwoOperands(a0, task, &a, &b, p);
        anim = (ModelAnim *)*a;
        number = *b;
        MAP_ANIM_JOINT(joint, anim, number);
        model = anim->model;
        MODEL_JOINT_INDEX(i, model, joint);
        if (i >= 0) {
            r = (s32)(anim->joints[i].jobj + 0x44);
            task->result = r;
            task->value = r;
        } else {
            task->result = 0;
            task->value = 0;
        }
        break;
    }
    case 20: {
        ModelAnim *anim;
        s32 number;
        s32 joint;
        s32 i;
        p = scrGetTwoOperands(a0, task, &a, &b, p);
        anim = (ModelAnim *)*a;
        number = *b;
        MAP_ANIM_JOINT(joint, anim, number);
        model = anim->model;
        MODEL_JOINT_INDEX(i, model, joint);
        if (i >= 0) {
            r = (s32)anim->joints[i].jobj;
            task->result = r;
            task->value = r;
        } else {
            task->result = 0;
            task->value = 0;
        }
        break;
    }
    case 21: {
        ModelAnim *anim;
        s32 number;
        s32 joint;
        s32 i;
        p = scrGetTwoOperands(a0, task, &a, &b, p);
        anim = (ModelAnim *)*a;
        number = *b;
        MAP_ANIM_JOINT(joint, anim, number);
        model = anim->model;
        MODEL_JOINT_INDEX(i, model, joint);
        if (i >= 0) {
            r = anim->joints[i].unkB0;
            task->result = r;
            task->value = r;
        } else {
            task->result = 0;
            task->value = 0;
        }
        break;
    }
    case 22:
        p = scrGetTwoOperands(a0, task, &a, &b, p);
        r = motFindBank(*a, *b);
        task->result = r;
        task->value = r;
        break;
    case 23:
        p = scrGetTwoOperands(a0, task, &a, &b, p);
        q = task->sp;
        r = motFindBankOf(*a, *b, *q);
        task->result = r;
        task->value = r;
        task->sp++;
        break;
    }
    return p;
}

/* a list of collision shape sets */
typedef struct ColList {
    u8 pad0[0x18];
} ColList;

/* collision shape: a sphere, a capsule or a box attached to a matrix */
typedef struct ColShape {
    u32 flags;
    void *mtx;
    s32 id;
    void *mtx2;
    u8 pad10[0x10];
    f32 start[3];
    f32 radius;
    f32 end[3];
    u8 pad3C[4];
} ColShape;

typedef struct ColSet {
    u8 pad0[0x34];
    s32 count;
    u8 pad38[4];
    ColShape *shapes;
} ColSet;

extern u8 lbl_801A8D78[];

static inline void *getIdentityMtx(void) {
    return lbl_801A8D78;
}

/* dst = matrix of the model's joint, the identity matrix for a negative number */
#define MODEL_JOINT_MTX(dst, model, number) { \
    dst = NULL; \
    if ((number) < 0) { \
        dst = getIdentityMtx(); \
    } else { \
        s32 joint_; \
        MODEL_JOINT_INDEX(joint_, model, number); \
        if (joint_ >= 0) { \
            dst = (model)->joints[joint_].jobj + 0x44; \
        } \
    } \
}

static inline void setColSphere(ColShape *shape, void *mtx, f32 x, f32 y, f32 z, f32 radius) {
    shape->flags = 4;
    if (0.0f == radius) {
        shape->flags |= 0x400;
    }
    if (x == y == z == 0.0f) {
        shape->flags |= 0x800;
    }
    if (mtx != NULL) {
        shape->mtx = mtx;
    }
    shape->start[0] = x;
    shape->start[1] = y;
    shape->start[2] = z;
    shape->radius = radius;
}

static inline void setColCapsule(ColShape *shape, void *mtx, f32 x0, f32 y0, f32 z0, f32 x1, f32 y1, f32 z1, f32 r0, f32 r1) {
    shape->flags = 8;
    if (mtx != NULL) {
        shape->mtx = mtx;
        shape->mtx2 = mtx;
    }
    shape->start[0] = x0;
    shape->start[1] = y0;
    shape->start[2] = z0;
    shape->radius = r0;
    shape->end[0] = x1;
    shape->end[1] = y1;
    shape->end[2] = z1;
    shape->radius = r1;
}

static inline void setColBox10(ColShape *shape, u32 flags, void *mtx, f32 x0, f32 y0, f32 z0, f32 x1, f32 y1, f32 z1) {
    shape->flags = flags | 0x10;
    if (mtx != NULL) {
        shape->mtx = mtx;
    }
    shape->start[0] = x0;
    shape->start[1] = y0;
    shape->start[2] = z0;
    shape->end[0] = x1;
    shape->end[1] = y1;
    shape->end[2] = z1;
}

static inline void setColBox20(ColShape *shape, u32 flags, void *mtx, f32 x0, f32 y0, f32 z0, f32 x1, f32 y1, f32 z1) {
    shape->flags = flags | 0x20;
    if (mtx != NULL) {
        shape->mtx = mtx;
    }
    shape->start[0] = x0;
    shape->start[1] = y0;
    shape->start[2] = z0;
    shape->end[0] = x1;
    shape->end[1] = y1;
    shape->end[2] = z1;
}

/* script lengths are in tenths */
#define COL_ARG(p, n) (0.1 * ((f32 *)(p))[n])

u32 *scrOpCol(void *a0, u8 *a1, u32 *p) {
    extern u32 *scrGetOperand(void *, void *, s32 **, u32 *);
    extern u32 *scrGetTwoOperands(void *, void *, s32 **, s32 **, u32 *);
    extern ColList lbl_801AA480[];
    extern s32 colSetCreateIn(s32, ColList *);
    extern s32 colSetCreate(s32, ColList *);
    extern void colSetFree(s32, ColList *);
    extern void colSetUnlink(s32, ColList *);
    extern void colSetEnable(s32, s32);
    extern void colListDraw(s32, s32, s32, ColList *);
    extern s32 colTestShape(s32, s32, s32, s32, ColList *);
    extern f32 colFindDeepest(ColList *);
    extern f32 colSumPush(ColList *);
    extern f32 colProjectPoint(s32 *, ColList *);
    extern f32 colFindNearest(s32 *, ColList *);
    extern void colSetBindJoints(s32, s32);
    s32 *a;
    s32 *b;
    s32 *q;
    int n;
    switch ((u8)(*p >> 16)) {
    case 0:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        n = colSetCreateIn(*a, &lbl_801AA480[*b]);
        *(s32 *)(a1 + 0x4C) = n;
        *(s32 *)(a1 + 0x54) = n;
        break;
    case 1:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        n = colSetCreate(*a, &lbl_801AA480[*b]);
        *(s32 *)(a1 + 0x4C) = n;
        *(s32 *)(a1 + 0x54) = n;
        break;
    case 2:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        if (*a != 0) {
            colSetFree(*a, &lbl_801AA480[*b]);
        }
        break;
    case 3:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        colSetUnlink(*a, &lbl_801AA480[*b]);
        break;
    case 4: {
        ColSet *set;
        Model *model;
        void *mtx;
        ColShape *shape;
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        set = (ColSet *)*a;
        model = (Model *)*b;
        shape = &set->shapes[(s16)(*p >> 16)];
        n = (s16)*p;
        MODEL_JOINT_MTX(mtx, model, n);
        setColSphere(shape, mtx, COL_ARG(p, 1), COL_ARG(p, 2), COL_ARG(p, 3), COL_ARG(p, 4));
        if (mtx == NULL) {
            shape->flags |= 2;
        }
        shape->flags |= 1;
        shape->id = (s16)*p;
        p += 5;
        break;
    }
    case 5: {
        ColSet *set;
        Model *model;
        void *mtx;
        ColShape *shape;
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        set = (ColSet *)*a;
        model = (Model *)*b;
        shape = &set->shapes[(s16)(*p >> 16)];
        n = (s16)*p;
        MODEL_JOINT_MTX(mtx, model, n);
        setColCapsule(shape, mtx, COL_ARG(p, 1), COL_ARG(p, 2), COL_ARG(p, 3), COL_ARG(p, 4), COL_ARG(p, 5), COL_ARG(p, 6), COL_ARG(p, 7), COL_ARG(p, 8));
        if (mtx == NULL) {
            shape->flags |= 2;
        }
        shape->flags |= 1;
        shape->id = (s16)*p;
        p += 9;
        break;
    }
    case 6: {
        ColSet *set;
        Model *model;
        void *mtx;
        ColShape *shape;
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        set = (ColSet *)*a;
        model = (Model *)*b;
        shape = &set->shapes[(s16)(*p >> 16)];
        n = (s16)*p;
        MODEL_JOINT_MTX(mtx, model, n);
        setColBox10(shape, p[7], mtx, COL_ARG(p, 1), COL_ARG(p, 2), COL_ARG(p, 3), COL_ARG(p, 4), COL_ARG(p, 5), COL_ARG(p, 6));
        if (mtx == NULL) {
            shape->flags |= 2;
        }
        shape->flags |= 1;
        shape->id = (s16)*p;
        p += 8;
        break;
    }
    case 7: {
        ColSet *set;
        Model *model;
        void *mtx;
        ColShape *shape;
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        set = (ColSet *)*a;
        model = (Model *)*b;
        shape = &set->shapes[(s16)(*p >> 16)];
        n = (s16)*p;
        MODEL_JOINT_MTX(mtx, model, n);
        setColBox20(shape, p[7], mtx, COL_ARG(p, 1), COL_ARG(p, 2), COL_ARG(p, 3), COL_ARG(p, 4), COL_ARG(p, 5), COL_ARG(p, 6));
        if (mtx == NULL) {
            shape->flags |= 2;
        }
        shape->flags |= 1;
        shape->id = (s16)*p;
        p += 8;
        break;
    }
    case 8:
        p = scrGetOperand(a0, a1, &a, p);
        colSetEnable(*a, 1);
        break;
    case 9:
        p = scrGetOperand(a0, a1, &a, p);
        colSetEnable(*a, 0);
        break;
    case 10: {
        ColSet *set;
        s32 offset;
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        set = (ColSet *)*a;
        offset = *b * sizeof(ColShape);
        if (*(u32 *)((u8 *)set->shapes + offset) & 0x3C) {
            *(u32 *)((u8 *)set->shapes + offset) &= ~1;
        }
        break;
    }
    case 11:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        ((ColSet *)*a)->shapes[*b].flags |= 1;
        break;
    case 12:
        q = *(s32 **)(a1 + 0x5C);
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        colListDraw(*a, *b, q[1], &lbl_801AA480[q[0]]);
        *(s32 *)(a1 + 0x5C) += 8;
        break;
    case 13:
        q = *(s32 **)(a1 + 0x5C);
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        n = colTestShape(*a, *b, q[2], q[1], &lbl_801AA480[q[0]]);
        *(s32 *)(a1 + 0x4C) = n;
        *(s32 *)(a1 + 0x54) = n;
        *(s32 *)(a1 + 0x5C) += 0xC;
        break;
    case 14:
        p = scrGetOperand(a0, a1, &a, p);
        *(f32 *)(a1 + 0x4C) = colFindDeepest(&lbl_801AA480[*a]);
        *(s32 *)(a1 + 0x54) = *(f32 *)(a1 + 0x4C);
        break;
    case 15:
        p = scrGetOperand(a0, a1, &a, p);
        *(f32 *)(a1 + 0x4C) = colSumPush(&lbl_801AA480[*a]);
        *(s32 *)(a1 + 0x54) = *(f32 *)(a1 + 0x4C);
        break;
    case 16:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        *(f32 *)(a1 + 0x4C) = colProjectPoint(a, &lbl_801AA480[*b]);
        *(s32 *)(a1 + 0x54) = *(f32 *)(a1 + 0x4C);
        break;
    case 17:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        *(f32 *)(a1 + 0x4C) = colFindNearest(a, &lbl_801AA480[*b]);
        *(s32 *)(a1 + 0x54) = *(f32 *)(a1 + 0x4C);
        break;
    case 18:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        colSetBindJoints(*a, *b);
        break;
    case 19: {
        void *mtx;
        ColShape *shape;
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        mtx = (void *)*b;
        shape = &((ColSet *)*a)->shapes[(s16)(*p >> 16)];
        setColSphere(shape, mtx, COL_ARG(p, 1), COL_ARG(p, 2), COL_ARG(p, 3), COL_ARG(p, 4));
        if (mtx == NULL) {
            shape->flags |= 2;
        }
        shape->flags |= 1;
        shape->id = (s16)*p;
        p += 5;
        break;
    }
    case 20: {
        void *mtx;
        ColShape *shape;
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        mtx = (void *)*b;
        shape = &((ColSet *)*a)->shapes[(s16)(*p >> 16)];
        setColCapsule(shape, mtx, COL_ARG(p, 1), COL_ARG(p, 2), COL_ARG(p, 3), COL_ARG(p, 4), COL_ARG(p, 5), COL_ARG(p, 6), COL_ARG(p, 7), COL_ARG(p, 8));
        if (mtx == NULL) {
            shape->flags |= 2;
        }
        shape->flags |= 1;
        shape->id = (s16)*p;
        p += 9;
        break;
    }
    case 21: {
        void *mtx;
        ColShape *shape;
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        mtx = (void *)*b;
        shape = &((ColSet *)*a)->shapes[(s16)(*p >> 16)];
        setColBox10(shape, 0.1 * (f32)p[7], mtx, COL_ARG(p, 1), COL_ARG(p, 2), COL_ARG(p, 3), COL_ARG(p, 4), COL_ARG(p, 5), COL_ARG(p, 6));
        if (mtx == NULL) {
            shape->flags |= 2;
        }
        shape->flags |= 1;
        shape->id = (s16)*p;
        p += 8;
        break;
    }
    case 22: {
        void *mtx;
        ColShape *shape;
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        mtx = (void *)*b;
        shape = &((ColSet *)*a)->shapes[(s16)(*p >> 16)];
        setColBox20(shape, 0.1 * (f32)p[7], mtx, COL_ARG(p, 1), COL_ARG(p, 2), COL_ARG(p, 3), COL_ARG(p, 4), COL_ARG(p, 5), COL_ARG(p, 6));
        if (mtx == NULL) {
            shape->flags |= 2;
        }
        shape->flags |= 1;
        shape->id = (s16)*p;
        p += 8;
        break;
    }
    case 23:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        p += 2;
        break;
    case 24:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        p += 2;
        break;
    }
    return p;
}

u32 *scrOpPause(void *a0, u8 *a1, u32 *p) {
    extern u32 *scrGetOperand(void *, void *, s32 **, u32 *);
    extern void pauseInit(s32, s32 *);
    extern void pauseExit(void);
    extern s32 pauseUpdate(s32, s32 *);
    extern void pauseHold(s32, s32 *);
    extern void padFlush(s32, s32 *);
    extern s32 padSetConfig(s32, s32 *);
    s32 *a;
    s32 r;
    switch ((u8)(*p >> 16)) {
    case 0:
        p = scrGetOperand(a0, a1, &a, p);
        pauseInit(*a, a);
        break;
    case 1:
        pauseExit();
        p += 1;
        break;
    case 2:
        p = scrGetOperand(a0, a1, &a, p);
        r = pauseUpdate(*a, a);
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        break;
    case 3:
        p = scrGetOperand(a0, a1, &a, p);
        pauseHold(*a, a);
        break;
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
        p = scrGetOperand(a0, a1, &a, p);
        padFlush(*a, a);
        break;
    case 11:
        p = scrGetOperand(a0, a1, &a, p);
        r = padSetConfig(*a, a);
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        break;
    }
    return p;
}

u32 *scrOpSnd(void *a0, u8 *a1, u32 *p) {
    extern u32 *scrGetOperand(void *, void *, s32 **, u32 *);
    extern u32 *scrGetTwoOperands(void *, void *, s32 **, s32 **, u32 *);
    extern void sndReverbInit(void);
    extern void sndReverbOff(void);
    extern void sndReverbSetMode(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
    extern s32 bgmFadeOut(void);
    extern s32 bgmRequestStage(u32 arg0);
    extern s32 sndBankLoad(s32 arg0, s32 arg1, s32 arg2);
    s32 *a;
    s32 *b;
    s32 r;
    u32 *q;
    switch ((u8)(*p >> 16)) {
    case 0:
        p = scrGetOperand(a0, a1, &a, p);
        sndRequest(0x203, *a, 0, 0);
        sndRequest(0x200, *a, 0, 0);
        break;
    case 1: p += 1; bgmStop(); break;
    case 2: p += 1; bgmFadeOut(); break;
    case 3: p += 1; bgmPause(); break;
    case 4: p += 1; bgmResume(); break;
    case 5:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        sndRequest(0x300, *a, 0x7f00, *b);
        break;
    case 6:
        p += 1;
        sndRequest(0x303, -1, 0x7f00, 0);
        break;
    case 7:
        p = scrGetOperand(a0, a1, &a, p);
        r = bgmRequestStage(*a);
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        break;
    case 8:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        r = sndBankLoad(*a, *b, 0);
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        break;
    case 9:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        r = sndBankLoad(*a, *b + 2, 0);
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        break;
    case 10:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        r = sndRequest(0x303, *a, 0x7f00, *b);
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        break;
    case 11:
        p += 1;
        sndReverbInit();
        break;
    case 12:
        q = *(u32 **)(a1 + 0x5C);
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        sndReverbSetMode(*a, *b, q[1], q[0]);
        *(u32 **)(a1 + 0x5C) += 2;
        break;
    case 13: p += 1; sndReverbOff(); break;
    case 14: p += 1; sndBankUnload(); break;
    }
    return p;
}

u32 *scrOpDebugFile(void *arg0, void *arg1, u32 *arg2) {
    void dbgPanic(void *, ...);
    void strcpy(void *, u32 *);
    extern u8 lbl_80185F9C[];
    u32 sp14[64];
    switch ((*arg2 >> 16) & 0xFF) {
    case 0:
        arg2++;
        strcpy(sp14, arg2);
        {
            s32 *p = (s32 *)(*(u8 **)((u8 *)arg0 + 0x10) + 0x30);
            if (*p < 0) {
                dbgPanic(lbl_80185F9C);
            } else {
                *p = *p + 1;
            }
        }
        while (1) {
            u32 v = *arg2;
            if ((v & 0xFF000000) && (v & 0xFF0000) && (v & 0xFF00) && (v & 0xFF)) {
                arg2++;
            } else {
                break;
            }
        }
        arg2++;
        break;
    case 1:
        arg2++;
        *(s32 *)(*(u8 **)((u8 *)arg0 + 0x10) + 0x30) = 0;
        break;
    case 2:
        break;
    }
    return arg2;
}

extern u32 *scrGetOperand(void *, void *, s32 **, u32 *);
extern u32 *scrGetTwoOperands(void *, void *, s32 **, s32 **, u32 *);
extern s32 txgLoad(s32, s32);
u32 *scrOpTxg(void *arg0, u8 *arg1, u32 *arg2) {
    u32 *scrGetOperand(void *, void *, s32 **, u32 *);
    u32 *scrGetTwoOperands(void *, u8 *, s32 **, s32 **, u32 *);
    s32 txgLoad(u32 *, s32);
    s32 *sp18;
    s32 *sp14;
    s32 r;
    switch ((*arg2 >> 16) & 0xFF) {
    case 0:
        arg2 = scrGetOperand(arg0, arg1, &sp18, arg2);
        r = txgLoad(arg2, *sp18 | 8);
        *(s32 *)(arg1 + 0x4C) = r;
        *(s32 *)(arg1 + 0x54) = r;
        while (1) {
            u32 v = *arg2;
            if ((v & 0xFF000000) && (v & 0xFF0000) && (v & 0xFF00) && (v & 0xFF)) {
                arg2++;
            } else {
                break;
            }
        }
        arg2++;
        break;
    case 1:
        arg2 = scrGetTwoOperands(arg0, arg1, &sp18, &sp14, arg2);
        r = txgLoad((u32 *)*sp18, *sp14 | 8);
        *(s32 *)(arg1 + 0x4C) = r;
        *(s32 *)(arg1 + 0x54) = r;
        break;
    }
    return arg2;
}

u32 *scrOpDbg(void *a0, void *a1, u32 *p) {
    extern u32 *scrGetOperand(void *, void *, s32 **, u32 *);
    extern u32 *scrGetTwoOperands(void *, void *, s32 **, s32 **, u32 *);
    extern char lbl_801FE6BC;
    extern char lbl_801FE6C0;
    extern char lbl_801FE6C4;
    extern char lbl_801FE6C8;
    s32 *c;
    s32 *a;
    s32 *b;
    switch ((u8)(*p >> 16)) {
    case 0:
        switch ((u8)(*p >> 8)) {
        case 0:
            dbgMoveTo((s16)(p[1] >> 16), (s16)p[1]);
            p += 2;
            break;
        case 1:
            if ((u8)*p != 0) {
                dbgSetPos(0, 0, 1);
                p += 1;
            } else {
                dbgSetPos((s16)(p[1] >> 16), (s16)p[1], 0);
                p += 2;
            }
            break;
        }
        break;
    case 1:
        dbgSetColor(p[1] >> 24, p[1] >> 16, p[1] >> 8, p[1]);
        p += 2;
        break;
    case 2:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        dbgSetCharSize(*(f32 *)a, *(f32 *)b);
        break;
    case 3:
        switch ((u8)(*p >> 8)) {
        case 0:
            p += 1;
            dbgPrintf((char *)p);
            for (;;) {
                if (!(*p & 0xFF000000) || !(*p & 0xFF0000) || !(*p & 0xFF00) || !(*p & 0xFF)) break;
                p++;
            }
            p++;
            break;
        case 1:
            p = scrGetOperand(a0, a1, &c, p);
            dbgPrintf(&lbl_801FE6BC, *c);
            break;
        case 2:
            p = scrGetOperand(a0, a1, &c, p);
            dbgPrintf(&lbl_801FE6C0, *c);
            break;
        case 3:
            p = scrGetOperand(a0, a1, &a, p);
            dbgPrintf(&lbl_801FE6C4, *(f32 *)a);
            break;
        }
        break;
    case 4:
        switch ((u8)(*p >> 8)) {
        case 0:
            {
                u32 v = p[1];
                p += 2;
                dbgPrintfColor(v, (char *)p);
            }
            for (;;) {
                if (!(*p & 0xFF000000) || !(*p & 0xFF0000) || !(*p & 0xFF00) || !(*p & 0xFF)) break;
                p++;
            }
            p++;
            break;
        case 1:
            p = scrGetOperand(a0, a1, &c, p);
            dbgPrintfColor(*p, &lbl_801FE6C8, *c);
            p++;
            break;
        case 2:
            p = scrGetOperand(a0, a1, &c, p);
            dbgPrintfColor(*p, &lbl_801FE6C0, *c);
            p++;
            break;
        case 3:
            p = scrGetOperand(a0, a1, &a, p);
            dbgPrintfColor(*p, &lbl_801FE6C4, *(f32 *)a);
            p++;
            break;
        }
        break;
    case 5:
        switch ((u8)(*p >> 8)) {
        case 0:
            {
                f32 x = ((f32 *)p)[1];
                f32 y = ((f32 *)p)[2];
                p += 3;
                dbgPrintfSize((char *)p, x, y);
            }
            for (;;) {
                if (!(*p & 0xFF000000) || !(*p & 0xFF0000) || !(*p & 0xFF00) || !(*p & 0xFF)) break;
                p++;
            }
            p++;
            break;
        case 1:
            p = scrGetOperand(a0, a1, &c, p);
            dbgPrintfSize(&lbl_801FE6C8, ((f32 *)p)[0], ((f32 *)p)[1], *c);
            p += 2;
            break;
        case 2:
            p = scrGetOperand(a0, a1, &c, p);
            dbgPrintfSize(&lbl_801FE6C0, ((f32 *)p)[0], ((f32 *)p)[1], *c);
            p += 2;
            break;
        case 3:
            p = scrGetOperand(a0, a1, &a, p);
            dbgPrintfSize(&lbl_801FE6C4, ((f32 *)p)[0], ((f32 *)p)[1], *(f32 *)a);
            p += 2;
            break;
        }
        break;
    case 6:
        switch ((u8)(*p >> 8)) {
        case 0:
            {
                f32 x = ((f32 *)p)[2];
                f32 y = ((f32 *)p)[3];
                s32 v = p[1];
                p += 4;
                dbgPrintfColorSize(v, (char *)p, x, y);
            }
            for (;;) {
                if (!(*p & 0xFF000000) || !(*p & 0xFF0000) || !(*p & 0xFF00) || !(*p & 0xFF)) break;
                p++;
            }
            p++;
            break;
        case 1:
            {
                f32 x, y;
                p = scrGetOperand(a0, a1, &c, p);
                x = ((f32 *)p)[1];
                y = ((f32 *)p)[2];
                dbgPrintfColorSize(p[0], &lbl_801FE6C8, x, y, *c);
                p += 3;
            }
            break;
        case 2:
            {
                f32 x, y;
                p = scrGetOperand(a0, a1, &c, p);
                x = ((f32 *)p)[1];
                y = ((f32 *)p)[2];
                dbgPrintfColorSize(p[0], &lbl_801FE6C0, x, y, *c);
                p += 3;
            }
            break;
        case 3:
            {
                f32 x, y;
                p = scrGetOperand(a0, a1, &a, p);
                x = ((f32 *)p)[1];
                y = ((f32 *)p)[2];
                dbgPrintfColorSize(p[0], &lbl_801FE6C4, x, y, *(f32 *)a);
                p += 3;
            }
            break;
        }
        break;
    case 7:
    case 8:
    case 9:
    case 10:
        break;
    }
    return p;
}

u32 *scrOpLight(void *a0, u8 *a1, u32 *p) {
    extern u32 *scrGetOperand(void *, void *, s32 **, u32 *);
    extern u32 *scrGetTwoOperands(void *, void *, s32 **, s32 **, u32 *);
    extern s32 lightCreateAmbient();
    extern void *lightCreateInfinite();
    extern s32 lightCreateSpot();
    extern void *fightLightSet();
    extern void *lightGetNth();
    extern s32 fogFreeAll();
    extern s32 fn_80013AC4();
    extern s32 lightFreeAll();
    extern s32 fn_80013564();
    s32 *a;
    s32 *b;
    s32 r;
    s32 w;
    s32 h;
    s32 *t;
    f32 *o;
    f32 v[3];
    switch ((u8)(*p >> 16)) {
    case 0:
        p = scrGetOperand(a0, a1, &a, p);
        r = (s32)fogLoad((s32)p, *a | 1);
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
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
        r = (s32)fogLoad(*a, *b | 1);
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        break;
    case 2:
        p = scrGetOperand(a0, a1, &a, p);
        r = *a;
        if ((u32)r == 0) {
            r = fogFreeAll();
            *(s32 *)(a1 + 0x4C) = r;
            *(s32 *)(a1 + 0x54) = r;
        } else {
            r = fn_80013AC4(r);
            *(s32 *)(a1 + 0x4C) = r;
            *(s32 *)(a1 + 0x54) = r;
        }
        break;
    case 20:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        r = lightLoad(p, *a, *b | 1);
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        for (;;) {
            if (!(*p & 0xFF000000) || !(*p & 0xFF0000) || !(*p & 0xFF00) || !(*p & 0xFF)) {
                break;
            }
            p++;
        }
        p++;
        break;
    case 21:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        t = *(s32 **)(a1 + 0x5C);
        r = lightLoad((void *)*a, *b, *t | 1);
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        *(s32 **)(a1 + 0x5C) += 1;
        break;
    case 22:
        p = scrGetOperand(a0, a1, &a, p);
        r = *a;
        if ((u32)r == 0) {
            r = lightFreeAll();
            *(s32 *)(a1 + 0x4C) = r;
            *(s32 *)(a1 + 0x54) = r;
        } else {
            r = fn_80013564(r);
            *(s32 *)(a1 + 0x4C) = r;
            *(s32 *)(a1 + 0x54) = r;
        }
        break;
    case 23:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        w = *a;
        h = lightCreateAmbient(0, 0);
        r = (s32)fightLightSet(w, h, *b, 0);
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        break;
    case 24:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        w = *a;
        h = (s32)lightCreateInfinite(0, 0);
        r = (s32)fightLightSet(w, h, *b, 0);
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        break;
    case 25:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        w = *a;
        h = lightCreatePoint(0, 0);
        r = (s32)fightLightSet(w, h, *b, 0);
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        break;
    case 26:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        w = *a;
        h = lightCreateSpot(0, 0);
        r = (s32)fightLightSet(w, h, *b, 0);
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        break;
    case 27:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        w = *a;
        r = (s32)fightLightSet(w, 0, *b, 0);
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        break;
    case 28:
        p = scrGetOperand(a0, a1, &a, p);
        o = (f32 *)*a;
        v[0] = 0.1 * o[4];
        v[1] = 0.1 * o[5];
        v[0] = 0.1 * o[6];
        HSD_LObjSetPosition(*(void **)((u8 *)o + 0x38), (s32 *)v);
        break;
    case 29:
        p = scrGetOperand(a0, a1, &a, p);
        HSD_LObjSetDistAttn(*(s32 *)((u8 *)*a + 0x38), 3, (f32)(0.1 * ((f32 *)p)[0]), ((f32 *)p)[1]);
        p += 2;
        break;
    case 40:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        modelAddShadow((u8 *)*a, *b, (s16)(*p >> 16), (s16)*p);
        p++;
        break;
    case 41:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        modelUpdateShadows((u8 *)*a, *b);
        break;
    case 42:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        r = (s32)lightGetNth(*a, *b);
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        break;
    case 43:
        p = scrGetOperand(a0, a1, &a, p);
        modelEnableShadow((char *)*a);
        break;
    case 44:
        p = scrGetOperand(a0, a1, &a, p);
        modelDisableShadow((char *)*a);
        break;
    case 45:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        modelEnableJointShadow((char *)*a, *b);
        break;
    case 46:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        modelDisableJointShadow((char *)*a, *b);
        break;
    case 47:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        modelEnablePartShadow((void *)*a, *b);
        break;
    case 48:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        modelDisablePartShadow((void *)*a, *b);
        break;
    case 49:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        modelSetShadowActive((u8 *)*a, *b);
        break;
    }
    return p;
}

u32 *scrOpCam(void *arg0, u8 *arg1, u32 *arg2) {
    u32 *scrGetOperand(void *, void *, s32 **, u32 *);
    u32 *scrGetTwoOperands(void *, u8 *, u32 **, u32 **, u32 *);
    s32 camLoad(u32, u32);
    s32 fn_80013258(u32);
    s32 camFreeAll(u32);
    u32 *sp18;
    u32 *sp14;
    s32 r;
    switch ((*arg2 >> 16) & 0xFF) {
    case 0:
        arg2 = scrGetOperand(arg0, arg1, (void *)&sp18, arg2);
        r = camLoad((u32)arg2, *sp18 | 1);
        *(s32 *)(arg1 + 0x4C) = r;
        *(s32 *)(arg1 + 0x54) = r;
        while (1) {
            u32 v = *arg2;
            if ((v & 0xFF000000) && (v & 0xFF0000) && (v & 0xFF00) && (v & 0xFF)) {
                arg2++;
            } else {
                break;
            }
        }
        arg2++;
        break;
    case 1:
        arg2 = scrGetTwoOperands(arg0, arg1, &sp18, &sp14, arg2);
        r = camLoad(*sp18, *sp14 | 1);
        *(s32 *)(arg1 + 0x4C) = r;
        *(s32 *)(arg1 + 0x54) = r;
        break;
    case 2:
        arg2 = scrGetOperand(arg0, arg1, (void *)&sp18, arg2);
        if (*sp18 == 0) {
            r = camFreeAll(*sp18);
            *(s32 *)(arg1 + 0x4C) = r;
            *(s32 *)(arg1 + 0x54) = r;
        } else {
            r = fn_80013258(*sp18);
            *(s32 *)(arg1 + 0x4C) = r;
            *(s32 *)(arg1 + 0x54) = r;
        }
        break;
    }
    return arg2;
}

u32 *scrOpAnim(void *a0, u8 *a1, u32 *p) {
    extern u32 *scrGetTwoOperands(void *, void *, s32 **, void *, u32 *);
    extern u32 *scrGetOperand(void *, void *, s32 **, u32 *);
    extern s32 modelAddAnim(s32, s32, s32);
    extern s32 modelCountAnims(s32);
    extern void modelReqAnim(s32, f32);
    s32 *a;
    s32 *b;
    f32 *c;
    s32 *q;
    s32 r;
    switch ((u8)(*p >> 16)) {
    case 0:
        p = scrGetTwoOperands(a0, a1, &a, &b, p);
        q = *(s32 **)(a1 + 0x5C);
        r = modelAddAnim(*a, *b, *q);
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        *(s32 *)(a1 + 0x5C) += 4;
        break;
    case 1:
        p = scrGetOperand(a0, a1, &a, p);
        r = modelCountAnims(*a);
        *(s32 *)(a1 + 0x4C) = r;
        *(s32 *)(a1 + 0x54) = r;
        break;
    case 2:
        p = scrGetTwoOperands(a0, a1, &a, &c, p);
        modelReqAnim(*a, *c);
        break;
    }
    return p;
}
