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
    return offset == 0 ? NULL : (void *)(vm->data->base + offset);
}

void fn_800415EC(CmdPlayer *p, int arg1) {
    extern s32 fn_8003625C();
    CmdStep *n;
    int i;
    u16 inp;
    CmdState *s = p->cmdStates;
    CmdEntry *e = p->cmds;
    CmdVm *vm;
    int idx;
    s32 offset;

    if (e == NULL) return;
    if (p->unk38 == NULL) return;
    if (p->unk120 & 0x8000) return;

    for (i = 0; i < 48; i++, s++, e++) {
        if (e->flags == 0) break;
        if ((e->flags & 0x100000) && ((CmdGame *)lbl_801A8D78)->unk1364 == 0) continue;
    retry:
        idx = s->step - 1;
        if (idx < 0) idx = 0;
        offset = e->steps + idx * sizeof(CmdStep);
        vm = &p->unk30->vm;
        if (offset == 0) {
            n = NULL;
        } else {
            n = (CmdStep *)(vm->data->base + offset);
        }
        switch (n->type) {
        case 9:
            s->step = 0;
            if (e->flags & 0x80000) {
                if (p->unk20 & 0xF0) goto accept;
                continue;
            }
            if ((e->flags & 0x40) && !(p->unk20 & 0xF0)) {
                if (e->flags & 0x80) continue;
                if (fn_8003625C(p, 0) == 0) continue;
            }
        accept:
            if (e->flags & 0x80) {
                if ((e->flags & 0x3000) != 0x3000) {
                    if (e->flags & 0x1000) {
                        if (p->unk38->unk124 & 0x400000) continue;
                        if (e->flags & 0x200000) {
                            if ((e->flags & 0x200) && !(p->unk38->unk120 & 1)) continue;
                            if ((e->flags & 0x400) && !(p->unk38->unk120 & 0x30)) continue;
                        }
                    }
                    if (e->flags & 0x2000) {
                        if (!(p->unk38->unk124 & 0x400000)) continue;
                        if (e->flags & 0x200000) {
                            if ((e->flags & 0x200) && !(p->unk38->unk120 & 1)) continue;
                            if ((e->flags & 0x400) && !(p->unk38->unk120 & 0x30)) continue;
                        }
                    }
                }
                if (p->unk120 & 0x800) continue;
                if (p->unk7D8 & 0x8000) continue;
                if (p->unk7E4 >= i) continue;
                p->unk7D8 = e->flags;
                p->unk7DC = e->unk4;
                p->unk7DE = e->unk6;
                p->unk7E0 = 0.1 * e->unkC;
                p->unk7E4 = i;
            } else if (e->flags & 0x100) {
                if (!(p->unk120 & 0x800)) continue;
                if (p->unk7D8 & 0x8000) continue;
                if (p->unk7E4 >= i) continue;
                p->unk7D8 = e->flags;
                p->unk7DC = e->unk4;
                p->unk7DE = e->unk6;
                p->unk7E0 = 0.1 * e->unkC;
                p->unk7E4 = i;
            } else if (e->flags & 0x10000) {
                if (!(p->unk120 & 0x1000)) continue;
                if (e->flags & 0x20000) {
                    if (p->unk120 & 0x2800) continue;
                    if (p->unk7EC >= e->unk4) continue;
                    p->unk7E8 = e->flags;
                    p->unk7EC = e->unk4;
                    p->unk7EE = e->unk6;
                    p->unk7F0 = 0.1 * -e->unkC;
                    if (p->unk11C & 0x20) {
                        p->unk7F0 *= 0.5f;
                    } else if (p->unk11C & 0x40) {
                        p->unk7F0 = 7.0f * p->unk7F0 / 8.0f;
                    }
                } else if (e->flags & 0x40000) {
                    if (!(p->unk120 & 0x2000)) continue;
                    if (p->unk120 & 0x80000010) continue;
                    if (p->unk7EC >= e->unk4) continue;
                    p->unk7E8 = e->flags;
                    p->unk7EC = e->unk4;
                    p->unk7EE = e->unk6;
                    p->unk7F0 = 0.1 * -e->unkC;
                    if (p->unk11C & 0x20) {
                        p->unk7F0 *= 0.5f;
                    } else if (p->unk11C & 0x40) {
                        p->unk7F0 = 7.0f * p->unk7F0 / 8.0f;
                    }
                } else {
                    if (!(p->unk120 & 0x800)) continue;
                    if (p->unk7EC >= e->unk4) continue;
                    p->unk7E8 = e->flags;
                    p->unk7EC = e->unk4;
                    p->unk7EE = e->unk6;
                    p->unk7F0 = 0.1 * -e->unkC;
                    if (p->unk11C & 0x20) {
                        p->unk7F0 *= 0.5f;
                    } else if (p->unk11C & 0x40) {
                        p->unk7F0 = 7.0f * p->unk7F0 / 8.0f;
                    }
                }
            } else {
                if (p->unk504 >= e->unk4) continue;
                p->unk500 = e->flags;
                p->unk504 = e->unk4;
                p->unk506 = e->unk6;
            }
            continue;
        case 0:
            inp = p->unk36E;
            break;
        case 1:
            inp = p->unk370;
            break;
        case 2:
            inp = p->unk376;
            break;
        case 3:
            inp = p->unk37A;
            break;
        case 4:
            inp = p->unk378;
            break;
        case 5:
            inp = (p->unk36E & 0xF) | (p->unk370 & 0x270);
            break;
        case 6:
            inp = (p->unk36E & 0xF) | (p->unk370 & 0x270);
            if (inp & 0x200) break;
            goto fail;
        case 7:
            inp = (p->unk36E & 0xF) | (p->unk376 & 0x270);
            break;
        case 8:
            inp = (p->unk36E & 0x4F) | (p->unk370 & 0x230);
            break;
        }
        if (!(p->unk20 & 0xF0) && fn_8003625C(p, 0) == 0) {
            inp &= ~0x40;
        }
        if (n->value == (inp & n->mask)) {
            if (s->step == 0) {
                s->step++;
                s->held = s->missed = s->total = 0;
            }
            s->held++;
            if (s->held >= n->hold) {
                s->step++;
                s->held = 0;
                s->missed = 0;
                goto retry;
            }
            s->total++;
            if (s->total >= e->limit) {
                s->step = 0;
            }
        } else {
        fail:
            if (s->step != 0) {
                s->missed++;
                if (s->missed >= n->maxMiss) {
                    s->step = 0;
                }
                s->total++;
                if (s->total >= e->limit) {
                    s->step = 0;
                }
            }
        }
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
