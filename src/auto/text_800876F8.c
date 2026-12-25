/* 0x800876F8-0x800885B4. Original file name unknown; boundaries from constant pools. */
#include "common.h"

extern u32 HSD_Rand();
s32 taskSendAll(s32 n);
s32 menuTestRun();
extern s32 txgLoad(s32, s32);
extern u32 lbl_801A8C34[];
extern s32 aramFileSetCacheFlags(s32);
extern s32 packOpen(void *, s32);
extern s32 packClose(s32);
extern s32 texIdSet(s32, s32);
s32 *taskCreate(s32, void *, s32);
extern u8 lbl_801A8D78[];
void frameLoopBegin(void);
void frameLoopEnd(void);
u8 frameWait(void);
void frameDraw(void);
void frameInit(void);
void frameExit(void);
void *memset(void *, int, unsigned long);
s32 *taskCreate(s32 arg0, void *arg1, s32 arg2);
void taskRunAll(void);
void taskRunLists(s32 a, s32 b);
s32 taskSendAll(s32 arg0);
void padUpdate(void);
void pauseInit(s32 arg0);
void pauseExit(void);
s32 pauseUpdate(void *arg);
s32 aramFileSetCacheFlags(s32 arg0);
s32 packOpen(void *arg0, s32 flags);
s32 packClose(s32 arg0);
s32 assetFreeByFlags(u32 arg0, u32 arg1);
void assetReport(s32 arg0);
void modelFreeAll(void);
s32 txgLoad(s32 arg0, s32 arg1);
extern void nameEntryCreate(void *, s32);
void selectCreate(s32);
extern s32 taskSendAll(s32);
extern void *memset(void *, int, u32);
void nameEntryCreate(void *arg0, s32 arg1);
extern u32 HSD_Rand();
extern u32 HSD_Rand();
void selectCreate(s32 arg0);
extern s32 aramFileSetCacheFlags(s32);
extern s32 packOpen(void *, s32);
s32 howToLoad(void);
void *padConfigCreate(s32 arg0);
void rankViewCreate(s32 arg0);
extern s32 txgLoad(s32, s32);
s32 menuTestRun() {
    extern void assetReport(s32);
    extern void fn_800C9A68(void);
    extern void pauseInit(s32);
    extern void frameInit(s32);
    extern void frameLoopBegin(void);
    extern void drawInit(s32, s32);
    extern void menuTestOpen(s32);
    extern u8 HSD_PadGetRawQueueCount(void);
    extern void padUpdate(void);
    extern s32 pauseUpdate(void *);
    extern void taskSendAll(s32);
    extern void taskRunLists(s32, s32);
    extern void HSD_GObj_RunProcs(void);
    extern void frameWait(void);
    extern void frameDraw(void);
    extern void taskRunAll(void);
    extern void frameLoopEnd(void);
    extern void frameExit(void);
    extern void pauseExit(void);
    extern void drawExit(void);
    extern void fn_800C9A6C(void);
    extern void menuTestClose(s32);
    extern void modelFreeAll(void);
    extern void assetFreeByFlags(s32, s32);
    u8 *g;
    s32 *cnt;
    s32 *res;
    s32 neg;

    assetReport(0);
    fn_800C9A68();
    pauseInit(1);
    frameInit(0);
    frameLoopBegin();
    drawInit(0x100, 0);
    g = lbl_801A8D78;
    res = (s32 *)(g + 0x4C);
    *res = 0;
    *(s32 *)(g + 0x50) = 0;
    menuTestOpen(9);
    cnt = (s32 *)(g + 0x3C);
    while (*res >= 0) {
        *cnt = HSD_PadGetRawQueueCount();
        neg = -1;
        while ((u32)*cnt != 0) {
            padUpdate();
            if (pauseUpdate(lbl_801A8C34) < 0) {
                taskSendAll(1);
                *res = neg;
            }
            taskRunLists(0, 5);
            HSD_GObj_RunProcs();
            taskRunLists(5, 0x19);
            *cnt = *cnt - 1;
        }
        frameWait();
        *cnt = 0;
        padUpdate();
        if (pauseUpdate(lbl_801A8C34) < 0) {
            taskSendAll(1);
            *res = -1;
        }
        taskRunLists(0, 5);
        HSD_GObj_RunProcs();
        taskRunLists(5, 0x19);
        frameDraw();
    }
    taskRunAll();
    frameLoopEnd();
    frameExit();
    pauseExit();
    drawExit();
    fn_800C9A6C();
    menuTestClose(9);
    modelFreeAll();
    assetFreeByFlags(0xFF, 0x10000);
    return *res;
}

extern u8 lbl_801874A8[];
extern u8 lbl_801AC8F0[];
void drawTestCreate(void);
void versusTestInit(void);
void rankViewCreate(s32);
s32 howToLoad(void);
s32 sndTestCreate(void);
s32 messageTestCreate(s32);
s32 howToLoad();
s32 sndTestCreate();
void menuTestOpen(u32 arg0) {
    u8 *b = lbl_801874A8;
    s32 h;
    switch (arg0) {
    case 0:
        memset(lbl_801AC8F0, 0, 0x12);
        break;
    case 1:
        drawTestCreate();
        break;
    case 2:
        versusTestInit();
        break;
    case 3:
        selectCreate(0);
        break;
    case 4:
        rankViewCreate(((u16)HSD_Rand() * 3) / 65536);
        break;
    case 5:
        nameEntryCreate(0, ((u16)HSD_Rand() * 4) / 65536);
        break;
    case 6:
        howToLoad(0);
        break;
    case 7:
        aramFileSetCacheFlags(0x2000);
        h = packOpen(lbl_801874A8, 0);
        texIdSet(txgLoad((s32)b + 0x14, 0x800), 0x69);
        texIdSet(txgLoad((s32)b + 0x24, 0x800), 0x68);
        packClose(h);
        aramFileSetCacheFlags(0);
        padConfigCreate(0);
        break;
    case 8:
        sndTestCreate(0);
        break;
    case 9:
        if (lbl_801A8C34[9] & 0x400) {
            messageTestCreate(1);
        } else if (lbl_801A8C34[9] & 0x800) {
            messageTestCreate(0);
        } else {
            messageTestCreate(0);
        }
        break;
    }
}

void versusTestExit(void);
void menuTestClose(s32 arg0) {
    switch (arg0) {
    case 0:
    case 1:
        break;
    case 2:
        versusTestExit();
        break;
    }
}

void drawTestCreate(void) {
    extern char drawTestTask[];
    extern char lbl_80187508[];
    s32 *temp_r3;

    texIdSet(txgLoad((s32)lbl_80187508, 0x800), 0x69);
    temp_r3 = taskCreate(6, drawTestTask, 8);
    if (temp_r3 != NULL) {
        memset(temp_r3, 0, 8);
        *temp_r3 = 0;
    }
}

extern s16 lbl_801AA1F8[];
extern f32 lbl_801FF600;
extern s32 taskDelete(void *);
extern void textPutPos(s16, s16);
extern void textPutSizeDepth(u8, u8, u8);
extern void textPutColor(u32);
extern void textPutNumber(s32, s32);
extern void textPutStringPtr(const char *);
extern void textPutSize(u8, u8);
extern void textPutMoveX(u8);
extern void textPutFlagsOr(u32);
extern void textPutFlagsAnd(u32);
extern void spriteBeginCentered(s16, s32);
extern void spriteCurSetTex(s8, s8, s8);
extern void spriteCurSetPos(s16, s16);
extern void spriteCurSetColor(s32);
extern void spriteCurFlagsOr(s32);
extern void spriteCurClear(void);
extern void primAddLine(f32 *, f32 *, s32, s32, s8, s32);
extern void primAddLineStrip(f32 *, u32 *, u16, u8, u16);
extern void primAddSprite(u16, f32 *, f32 *, s32, u32, s32, f32 *, u16, f32);
extern void primAddTriStrip(void *, void *, void *, void *, void *, u16, u32, s32, u16);
extern void primAddTriFan(void *, void *, void *, void *, void *, u16, u32, s32, u16);
extern void PSMTXRotRad(f32 (*)[4], char, f32);
extern void dbgDrawBox(s32, void *, f32 *, f32 *, u32, u32);
extern void dbgDrawAxes(void *, void *, f32);
extern void primAddCircle(f32 *, s32, s8, s8, s16, f32);
extern void dbgDrawCross(void *, f32 *, s32, f32);
extern void dbgDrawCircle(s32, f32 *, s32, f32);
extern void primAddDisc(f32 *, u32 *, f32 *, f32, f32, u8, u32, s32, u16);
extern void spriteCurSetSize(s16, s16);
extern void spriteCurSetAlpha(u8);
extern void textPutCamViewport(s16, s16, s16, s16);
extern void textPutFontDef(u32, u32, u32, u32);
extern void textPutScissor(s16, s16, s16, s16);
extern void textPutPushPos(s16, s16);
extern void textPutPopPos(void);
extern void spriteListBeginCentered(s16);
extern void spriteListCreate(s32, s32, u32, s32);
extern void spriteListEnd(void);
extern void spriteCurSetTexFlags(s8);
extern void textPutSprite(u16, s16, s16, u32, s16, s16, u32);
s32 drawTestTask(s32 *arg0, u32 arg1) {
    extern char lbl_80187508[];
    char *str = lbl_80187508;
    if (arg1 != 0) {
        if (arg1 & 1) {
            arg0[0] = 0xF0;
            return 1;
        }
        return 0;
    }
    switch (arg0[0]) {
    case 0:
        arg0[1] = 0;
        arg0[0] = 2;
        break;
    case 2:
        if (lbl_801AA1F8[0] == 0) {
            arg0[1]++;
        }
        textPutPos(0x20, 0xD8);
        textPutSizeDepth(0x30, 0x30, 0);
        textPutColor(((u32 *)(str + 0x118))[(arg0[1] >> 3) & 0xF]);
        textPutNumber(((u32 *)(str + 0x118))[arg0[1] & 0xF], 0);
        textPutStringPtr("\n");
        textPutPos(0, 0x10);
        textPutSizeDepth(0x10, 0x10, 0);
        textPutColor(0xFFFFFF40);
        textPutStringPtr(str + 0x10);
        textPutStringPtr(str + 0xEC);
        textPutStringPtr(str + 0xEC);
        textPutStringPtr(str + 0xEC);
        textPutStringPtr(str + 0x10);
        textPutSize(0x20, 8);
        textPutColor(0x0000FF40);
        textPutStringPtr(str + 0x3C);
        textPutStringPtr(str + 0x68);
        textPutStringPtr(str + 0x3C);
        textPutStringPtr(str + 0x68);
        textPutStringPtr(str + 0x3C);
        textPutStringPtr(str + 0x68);
        textPutStringPtr(str + 0x3C);
        textPutStringPtr(str + 0x68);
        textPutStringPtr(str + 0x3C);
        textPutStringPtr(str + 0x68);
        textPutSize(0x10, 0x10);
        textPutColor(0xFF000040);
        textPutNumber(1234, 0);
        textPutStringPtr("\n");
        textPutNumber(1234, 5);
        textPutStringPtr("\n");
        textPutNumber(1234, 0x15);
        textPutStringPtr("\n");
        textPutNumber(123456, 5);
        textPutStringPtr("\n");
        textPutNumber(123456, 0x25);
        textPutStringPtr("\n");
        textPutColor(0xFFFF0040);
        textPutMoveX(0x20);
        textPutStringPtr("0");
        textPutMoveX(0x20);
        textPutStringPtr("1");
        textPutStringPtr("\n");
        textPutStringPtr(str + 0xEC);
        textPutPos(0x140, 0xF0);
        textPutSizeDepth(0x10, 0x10, 0);
        textPutColor(0xFFFFFFFF);
        textPutFlagsOr(0x10);
        textPutStringPtr("\x83\x65\x83\x58\x83\x67");
        textPutFlagsAnd(~0x10);
        break;
    case 3:
        if (lbl_801AA1F8[0] == 0) {
            arg0[1]++;
        }
        spriteBeginCentered(0x69, 7);
        spriteCurSetTex(0, 0, 0);
        spriteCurSetPos(0x140, 0xF0);
        spriteCurSetColor(-1);
        spriteCurFlagsOr(0x4000);
        spriteCurClear();
        break;
    case 4:
        if (lbl_801AA1F8[0] == 0) {
            arg0[1]++;
        }
        {
            f32 from[3] = {64.0f, 0.0f, 0.0f};
            f32 to[3] = {0.0f, 64.0f, 0.0f};
            primAddLine(from, to, 0xFF0000FF, 0x0000FFFF, 6, 0);
        }
        {
            f32 verts[5][3] = {
                {0.0f, 16.0f, 32.0f}, {32.0f, 16.0f, 0.0f}, {0.0f, 16.0f, -32.0f},
                {-32.0f, 16.0f, 0.0f}, {0.0f, 16.0f, 32.0f},
            };
            u32 colors[5] = {0xFF000040, 0x0000FFFF, 0xFF000040, 0x0000FFFF, 0xFF000040};
            primAddLineStrip(verts[0], colors, 5, 6, 0x200);
        }
        {
            f32 pos[3] = {0.0f, 16.0f, 0.0f};
            f32 size[2] = {32.0f, 32.0f};
            f32 uv[4][2] = {{0.0f, 0.0f}, {1.0f, 0.0f}, {1.0f, 1.0f}, {0.0f, 1.0f}};
            primAddSprite(0x61, pos, size, 0xFFFFFF40, 0, 0, NULL, 0x216, 0.0f);
            uv[0][1] += lbl_801FF600;
            uv[1][1] += lbl_801FF600;
            uv[2][1] += lbl_801FF600;
            uv[3][1] += lbl_801FF600;
            pos[0] = 64.0f;
            primAddSprite(0x71, pos, size, 0xFFFFFF40, 1, 0x10400, uv[0], 0x216, 0.0f);
            uv[0][0] += lbl_801FF600;
            uv[1][0] += lbl_801FF600;
            uv[2][0] += lbl_801FF600;
            uv[3][0] += lbl_801FF600;
            pos[0] = 64.0f;
            primAddSprite(0x31, pos, size, 0xFFFFFF40, 1, 0x10400, uv[0], 0x216, 0.0f);
            pos[0] = -64.0f;
            primAddSprite(9, pos, size, 0xFFFFFF40, 1, 0x10400, NULL, 0x216, (arg0[1] * 8) % 360);
            pos[0] = 128.0f;
            primAddSprite(0x29, pos, size, 0xFFFFFF40, 1, 0x10400, NULL, 0x216, (arg0[1] * 8) % 360);
            lbl_801FF600 += 0.01f;
            if (lbl_801FF600 > 1.0f) {
                lbl_801FF600 = 0.0f;
            }
        }
        {
            f32 verts[4][3] = {
                {16.0f, 16.0f, 32.0f}, {0.0f, 0.0f, 32.0f}, {0.0f, 32.0f, 32.0f}, {-16.0f, 16.0f, 32.0f},
            };
            u32 colors[4] = {0xFFFFFF40, 0xFFFFFFFF, 0xFFFFFF40, 0xFFFFFFFF};
            primAddTriStrip(verts, colors, NULL, NULL, NULL, 4, 0, 0x10400, 0x216);
        }
        {
            f32 verts[10][3] = {
                {0.0f, 16.0f, -32.0f}, {0.0f, 32.0f, -32.0f}, {-16.0f, 32.0f, -32.0f}, {-16.0f, 16.0f, -32.0f},
                {-16.0f, 0.0f, -32.0f}, {0.0f, 0.0f, -32.0f}, {16.0f, 0.0f, -32.0f}, {16.0f, 16.0f, -32.0f},
                {16.0f, 32.0f, -32.0f}, {0.0f, 32.0f, -32.0f},
            };
            u32 colors[10] = {0xFFFFFFFF, 0, 0, 0, 0, 0, 0, 0, 0, 0};
            primAddTriFan(verts, colors, NULL, NULL, NULL, 10, 0, 0, 0x216);
        }
        {
            f32 min[3] = {-16.0f, -16.0f, -16.0f};
            f32 max[3] = {16.0f, 16.0f, 16.0f};
            f32 mtx[3][4];
            PSMTXRotRad(mtx, 'y', 0.017453292f * ((arg0[1] * 8) % 360));
            mtx[0][3] = 0.0f;
            mtx[1][3] = -32.0f;
            mtx[2][3] = 32.0f;
            dbgDrawAxes(NULL, mtx, 1.0f);
            dbgDrawBox(0, mtx, min, max, 0xFFFFFFFF, 0x1C0000);
        }
        {
            f32 centre[3] = {0.0f, 32.0f, 32.0f};
            primAddCircle(centre, 0xFFFFFFFF, 10, 6, 0x216, 3.0f);
            dbgDrawCross(NULL, centre, -0x80, 1.0f);
            dbgDrawCircle(0, centre, -1, 16.0f);
        }
        {
            f32 pos[3] = {0.0f, 64.0f, 0.0f};
            f32 size[2] = {2.0f, 2.0f};
            u32 colors[8] = {
                0xFF0000FF, 0x00FF00FF, 0x0000FFFF, 0xFF0000FF, 0x00FF00FF, 0x0000FFFF, 0xFF0000FF, 0x00FF00FF,
            };
            f32 angle = 0.0f;
            primAddDisc(pos, colors, size, 6.4f, angle, 8, 2, 0x10000, 0x616);
        }
        break;
    case 5:
        spriteListCreate(0x14, 0x80, 0, 1);
        spriteListBeginCentered(0);
        spriteCurSetPos(0x140, 0xF0);
        spriteCurSetTex(0, 0, 0);
        spriteCurSetAlpha(0xC0);
        spriteCurSetSize(0x280, 0x1E0);
        spriteCurSetTexFlags(0x10);
        spriteCurClear();
        spriteListEnd();
        textPutPos(0x10, 0x40);
        textPutSize(0x10, 0x10);
        textPutColor(-1);
        textPutStringPtr("START\n");
        textPutSprite(0, 0x138, 0xE8, -0x80, 0x90, 0x60, 0);
        textPutPushPos(0x140, 0xF0);
        textPutScissor(0x140, 0x1C0, 0xF0, 0x140);
        textPutStringPtr("PUSH\n");
        textPutStringPtr(str + 0x158);
        textPutStringPtr("PUSH\n");
        textPutStringPtr(str + 0x158);
        textPutStringPtr("PUSH\n");
        textPutStringPtr(str + 0x158);
        textPutStringPtr("PUSH\n");
        textPutScissor(0, 0x280, 0, 0x1E0);
        textPutPopPos();
        textPutStringPtr("END\n");
        break;
    case 0xF0:
        arg0[0] = 0xF1;
        break;
    case 0xF1:
        arg0[0] = -1;
        taskDelete(arg0);
        break;
    case 6:
    case 0xF8:
    case 0xF9:
    case 0xFA:
        break;
    }
    return 0;
}
