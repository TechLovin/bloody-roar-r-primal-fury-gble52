/* 0x800415EC-0x80041CD8. Original file name unknown; boundaries from constant pools. */
#include "common.h"

extern s32 dbgPrintf(const char *, ...);
extern u8 sysWork[];
s32 dbgPrintf(const char *fmt, ...);
s32 gaugeIsReady(void *arg0);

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
    /* 0x04 */ s16 priority;
    /* 0x06 */ s16 time;
    /* 0x08 */ s16 limit;
    /* 0x0C */ f32 dist;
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
    /* 0x020 */ u32 form;
    /* 0x024 */ u8 pad24[0xC];
    /* 0x030 */ CmdOwner *script;
    /* 0x034 */ u8 pad34[4];
    /* 0x038 */ struct CmdPlayer *enemy;
    /* 0x03C */ u8 pad3C[0xE0];
    /* 0x11C */ u32 chrFlags;
    /* 0x120 */ u32 actionFlags;
    /* 0x124 */ u32 stateFlags;
    /* 0x128 */ u8 pad128[0x246];
    /* 0x36E */ u16 padHeld;
    /* 0x370 */ u16 padPressed;
    /* 0x372 */ u8 pad372[4];
    /* 0x376 */ u16 padRecent;
    /* 0x378 */ u16 padRepeat;
    /* 0x37A */ u16 padHolding;
    /* 0x37C */ CmdState cmdStates[48];
    /* 0x4FC */ CmdEntry *cmds;
    /* 0x500 */ u32 spAtkFlags;
    /* 0x504 */ s16 spAtkPriority;
    /* 0x506 */ s16 spAtkTime;
    /* 0x508 */ u8 pad508[0x2D0];
    /* 0x7D8 */ u32 throwFlags;
    /* 0x7DC */ s16 throwPriority;
    /* 0x7DE */ s16 throwInputTime;
    /* 0x7E0 */ f32 throwDist;
    /* 0x7E4 */ s16 throwIndex;
    /* 0x7E8 */ u32 jpAtkFlags;
    /* 0x7EC */ s16 jpAtkPriority;
    /* 0x7EE */ s16 jpAtkTime;
    /* 0x7F0 */ f32 jpAtkDist;
} CmdPlayer;

typedef struct CmdGame {
    /* 0x0000 */ u8 pad0[0x1364];
    /* 0x1364 */ s32 unk1364;
} CmdGame;

void spAtkUpdate(CmdPlayer *p, int arg1) {
    extern s32 gaugeIsReady();
    CmdStep *n;
    int i;
    u16 inp;
    CmdState *s = p->cmdStates;
    CmdEntry *e = p->cmds;
    CmdVm *vm;
    int idx;
    s32 offset;

    if (e == NULL) return;
    if (p->enemy == NULL) return;
    if (p->actionFlags & 0x8000) return;

    for (i = 0; i < 48; i++, s++, e++) {
        if (e->flags == 0) break;
        if ((e->flags & 0x100000) && ((CmdGame *)sysWork)->unk1364 == 0) continue;
    retry:
        idx = s->step - 1;
        if (idx < 0) idx = 0;
        offset = e->steps + idx * sizeof(CmdStep);
        vm = &p->script->vm;
        if (offset == 0) {
            n = NULL;
        } else {
            n = (CmdStep *)(vm->data->base + offset);
        }
        switch (n->type) {
        case 0:
            s->step = 0;
            if (e->flags & 0x80000) {
                if (p->form & 0xF0) goto accept;
                continue;
            }
            if ((e->flags & 0x40) && !(p->form & 0xF0)) {
                if (e->flags & 0x80) continue;
                if (gaugeIsReady(p, 0) == 0) continue;
            }
        accept:
            if (e->flags & 0x80) {
                if ((e->flags & 0x3000) != 0x3000) {
                    if (e->flags & 0x1000) {
                        if (p->enemy->stateFlags & 0x400000) continue;
                        if (e->flags & 0x200000) {
                            if ((e->flags & 0x200) && !(p->enemy->actionFlags & 1)) continue;
                            if ((e->flags & 0x400) && !(p->enemy->actionFlags & 0x30)) continue;
                        }
                    }
                    if (e->flags & 0x2000) {
                        if (!(p->enemy->stateFlags & 0x400000)) continue;
                        if (e->flags & 0x200000) {
                            if ((e->flags & 0x200) && !(p->enemy->actionFlags & 1)) continue;
                            if ((e->flags & 0x400) && !(p->enemy->actionFlags & 0x30)) continue;
                        }
                    }
                }
                if (p->actionFlags & 0x800) continue;
                if (p->throwFlags & 0x8000) continue;
                if (p->throwIndex >= i) continue;
                p->throwFlags = e->flags;
                p->throwPriority = e->priority;
                p->throwInputTime = e->time;
                p->throwDist = 0.1 * e->dist;
                p->throwIndex = i;
            } else if (e->flags & 0x100) {
                if (!(p->actionFlags & 0x800)) continue;
                if (p->throwFlags & 0x8000) continue;
                if (p->throwIndex >= i) continue;
                p->throwFlags = e->flags;
                p->throwPriority = e->priority;
                p->throwInputTime = e->time;
                p->throwDist = 0.1 * e->dist;
                p->throwIndex = i;
            } else if (e->flags & 0x10000) {
                if (!(p->actionFlags & 0x1000)) continue;
                if (e->flags & 0x20000) {
                    if (p->actionFlags & 0x2800) continue;
                    if (p->jpAtkPriority >= e->priority) continue;
                    p->jpAtkFlags = e->flags;
                    p->jpAtkPriority = e->priority;
                    p->jpAtkTime = e->time;
                    p->jpAtkDist = 0.1 * -e->dist;
                    if (p->chrFlags & 0x20) {
                        p->jpAtkDist *= 0.5f;
                    } else if (p->chrFlags & 0x40) {
                        p->jpAtkDist = 7.0f * p->jpAtkDist / 8.0f;
                    }
                } else if (e->flags & 0x40000) {
                    if (!(p->actionFlags & 0x2000)) continue;
                    if (p->actionFlags & 0x80000010) continue;
                    if (p->jpAtkPriority >= e->priority) continue;
                    p->jpAtkFlags = e->flags;
                    p->jpAtkPriority = e->priority;
                    p->jpAtkTime = e->time;
                    p->jpAtkDist = 0.1 * -e->dist;
                    if (p->chrFlags & 0x20) {
                        p->jpAtkDist *= 0.5f;
                    } else if (p->chrFlags & 0x40) {
                        p->jpAtkDist = 7.0f * p->jpAtkDist / 8.0f;
                    }
                } else {
                    if (!(p->actionFlags & 0x800)) continue;
                    if (p->jpAtkPriority >= e->priority) continue;
                    p->jpAtkFlags = e->flags;
                    p->jpAtkPriority = e->priority;
                    p->jpAtkTime = e->time;
                    p->jpAtkDist = 0.1 * -e->dist;
                    if (p->chrFlags & 0x20) {
                        p->jpAtkDist *= 0.5f;
                    } else if (p->chrFlags & 0x40) {
                        p->jpAtkDist = 7.0f * p->jpAtkDist / 8.0f;
                    }
                }
            } else {
                if (p->spAtkPriority >= e->priority) continue;
                p->spAtkFlags = e->flags;
                p->spAtkPriority = e->priority;
                p->spAtkTime = e->time;
            }
            continue;
        case 1:
            inp = p->padHeld;
            break;
        case 2:
            inp = p->padPressed;
            break;
        case 3:
            inp = p->padRecent;
            break;
        case 4:
            inp = p->padHolding;
            break;
        case 5:
            inp = p->padRepeat;
            break;
        case 6:
            inp = (p->padHeld & 0xF) | (p->padPressed & 0x270);
            break;
        case 7:
            inp = (p->padHeld & 0xF) | (p->padPressed & 0x270);
            if (inp & 0x200) break;
            goto fail;
        case 8:
            inp = (p->padHeld & 0xF) | (p->padRecent & 0x270);
            break;
        case 9:
            inp = (p->padHeld & 0x4F) | (p->padPressed & 0x230);
            break;
        }
        if (!(p->form & 0xF0) && gaugeIsReady(p, 0) == 0) {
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

void chrPrintSpAtk(char *arg0) {
    dbgPrintf("SPATK(%04X,%02X,%d)\n", *(s32 *)(arg0 + 0x500), *(s16 *)(arg0 + 0x504), *(s16 *)(arg0 + 0x506));
}

void chrPrintJpAtk(char *arg0) {
    dbgPrintf("JPATK(%04X,%02X,%d)\n", *(s32 *)(arg0 + 0x7E8), *(s16 *)(arg0 + 0x7EC), *(s16 *)(arg0 + 0x7EE));
}

void chrPrintThrow(char *arg0) {
    dbgPrintf("THROW(%04X,%02X,%d) CNT%x\n", *(s32 *)(arg0 + 0x7D8), *(s16 *)(arg0 + 0x7DC), *(s16 *)(arg0 + 0x7DE), *(s32 *)(arg0 + 0x2B0));
}
