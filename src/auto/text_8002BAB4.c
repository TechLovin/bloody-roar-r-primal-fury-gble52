/* 0x8002BAB4-0x8002E124. Original file name unknown; boundaries from constant pools. */
#include "common.h"
#include "auto/text_80007778.h"
#include "auto/text_8000984C.h"
#include "auto/text_8000A300.h"
#include "auto/text_80021D60.h"
#include "auto/text_80022F58.h"
#include "auto/text_8002BAB4.h"
#include "auto/text_80036294.h"
#include "auto/text_8003A81C.h"
#include "auto/text_8003CC08.h"
#include "auto/text_8003DD68.h"
#include "auto/text_80089318.h"
#include "game/d_put.h"
#include "string.h"

#define FLD(p, o, t) (*(t *)((u8 *)(p) + (o)))


/* Restart the HUD object in the variable `obj` on animation `anim`. */
#define HUD_SET_ANIM(obj, anim) \
    do { \
        (obj)->flags &= ~0x8000; \
        (obj)->cmdStart = (obj)->cmd = (anim); \
        (obj)->wait = 0; \
    } while (0)

/* The same for an object that has to be loaded first. */
#define HUD_SET_ICON_ANIM(icon, anim) \
    do { \
        Obj2d *_icon = (icon); \
        HUD_SET_ANIM(_icon, anim); \
    } while (0)


#define BE_SC(n, d) ((f32)(n) * (100.0f / (f32)(d) / 100.0f))

static char *trainingLabels[2][5] = {
    {
        "BASE DMG",
        "COMBO DMG",
        "MAX COMBO DMG",
        "TOTAL DMG",
        "MAX COMBO",
    },
    {
        "     BASE DMG",
        "    COMBO DMG",
        "MAX COMBO DMG",
        "    TOTAL DMG",
        "    MAX COMBO",
    },
};
s32 hudTaskTraining(Hud *p, u32 arg);
/* One controller's input this frame. */
void *hudCreate(s32 arg0, s32 arg1) {
    void *r;
    switch (arg0) {
    case 0:
        if (arg1 == 0) {
            r = taskCreate(9, hudTask, sizeof(Hud));
        } else {
            r = taskCreateFirst(9, hudTask, sizeof(Hud));
        }
        break;
    case 1:
        if (arg1 == 0) {
            r = taskCreate(9, hudTaskTraining, sizeof(Hud));
        } else {
            r = taskCreateFirst(9, hudTaskTraining, sizeof(Hud));
        }
        break;
    }
    if (r != NULL) {
        memset(r, 0, sizeof(Hud));
        ((Hud *) r)->chrs[0] = gameWork.chrs[0];
        ((Hud *) r)->chrs[1] = gameWork.chrs[1];
        return r;
    }
    return NULL;
}


#define CHK5(o) if (gameWork.fight->state != 5) FLD(o, 4, u32) &= ~0x10000

s32 hudTask(Hud *hud, u32 msg) {
    s32 v = gameWork.fight->state;
    if (msg != 0) {
        if (msg & 1) {
            hud->state = 0xF0;
            return 1;
        }
        return 0;
    }
    switch (hud->state) {
    case 0xF2: case 0xF3: case 0xF4: case 0xF5: case 0xF6: case 0xF7:
        (void)hud->state;
        break;
    case 0:
        hud->state = 1;
        break;
    case 1:
        if (pauseState.active == 0) {
            if (v >= 1 && v <= 5) {
                hudUpdateLife(hud);
            }
            if (v >= 1 && v <= 5 && fn_8003FFA8(-1) == 0) {
                hudUpdateBeast(hud);
            }
            if (v >= 4 && v <= 5) {
                if (fn_8003FFA8(-1) == 0) {
                    hudUpdateCombo(hud);
                } else {
                    hud->flags &= ~0x820;
                }
            }
        }
        break;
    case 0xF0:
        hud->state = 0xF1;
        break;
    case 0xF1:
        hud->state = -1;
        taskDelete(hud);
        break;
    }
    return 0;
}


static inline void hudUpdate(Hud *self, Chr *A, Chr *B, HudCombo *p, u32 flag)
{
    s32 hp = B->hitCount + B->addedHits;
    if (A->pendingDamage > 0) {
        p->damage = A->pendingDamage;
        p->totalDamage = p->totalDamage + A->pendingDamage;
        p->showTime = 60;
    }
    if (A->stateFlags & 0x20000000) {
        if (hp > 1) {
            Obj2d *i;
            s32 t;
            s32 v;
            s32 pad[2];
            if (hp > 99) v = 99; else v = hp;
            if (p->hits != hp) {
                i = p->unitsDigit;
                i->image = v % 10;
                i->flags &= ~0x8000;
                i->cmdStart = i->cmd = p->cmdUnits;
                i->wait = 0;
            }
            t = v / 10;
            if (t != 0 && p->tens != t) {
                i = p->tensDigit;
                i->image = t;
                i->flags &= ~0x8000;
                i->cmdStart = i->cmd = p->cmdTens;
                i->wait = 0;
                p->tens = t;
            }
            if ((hp == 2 && hp != p->hits) || (hp - p->hits != 1 && hp != p->hits)) {
                Obj2d *i = p->label;
                i->flags &= ~0x8000;
                i->cmdStart = i->cmd = p->cmdLabel;
                i->wait = 0;
                self->flags |= flag;
            }
            if (!(self->flags & flag)) {
                Obj2d *i = p->label;
                i->color = -1;
                i->flags &= ~0x10000;
                i = p->unitsDigit;
                i->flags &= ~0x10000;
                i = p->tensDigit;
                i->flags &= ~0x10000;
                self->flags |= flag;
            }
            {
                s32 m = p->maxHits;
                if (hp > m) m = hp;
                p->maxHits = m;
            }
            if (A->pendingDamage > 0) {
                p->comboDamage += A->pendingDamage;
                p->maxComboDamage = (p->comboDamage > p->maxComboDamage) ? p->comboDamage : p->maxComboDamage;
            }
            p->showTime = 60;
        } else if (hp == 1) {
            if (A->pendingDamage > 0) {
                p->comboDamage = A->pendingDamage;
                p->maxComboDamage = (p->comboDamage > p->maxComboDamage) ? p->comboDamage : p->maxComboDamage;
            }
            p->showTime = 60;
        }
    }
    if ((self->flags & flag) && hp == 0) {
        Obj2d *i = p->unitsDigit;
        i->flags &= ~0x8000;
        i->cmdStart = i->cmd = p->cmdHide;
        i->wait = 0;
        if (p->tens != 0) {
            i = p->tensDigit;
            i->flags &= ~0x8000;
            i->cmdStart = i->cmd = p->cmdHide;
            i->wait = 0;
            p->tens = 0;
        }
        i = p->label;
        i->flags &= ~0x8000;
        i->cmdStart = i->cmd = p->cmdHide;
        i->wait = 0;
        self->flags &= ~flag;
        p->showTime = 60;
    }
    p->hits = hp;
    if (gameWork.mode == 4) {
        if (B->actionFlags & 0x40000000) p->showTime = 60;
        if (p->showTime != 0) p->showTime--;
        if (p->showTime == 0) lifeRecover(A, 0xC8);
    }
}

/* Clear the counters and gauges of both players. */
static inline void hudReset(Hud *p) {
    p->flags = 0;
    memset(p->log.keys, 0, sizeof(p->log.keys));
    memset(p->log.attacks, 0, sizeof(p->log.attacks));
    p->log.held = 0;
    p->log.keyIdleTime = 0;
    p->log.keyCount = 0;
    p->log.attackIdleTime = 0;
    p->log.attackCount = 0;
    p->combos[0].showTime = 0;
    p->combos[0].totalDamage = 0;
    p->combos[0].maxComboDamage = 0;
    p->combos[0].comboDamage = 0;
    p->combos[0].unk30 = 0;
    p->combos[0].damage = 0;
    p->combos[0].hits = 0;
    p->combos[0].maxHits = 0;
    p->combos[0].tens = 0;
    p->combos[1].showTime = 0;
    p->combos[1].totalDamage = 0;
    p->combos[1].maxComboDamage = 0;
    p->combos[1].comboDamage = 0;
    p->combos[1].unk30 = 0;
    p->combos[1].damage = 0;
    p->combos[1].hits = 0;
    p->combos[1].maxHits = 0;
    p->combos[1].tens = 0;
    lifeRecover(p->chrs[0], 0xC8);
    lifeRecover(p->chrs[1], 0xC8);
}

s32 hudTaskTraining(Hud *p, u32 arg) {
    Chr *player;
    if (arg != 0) {
        if (arg & 1) {
            p->state = 0xF0;
            return 1;
        }
        return 0;
    }
    switch (p->state) {
    case 0xF2: case 0xF3: case 0xF4: case 0xF5: case 0xF6: case 0xF7:
        (void)p->state;
        break;
    case 0:
        p->state = 1;
        break;
    case 1:
        player = gameWork.chrs[0];
        p->log.player = player->chrState & 2 ? 1 : 0;
        p->state = 2;
        break;
    case 2:
        if (pauseState.active == 0) {
            if (padAll.pressed & 0x100000) {
                hudReset(p);
            }
            hudUpdateLife(p);
            hudUpdateBeast(p);
            hudUpdateCombo(p);
        }
        break;
    case 0xF0:
        p->state = 0xF1;
        break;
    case 0xF1:
        p->state = -1;
        taskDelete(p);
        break;
    }
    return 0;
}

void hudUpdateLife(Hud *hud) {
    {
        HudGauge *p = &hud->gauges[0];
        Chr *A = hud->chrs[0];
        Chr *B = hud->chrs[1];
        Obj2d *a = p->a;
        Obj2d *b = p->b;
        Obj2d *c = p->c;
        s32 hp = B->hitCount + B->addedHits;
        f32 t;
        f32 x;

        if (A->damage != -1) {
            if (p->damage != A->damage) {
                t = BE_SC(A->damage, A->maxLife);
                x = 240.0f - 2.4f * (100.0f * t);
                a->uv[0] = a->uv[6] = t;
                a->w = x;
                a->x = (0x107 - (s32)x) << 16;
                p->damage = A->damage;
            }
            t = BE_SC(A->fixedDamage, A->maxLife);
            x = 240.0f - 2.4f * (100.0f * t);
            c->uv[0] = c->uv[6] = t;
            c->w = x;
            c->x = (0x107 - (s32)x) << 16;
            if (hp == 0) {
                if (gameWork.fight->state == 1) {
                    t = BE_SC(A->damage, A->maxLife);
                    x = 240.0f - 2.4f * (100.0f * t);
                    b->uv[0] = b->uv[6] = t;
                    b->w = x;
                    b->x = (0x107 - (s32)x) << 16;
                } else {
                    t = BE_SC(A->damage, A->maxLife);
                    x = 240.0f - 2.4f * (100.0f * t);
                    b->destUv[0] = b->destUv[6] = t;
                    b->destUv[2] = b->destUv[4] = b->destUv[5] = b->destUv[7] = 1.0f;
                    b->destUv[1] = b->destUv[3] = 0.0f;
                    b->destW = x;
                    b->destH = 0x10;
                    b->destX = (0x107 - (s32)x) << 16;
                    b->destY = 0x320000;
                    b->uvTime = b->sizeTime = b->posTime = (b->w - (s32)x) >> 1;
                    b->animFlags |= 0x62;
                }
            }
        } else {
            a->w = 0;
            b->w = 0;
            c->w = 0;
            a->animFlags = 0;
            b->animFlags = 0;
            c->animFlags = 0;
        }
    }
    {
        HudGauge *p = &hud->gauges[1];
        Chr *A = hud->chrs[1];
        Chr *B = hud->chrs[0];
        Obj2d *a = p->a;
        Obj2d *b = p->b;
        Obj2d *c = p->c;
        s32 hp = B->hitCount + B->addedHits;
        f32 t;
        f32 x;

        if (A->damage != -1) {
            if (p->damage != A->damage) {
                t = BE_SC(A->damage, A->maxLife);
                x = 2.4f * (100.0f * t) + -240.0f;
                a->uv[0] = a->uv[6] = t;
                a->w = x;
                a->x = (0x179 - (s32)x) << 16;
                p->damage = A->damage;
            }
            t = BE_SC(A->fixedDamage, A->maxLife);
            x = 2.4f * (100.0f * t) + -240.0f;
            c->uv[0] = c->uv[6] = t;
            c->w = x;
            c->x = (0x179 - (s32)x) << 16;
            if (hp == 0) {
                if (gameWork.fight->state == 1) {
                    t = BE_SC(A->damage, A->maxLife);
                    x = 2.4f * (100.0f * t) + -240.0f;
                    b->uv[0] = b->uv[6] = t;
                    b->w = x;
                    b->x = (0x179 - (s32)x) << 16;
                } else {
                    t = BE_SC(A->damage, A->maxLife);
                    x = 2.4f * (100.0f * t) + -240.0f;
                    b->destUv[0] = b->destUv[6] = t;
                    b->destUv[2] = b->destUv[4] = b->destUv[5] = b->destUv[7] = 1.0f;
                    b->destUv[1] = b->destUv[3] = 0.0f;
                    b->destW = x;
                    b->destH = 0x10;
                    b->destX = (0x179 - (s32)x) << 16;
                    b->destY = 0x320000;
                    b->uvTime = b->sizeTime = b->posTime = -(b->w - (s32)x) >> 1;
                    b->animFlags |= 0x62;
                }
            }
        } else {
            a->w = 0;
            b->w = 0;
            c->w = 0;
            a->animFlags = 0;
            b->animFlags = 0;
            c->animFlags = 0;
        }
    }
}

void hudUpdateBeast(Hud *hud) {
    {
        HudBeast *p = &hud->beasts[0];
        Chr *A = hud->chrs[0];
        Obj2d *bar = p->bar;
        f32 t;
        f32 x;

        if (!(hud->flags & 0x10)) {
            if (A->form != 0) {
                t = (1.0f / 15359.0f) * (f32)A->beast;
                x = 1.2f * (100.0f * t);
                bar->uv[0] = bar->uv[6] = 1.0f - t;
                bar->w = x;
                bar->x = (0x8F - (s32)x) << 16;
                if (A->form == 0x31 && !(hud->flags & 8)) {
                    HUD_SET_ICON_ANIM(p->b, p->cmdBeast);
                    HUD_SET_ANIM(bar, p->unk1C);
                    hud->flags |= 8;
                } else if (A->form == 0x21 && !(hud->flags & 4)) {
                    HUD_SET_ICON_ANIM(p->b, p->cmdBeast);
                    HUD_SET_ICON_ANIM(p->c, p->unk24);
                    HUD_SET_ANIM(bar, p->unk40);
                    hud->flags |= 4;
                }
            } else {
                if (A->beast <= 0x1E00) {
                    t = BE_SC(A->beast, 7680);
                    x = 1.2f * (100.0f * t);
                    bar->uv[0] = bar->uv[6] = 1.0f - t;
                    bar->w = x;
                    bar->x = (0x8F - (s32)x) << 16;
                    if (hud->flags & 3) {
                        HUD_SET_ICON_ANIM(p->b, p->cmdEmpty);
                        HUD_SET_ANIM(bar, p->unk34);
                        hud->flags &= ~3;
                    }
                } else if (A->beast < 0x3BFF) {
                    t = (1.0f / 7679.0f) * (f32)(A->beast - 0x1E00);
                    x = 1.2f * (100.0f * t);
                    bar->uv[0] = bar->uv[6] = 1.0f - t;
                    bar->w = x;
                    bar->x = (0x8F - (s32)x) << 16;
                    if (!(hud->flags & 1)) {
                        Obj2d *o = p->b;
                        HUD_SET_ANIM(o, p->cmdHalf);
                        CHK5(o);
                        HUD_SET_ICON_ANIM(p->c, p->unk1C);
                        HUD_SET_ANIM(bar, p->unk38);
                        hud->flags |= 1;
                    }
                    if (hud->flags & 2) {
                        HUD_SET_ICON_ANIM(p->b, p->cmdHalf);
                        HUD_SET_ANIM(bar, p->unk38);
                        hud->flags &= ~2;
                        hud->flags |= 1;
                    }
                } else if (!(hud->flags & 2)) {
                    Obj2d *o = p->b;
                    HUD_SET_ANIM(o, p->cmdFull);
                    CHK5(o);
                    HUD_SET_ICON_ANIM(p->c, p->unk20);
                    HUD_SET_ANIM(bar, p->unk3C);
                    bar->uv[0] = bar->uv[6] = 0.0f;
                    bar->w = 0x78;
                    bar->x = 0x17 << 16;
                    hud->flags |= 2;
                }
                if (hud->flags & 0xC) {
                    HUD_SET_ANIM(bar, p->unk34);
                    hud->flags &= ~0xF;
                }
            }
        }
    }
    {
        HudBeast *p = &hud->beasts[1];
        Chr *A = hud->chrs[1];
        Obj2d *bar = p->bar;
        f32 t;
        f32 x;

        if (!(hud->flags & 0x400)) {
            if (A->form != 0) {
                t = (1.0f / 15359.0f) * (f32)A->beast;
                x = -1.2f * (100.0f * t);
                bar->uv[0] = bar->uv[6] = 1.0 - t;
                bar->w = x;
                bar->x = (0x1F1 - (s32)x) << 16;
                if (A->form == 0x31 && !(hud->flags & 0x200)) {
                    HUD_SET_ICON_ANIM(p->b, p->cmdBeast);
                    HUD_SET_ANIM(bar, p->unk1C);
                    hud->flags |= 0x200;
                } else if (A->form == 0x21 && !(hud->flags & 0x100)) {
                    HUD_SET_ICON_ANIM(p->b, p->cmdBeast);
                    HUD_SET_ICON_ANIM(p->c, p->unk24);
                    HUD_SET_ANIM(bar, p->unk40);
                    hud->flags |= 0x100;
                }
            } else {
                if (A->beast <= 0x1E00) {
                    t = BE_SC(A->beast, 7680);
                    x = -1.2f * (100.0f * t);
                    bar->uv[0] = bar->uv[6] = 1.0 - t;
                    bar->w = x;
                    bar->x = (0x1F1 - (s32)x) << 16;
                    if (hud->flags & 0xC0) {
                        HUD_SET_ICON_ANIM(p->b, p->cmdEmpty);
                        HUD_SET_ANIM(bar, p->unk34);
                        hud->flags &= ~0xC0;
                    }
                } else if (A->beast < 0x3BFF) {
                    t = (1.0f / 7679.0f) * (f32)(A->beast - 0x1E00);
                    x = -1.2f * (100.0f * t);
                    bar->uv[0] = bar->uv[6] = 1.0 - t;
                    bar->w = x;
                    bar->x = (0x1F1 - (s32)x) << 16;
                    if (!(hud->flags & 0x40)) {
                        Obj2d *o = p->b;
                        HUD_SET_ANIM(o, p->cmdHalf);
                        CHK5(o);
                        HUD_SET_ICON_ANIM(p->c, p->unk1C);
                        HUD_SET_ANIM(bar, p->unk38);
                        hud->flags |= 0x40;
                    }
                    if (hud->flags & 0x80) {
                        HUD_SET_ICON_ANIM(p->b, p->cmdHalf);
                        HUD_SET_ANIM(bar, p->unk38);
                        hud->flags &= ~0x80;
                        hud->flags |= 0x40;
                    }
                } else if (!(hud->flags & 0x80)) {
                    Obj2d *o = p->b;
                    HUD_SET_ANIM(o, p->cmdFull);
                    CHK5(o);
                    HUD_SET_ICON_ANIM(p->c, p->unk20);
                    HUD_SET_ANIM(bar, p->unk3C);
                    bar->uv[0] = bar->uv[6] = 0.0f;
                    bar->w = -0x78;
                    bar->x = 0x269 << 16;
                    hud->flags |= 0x80;
                }
                if (hud->flags & 0x300) {
                    HUD_SET_ANIM(bar, p->unk34);
                    hud->flags &= ~0x3C0;
                }
            }
        }
    }
}

void hudUpdateCombo(Hud *hud) {
    s32 pad[2];
    HudCombo *p = &hud->combos[0];
    hudUpdate(hud, hud->chrs[1], hud->chrs[0], p, 0x20);
    p = &hud->combos[1];
    hudUpdate(hud, hud->chrs[0], hud->chrs[1], p, 0x800);
}

void keyLogUpdate(Hud *hud) {
    u32 held;
    s32 mask = 0xF0F7F;
    HudLog *log = &hud->log;
    s32 cnt = 0;
    u32 b10, b20, b40, b80;
    u32 pressed;
    u32 flags;
    u32 dir;

    held = padStates[log->player].held & mask;
    pressed = padStates[log->player].pressed & mask;
    held = inputMapButtons((u8 *)&saveData + (log->player << 4) + 0x914, held);
    pressed = inputMapButtons((u8 *)&saveData + (log->player << 4) + 0x914, pressed);
    if (log->keyIdleTime >= 0x3C && pressed != 0) {
        memset(log->keys, 0, sizeof(log->keys));
        log->held = 0;
        log->keyCount = 0;
    }
    if (pressed != 0) {
        log->keyIdleTime = 0;
    } else if (log->keyIdleTime <= 0x3C) {
        log->keyIdleTime++;
    }
    if (pressed != 0 || ((held & 0xF) != 0 && (log->held & 0xF) != (held & 0xF))) {
        dir = held & 0xF;
        if (dir != 0) cnt = 1;
        b10 = held & 0x10;
        if (b10 != 0) cnt++;
        b20 = held & 0x20;
        if (b20 != 0) cnt++;
        b40 = held & 0x40;
        if (b40 != 0) cnt++;
        b80 = held & 0x80;
        if (b80 != 0) cnt++;
        flags = (cnt >= 2) ? 0x80000000 : 0;
        flags |= dir;
        if (flags & 0x7FFFFFFF) {
            keyLogPush(log, flags);
            flags = 0;
        }
        if (b10 != 0) {
            keyLogPush(log, flags | 0x10);
            flags = 0;
        }
        if (b20 != 0) {
            keyLogPush(log, flags | 0x20);
            flags = 0;
        }
        if (b40 != 0) {
            keyLogPush(log, flags | 0x40);
            flags = 0;
        }
        if (b80 != 0) {
            keyLogPush(log, flags | 0x80);
        }
        if (cnt >= 2) {
            if (log->keyCount == 0x19) {
                log->keys[0x18] |= 0x40000000;
            } else {
                log->keys[log->keyCount - 1] |= 0x40000000;
            }
        }
        log->held = held;
    }
    keyLogDraw(log);
}

void keyLogPush(HudLog *log, s32 keys) {
    if (log->keyCount == 0x19) {
        int i;
        for (i = 0; i < 0x18; i++) {
            log->keys[i] = log->keys[i + 1];
        }
        log->keys[0x18] = keys;
        return;
    }
    log->keys[log->keyCount] = keys;
    log->keyCount = log->keyCount + 1;
}

void keyLogDraw(HudLog *log) {
    s8 a, b, c;
    int i;

    spriteBegin(0, 4);
    spriteCurSetTex(0, 0, 0);
    spriteCurSetPos(0, 0x168);
    spriteCurSetSize(0x280, 0x18);
    spriteCurSetColor(0x280F80);
    spriteCurClear();
    for (i = 0; i < 0x19; i++) {
        switch (log->keys[i] & 0x3FFFFFFF) {
        case 0xA: a = 0; b = 0; c = 0; break;
        case 0x8: a = 0; b = 1; c = 0; break;
        case 0x9: a = 0; b = 2; c = 0; break;
        case 0x2: a = 0; b = 3; c = 0; break;
        case 0x1: a = 0; b = 4; c = 0; break;
        case 0x6: a = 0; b = 5; c = 0; break;
        case 0x4: a = 0; b = 6; c = 0; break;
        case 0x5: a = 0; b = 7; c = 0; break;
        case 0x10: a = 1; b = 3; c = 3; break;
        case 0x20: a = 1; b = 2; c = 2; break;
        case 0x40: a = 1; b = 0; c = 0; break;
        case 0x80: a = 5; b = 0; c = 0; break;
        case 0x800: a = 1; b = 1; c = 0; break;
        case 0x1000: a = 1; b = 2; c = 0; break;
        case 0x2000: a = 1; b = 3; c = 0; break;
        default: continue;
        }
        spriteBegin(0x68, 4);
        spriteCurSetTex(a, b, c);
        spriteCurSetPos(i * 0x18 + 0x14, 0x168);
        spriteCurSetSize(0x18, 0x18);
        spriteCurSetColor(-1);
        spriteCurClear();
        if (log->keys[i] & 0x80000000) {
            spriteBegin(0x68, 4);
            spriteCurSetTex(3, 0, 0);
            spriteCurSetPos(i * 0x18 + 0x14, 0x168);
            spriteCurSetSize(0x10, 0x10);
            spriteCurSetColor(0xFFFF00FF);
            spriteCurClear();
        } else if (log->keys[i] & 0x40000000) {
            spriteBegin(0x68, 4);
            spriteCurSetTex(3, 1, 0);
            spriteCurSetPos(i * 0x18 + 0x1C, 0x170);
            spriteCurSetSize(0x10, 0x10);
            spriteCurSetColor(0xFFFF00FF);
            spriteCurClear();
        }
    }
}

void attackLogUpdate(Hud *hud) {
    s32 t;
    HudLog *log = &hud->log;
    s32 heights = 0;
    Chr *chr = hud->chrs[log->player];

    if (log->attackIdleTime >= 0x3C && (chr->actionFlags & 0x80000000)) {
        memset(log->attacks, 0, sizeof(log->attacks));
        log->attackCount = 0;
    }
    if (chr->actionFlags & 0x80000000) {
        if (chr->effectFlags & 0x800) {
            t = chr->attackFlags;
            if (t & 0x100) {
                heights |= 1;
            }
            if (t & 0x80) {
                heights |= 2;
            }
            if (t & 0x40) {
                heights |= 4;
            }
            if (t & 0x80000000) {
                heights |= 8;
            }
            if (heights & 0xFFFFFFF7) {
                attackLogPush(log, heights);
            }
        }
        log->attackIdleTime = 0;
    } else {
        t = log->attackIdleTime;
        if (t <= 0x3C) {
            log->attackIdleTime = t + 1;
        }
    }
    attackLogDraw(log);
}

void attackLogPush(HudLog *log, s32 heights) {
    if (log->attackCount == 0x19) {
        int i;
        for (i = 0; i < 0x18; i++) {
            log->attacks[i] = log->attacks[i + 1];
        }
        log->attacks[0x18] = heights;
        return;
    }
    log->attacks[log->attackCount] = heights;
    log->attackCount = log->attackCount + 1;
}

void attackLogDraw(HudLog *log) {
    s32 i;

    spriteBegin(0, 4);
    spriteCurSetTex(0, 0, 0);
    spriteCurSetPos(0, 0x140);
    spriteCurSetSize(0x280, 0x28);
    spriteCurSetColor(0xA1480);
    spriteCurClear();
    for (i = 0; i < 0x19; i++) {
        if (log->attacks[i] & 8) {
            spriteBegin(0, 4);
            spriteCurSetTex(0, 0, 0);
            spriteCurSetPos(i * 0x18 + 0x14, 0x140);
            spriteCurSetSize(0x18, 0x28);
            spriteCurSetColor(0xA0A0A080);
            spriteCurClear();
        }
        if (log->attacks[i] & 2) {
            spriteBegin(0x67, 4);
            spriteCurSetTex(0, 0x16, 1);
            spriteCurSetPos(i * 0x18 + 0x14, 0x148);
            spriteCurSetSize(0x18, 0x18);
            spriteCurSetColor(-1);
            spriteCurClear();
        }
        if (log->attacks[i] & 1) {
            spriteBegin(0x67, 4);
            spriteCurSetTex(0, 0x11, 2);
            spriteCurSetPos(i * 0x18 + 0x14, 0x140);
            spriteCurSetSize(0x18, 0x18);
            spriteCurSetColor(-1);
            spriteCurClear();
        }
        if (log->attacks[i] & 4) {
            spriteBegin(0x67, 4);
            spriteCurSetTex(0, 0x15, 3);
            spriteCurSetPos(i * 0x18 + 0x14, 0x150);
            spriteCurSetSize(0x18, 0x18);
            spriteCurSetColor(-1);
            spriteCurClear();
        }
    }
}

/* Position, size and color of the text printed next. */
static inline void beginText(s32 x, s32 y, s32 width, s32 height) {
    textPutPos(x, y);
    textPutSizeDepth(width, height, 0);
    textPutColor(-1);
}

void trainingInfoDraw(Hud *hud) {
    s32 v, x, j, i;
    HudCombo *ents[2];
    s32 a, n;
    s32 damage;
    s32 hits;

    a = 10;
    for (n = 0; n < 2; n++) {
        spriteBegin(0, 4);
        spriteCurSetTex(0, 0, 0);
        spriteCurSetPos(a, 0x7F);
        spriteCurSetSize(0xA8, 0xB0);
        spriteCurSetColor(0x80);
        spriteCurClear();
        a = 0x1CE;
    }
    x = 0x10;
    for (i = 0; i < 2; i++) {
        v = 0x87;
        for (j = 0; j < 5; j++) {
            beginText(x, v, 0xC, 0x10);
            textPutStringPtr(trainingLabels[i][j]);
            v += 0x20;
        }
        x = 0x1D4;
    }
    ents[0] = &hud->combos[0];
    ents[1] = &hud->combos[1];
    x = 0x30;
    for (i = 0; i < 2; i++) {
        beginText(x, 0x97, 0x10, 0x10);
        textPutNumber(ents[i]->damage, 0x25);
        damage = ents[i]->comboDamage;
        if (damage > 99999) damage = 99999;
        v = damage;
        beginText(x, 0xB7, 0x10, 0x10);
        textPutNumber(v, 0x25);
        v = (ents[i]->maxComboDamage > 99999) ? 99999 : ents[i]->maxComboDamage;
        beginText(x, 0xD7, 0x10, 0x10);
        textPutNumber(v, 0x25);
        v = (ents[i]->totalDamage > 99999) ? 99999 : ents[i]->totalDamage;
        beginText(x, 0xF7, 0x10, 0x10);
        textPutNumber(v, 0x25);
        hits = ents[i]->maxHits;
        if (hits > 99) hits = 99;
        v = hits;
        beginText(x, 0x117, 0x10, 0x10);
        textPutNumber(v, 0x25);
        x = 0x200;
    }
}
