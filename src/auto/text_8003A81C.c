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

void inputResetConfig(s32 arg0) {
    u16 *s = inputDefaultButtons;
    int j;
    for (j = 0; j < 8; j++) saveData.padMaps[0][j] = s[j];
    for (j = 0; j < 8; j++) saveData.padMaps[1][j] = s[j];
    for (j = 0; j < 8; j++) saveData.padMaps[2][j] = s[j];
    for (j = 0; j < 8; j++) saveData.padMaps[3][j] = s[j];
}

u16 inputMapButtons(u16 *arg0, s32 arg1) {
    u16 var_r0 = 0;
    if (dbgOptions.debug != 0) {
        if (arg1 & 0x80000) var_r0 |= 1;
        if (arg1 & 0x40000) var_r0 |= 2;
        if (arg1 & 0x10000) var_r0 |= 4;
        if (arg1 & 0x20000) var_r0 |= 8;
    } else {
        if (arg1 & 0x80002) var_r0 |= 1;
        if (arg1 & 0x40001) var_r0 |= 2;
        if (arg1 & 0x10008) var_r0 |= 4;
        if (arg1 & 0x20004) var_r0 |= 8;
        if (arg1 & 0x10) var_r0 |= arg0[6];
    }
    if (arg1 & 0x200) var_r0 |= arg0[0];
    if (arg1 & 0x100) var_r0 |= arg0[1];
    if (arg1 & 0x400) var_r0 |= arg0[2];
    if (arg1 & 0x800) var_r0 |= arg0[3];
    if (arg1 & 0x40) var_r0 |= arg0[4];
    if (arg1 & 0x20) var_r0 |= arg0[5];
    return var_r0;
}

void inputClear(Chr *arg0) {
    arg0->padPrev = 0;
    arg0->padHeld = 0;
    arg0->padPressed = 0;
    arg0->padNew = 0;
    arg0->padReleased = 0;
    arg0->padRecent = 0;
    arg0->padRepeat = 0;
    arg0->padHolding = 0;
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

void inputInit(Chr *arg0, s32 unused) {
    ChrInput *t = &arg0->input;
    s16 *h = (s16 *)&arg0->input;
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
    inputClearHistory(arg0);
    cmdClear(arg0);
    cmdClearStates(arg0->comboStates);
    chrClearSpAtk(arg0);
    cmdResetStates(arg0->cmdStates);
    chrClearThrow(arg0);
    chrClearJpAtk(arg0);
}

s32 inputCheckGuard(Chr *p, s32 arg1) {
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

void inputUpdateTimers(Chr *arg0, s32 unused) {
    ChrInput *t = &arg0->input;
    u16 repeat = 0;
    u16 recent = 0;
    u16 held = 0;
    int i;

    if (arg0->chrState & 0x10) {
        arg0->padPressed = 0;
        arg0->padReleased = 0;
        arg0->padNew = 0;
        arg0->padHeld = 0;
        arg0->padPrev = 0;
        arg0->padRepeat = 0;
        arg0->padRecent = 0;
        arg0->padHolding = 0;
        return;
    }
    for (i = 0; i < 16; i++) {
        int mask = 1 << i;
        if (arg0->padPressed & mask) {
            if (t->off[i] <= t->idle && t->off[i] < 12) {
                repeat |= mask;
            }
            t->off[i] = 0;
            t->on[i] = 0;
        } else {
            if (arg0->padHeld & mask) {
                t->on[i]++;
                if (t->on[i] <= 16 && (arg0->padRepeat & mask)) {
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
    inputCheckGuard(arg0, 0);
    if (arg0->padPressed != 0) {
        t->idle = 0;
    } else {
        t->idle++;
    }
    arg0->padHolding = held;
    arg0->padRecent = recent;
    arg0->padRepeat = repeat;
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

void inputUpdate(Chr *arg0, int arg1) {
    s32 *temp_r4;
    s32 base;
    s32 angle;
    s32 flags;
    s32 front;
    s32 pad; /* needs 4 more bytes of frame here; cause unknown */
    s32 cur;

    front = 0;
    pad = 0;
    base = camGetAngleY(0);
    if (!(arg0->chrState & 0x10)) {
        pad = arg1;
        if ((arg0->stateFlags & 0x40) || (arg0->moveSetFlags & 0x10)) {
            angle = base + arg0->angle;
        } else {
            angle = base + arg0->modelAngle;
        }
        front = isAngleFront(angle);
        if (arg0->effectFlags & 0x2000) {
            front = !front;
        }
        if (arg0->control == 0) {
            pad = inputMapButtons(saveData.padMaps[arg0->index], arg1);
            if (front != 0) {
                /* Mirror: swap the left and right bits. */
                arg1 = pad & ~3;
                if (pad & 2) {
                    arg1 |= 1;
                }
                if (pad & 1) {
                    arg1 |= 2;
                }
                pad = arg1;
            }
            if (!(arg0->moveSetFlags & 0x400000) && ((arg0->chrFlags & 1) || (pad & 0x80))) {
                pad |= 0x400;
            }
        }
    }
    if ((arg0->chrFlags & 1) && (pad & 2)) {
        pad |= 0x80;
    }
    flags = arg0->moveSetFlags;
    if (flags & 0x80000000) {
        pad &= ~0x3A0F;
    }
    if (flags & 0x20000) {
        pad &= 0x3A0F;
    }
    if (front != 0) {
        pad |= 0x100;
    }
    cur = replayInput(arg0->index, pad, 0);
    temp_r4 = (s32 *) arg0->cpu;
    if (temp_r4 != NULL && (*temp_r4 & 0x40000)) {
        *temp_r4 &= ~0x40000;
        cur &= ~0x3A7F;
    }
    updatePad(arg0, cur);
}

void inputPrint(Chr *p, s32 unused) {
    dbgPrintf("%04x %04x %04x %04x %04x %04x\n", p->padHeld, p->padPressed, p->padReleased, p->padRecent, p->padRepeat, p->padHolding);
}

void inputPrintHistory(Chr *arg0, s32 unused) {
    ChrInput *in = &arg0->input;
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

void playerInit(Player *p, s32 index, s32 arg2) {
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
    playerInitSelection(p, arg2);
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

void fn_8003B7E0(Player *arg0, s32 arg1) {

}

void playerStartFight(Player *p, s32 unused1) {
    p->unk40 = 0;
    p->fightCount++;
    p->fightTime = 0;
}
