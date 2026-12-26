/* 0x8003A81C-0x8003B800. Original file name unknown; boundaries from constant pools. */
#include "common.h"
#include "auto/text_80006680.h"
#include "auto/text_80006718.h"
#include "auto/text_800086DC.h"
#include "auto/text_8000A300.h"
#include "auto/text_80010120.h"
#include "auto/text_80021D60.h"
#include "auto/text_800225B0.h"
#include "auto/text_80022F58.h"
#include "auto/text_8003A81C.h"
#include "auto/text_8003CC08.h"
#include "auto/text_8003DD68.h"
#include "auto/text_80042844.h"
#include "auto/text_80046AE8.h"
#include "dolphin/mtx.h"

static u16 inputDefaultButtons[8] = { 16, 32, 64, 640, 2048, 4096, 8192, 0 };

void inputResetConfig(s32 unused0) {
    u16 *s = inputDefaultButtons;
    int j;
    for (j = 0; j < 8; j++) saveData.padMaps[0][j] = s[j];
    for (j = 0; j < 8; j++) saveData.padMaps[1][j] = s[j];
    for (j = 0; j < 8; j++) saveData.padMaps[2][j] = s[j];
    for (j = 0; j < 8; j++) saveData.padMaps[3][j] = s[j];
}

u16 inputMapButtons(u16 *padMap, s32 buttons) {
    u16 mapped = 0;
    if (dbgOptions.debug != 0) {
        if (buttons & 0x80000) mapped |= 1;
        if (buttons & 0x40000) mapped |= 2;
        if (buttons & 0x10000) mapped |= 4;
        if (buttons & 0x20000) mapped |= 8;
    } else {
        if (buttons & 0x80002) mapped |= 1;
        if (buttons & 0x40001) mapped |= 2;
        if (buttons & 0x10008) mapped |= 4;
        if (buttons & 0x20004) mapped |= 8;
        if (buttons & 0x10) mapped |= padMap[6];
    }
    if (buttons & 0x200) mapped |= padMap[0];
    if (buttons & 0x100) mapped |= padMap[1];
    if (buttons & 0x400) mapped |= padMap[2];
    if (buttons & 0x800) mapped |= padMap[3];
    if (buttons & 0x40) mapped |= padMap[4];
    if (buttons & 0x20) mapped |= padMap[5];
    return mapped;
}

void inputClear(Chr *chr) {
    chr->padPrev = 0;
    chr->padHeld = 0;
    chr->padPressed = 0;
    chr->padNew = 0;
    chr->padReleased = 0;
    chr->padRecent = 0;
    chr->padRepeat = 0;
    chr->padHolding = 0;
}

static inline void inputClearHistory(Chr *p) {
    ChrInput *h = &p->input;
    int i;
    h->head = 0;
    h->tail = 0;
    h->bufIdle = 0;
    for (i = 0; i < 16; i++) {
        h->buf[i] = 0;
    }
}

void inputInit(Chr *chr, s32 unused) {
    ChrInput *t = &chr->input;
    s16 *h = (s16 *)&chr->input;
    int i;
    /* needs h: padPrev to padHolding by name change one instruction */
    h[0x58] = 0;
    h[0x59] = 0;
    h[0x5A] = 0;
    h[0x5B] = 0;
    h[0x5C] = 0;
    h[0x5D] = 0;
    h[0x5E] = 0;
    h[0x5F] = 0;
    for (i = 0; i < 16; i++) {
        t->on[i] = 0;
        t->off[i] = 100;
    }
    t->idle = 0;
    t->count = 0;
    inputClearHistory(chr);
    cmdClear(chr);
    cmdClearStates(chr->comboStates);
    chrClearSpAtk(chr);
    cmdResetStates(chr->cmdStates);
    chrClearThrow(chr);
    chrClearJpAtk(chr);
}

s32 inputCheckGuard(Chr *p, s32 unused1) {
    ChrInput *in = &p->input;
    s32 r = 0;
    u16 t;
    if (p->actionFlags & 0x800) {
        t = p->padHeld;
        if (((t & 0xF) == 0 || (t & 0xC)) && (p->padRecent & 0x200)) {
            r = 1;
            if (in->count >= (u32)dbgOptions.escapeKey) {
                r = 2;
            }
        }
    }
    t = p->padHeld;
    if (((t & 0xF) == 0 || (t & 8)) && (p->padRecent & 0x200)) {
        r = 1;
        if (in->count >= (u32)dbgOptions.escapeKey) {
            r = 2;
        }
    }
    return r;
}

void inputResetGuard(Chr *p) {
    ChrInput *q = &p->input;
    s32 flags = p->actionFlags;
    if (!(flags & 0x400000)) {
        q->count = 0;
    }
}

void inputUpdateTimers(Chr *chr, s32 unused) {
    ChrInput *t = &chr->input;
    u16 repeat = 0;
    u16 recent = 0;
    u16 held = 0;
    int i;

    if (chr->chrState & 0x10) {
        chr->padPressed = 0;
        chr->padReleased = 0;
        chr->padNew = 0;
        chr->padHeld = 0;
        chr->padPrev = 0;
        chr->padRepeat = 0;
        chr->padRecent = 0;
        chr->padHolding = 0;
        return;
    }
    for (i = 0; i < 16; i++) {
        int mask = 1 << i;
        if (chr->padPressed & mask) {
            if (t->off[i] <= t->idle && t->off[i] < 12) {
                repeat |= mask;
            }
            t->off[i] = 0;
            t->on[i] = 0;
        } else {
            if (chr->padHeld & mask) {
                t->on[i]++;
                if (t->on[i] <= 16 && (chr->padRepeat & mask)) {
                    repeat |= mask;
                }
            } else {
                t->on[i] = 0;
            }
            t->off[i]++;
        }
        if (t->off[i] <= 4) {
            recent |= mask;
        }
        if (t->on[i] >= 3) {
            held |= mask;
        }
    }
    if (t->count < 1000) {
        t->count++;
    }
    inputCheckGuard(chr, 0);
    if (chr->padPressed != 0) {
        t->idle = 0;
    } else {
        t->idle++;
    }
    chr->padHolding = held;
    chr->padRecent = recent;
    chr->padRepeat = repeat;
}

void inputUpdateHistory(Chr *obj, int unused) {
    ChrInput *h = &obj->input;
    u16 cur = obj->padHeld & 0x27F;
    u16 prev = obj->padPressed & 0x27F;
    s32 n;
    int i;

    if (h->bufIdle >= 0x3C && prev != 0) {
        h->head = 0;
        h->tail = 0;
        h->bufIdle = 0;
        for (i = 0; i < 16; i++) {
            h->buf[i] = 0;
        }
    }
    if (prev != 0) {
        h->bufIdle = 0;
    } else if (h->bufIdle <= 0x3C) {
        h->bufIdle++;
    }
    h->head %= 16;
    h->tail %= 16;
    if ((prev & 0x27F) || ((n = cur & 0xF) != 0 && (h->buf[h->tail] & 0xF) != n)) {
        h->tail++;
        h->tail %= 16;
        if (h->tail == h->head) {
            h->head++;
            h->head %= 16;
        }
        h->buf[h->tail] = cur;
    }
}

/* Angles are 16 bits wide: the sign of the low half tells the side. */
static inline s32 isAngleFront(s32 angle) {
    if (((angle << 16) >> 16) < 0) {
        return 0;
    }
    return 1;
}

/* Store this frame's pad word with its pressed and released edges. */
static inline void updatePad(Chr *p, s32 pad) {
    u16 prev;
    p->padPrev = p->padHeld;
    p->padHeld = pad;
    p->padNew = pad & (pad ^ p->padPrev);
    prev = p->padPrev;
    p->padReleased = prev & (pad ^ prev);
    p->padPressed = p->padNew;
}

void inputUpdate(Chr *chr, int buttons) {
    s32 *cpuFlags;
    s32 base;
    s32 angle;
    s32 flags;
    s32 front;
    s32 pad; /* needs 4 more bytes of frame here; cause unknown */
    s32 cur;

    front = 0;
    pad = 0;
    base = camGetAngleY(0);
    if (!(chr->chrState & 0x10)) {
        pad = buttons;
        if ((chr->stateFlags & 0x40) || (chr->moveSetFlags & 0x10)) {
            angle = base + chr->angle;
        } else {
            angle = base + chr->modelAngle;
        }
        front = isAngleFront(angle);
        if (chr->effectFlags & 0x2000) {
            front = !front;
        }
        if (chr->control == 0) {
            pad = inputMapButtons(saveData.padMaps[chr->index], buttons);
            if (front != 0) {
                /* Mirror: swap the left and right bits. */
                buttons = pad & ~3;
                if (pad & 2) {
                    buttons |= 1;
                }
                if (pad & 1) {
                    buttons |= 2;
                }
                pad = buttons;
            }
            if (!(chr->moveSetFlags & 0x400000) && ((chr->chrFlags & 1) || (pad & 0x80))) {
                pad |= 0x400;
            }
        }
    }
    if ((chr->chrFlags & 1) && (pad & 2)) {
        pad |= 0x80;
    }
    flags = chr->moveSetFlags;
    if (flags & 0x80000000) {
        pad &= ~0x3A0F;
    }
    if (flags & 0x20000) {
        pad &= 0x3A0F;
    }
    if (front != 0) {
        pad |= 0x100;
    }
    cur = replayInput(chr->index, pad, 0);
    cpuFlags = (s32 *) chr->cpu;
    if (cpuFlags != NULL && (*cpuFlags & 0x40000)) {
        *cpuFlags &= ~0x40000;
        cur &= ~0x3A7F;
    }
    updatePad(chr, cur);
}

void inputPrint(Chr *p, s32 unused) {
    dbgPrintf("%04x %04x %04x %04x %04x %04x\n", p->padHeld, p->padPressed, p->padReleased, p->padRecent, p->padRepeat, p->padHolding);
}

void inputPrintHistory(Chr *chr, s32 unused) {
    ChrInput *in = &chr->input;
    u8 buf2[8];
    u8 buf[8];
    s32 idx;
    s32 i = 0;
    idx = in->head + 1;
    idx = idx % 16;
    for (; i < 16; i++) {
        u16 *e = &in->buf[idx];
        switch (*e & 0xF) {
        case 0: buf[0] = '-'; break;
        case 1: buf[0] = '6'; break;
        case 2: buf[0] = '4'; break;
        case 4: buf[0] = '8'; break;
        case 8: buf[0] = '2'; break;
        case 5: buf[0] = '9'; break;
        case 9: buf[0] = '3'; break;
        case 6: buf[0] = '7'; break;
        case 10: buf[0] = '1'; break;
        default: buf[0] = 'X'; break;
        }
        if (*e & 0x10) buf[1] = 'P'; else buf[1] = '-';
        if (*e & 0x20) buf[2] = 'K'; else buf[2] = '-';
        if (*e & 0x40) buf[3] = 'B'; else buf[3] = '-';
        if (*e & 0x200) buf[4] = 'G'; else buf[4] = '-';
        buf[5] = ' ';
        buf[6] = 0;
        dbgPrintf((char *)buf);
        if (i == 7) {
            dbgPrintf("\n");
        }
        idx++;
        idx = idx % 16;
    }
    dbgPrintf("\n");
}

void playerInit(Player *p, s32 index, s32 unused2) {
    p->flags = 0;
    if (index == 0) {
        p->flags |= 1;
    }
    if (index == 1) {
        p->flags |= 1;
    }
    p->index = index;
    p->state = 0;
    p->mode = 0;
    playerInitSelection(p, unused2);
    p->playTime = 0;
    p->stateTime = 0;
    p->chrFlags = 0;
    p->creditCount = 0;
    p->unk20 = 0;
    p->unk24 = 0;
    p->fighter = 0;
    p->life = 0x4B;
    p->opponentIndex = 0;
    p->bestStreak = 0;
    p->winStreak = 0;
    p->unk40 = 0;
    p->cpuWins = 0;
    p->wins = 0;
    p->fightCount = 0;
    p->straightWins = 0;
    p->continueCount = 0;
    p->totalTime = 0;
    p->fightTime = 0;
}

void playerInitSelection(Player *p, s32 unused) {
    int base;
    int zero;
    int i;
    switch (p->index) {
    case 0:
        base = 0x11;
        zero = 0;
        break;
    default:
        base = 0xB;
        zero = 0;
        break;
    }
    p->chr = base;
    p->color = zero;
    p->control = 0;
    p->loseCount = 0;
    for (i = 0; i < 9; i++) {
        p->members[i] = (base + i) % 18;
    }
    for (i = 0; i < 9; i++) {
        p->memberColors[i] = zero;
    }
    p->keptDamage = 0;
    p->keptForm = 0;
    p->keptBeast = 0x1E00;
    p->playTime = 0;
    p->stateTime = 0;
    p->totalTime = 0;
    p->chrFlags &= 0xF;
    if (gameWork.cheatsOn != 0 && (optionData.cheats & 1)) {
        p->chrFlags |= 0x10;
    }
    if (gameWork.cheatsOn != 0 && (optionData.cheats & 2)) {
        p->chrFlags |= 0x20;
    }
    if (gameWork.cheatsOn != 0 && (optionData.cheats & 4)) {
        p->chrFlags |= 0x40;
    }
}

void fn_8003B7E0(Player *player, s32 unused1) {

}

void playerStartFight(Player *p, s32 unused1) {
    p->unk40 = 0;
    p->fightCount++;
    p->fightTime = 0;
}
