/* 0x80087A28-0x8008B190. Original file name unknown; boundaries from constant pools. */
#include "common.h"
#include "auto/text_8000709C.h"
#include "auto/text_80007778.h"
#include "auto/text_8000984C.h"
#include "auto/text_8000A300.h"
#include "auto/text_8000C85C.h"
#include "auto/text_8000DDBC.h"
#include "auto/text_8000EBC4.h"
#include "auto/text_80010120.h"
#include "auto/text_80017E34.h"
#include "auto/text_80022F58.h"
#include "auto/text_8002E124.h"
#include "auto/text_80051E30.h"
#include "auto/text_8005A654.h"
#include "auto/text_8005C244.h"
#include "auto/text_8006BDA8.h"
#include "auto/text_80087A28.h"
#include "auto/text_8008B190.h"
#include "auto/text_8008DFB4.h"
#include "game/d_put.h"
#include "game/mc_main.h"
#include "game/saho_par.h"
#include "sysdolphin/baselib/controller.h"
#include "sysdolphin/baselib/gobj.h"
#include "sysdolphin/baselib/random.h"
#include "dolphin/mtx.h"
#include "string.h"

static f32 drawTestScroll;

void drawTestCreate(void) {
    s32 *task;

    texIdSet(txgLoad("game/0030.txg", 0x800), 0x69);
    task = taskCreate(6, drawTestTask, 8);
    if (task != NULL) {
        memset(task, 0, 8);
        *task = 0;
    }
}

/* not in the game, but its strings are; GUESS: name and code */
void drawTestStrings(void) {
    textPutStringPtr("0123456789012345678901234567890123456789\n");
    textPutStringPtr(" 0 1 2 3 4 5 6 7 8 9 0 1 2 3 4 5 6 7 8 9\n");
    textPutStringPtr("0 1 2 3 4 5 6 7 8 9 0 1 2 3 4 5 6 7 8 9 \n");
    textPutStringPtr("                   9                    \n");
    textPutStringPtr("     2             9               7    \n");
    textPutStringPtr("0                                      0\n");
}

/* colours of the counter */
static u32 drawTestColors[16] = {
    0x00FF00FF, 0x00FF00E0, 0x00FF00C0, 0x00FF00A0,
    0x00FF0080, 0x00FF0060, 0x00FF0040, 0x00FF0020,
    0x00FF0000, 0x00FF0020, 0x00FF0040, 0x00FF0060,
    0x00FF00C0, 0x00FF00A0, 0x00FF00FF, 0x00FF00E0,
};



s32 drawTestTask(s32 *task, u32 msg) {
    if (msg != 0) {
        if (msg & 1) {
            task[0] = 0xF0;
            return 1;
        }
        return 0;
    }
    switch (task[0]) {
    case 0:
        task[1] = 0;
        task[0] = 2;
        break;
    case 2:
        if (pauseState.active == 0) {
            task[1]++;
        }
        textPutPos(0x20, 0xD8);
        textPutSizeDepth(0x30, 0x30, 0);
        textPutColor(drawTestColors[(task[1] >> 3) & 0xF]);
        textPutNumber(drawTestColors[task[1] & 0xF], 0);
        textPutStringPtr("\n");
        textPutPos(0, 0x10);
        textPutSizeDepth(0x10, 0x10, 0);
        textPutColor(0xFFFFFF40);
        textPutStringPtr("0123456789012345678901234567890123456789\n");
        textPutStringPtr("0                                      0\n");
        textPutStringPtr("0                                      0\n");
        textPutStringPtr("0                                      0\n");
        textPutStringPtr("0123456789012345678901234567890123456789\n");
        textPutSize(0x20, 8);
        textPutColor(0x0000FF40);
        textPutStringPtr(" 0 1 2 3 4 5 6 7 8 9 0 1 2 3 4 5 6 7 8 9\n");
        textPutStringPtr("0 1 2 3 4 5 6 7 8 9 0 1 2 3 4 5 6 7 8 9 \n");
        textPutStringPtr(" 0 1 2 3 4 5 6 7 8 9 0 1 2 3 4 5 6 7 8 9\n");
        textPutStringPtr("0 1 2 3 4 5 6 7 8 9 0 1 2 3 4 5 6 7 8 9 \n");
        textPutStringPtr(" 0 1 2 3 4 5 6 7 8 9 0 1 2 3 4 5 6 7 8 9\n");
        textPutStringPtr("0 1 2 3 4 5 6 7 8 9 0 1 2 3 4 5 6 7 8 9 \n");
        textPutStringPtr(" 0 1 2 3 4 5 6 7 8 9 0 1 2 3 4 5 6 7 8 9\n");
        textPutStringPtr("0 1 2 3 4 5 6 7 8 9 0 1 2 3 4 5 6 7 8 9 \n");
        textPutStringPtr(" 0 1 2 3 4 5 6 7 8 9 0 1 2 3 4 5 6 7 8 9\n");
        textPutStringPtr("0 1 2 3 4 5 6 7 8 9 0 1 2 3 4 5 6 7 8 9 \n");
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
        textPutStringPtr("0                                      0\n");
        textPutPos(0x140, 0xF0);
        textPutSizeDepth(0x10, 0x10, 0);
        textPutColor(0xFFFFFFFF);
        textPutFlagsOr(0x10);
        textPutStringPtr("\x83\x65\x83\x58\x83\x67");
        textPutFlagsAnd(~0x10);
        break;
    case 3:
        if (pauseState.active == 0) {
            task[1]++;
        }
        spriteBeginCentered(0x69, 7);
        spriteCurSetTex(0, 0, 0);
        spriteCurSetPos(0x140, 0xF0);
        spriteCurSetColor(-1);
        spriteCurFlagsOr(0x4000);
        spriteCurClear();
        break;
    case 4:
        if (pauseState.active == 0) {
            task[1]++;
        }
        {
            f32 from[3] = {64.0f, 0.0f, 0.0f};
            f32 to[3] = {0.0f, 64.0f, 0.0f};
            primAddLine((Vec *) from, (Vec *) to, 0xFF0000FF, 0x0000FFFF, 6, 0);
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
            primAddSprite(0x61, (Vec *) pos, size, 0xFFFFFF40, 0, 0, NULL, 0.0f, 0x216);
            uv[0][1] += drawTestScroll;
            uv[1][1] += drawTestScroll;
            uv[2][1] += drawTestScroll;
            uv[3][1] += drawTestScroll;
            pos[0] = 64.0f;
            primAddSprite(0x71, (Vec *) pos, size, 0xFFFFFF40, 1, 0x10400, uv[0], 0.0f, 0x216);
            uv[0][0] += drawTestScroll;
            uv[1][0] += drawTestScroll;
            uv[2][0] += drawTestScroll;
            uv[3][0] += drawTestScroll;
            pos[0] = 64.0f;
            primAddSprite(0x31, (Vec *) pos, size, 0xFFFFFF40, 1, 0x10400, uv[0], 0.0f, 0x216);
            pos[0] = -64.0f;
            primAddSprite(9, (Vec *) pos, size, 0xFFFFFF40, 1, 0x10400, NULL, (task[1] * 8) % 360, 0x216);
            pos[0] = 128.0f;
            primAddSprite(0x29, (Vec *) pos, size, 0xFFFFFF40, 1, 0x10400, NULL, (task[1] * 8) % 360, 0x216);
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
            PSMTXRotRad(mtx, 'y', 0.017453292f * ((task[1] * 8) % 360));
            mtx[0][3] = 0.0f;
            mtx[1][3] = -32.0f;
            mtx[2][3] = 32.0f;
            dbgDrawAxes(NULL, mtx, 1.0f);
            dbgDrawBox(0, mtx, (Vec *) min, (Vec *) max, 0xFFFFFFFF, 0x1C0000);
        }
        {
            f32 centre[3] = {0.0f, 32.0f, 32.0f};
            primAddCircle((Vec *) centre, 0xFFFFFFFF, 3.0f, 10, 6, 0x216);
            dbgDrawCross(NULL, (Vec *) centre, -0x80, 1.0f);
            dbgDrawCircle(0, (Vec *) centre, -1, 16.0f);
        }
        {
            f32 pos[3] = {0.0f, 64.0f, 0.0f};
            f32 size[2] = {2.0f, 2.0f};
            u32 colors[8] = {
                0xFF0000FF, 0x00FF00FF, 0x0000FFFF, 0xFF0000FF, 0x00FF00FF, 0x0000FFFF, 0xFF0000FF, 0x00FF00FF,
            };
            f32 angle = 0.0f;
            primAddDisc((Vec *) pos, colors, size, 6.4f, angle, 8, 2, 0x10000, 0x616);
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
        textPutStringPtr("0123456789\n");
        textPutStringPtr("PUSH\n");
        textPutStringPtr("0123456789\n");
        textPutStringPtr("PUSH\n");
        textPutStringPtr("0123456789\n");
        textPutStringPtr("PUSH\n");
        textPutScissor(0, 0x280, 0, 0x1E0);
        textPutPopPos();
        textPutStringPtr("END\n");
        break;
    case 0xF0:
        task[0] = 0xF1;
        break;
    case 0xF1:
        task[0] = -1;
        taskDelete(task);
        break;
    case 6:
    case 0xF8:
    case 0xF9:
    case 0xFA:
        break;
    }
    return 0;
}

#undef memcpy

/* not used by any function left in the game */
u32 drawTestUnusedColors[16] = {
    0, 0,
    0xFF0000FF, 0x00FF00FF, 0x0000FFFF, 0xFF00FFFF, 0, 0,
    0x00FF00FF, 0xFF0000FF, 0x00FFFFFF, 0xFFFF00FF, 0xFF00FFFF, 0x0000FFFF, 0x00FF00FF, 0xFF0000FF,
};

s32 sndTestCreate(s32 unused) {
    s32 *p = taskCreate(5, sndTestTask, 0x10);
    *p = 0;
    return 0;
}

s32 sndTestTask(s32 *task, u32 msg) {
    if (msg != 0) {
        return 0;
    }
    switch (task[0]) {
    case 0:
        task[2] = 0;
        task[1] = 0;
        task[3] = 0;
        task[0] = 1;
        break;
    case 1:
        task[3] = packLoad("fpack/chr/yug1000.fpk", 0);
        if (task[3] >= 0) {
            task[1] = sndBankLoad(0x11, 2, 0);
            task[2]++;
            packClose(task[3]);
            task[0] = 2;
        }
        break;
    case 2:
        if (padAll.pressed & 0x100) {
            sndRequest(0x300, 0x225, 0x7F00, 0);
        } else if (padAll.pressed & 0x200) {
            task[0] = 0xF0;
        }
        break;
    case 0xF0:
        while (task[2] != 0) {
            sndBankUnload();
            task[2]--;
        }
        task[0] = 0xF1;
        break;
    case 0xF1:
        task[0] = -1;
        taskDelete(task);
        break;
    }
    return 0;
}

s32 messageTestCreate(s32 kind) {
    s32 t;
    s32 *p;

    switch (kind) {
    case 0:
        p = taskCreate(5, messageTestUnlockTask, 0x10);
        aramFileSetCacheFlags(0x2000);
        t = packOpen("fpack/game0003.fpk", 0);
        texIdSet(txgLoad("game/0160.txg", 0x800), 0x69);
        packClose(t);
        aramFileSetCacheFlags(0);
        break;
    case 1:
        p = taskCreate(5, messageTestCardTask, 0x10);
        break;
    }
    p[0] = 0;
    p[1] = kind;
    return 0;
}

s32 messageTestUnlockTask(s32 *task, u32 msg) {
    char *str = NULL;
    if (msg != 0) {
        task[0] = 0xF0;
    }
    switch (task[0]) {
    case 0:
        task[2] = 0;
        task[0] = 1;
        break;
    case 1:
        if (padAll.pressed & 0x100) {
            task[2] = task[2] >= 0x28 ? 0 : task[2] + 1;
        }
        if (padAll.pressed & 0x200) {
            task[2] = task[2] <= 0 ? 0x28 : task[2] - 1;
        }
        switch (task[2]) {
        case 0: task[3] = 0; str = "\202f\202`\202m\202d\202r\202g\202`\202\305\203v\203\214\203C\202\305\202\253\202\351\202\346\202\244\202\311\202\310\202\350\202\334\202\265\202\275\201B\n"; break;
        case 1: task[3] = 1; str = "You've unlocked GANESHA and\nthe INDIAN PALACE stage!\n"; break;
        case 2: task[3] = 0; str = "\202b\202q\202n\202m\202n\202r\202\305\203v\203\214\203C\202\305\202\253\202\351\202\346\202\244\202\311\202\310\202\350\202\334\202\265\202\275\201B\n"; break;
        case 3: task[3] = 1; str = "You've unlocked CRONOS and\nthe EVIL LABORATORY stage!\n"; break;
        case 4: task[3] = 0; str = "\202j\202n\202g\202q\202x\202t\202\305\203v\203\214\203C\202\305\202\253\202\351\202\346\202\244\202\311\202\310\202\350\202\334\202\265\202\275\201B\n"; break;
        case 5: task[3] = 1; str = "You've unlocked KOHRYU!\n"; break;
        case 6: task[3] = 0; str = "\202t\202q\202`\202m\202t\202r\202\305\203v\203\214\203C\202\305\202\253\202\351\202\346\202\244\202\311\202\310\202\350\202\334\202\265\202\275\201B\n"; break;
        case 7: task[3] = 1; str = "You've unlocked URANUS and\nthe CHAOS LABORATORY stage!\n"; break;
        case 8: task[3] = 0; str = "\202e\202`\202m\202f\202\305\203v\203\214\203C\202\305\202\253\202\351\202\346\202\244\202\311\202\310\202\350\202\334\202\265\202\275\201B\n\202x\202t\202f\202n\202\314\203R\203X\203`\203\205\201[\203\200\203`\203F\203\223\203W\202\305\214\273\202\352\202\334\202\267\201B"; break;
        case 9: task[3] = 0; str = "\202l\202n\202u\202h\202d\201@\202o\202k\202`\202x\202d\202q\203\201\203j\203\205\201[\202\252\217o\214\273\202\265\202\334\202\265\202\275\201B\n"; break;
        case 10: task[3] = 1; str = "You've unlocked the MOVIE PLAYER!\n"; break;
        case 11: task[3] = 0; str = "\202v\202`\202s\202b\202g\203\201\203j\203\205\201[\202\252\217o\214\273\202\265\202\334\202\265\202\275\201B\n"; break;
        case 12: task[3] = 1; str = "You've unlocked COM BATTLE mode!\n"; break;
        case 13: task[3] = 0; str = "\202d\202w\202s\202q\202` \202n\202o\202s\202h\202n\202m\202r\202\252\217o\214\273\202\265\202\334\202\265\202\275\201B\n\202\273\202\314\222\206\202\311\202j\202h\202c\202r \202l\202n\202c\202d\203\201\203j\203\205\201[\202\252\217o\214\273\202\265\202\334\202\265\202\275\201B\n"; break;
        case 14: task[3] = 1; str = "You've unlocked a CHEAT!\nPlay as a kid in KIDS MODE!\n"; break;
        case 15: task[3] = 0; str = "\202d\202w\202s\202q\202` \202n\202o\202s\202h\202n\202m\202r\202\314\222\206\202\305\201A\n\202a\202h\202f \202g\202d\202`\202c\202\252\221I\202\327\202\351\202\346\202\244\202\311\202\310\202\350\202\334\202\265\202\275\201B\n"; break;
        case 16: task[3] = 1; str = "You've unlocked a CHEAT!\nGet a big head in KIDS MODE!\n"; break;
        case 17: task[3] = 0; str = "\202d\202w\202s\202q\202` \202n\202o\202s\202h\202n\202m\202r\202\314\222\206\202\305\201A\n\202a\202h\202f \202`\202q\202l\202\252\221I\202\327\202\351\202\346\202\244\202\311\202\310\202\350\202\334\202\265\202\275\201B\n"; break;
        case 18: task[3] = 1; str = "You've unlocked a CHEAT!\nGet super buff in KIDS MODE!\n"; break;
        case 19: task[3] = 0; str = "\202d\202w\202s\202q\202` \202n\202o\202s\202h\202n\202m\202r\202\314\222\206\202\305\201A\n\202b\202g\202`\202m\202f\202d \202v\202`\202k\202k\202r\203\201\203j\203\205\201[\202\252\217o\214\273\202\265\202\334\202\265\202\275\201B\n"; break;
        case 20: task[3] = 1; str = "You've unlocked a CHEAT!\nEliminate all walls on the CHEATS menu!\n"; break;
        case 21: task[3] = 0; str = "\202d\202w\202s\202q\202` \202n\202o\202s\202h\202n\202m\202r\202\314\222\206\202\305\201A\n\202l\202h\202m \202v\202`\202k\202k\202r\202\252\221I\202\327\202\351\202\346\202\244\202\311\202\310\202\350\202\334\202\265\202\275\201B\n"; break;
        case 22: task[3] = 1; str = "You've unlocked a CHEAT!\nWeaken all walls on the CHEATS menu!"; break;
        case 23: task[3] = 0; str = "\202d\202w\202s\202q\202` \202n\202o\202s\202h\202n\202m\202r\202\314\222\206\202\305\201A\n\202e\202h\202m\202`\202k \202v\202`\202k\202k\202r\202\252\221I\202\327\202\351\202\346\202\244\202\311\202\310\202\350\202\334\202\265\202\275\201B\n"; break;
        case 24: task[3] = 1; str = "You've unlocked a CHEAT!\nBreak walls only in the FINAL ROUND!\n"; break;
        case 25: task[3] = 0; str = "\202d\202w\202s\202q\202` \202n\202o\202s\202h\202n\202m\202r\202\314\222\206\202\305\201A\n\202b\202g\202`\202m\202f\202d \202f\202`\202l\202d \202r\202o\202d\202d\202c\203\201\203j\203\205\201[\202\252\217o\214\273\202\265\202\334\202\265\202\275\201B\n"; break;
        case 26: task[3] = 1; str = "You've unlocked a CHEAT!\nSlow down the action on the CHEATS menu!\n"; break;
        case 27: task[3] = 0; str = "\202d\202w\202s\202q\202` \202n\202o\202s\202h\202n\202m\202r\202\314\222\206\202\305\201A\n\202g\202h\202f\202g \202r\202o\202d\202d\202c\202\252\221I\202\327\202\351\202\346\202\244\202\311\202\310\202\350\202\334\202\265\202\275\201B\n"; break;
        case 28: task[3] = 1; str = "You've unlocked a CHEAT!\nSpeed things up on the CHEATS menu!\n"; break;
        case 29: task[3] = 0; str = "\202d\202w\202s\202q\202` \202n\202o\202s\202h\202n\202m\202r\202\314\222\206\202\305\201A\n\202m\202n \202f\202t\202q\202`\202c\203\201\203j\203\205\201[\202\252\217o\214\273\202\265\202\334\202\265\202\275\201B\n"; break;
        case 30: task[3] = 1; str = "You've unlocked a CHEAT!\nBetter play fast in NO BLOCKING MODE!\n"; break;
        case 31: task[3] = 0; str = "\202d\202w\202s\202q\202` \202n\202o\202s\202h\202n\202m\202r\202\314\222\206\202\305\201A\n\202l\202`\202w \202c\202d\202e\202e\202h\202b\202t\202k\202s\202x\203\201\203j\203\205\201[\202\252\217o\214\273\202\265\202\334\202\265\202\275\201B\n"; break;
        case 32: task[3] = 1; str = "You've unlocked a CHEAT!\nAre you ready to play at MAX DIFFICULTY!\n"; break;
        case 33: task[3] = 0; str = "\202d\202w\202s\202q\202` \202n\202o\202s\202h\202n\202m\202r\202\314\222\206\202\305\201A\n\202j\202m\202n\202b\202j\202c\202n\202v\202m \202`\202s\202s\202`\202b\202j\203\201\203j\203\205\201[\202\252\217o\214\273\202\265\202\334\202\265\202\275\201B\n"; break;
        case 34: task[3] = 1; str = "You've unlocked a CHEAT!\nOne hit will knock you down\nin KNOCK DOWN BATTLE MODE!\n"; break;
        case 35: task[3] = 0; str = "\202d\202w\202s\202q\202` \202n\202o\202s\202h\202n\202m\202r\202\314\222\206\202\305\201A\n\202n\202m\202d \202e\202n\202q\202l \202n\202m\202k\202x\203\201\203j\203\205\201[\202\252\217o\214\273\202\265\202\334\202\265\202\275\201B\n"; break;
        case 36: task[3] = 1; str = "You've unlocked a CHEAT!\nBe humane, play as a HUMAN ONLY!\n"; break;
        case 37: task[3] = 0; str = "\202d\202w\202s\202q\202` \202n\202o\202s\202h\202n\202m\202r\202\314\222\206\202\305\201A\n\202a\202d\202`\202r\202s \202n\202m\202k\202x\202\252\221I\202\327\202\351\202\346\202\244\202\311\202\310\202\350\202\334\202\265\202\275\201B\n"; break;
        case 38: task[3] = 1; str = "You've unlocked a CHEAT!\nFight like a BEAST ONLY!\n"; break;
        case 39: task[3] = 0; str = "\202d\202w\202s\202q\202` \202n\202o\202s\202h\202n\202m\202r\202\314\222\206\202\305\201A\n\202g\202x\202o\202d\202q \202n\202m\202k\202x\202\252\221I\202\327\202\351\202\346\202\244\202\311\202\310\202\350\202\334\202\265\202\275\201B\n"; break;
        case 40: task[3] = 1; str = "You've unlocked a CHEAT!\nLet it all loose and fight HYPER ONLY!\n"; break;
        }
        textPutColor(-1);
        textPutFlagsOr(0x13);
        textPutSize(0x18, 0x18);
        textPutPos(0x10, 0x96);
        if (str != NULL) {
            textPutString(str);
        }
        if (task[3] == 0) {
            textPutSize(0x18, 0x18);
            textPutPos(0x10, 0x12C);
            textPutString("\202`\203{\203^\203\223\202\360\211\237\202\265\202\304\202\255\202\276\202\263\202\242\201B\n");
            textPutFlagsAnd(-4);
            textPutFlagsAnd(-0x31);
        } else {
            textPutSize(0x18, 0x18);
            textPutPos(0x10, 0x12C);
            textPutString("Press the A Button.\n");
            textPutFlagsAnd(-4);
            textPutFlagsAnd(-0x31);
        }
        spriteBeginCentered(0x69, 4);
        spriteCurSetTex(0, 0, 0);
        spriteCurSetPos(0x140, 0xF0);
        spriteCurSetColor(0x841F00FF);
        spriteCurSetSize(0x280, 0x1E0);
        spriteCurClear();
        break;
    case 0xF0:
        task[0] = 0xF1;
        break;
    case 0xF1:
        task[0] = -1;
        taskDelete(task);
        break;
    }
    return 0;
}

/* GUESS: an inline of its own, for the frame it takes. */
static inline s32 getLanguage(void) {
    return sysWork.language;
}

/* text_8005AD58.c has the same. */
static inline void setLanguage(s32 language) {
    sysWork.language = language;
}

s32 messageTestCardTask(s32 *task, u32 msg) {
    s32 saved;
    if (msg != 0) {
        *task = 0xF0;
    }
    switch (*task) {
    case 0:
        task[2] = 0;
        *task = 1;
        break;
    case 1:
        if (padAll.pressed & 0x100) {
            task[2] = (task[2] >= 0x7D) ? 0 : task[2] + 1;
        }
        if (padAll.pressed & 0x200) {
            task[2] = (task[2] <= 0) ? 0x7D : task[2] - 1;
        }
        if ((task[2] & 1) == 0) {
            saved = getLanguage();
            setLanguage(0);
        } else {
            saved = getLanguage();
            setLanguage(1);
        }
        switch (task[2]) {
        case 0x0: case 0x1: mcDrawMessage(0, 0, 8); break;
        case 0x2: case 0x3: mcDrawMessage(0, 1, 8); break;
        case 0x4: case 0x5: mcDrawMessage(0, 2, 8); break;
        case 0x6: case 0x7: mcDrawMessage(0, 3, 8); break;
        case 0x8: case 0x9: mcDrawMessage(0, 4, 8); break;
        case 0xC: case 0xD: mcDrawMessage(0, 6, 8); break;
        case 0xE: case 0xF: mcDrawMessage(0, 7, 8); break;
        case 0x10: case 0x11: mcDrawMessage(0, 0xE, 8); break;
        case 0x12: case 0x13: mcDrawMessage(0, 0xF, 8); break;
        case 0x14: case 0x15: mcDrawMessage(0, 0x10, 8); break;
        case 0x16: case 0x17: mcDrawMessage(0, 0x11, 8); break;
        case 0x18: case 0x19: mcDrawMessage(0, 0x12, 8); break;
        case 0x1A: case 0x1B: mcDrawMessage(0, 0x13, 8); break;
        case 0x1C: case 0x1D: mcDrawMessage(0, 0x14, 8); break;
        case 0x1E: case 0x1F: mcDrawMessage(0, 0x15, 8); break;
        case 0x20: case 0x21: mcDrawMessage(0, 0x16, 8); break;
        case 0x22: case 0x23: mcDrawMessage(0, 0x17, 8); break;
        case 0x24: case 0x25: mcDrawMessage(0, 0x18, 8); break;
        case 0x26: case 0x27: mcDrawMessage(0, 0x19, 8); break;
        case 0x28: case 0x29: mcDrawMessage(0, 0x1A, 8); break;
        case 0x2A: case 0x2B: mcDrawMessage(0, 0x1B, 8); break;
        case 0x2C: case 0x2D: mcDrawMessage(0, 0x1C, 8); break;
        case 0x2E: case 0x2F: mcDrawMessage(0, 0x1D, 8); break;
        case 0x30: case 0x31: mcDrawMessage(0, 0x1E, 8); break;
        case 0x32: case 0x33: mcDrawMessage(0, 0x1F, 8); break;
        case 0x34: case 0x35: mcDrawMessage(0, 0x20, 8); break;
        case 0x36: case 0x37: mcDrawMessage(0, 0x21, 8); break;
        case 0x38: case 0x39: mcDrawMessage(0, 0x22, 8); break;
        case 0x3A: case 0x3B: mcDrawMessage(0, 0x23, 8); break;
        case 0x3C: case 0x3D: mcDrawMessage(0, 0x24, 8); break;
        case 0x3E: case 0x3F: mcDrawMessage(0, 0x25, 8); break;
        case 0x40: case 0x41: mcDrawMessage(0, 0x26, 8); break;
        case 0x42: case 0x43: mcDrawMessage(0, 0x27, 8); break;
        case 0x44: case 0x45: mcDrawMessage(0, 0x28, 8); break;
        case 0x46: case 0x47: mcDrawMessage(0, 0x29, 8); break;
        case 0x48: case 0x49: mcDrawMessage(0, 0x2A, 8); break;
        case 0x4A: case 0x4B: mcDrawMessage(0, 0x2B, 8); break;
        case 0x4C: case 0x4D: mcDrawMessage(0, 0x2C, 8); break;
        case 0x4E: case 0x4F: mcDrawMessage(0, 0x2D, 8); break;
        case 0x50: case 0x51: mcDrawMessage(0, 0x2F, 8); break;
        case 0x52: case 0x53: mcDrawMessage(0, 0x30, 8); break;
        case 0x54: case 0x55: mcDrawMessage(0, 0x31, 8); break;
        case 0x56: case 0x57: mcDrawMessage(0, 0x32, 8); break;
        case 0x58: case 0x59: mcDrawMessage(0, 0x33, 8); break;
        case 0x5A: case 0x5B: mcDrawMessage(0, 0x34, 8); break;
        case 0x5C: case 0x5D: mcDrawMessage(0, 0x36, 8); break;
        case 0x5E: case 0x5F: mcDrawMessage(0, 0x38, 8); break;
        case 0x60: case 0x61: mcDrawMessage(0, 0x39, 8); break;
        case 0x62: case 0x63: mcDrawMessage(0, 0x3A, 8); break;
        case 0x64: case 0x65: mcDrawMessage(0, 0x3B, 8); break;
        case 0x66: case 0x67: mcDrawMessage(0, 0x3C, 8); break;
        case 0x68: case 0x69: mcDrawMessage(0, 0x3D, 8); break;
        case 0x6A: case 0x6B: mcDrawMessage(0, 0x3E, 8); break;
        case 0x6C: case 0x6D: mcDrawMessage(0, 0x3F, 8); break;
        case 0x6E: case 0x6F: mcDrawMessage(0, 0x40, 8); break;
        case 0x70: case 0x71: mcDrawMessage(0, 0x41, 8); break;
        case 0x72: case 0x73: mcDrawMessage(0, 0x42, 8); break;
        case 0x74: case 0x75: mcDrawMessage(0, 0x43, 8); break;
        case 0x76: case 0x77: mcDrawMessage(0, 0x44, 8); break;
        case 0x78: case 0x79: mcDrawMessage(0, 0x45, 8); break;
        case 0x7A: case 0x7B: mcDrawMessage(0, 0x46, 8); break;
        case 0x7C: case 0x7D: mcDrawMessage(0, 0x48, 8); break;
        }
        setLanguage(saved);
        break;
    case 0xF0:
        *task = 0xF1;
        break;
    case 0xF1:
        *task = -1;
        taskDelete(task);
        break;
    }
    return 0;
}
