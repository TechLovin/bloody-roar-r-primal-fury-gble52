/* 0x8003AA6C-0x8003B800. Original file name unknown; boundaries from constant pools. */
#include "common.h"

void chrClearThrow(void *);
void chrClearJpAtk(void *);
void cmdClear(s16 *);
void chrClearSpAtk(u8 *);
typedef struct { u8 pad[0x88]; u16 buf[16]; s16 head; s16 tail; s16 idle; } InputHist;
extern u16 inputMapButtons(void *, s32);
typedef struct GSt { s32 pad0[4]; s32 f10; u8 pad14[0x40]; s32 f54; } GSt;
extern GSt lbl_801AAFF8;
extern s32 dbgPrintf(const char *, ...);
extern s16 lbl_801AA12C[];
extern s16 lbl_801AA188[];
s32 dbgPrintf(const char *fmt, ...);
void cmdClearStates(s16 *p);
extern u8 lbl_801AA6A0[];
void cmdClearStates(s16 *p);
extern u8 lbl_801AA6A0[];
extern s16 lbl_801AA12C[];
extern s16 lbl_801AA188[];
void cmdClear(s16 *base);
extern void playerInitSelection();
extern void fn_8003B7E0(u8 *, s32);
u16 inputMapButtons(void *p, s32 arg1);
typedef struct { u32 on[16]; u32 off[16]; u32 idle; u32 count; } InputTimer;

static inline void InputHist_Init(u8 *p) {
    InputHist *h = (InputHist *)(p + 0x2BC);
    int i;
    h->head = 0;
    h->tail = 0;
    h->idle = 0;
    for (i = 0; i < 16; i++) {
        h->buf[i] = 0;
    }
}

void inputInit(u8 *arg0, s32 unused) {
    extern void cmdResetStates(void *);
    InputTimer *t = (InputTimer *)(arg0 + 0x2BC);
    s16 *h = (s16 *)(arg0 + 0x2BC);
    int i;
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
    InputHist_Init(arg0);
    cmdClear((s16 *)arg0);
    cmdClearStates((s16 *)(arg0 + 0x508));
    chrClearSpAtk(arg0);
    cmdResetStates(arg0 + 0x37C);
    chrClearThrow(arg0);
    chrClearJpAtk(arg0);
}

s32 inputCheckGuard(void *arg0, s32 arg1) {
    char *p = arg0;
    char *q = p + 0x2BC;
    s32 r = 0;
    u16 t;
    if (*(u32 *)(p + 0x120) & 0x800) {
        t = *(u16 *)(p + 0x36E);
        if (((t & 0xF) == 0 || (t & 0xC)) && (*(u16 *)(p + 0x376) & 0x200)) {
            r = 1;
            if (*(u32 *)(q + 0x84) >= (u32)lbl_801AA188[0x30]) {
                r = 2;
            }
        }
    }
    t = *(u16 *)(p + 0x36E);
    if (((t & 0xF) == 0 || (t & 8)) && (*(u16 *)(p + 0x376) & 0x200)) {
        r = 1;
        if (*(u32 *)(q + 0x84) >= (u32)lbl_801AA188[0x30]) {
            r = 2;
        }
    }
    return r;
}

void playerInitSelection(void *, s32);
void inputResetGuard(void *arg0) {
    char *p = arg0;
    char *q = p + 0x2BC;
    s32 flags = *(s32 *)(p + 0x120);
    if (!(flags & 0x400000)) {
        *(s32 *)(q + 0x84) = 0;
    }
}

void inputUpdateTimers(u8 *arg0, s32 unused) {
    InputTimer *t = (InputTimer *)(arg0 + 0x2BC);
    u16 repeat = 0;
    u16 recent = 0;
    u16 held = 0;
    int i;

    if (*(u32 *)arg0 & 0x10) {
        *(u16 *)(arg0 + 0x370) = 0;
        *(u16 *)(arg0 + 0x374) = 0;
        *(u16 *)(arg0 + 0x372) = 0;
        *(u16 *)(arg0 + 0x36E) = 0;
        *(u16 *)(arg0 + 0x36C) = 0;
        *(u16 *)(arg0 + 0x378) = 0;
        *(u16 *)(arg0 + 0x376) = 0;
        *(u16 *)(arg0 + 0x37A) = 0;
        return;
    }
    for (i = 0; i < 16; i++) {
        int mask = 1 << i;
        if (*(u16 *)(arg0 + 0x370) & mask) {
            if (t->off[i] <= t->idle && t->off[i] < 12) {
                repeat |= mask;
            }
            t->off[i] = 0;
            t->on[i] = 0;
        } else {
            if (*(u16 *)(arg0 + 0x36E) & mask) {
                t->on[i]++;
                if (t->on[i] <= 16 && (*(u16 *)(arg0 + 0x378) & mask)) {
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
    if (*(u16 *)(arg0 + 0x370) != 0) {
        t->idle = 0;
    } else {
        t->idle++;
    }
    *(u16 *)(arg0 + 0x37A) = held;
    *(u16 *)(arg0 + 0x376) = recent;
    *(u16 *)(arg0 + 0x378) = repeat;
}

void inputUpdateHistory(void *p, int unused) {
    u8 *obj = p;
    InputHist *h = (InputHist *)(obj + 0x2BC);
    u16 cur = *(u16 *)(obj + 0x36E) & 0x27F;
    u16 prev = *(u16 *)(obj + 0x370) & 0x27F;
    s32 n;
    int i;

    if (*(s16 *)(obj + 0x368) >= 0x3C && prev != 0) {
        h->head = 0;
        h->tail = 0;
        h->idle = 0;
        for (i = 0; i < 16; i++) {
            h->buf[i] = 0;
        }
    }
    if (prev != 0) {
        h->idle = 0;
    } else if (h->idle <= 0x3C) {
        h->idle++;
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
static inline void updatePad(u8 *p, s32 pad) {
    u16 prev;
    *(u16 *)(p + 0x36C) = *(u16 *)(p + 0x36E);
    *(u16 *)(p + 0x36E) = pad;
    *(u16 *)(p + 0x372) = pad & (pad ^ *(u16 *)(p + 0x36C));
    prev = *(u16 *)(p + 0x36C);
    *(u16 *)(p + 0x374) = prev & (pad ^ prev);
    *(u16 *)(p + 0x370) = *(u16 *)(p + 0x372);
}

void inputUpdate(void *arg0, int arg1) {
    u16 inputMapButtons(void *, int);
    u16 replayInput(s32, u16, M2C_UNK);
    s32 camGetAngleY(M2C_UNK);
    s32 *temp_r4;
    s32 base;
    s32 angle;
    s32 flags;
    s32 front;
    s32 pad;
    s32 cur;

    front = 0;
    pad = 0;
    base = camGetAngleY(0);
    if (!(M2C_FIELD(arg0, s32 *, 0) & 0x10)) {
        pad = arg1;
        if ((M2C_FIELD(arg0, s32 *, 0x124) & 0x40) || (M2C_FIELD(arg0, s32 *, 0x128) & 0x10)) {
            angle = base + M2C_FIELD(arg0, s32 *, 0x18C);
        } else {
            angle = base + M2C_FIELD(arg0, s32 *, 0x190);
        }
        front = isAngleFront(angle);
        if (M2C_FIELD(arg0, s32 *, 0x134) & 0x2000) {
            front = !front;
        }
        if (M2C_FIELD(arg0, s32 *, 0x10) == 0) {
            pad = inputMapButtons(lbl_801AA6A0 + (M2C_FIELD(arg0, s32 *, 4) * 0x10) + 0x914, arg1);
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
            if (!(M2C_FIELD(arg0, s32 *, 0x128) & 0x400000) && ((M2C_FIELD(arg0, s32 *, 0x11C) & 1) || (pad & 0x80))) {
                pad |= 0x400;
            }
        }
    }
    if ((M2C_FIELD(arg0, s32 *, 0x11C) & 1) && (pad & 2)) {
        pad |= 0x80;
    }
    flags = M2C_FIELD(arg0, s32 *, 0x128);
    if (flags & 0x80000000) {
        pad &= ~0x3A0F;
    }
    if (flags & 0x20000) {
        pad &= 0x3A0F;
    }
    if (front != 0) {
        pad |= 0x100;
    }
    cur = replayInput(M2C_FIELD(arg0, s32 *, 4), pad, 0);
    temp_r4 = M2C_FIELD(arg0, s32 **, 0x3C);
    if (temp_r4 != NULL && (*temp_r4 & 0x40000)) {
        *temp_r4 &= ~0x40000;
        cur &= ~0x3A7F;
    }
    updatePad(arg0, cur);
}

void inputPrint(void *arg0, s32 unused) {
    char *p = arg0;
    dbgPrintf("%04x %04x %04x %04x %04x %04x\n", *(u16 *)(p + 0x36E), *(u16 *)(p + 0x370), *(u16 *)(p + 0x374), *(u16 *)(p + 0x376), *(u16 *)(p + 0x378), *(u16 *)(p + 0x37A));
}

void inputPrintHistory(u8 *arg0, s32 unused) {
    u8 *base = arg0 + 0x2bc;
    u8 buf2[8];
    u8 buf[8];
    s32 idx;
    s32 i = 0;
    idx = *(s16 *)(arg0 + 0x364) + 1;
    idx = idx % 16;
    for (; i < 16; i++) {
        u16 *e = (u16 *)(base + idx * 2 + 0x88);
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

void playerInit(void *arg0, s32 arg1, s32 arg2) {
    char *p = arg0;
    *(u16 *)p = 0;
    if (arg1 == 0) {
        *(u16 *)p |= 1;
    }
    if (arg1 == 1) {
        *(u16 *)p |= 1;
    }
    *(s16 *)(p + 4) = arg1;
    *(s16 *)(p + 6) = 0;
    *(s16 *)(p + 8) = 0;
    playerInitSelection(arg0, arg2);
    *(s32 *)(p + 0x14) = 0;
    *(s32 *)(p + 0x18) = 0;
    *(s32 *)(p + 0x1C) = 0;
    *(s16 *)(p + 0x10) = 0;
    *(s32 *)(p + 0x20) = 0;
    *(s32 *)(p + 0x24) = 0;
    *(s32 *)(p + 0x28) = 0;
    *(s16 *)(p + 0x2C) = 0x4B;
    *(s16 *)(p + 0x34) = 0;
    *(s32 *)(p + 0x38) = 0;
    *(s32 *)(p + 0x3C) = 0;
    *(s32 *)(p + 0x40) = 0;
    *(s32 *)(p + 0x44) = 0;
    *(s32 *)(p + 0x48) = 0;
    *(s32 *)(p + 0x4C) = 0;
    *(s32 *)(p + 0x50) = 0;
    *(s32 *)(p + 0x54) = 0;
    *(s32 *)(p + 0x58) = 0;
    *(s32 *)(p + 0x5C) = 0;
}

void playerInitSelection(void *p, s32 unused) {
    s16 *h = (s16 *)p;
    s32 *w = (s32 *)p;
    int base;
    int zero;
    int i;
    switch (h[2]) {
    case 0:
        base = 0x11;
        zero = 0;
        break;
    default:
        base = 0xB;
        zero = 0;
        break;
    }
    h[5] = base;
    h[6] = zero;
    h[7] = 0;
    w[0x60 / 4] = 0;
    for (i = 0; i < 9; i++) {
        w[0x64 / 4 + i] = (base + i) % 18;
    }
    for (i = 0; i < 9; i++) {
        w[0x88 / 4 + i] = zero;
    }
    h[0x2E / 2] = 0;
    h[0x30 / 2] = 0;
    h[0x32 / 2] = 0x1E00;
    w[0x14 / 4] = 0;
    w[0x18 / 4] = 0;
    w[0x58 / 4] = 0;
    w[0x1C / 4] &= 0xF;
    if (*(s32 *)((u8 *)&lbl_801AAFF8 + 0x68C) != 0 && (*(u32 *)((u8 *)lbl_801AA12C + 0x54) & 1)) {
        w[0x1C / 4] |= 0x10;
    }
    if (*(s32 *)((u8 *)&lbl_801AAFF8 + 0x68C) != 0 && (*(u32 *)((u8 *)lbl_801AA12C + 0x54) & 2)) {
        w[0x1C / 4] |= 0x20;
    }
    if (*(s32 *)((u8 *)&lbl_801AAFF8 + 0x68C) != 0 && (*(u32 *)((u8 *)lbl_801AA12C + 0x54) & 4)) {
        w[0x1C / 4] |= 0x40;
    }
}

void fn_8003B7E0(u8 *arg0, s32 arg1) {

}

void playerStartFight(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0x40) = 0;
    M2C_FIELD(arg0, s32 *, 0x4C) = (s32) (M2C_FIELD(arg0, s32 *, 0x4C) + 1);
    M2C_FIELD(arg0, s32 *, 0x5C) = 0;
}
