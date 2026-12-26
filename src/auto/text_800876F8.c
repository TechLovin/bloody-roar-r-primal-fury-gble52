/* 0x800876F8-0x800885B4. Original file name unknown; boundaries from constant pools. */
#include "common.h"
#include "auto/text_8000709C.h"
#include "auto/text_80007778.h"
#include "auto/text_8000984C.h"
#include "auto/text_8000C85C.h"
#include "auto/text_8000DDBC.h"
#include "auto/text_8000EBC4.h"
#include "auto/text_80010120.h"
#include "auto/text_80017E34.h"
#include "auto/text_8002E124.h"
#include "auto/text_80051E30.h"
#include "auto/text_8005C244.h"
#include "auto/text_8006BDA8.h"
#include "auto/text_800876F8.h"
#include "auto/text_800885B4.h"
#include "auto/text_8008B190.h"
#include "game/d_put.h"
#include "game/saho_par.h"
#include "sysdolphin/baselib/controller.h"
#include "sysdolphin/baselib/gobj.h"
#include "sysdolphin/baselib/random.h"
#include "dolphin/mtx.h"
#include "string.h"

static u8 lbl_801AC8F0[24];
static f32 drawTestScroll;

s32 menuTestRun() {
    SysWork *g;
    u32 *cnt;
    s32 *res;
    s32 neg;

    assetReport(0);
    fn_800C9A68();
    pauseInit(1);
    frameInit(0);
    frameLoopBegin();
    drawInit(0x100, 0);
    g = &sysWork;
    res = &g->result;
    *res = 0;
    g->unk50 = 0;
    menuTestOpen(9);
    cnt = &g->padCount;
    while (*res >= 0) {
        *cnt = HSD_PadGetRawQueueCount();
        neg = -1;
        while (*cnt != 0) {
            padUpdate();
            if (pauseUpdate(&padAll) < 0) {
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
        if (pauseUpdate(&padAll) < 0) {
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

void menuTestOpen(u32 arg0) {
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
        h = packOpen("fpack/game0003.fpk", 0);
        texIdSet(txgLoad((s32)"game/0160.txg", 0x800), 0x69);
        texIdSet(txgLoad((s32)"game/0120.txg", 0x800), 0x68);
        packClose(h);
        aramFileSetCacheFlags(0);
        padConfigCreate(0);
        break;
    case 8:
        sndTestCreate(0);
        break;
    case 9:
        if (padAll.held & 0x400) {
            messageTestCreate(1);
        } else if (padAll.held & 0x800) {
            messageTestCreate(0);
        } else {
            messageTestCreate(0);
        }
        break;
    }
}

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
    s32 *temp_r3;

    texIdSet(txgLoad((s32)"game/0030.txg", 0x800), 0x69);
    temp_r3 = taskCreate(6, drawTestTask, 8);
    if (temp_r3 != NULL) {
        memset(temp_r3, 0, 8);
        *temp_r3 = 0;
    }
}

extern void primAddTriStrip(void *, void *, void *, void *, void *, u16, u32, s32, u16);

char lbl_80187508[420] = {
    103, 97, 109, 101, 47, 48, 48, 51, 48, 46, 116, 120, 103, 0, 0, 0, 48, 49, 50, 51, 52, 53, 54,
    55, 56, 57, 48, 49, 50, 51, 52, 53, 54, 55, 56, 57, 48, 49, 50, 51, 52, 53, 54, 55, 56, 57, 48,
    49, 50, 51, 52, 53, 54, 55, 56, 57, 10, 0, 0, 0, 32, 48, 32, 49, 32, 50, 32, 51, 32, 52, 32,
    53, 32, 54, 32, 55, 32, 56, 32, 57, 32, 48, 32, 49, 32, 50, 32, 51, 32, 52, 32, 53, 32, 54, 32,
    55, 32, 56, 32, 57, 10, 0, 0, 0, 48, 32, 49, 32, 50, 32, 51, 32, 52, 32, 53, 32, 54, 32, 55,
    32, 56, 32, 57, 32, 48, 32, 49, 32, 50, 32, 51, 32, 52, 32, 53, 32, 54, 32, 55, 32, 56, 32, 57,
    32, 10, 0, 0, 0, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32,
    57, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 10, 0, 0,
    0, 32, 32, 32, 32, 32, 50, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 57, 32, 32, 32,
    32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 55, 32, 32, 32, 32, 10, 0, 0, 0, 48, 32, 32,
    32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32,
    32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32, 48, 10, 0, 0, 0, 0, -1, 0, -1, 0, -1, 0, -32,
    0, -1, 0, -64, 0, -1, 0, -96, 0, -1, 0, -128, 0, -1, 0, 96, 0, -1, 0, 64, 0, -1, 0, 32, 0, -1,
    0, 0, 0, -1, 0, 32, 0, -1, 0, 64, 0, -1, 0, 96, 0, -1, 0, -64, 0, -1, 0, -96, 0, -1, 0, -1, 0,
    -1, 0, -32, 48, 49, 50, 51, 52, 53, 54, 55, 56, 57, 10, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, 0,
    -1, 0, -1, 0, -1, 0, 0, -1, -1, -1, 0, -1, -1, 0, 0, 0, 0, 0, 0, 0, 0, 0, -1, 0, -1, -1, 0, 0,
    -1, 0, -1, -1, -1, -1, -1, 0, -1, -1, 0, -1, -1, 0, 0, -1, -1, 0, -1, 0, -1, -1, 0, 0, -1,
};

s32 drawTestTask(s32 *arg0, u32 arg1) {
    extern void primAddDisc(f32 *, u32 *, f32 *, f32, f32, u8, u32, s32, u16); /* used differently here than in its header */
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
        if (pauseState[0] == 0) {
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
        if (pauseState[0] == 0) {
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
        if (pauseState[0] == 0) {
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
            uv[0][1] += drawTestScroll;
            uv[1][1] += drawTestScroll;
            uv[2][1] += drawTestScroll;
            uv[3][1] += drawTestScroll;
            pos[0] = 64.0f;
            primAddSprite(0x71, pos, size, 0xFFFFFF40, 1, 0x10400, uv[0], 0x216, 0.0f);
            uv[0][0] += drawTestScroll;
            uv[1][0] += drawTestScroll;
            uv[2][0] += drawTestScroll;
            uv[3][0] += drawTestScroll;
            pos[0] = 64.0f;
            primAddSprite(0x31, pos, size, 0xFFFFFF40, 1, 0x10400, uv[0], 0x216, 0.0f);
            pos[0] = -64.0f;
            primAddSprite(9, pos, size, 0xFFFFFF40, 1, 0x10400, NULL, 0x216, (arg0[1] * 8) % 360);
            pos[0] = 128.0f;
            primAddSprite(0x29, pos, size, 0xFFFFFF40, 1, 0x10400, NULL, 0x216, (arg0[1] * 8) % 360);
            drawTestScroll += 0.01f;
            if (drawTestScroll > 1.0f) {
                drawTestScroll = 0.0f;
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
