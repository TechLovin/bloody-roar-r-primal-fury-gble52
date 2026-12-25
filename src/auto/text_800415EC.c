/* 0x800415EC-0x80041CD8. Original file name unknown; boundaries from constant pools. */
#include "common.h"
#include "auto/text_800086DC.h"
#include "auto/text_8000984C.h"
#include "auto/text_800315DC.h"
#include "auto/text_8003B800.h"
#include "auto/text_800415EC.h"
#include "auto/text_8006BEF8.h"

/* One step of a command: the input it wants and for how long. */
typedef struct CmdStep {
    /* 0x0 */ s16 hold;
    /* 0x2 */ s16 maxMiss;
    /* 0x4 */ s16 type;
    /* 0x6 */ u16 mask;
    /* 0x8 */ u16 value;
} CmdStep;

void spAtkUpdate(Chr *p, int arg1) {
    CmdStep *n;
    int i;
    u16 inp;
    CmdState *s = p->cmdStates;
    CmdEntry *e = p->cmds;
    Script *vm;
    int idx;
    s32 offset;

    if (e == NULL) return;
    if (p->enemy == NULL) return;
    if (p->actionFlags & 0x8000) return;

    for (i = 0; i < 48; i++, s++, e++) {
        if (e->flags == 0) break;
        if ((e->flags & 0x100000) && sysWork.country == 0) continue;
    retry:
        idx = s->step - 1;
        if (idx < 0) idx = 0;
        offset = e->steps + idx * sizeof(CmdStep);
        vm = &p->script->script;
        if (offset == 0) {
            n = NULL;
        } else {
            n = (CmdStep *)(SCR_MAIN(vm)->script.code + offset);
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

void chrPrintSpAtk(Chr *arg0, s32 unused1) {
    dbgPrintf("SPATK(%04X,%02X,%d)\n", arg0->spAtkFlags, arg0->spAtkPriority, arg0->spAtkTime);
}

void chrPrintJpAtk(Chr *arg0, s32 unused1) {
    dbgPrintf("JPATK(%04X,%02X,%d)\n", arg0->jpAtkFlags, arg0->jpAtkPriority, arg0->jpAtkTime);
}

void chrPrintThrow(Chr *arg0, s32 unused1) {
    dbgPrintf("THROW(%04X,%02X,%d) CNT%x\n", arg0->throwFlags, arg0->throwPriority, arg0->throwInputTime, arg0->throwTime);
}
