/* 0x800415EC-0x80041CD8. Original file name unknown; boundaries from constant pools. */
#include "common.h"

extern s32 fn_80008924(const char *, ...);
extern u8 lbl_801A8D78[];
s32 fn_80008924(const char *fmt, ...);
s32 fn_8003625C(void *arg0);

/* One step of a command: the input it wants and for how long. */
typedef struct CmdStep {
    /* 0x0 */ s16 hold;
    /* 0x2 */ s16 maxMiss;
    /* 0x4 */ s16 type;
    /* 0x6 */ u16 mask;
    /* 0x8 */ u16 value;
} CmdStep;

/* Progress of one command. */
typedef struct CmdState {
    /* 0x0 */ s16 step;
    /* 0x2 */ s16 held;
    /* 0x4 */ s16 missed;
    /* 0x6 */ s16 total;
} CmdState;

typedef struct CmdEntry {
    /* 0x00 */ u32 flags;
    /* 0x04 */ s16 unk4;
    /* 0x06 */ s16 unk6;
    /* 0x08 */ s16 limit;
    /* 0x0C */ f32 unkC;
    /* 0x10 */ s32 steps;
} CmdEntry;

typedef struct CmdData {
    /* 0x00 */ u8 pad0[0x5C];
    /* 0x5C */ s32 base;
} CmdData;

typedef struct CmdVm {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ CmdData *data;
} CmdVm;

typedef struct CmdOwner {
    /* 0x00 */ u8 pad0[8];
    /* 0x08 */ CmdVm vm;
} CmdOwner;

typedef struct CmdPlayer {
    /* 0x000 */ u8 pad0[0x20];
    /* 0x020 */ u32 unk20;
    /* 0x024 */ u8 pad24[0xC];
    /* 0x030 */ CmdOwner *unk30;
    /* 0x034 */ u8 pad34[4];
    /* 0x038 */ struct CmdPlayer *unk38;
    /* 0x03C */ u8 pad3C[0xE0];
    /* 0x11C */ u32 unk11C;
    /* 0x120 */ u32 unk120;
    /* 0x124 */ u32 unk124;
    /* 0x128 */ u8 pad128[0x246];
    /* 0x36E */ u16 unk36E;
    /* 0x370 */ u16 unk370;
    /* 0x372 */ u8 pad372[4];
    /* 0x376 */ u16 unk376;
    /* 0x378 */ u16 unk378;
    /* 0x37A */ u16 unk37A;
    /* 0x37C */ CmdState cmdStates[48];
    /* 0x4FC */ CmdEntry *cmds;
    /* 0x500 */ u32 unk500;
    /* 0x504 */ s16 unk504;
    /* 0x506 */ s16 unk506;
    /* 0x508 */ u8 pad508[0x2D0];
    /* 0x7D8 */ u32 unk7D8;
    /* 0x7DC */ s16 unk7DC;
    /* 0x7DE */ s16 unk7DE;
    /* 0x7E0 */ f32 unk7E0;
    /* 0x7E4 */ s16 unk7E4;
    /* 0x7E8 */ u32 unk7E8;
    /* 0x7EC */ s16 unk7EC;
    /* 0x7EE */ s16 unk7EE;
    /* 0x7F0 */ f32 unk7F0;
} CmdPlayer;

typedef struct CmdGame {
    /* 0x0000 */ u8 pad0[0x1364];
    /* 0x1364 */ s32 unk1364;
} CmdGame;

static inline void *cmdPtr(CmdVm *vm, s32 offset) {
    if (offset == 0) {
        return NULL;
    }
    return (void *)(vm->data->base + offset);
}

void fn_800415EC(void *arg0, int arg1) {
    extern s32 fn_8003625C();
    u8 *p = arg0;
    s16 *s = (s16 *)(p + 0x37c);
    u32 *e = *(u32 **)(p + 0x4fc);
    int i;
    u16 inp;
    s16 *n;
#define HITA() do { \
        if (*(u32 *)(p + 0x7d8) & 0x8000) goto next; \
        if (*(s16 *)(p + 0x7e4) < i) goto next; \
        *(u32 *)(p + 0x7d8) = fl; \
        *(s16 *)(p + 0x7dc) = ((s16 *)e)[2]; \
        *(s16 *)(p + 0x7de) = ((s16 *)e)[3]; \
        *(f32 *)(p + 0x7e0) = 0.1 * *(f32 *)(e + 3); \
        *(s16 *)(p + 0x7e4) = i; \
    } while (0)
#define HITB() do { \
        if (*(s16 *)(p + 0x7ec) >= ((s16 *)e)[2]) goto next; \
        *(u32 *)(p + 0x7e8) = fl; \
        *(s16 *)(p + 0x7ec) = ((s16 *)e)[2]; \
        *(s16 *)(p + 0x7ee) = ((s16 *)e)[3]; \
        *(f32 *)(p + 0x7f0) = 0.1 * -*(f32 *)(e + 3); \
        if (*(u32 *)(p + 0x11c) & 0x20) { \
            *(f32 *)(p + 0x7f0) = *(f32 *)(p + 0x7f0) * 0.5f; \
        } else if (*(u32 *)(p + 0x11c) & 0x40) { \
            *(f32 *)(p + 0x7f0) = 7.0f * *(f32 *)(p + 0x7f0) * 0.125f; \
        } \
    } while (0)
    if (e == NULL || *(u32 *)(p + 0x38) == 0 || (*(u32 *)(p + 0x120) & 0x8000)) {
        return;
    }
    for (i = 0; i < 0x30; i++, s += 4, e += 5) {
        u32 fl = e[0];
        if (fl == 0) {
            return;
        }
        if ((fl & 0x100000) && *(s32 *)(lbl_801A8D78 + 0x1364) == 0) {
            continue;
        }
        while (1) {
            s32 idx = s[0] - 1;
            s32 off;
            u8 *base;
            if (idx < 0) {
                idx = 0;
            }
            base = *(u8 **)(p + 0x30) + 8;
            off = e[4] + idx * 10;
            if (off == 0) {
                n = NULL;
            } else {
                n = (s16 *)(*(u32 *)(*(u8 **)(base + 0x10) + 0x5c) + off);
            }
            switch (n[2]) {
            case 0: inp = *(u16 *)(p + 0x36e); break;
            case 1: inp = *(u16 *)(p + 0x370); break;
            case 2: inp = *(u16 *)(p + 0x376); break;
            case 3: inp = *(u16 *)(p + 0x37a); break;
            case 4: inp = *(u16 *)(p + 0x378); break;
            case 5: inp = (*(u16 *)(p + 0x370) & 0x270) | (*(u16 *)(p + 0x36e) & 0xf); break;
            case 6:
                inp = (*(u16 *)(p + 0x370) & 0x270) | (*(u16 *)(p + 0x36e) & 0xf);
                if (!(inp & 0x40)) goto fail;
                break;
            case 7: inp = (*(u16 *)(p + 0x376) & 0x270) | (*(u16 *)(p + 0x36e) & 0xf); break;
            case 8: inp = (*(u16 *)(p + 0x36e) & 0x4f) | (*(u16 *)(p + 0x370) & 0x230); break;
            case 9:
                s[0] = 0;
                if (fl & 0x80000) {
                    if (!(*(u32 *)(p + 0x20) & 0xf0)) goto next;
                } else if ((fl & 0x40) && !(*(u32 *)(p + 0x20) & 0xf0) && (fl & 0x80)) {
                    goto next;
                }
                if (fn_8003625C(p, 0) == 0) goto next;
                fl = e[0];
                if (fl & 0x80) {
                    if ((fl & 0x3000) != 0x3000) {
                        if (fl & 0x1000) {
                            u8 *q = *(u8 **)(p + 0x38);
                            if (*(u32 *)(q + 0x124) & 0x400000) goto next;
                            if (fl & 0x200000) {
                                if ((fl & 0x200) && !(*(u32 *)(q + 0x120) & 1)) goto next;
                                if ((fl & 0x400) && !(*(u32 *)(q + 0x120) & 0x30)) goto next;
                            }
                        }
                        if (fl & 0x2000) {
                            u8 *q = *(u8 **)(p + 0x38);
                            if (!(*(u32 *)(q + 0x124) & 0x400000)) goto next;
                            if (fl & 0x200000) {
                                if ((fl & 0x200) && !(*(u32 *)(q + 0x120) & 1)) goto next;
                                if ((fl & 0x400) && !(*(u32 *)(q + 0x120) & 0x30)) goto next;
                            }
                        }
                    }
                    if (*(u32 *)(p + 0x120) & 0x800) goto next;
                    HITA();
                } else if (fl & 0x100) {
                    if (!(*(u32 *)(p + 0x120) & 0x800)) goto next;
                    HITA();
                } else if (fl & 0x10000) {
                    u32 r4 = *(u32 *)(p + 0x120);
                    if (!(r4 & 0x1000)) goto next;
                    if (fl & 0x20000) {
                        if (r4 & 0x2800) goto next;
                        HITB();
                    } else if (fl & 0x40000) {
                        if (!(r4 & 0x4000)) goto next;
                        if (r4 & 0x80000010) goto next;
                        HITB();
                    } else {
                        if (!(r4 & 0x800)) goto next;
                        HITB();
                    }
                } else {
                    if (*(s16 *)(p + 0x504) >= ((s16 *)e)[2]) goto next;
                    *(u32 *)(p + 0x500) = fl;
                    *(s16 *)(p + 0x504) = ((s16 *)e)[2];
                    *(s16 *)(p + 0x506) = ((s16 *)e)[3];
                }
                goto next;
            default: break;
            }
            if (!(*(u32 *)(p + 0x20) & 0xf0) && fn_8003625C(p, 0) == 0) {
                inp &= ~0x40;
            }
            if (n[4] != (inp & n[3])) goto fail;
            if (s[0] == 0) {
                s[0] = 1;
                s[3] = 0;
                s[2] = 0;
                s[1] = 0;
            }
            s[1]++;
            if (s[1] < n[0]) {
                s[3]++;
                if (s[3] >= (s16)e[2]) s[0] = 0;
                break;
            }
            s[0]++;
            s[1] = 0;
            s[2] = 0;
            continue;
        fail:
            if (s[0] != 0) {
                s[2]++;
                if (s[2] >= n[1]) s[0] = 0;
                s[3]++;
                if (s[3] >= (s16)e[2]) s[0] = 0;
            }
            break;
        }
    next:;
    }
}

extern char lbl_8017F380[], lbl_8017F398[], lbl_8017F3B0[];
void fn_80041C20(char *arg0) {
    fn_80008924(lbl_8017F380, *(s32 *)(arg0 + 0x500), *(s16 *)(arg0 + 0x504), *(s16 *)(arg0 + 0x506));
}

void fn_80041C5C(char *arg0) {
    fn_80008924(lbl_8017F398, *(s32 *)(arg0 + 0x7E8), *(s16 *)(arg0 + 0x7EC), *(s16 *)(arg0 + 0x7EE));
}

void fn_80041C98(char *arg0) {
    fn_80008924(lbl_8017F3B0, *(s32 *)(arg0 + 0x7D8), *(s16 *)(arg0 + 0x7DC), *(s16 *)(arg0 + 0x7DE), *(s32 *)(arg0 + 0x2B0));
}
