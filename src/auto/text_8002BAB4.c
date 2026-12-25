/* 0x8002BAB4-0x8002E124. Original file name unknown; boundaries from constant pools. */
#include "common.h"

#define FLD(p, o, t) (*(t *)((u8 *)(p) + (o)))

typedef struct HudIcon { u8 pad0[4]; u32 flags; u8 pad8[8]; s32 cmdStart; s32 cmd; s32 wait; u8 pad1C[0x40]; s32 color; u8 pad60[0x89]; u8 image; } HudIcon;
typedef struct HudCtr {
    HudIcon *a; HudIcon *b; HudIcon *c; s32 cmdHide; s32 cmdUnits; s32 cmdTens; s32 cmdLabel; s32 unk1C;
    s32 tens; s32 maxHits; s32 hits; s32 damage; s32 unk30; s32 comboDamage; s32 maxComboDamage; s32 totalDamage; s32 showTime;
} HudCtr;
typedef struct HudSrc { u8 pad0[0x20]; s32 form; u8 pad24[0xfc]; u32 actionFlags; u32 stateFlags; u8 pad128[0x1c]; s16 hitCount; s16 addedHits; u8 pad148[0xf8]; s32 damage; s32 fixedDamage; u8 pad248[8]; s32 maxLife; s32 pendingDamage; u8 pad258[8]; s32 beast; } HudSrc;
typedef struct HudBar {
    u8 pad0[4]; u32 flags; s32 animFlags; u8 padC[4]; s32 cmdStart; s32 cmd; s32 wait; u8 pad1C[8]; s32 posTime; u8 pad28[0x14]; s32 sizeTime; s32 uvTime; u8 pad44[8];
    s32 x; s32 destX; u8 pad54[4]; s32 destY; u8 pad5C[8]; s32 w; s32 destW; u8 pad6C[4]; s32 destH;
    u8 pad74[0x20]; f32 u0; u8 pad98[0x14]; f32 u3; u8 padB0[4]; f32 destU0; f32 destV0; f32 destU1; f32 destV1;
    f32 destU2; f32 destV2; f32 destU3; f32 destV3;
} HudBar;
typedef struct HudGauge { HudBar *a; HudBar *b; HudBar *c; s32 damage; } HudGauge;
/* Beast gauge: the bar, its two icons and the animations they switch between. */
typedef struct HudBeast {
    HudBar *bar; HudBar *b; HudBar *c; s32 unkC; s32 cmdHalf; s32 cmdFull; s32 cmdBeast; s32 unk1C;
    s32 unk20; s32 unk24; s32 cmdEmpty; s32 unk2C; s32 unk30; s32 unk34; s32 unk38; s32 unk3C; s32 unk40;
} HudBeast;
typedef struct HudSelf { u8 pad0[4]; u32 flags; HudSrc *x; HudSrc *y; HudGauge g0; HudGauge g1; HudBeast beast0; HudBeast beast1; HudCtr c1; } HudSelf;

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
        HudBar *_icon = (icon); \
        HUD_SET_ANIM(_icon, anim); \
    } while (0)

#define G51F ((s32 *)&gameWork)

#define BE_SC(n, d) ((f32)(n) * (100.0f / (f32)(d) / 100.0f))

typedef struct { u8 pad[0x24]; s32 maxHits; u8 pad2[4]; s32 damage; u8 pad3[4]; s32 comboDamage; s32 maxComboDamage; s32 totalDamage; } trainingInfoDraw_Ent;
extern s32 lbl_8017E328[];
extern void textPutPos(s16, s16);
extern void textPutSizeDepth(u8, u8, u8);
extern void textPutColor(u32);
extern void textPutStringPtr(u32);
extern void textPutNumber(s32, s32);
extern void spriteCurSetColor(s32);
typedef struct S8002BD0C {
    s32 state;
    s32 unk4;
    void *chrA;
    void *chrB;
    u8 pad10[0xC8];
    s32 tensA, maxHitsA, hitsA, damageA, unkE8, comboDamageA, maxComboDamageA, totalDamageA, showTimeA;
    u8 padFC[0x20];
    s32 tensB, maxHitsB, hitsB, damageB, unk12C, comboDamageB, maxComboDamageB, totalDamageB, showTimeB;
    s32 unk140, unk144, unk148, unk14C;
    u8 unk150[0x64];
    s32 unk1B4, unk1B8;
    u8 unk1BC[0x64];
} S8002BD0C;
extern u16 inputMapButtons(void *, s32);
void spriteBegin(s32, s32);
void spriteCurSetTex(s8 a, s8 b, s8 c);
void spriteCurSetPos(s16 arg0, s16 arg1);
void spriteCurSetSize(s16 arg0, s16 arg1);
void spriteCurClear(void);
typedef struct GSt { s32 pad0[4]; s32 mode; u8 pad14[0x40]; s32 playerMax; } GSt;
extern GSt gameWork;
extern u32 padAll[];
s32 *taskCreate(s32, void *, s32);
s32 hudTask(s32 *arg0, u32 arg1);
s32 hudTaskTraining(S8002BD0C *p, u32 arg);
extern s16 pauseState[];
void *memset(void *, int, unsigned long);
s32 *taskCreateFirst(s32 arg0, void *arg1, s32 arg2);
s32 *taskCreate(s32 arg0, void *arg1, s32 arg2);
void taskDelete();
extern u8 saveData[];
extern u8 saveData[];
/* One controller's input this frame. */
typedef struct PadInput {
    u8 pad0[0x24];
    u32 held;
    u32 pressed;
    u8 pad2C[0x14];
} PadInput;
extern PadInput padStates[];
void *hudCreate(s32 arg0, s32 arg1) {
    void *r;
    switch (arg0) {
    case 0:
        if (arg1 == 0) {
            r = taskCreate(9, hudTask, 0x220);
        } else {
            r = taskCreateFirst(9, hudTask, 0x220);
        }
        break;
    case 1:
        if (arg1 == 0) {
            r = taskCreate(9, hudTaskTraining, 0x220);
        } else {
            r = taskCreateFirst(9, hudTaskTraining, 0x220);
        }
        break;
    }
    if (r != NULL) {
        memset(r, 0, 0x220);
        ((s32 *)r)[2] = *(s32 *)((u8 *)&gameWork + 0x668);
        ((s32 *)r)[3] = *(s32 *)((u8 *)&gameWork + 0x66C);
        return r;
    }
    return NULL;
}

#define SETV(o, v) do { u8 *_o = (o); s32 _v; FLD(_o, 4, u32) &= ~0x8000; _v = (v); FLD(_o, 0x14, s32) = _v; FLD(_o, 0x10, s32) = _v; FLD(_o, 0x18, s32) = 0; } while (0)

#define CHK5(o) if (*(s32 *)(*(u8 **)((u8 *)&gameWork + 0x664) + 8) != 5) FLD(o, 4, u32) &= ~0x10000

extern f32 lbl_802004B0, lbl_802004BC, lbl_802004C0, lbl_802004D0, lbl_802004D4, lbl_802004D8, lbl_802004DC, lbl_802004E0;
extern f64 lbl_802004E8;
extern void hudUpdateLife(void *);
extern void hudUpdateBeast(void *);
extern void hudUpdateCombo(void *);
extern s32 fn_8003FFA8(s32);
s32 hudTask(s32 *arg0, u32 arg1) {
    s32 v = *(s32 *)(*(u8 **)((u8 *)&gameWork + 0x664) + 8);
    if (arg1 != 0) {
        if (arg1 & 1) {
            arg0[0] = 0xF0;
            return 1;
        }
        return 0;
    }
    switch (arg0[0]) {
    case 0xF2: case 0xF3: case 0xF4: case 0xF5: case 0xF6: case 0xF7:
        (void)arg0[0];
        break;
    case 0:
        arg0[0] = 1;
        break;
    case 1:
        if (pauseState[0] == 0) {
            if (v >= 1 && v <= 5) {
                hudUpdateLife(arg0);
            }
            if (v >= 1 && v <= 5 && fn_8003FFA8(-1) == 0) {
                hudUpdateBeast(arg0);
            }
            if (v >= 4 && v <= 5) {
                if (fn_8003FFA8(-1) == 0) {
                    hudUpdateCombo(arg0);
                } else {
                    arg0[1] &= ~0x820;
                }
            }
        }
        break;
    case 0xF0:
        arg0[0] = 0xF1;
        break;
    case 0xF1:
        arg0[0] = -1;
        taskDelete(arg0);
        break;
    }
    return 0;
}

void lifeRecover(char *arg0, s32 arg1);

static inline void hudUpdate(HudSelf *self, HudSrc *A, HudSrc *B, HudCtr *p, u32 flag)
{
    s32 hp = B->hitCount + B->addedHits;
    if (A->pendingDamage > 0) {
        p->damage = A->pendingDamage;
        p->totalDamage = p->totalDamage + A->pendingDamage;
        p->showTime = 60;
    }
    if (A->stateFlags & 0x20000000) {
        if (hp > 1) {
            HudIcon *i;
            s32 t;
            s32 v;
            s32 pad[2];
            if (hp > 99) v = 99; else v = hp;
            if (p->hits != hp) {
                i = p->b;
                i->image = v % 10;
                i->flags &= ~0x8000;
                i->cmdStart = i->cmd = p->cmdUnits;
                i->wait = 0;
            }
            t = v / 10;
            if (t != 0 && p->tens != t) {
                i = p->c;
                i->image = t;
                i->flags &= ~0x8000;
                i->cmdStart = i->cmd = p->cmdTens;
                i->wait = 0;
                p->tens = t;
            }
            if ((hp == 2 && hp != p->hits) || (hp - p->hits != 1 && hp != p->hits)) {
                HudIcon *i = p->a;
                i->flags &= ~0x8000;
                i->cmdStart = i->cmd = p->cmdLabel;
                i->wait = 0;
                self->flags |= flag;
            }
            if (!(self->flags & flag)) {
                HudIcon *i = p->a;
                i->color = -1;
                i->flags &= ~0x10000;
                i = p->b;
                i->flags &= ~0x10000;
                i = p->c;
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
        HudIcon *i = p->b;
        i->flags &= ~0x8000;
        i->cmdStart = i->cmd = p->cmdHide;
        i->wait = 0;
        if (p->tens != 0) {
            i = p->c;
            i->flags &= ~0x8000;
            i->cmdStart = i->cmd = p->cmdHide;
            i->wait = 0;
            p->tens = 0;
        }
        i = p->a;
        i->flags &= ~0x8000;
        i->cmdStart = i->cmd = p->cmdHide;
        i->wait = 0;
        self->flags &= ~flag;
        p->showTime = 60;
    }
    p->hits = hp;
    if (G51F[4] == 4) {
        if (B->actionFlags & 0x40000000) p->showTime = 60;
        if (p->showTime != 0) p->showTime--;
        if (p->showTime == 0) lifeRecover((char *)A, 0xC8);
    }
}

/* Clear the counters and gauges of both players. */
static inline void hudReset(S8002BD0C *p) {
    p->unk4 = 0;
    memset(p->unk150, 0, 0x64);
    memset(p->unk1BC, 0, 0x64);
    p->unk14C = 0;
    p->unk148 = 0;
    p->unk144 = 0;
    p->unk1B8 = 0;
    p->unk1B4 = 0;
    p->showTimeA = 0;
    p->totalDamageA = 0;
    p->maxComboDamageA = 0;
    p->comboDamageA = 0;
    p->unkE8 = 0;
    p->damageA = 0;
    p->hitsA = 0;
    p->maxHitsA = 0;
    p->tensA = 0;
    p->showTimeB = 0;
    p->totalDamageB = 0;
    p->maxComboDamageB = 0;
    p->comboDamageB = 0;
    p->unk12C = 0;
    p->damageB = 0;
    p->hitsB = 0;
    p->maxHitsB = 0;
    p->tensB = 0;
    lifeRecover(p->chrA, 0xC8);
    lifeRecover(p->chrB, 0xC8);
}

s32 hudTaskTraining(S8002BD0C *p, u32 arg) {
    u32 *player;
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
        player = *(u32 **)((char *)&gameWork + 0x668);
        p->unk140 = player[0] & 2 ? 1 : 0;
        p->state = 2;
        break;
    case 2:
        if (pauseState[0] == 0) {
            if (padAll[10] & 0x100000) {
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

void hudUpdateLife(void *arg) {
    HudSelf *self = arg;

    {
        HudGauge *p = &self->g0;
        HudSrc *A = self->x;
        HudSrc *B = self->y;
        HudBar *a = p->a;
        HudBar *b = p->b;
        HudBar *c = p->c;
        s32 hp = B->hitCount + B->addedHits;
        f32 t;
        f32 x;

        if (A->damage != -1) {
            if (p->damage != A->damage) {
                t = BE_SC(A->damage, A->maxLife);
                x = 240.0f - 2.4f * (100.0f * t);
                a->u0 = a->u3 = t;
                a->w = x;
                a->x = (0x107 - (s32)x) << 16;
                p->damage = A->damage;
            }
            t = BE_SC(A->fixedDamage, A->maxLife);
            x = 240.0f - 2.4f * (100.0f * t);
            c->u0 = c->u3 = t;
            c->w = x;
            c->x = (0x107 - (s32)x) << 16;
            if (hp == 0) {
                if (*(s32 *)(*(u8 **)((u8 *)&gameWork + 0x664) + 8) == 1) {
                    t = BE_SC(A->damage, A->maxLife);
                    x = 240.0f - 2.4f * (100.0f * t);
                    b->u0 = b->u3 = t;
                    b->w = x;
                    b->x = (0x107 - (s32)x) << 16;
                } else {
                    t = BE_SC(A->damage, A->maxLife);
                    x = 240.0f - 2.4f * (100.0f * t);
                    b->destU0 = b->destU3 = t;
                    b->destU1 = b->destU2 = b->destV2 = b->destV3 = 1.0f;
                    b->destV0 = b->destV1 = 0.0f;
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
        HudGauge *p = &self->g1;
        HudSrc *A = self->y;
        HudSrc *B = self->x;
        HudBar *a = p->a;
        HudBar *b = p->b;
        HudBar *c = p->c;
        s32 hp = B->hitCount + B->addedHits;
        f32 t;
        f32 x;

        if (A->damage != -1) {
            if (p->damage != A->damage) {
                t = BE_SC(A->damage, A->maxLife);
                x = 2.4f * (100.0f * t) + -240.0f;
                a->u0 = a->u3 = t;
                a->w = x;
                a->x = (0x179 - (s32)x) << 16;
                p->damage = A->damage;
            }
            t = BE_SC(A->fixedDamage, A->maxLife);
            x = 2.4f * (100.0f * t) + -240.0f;
            c->u0 = c->u3 = t;
            c->w = x;
            c->x = (0x179 - (s32)x) << 16;
            if (hp == 0) {
                if (*(s32 *)(*(u8 **)((u8 *)&gameWork + 0x664) + 8) == 1) {
                    t = BE_SC(A->damage, A->maxLife);
                    x = 2.4f * (100.0f * t) + -240.0f;
                    b->u0 = b->u3 = t;
                    b->w = x;
                    b->x = (0x179 - (s32)x) << 16;
                } else {
                    t = BE_SC(A->damage, A->maxLife);
                    x = 2.4f * (100.0f * t) + -240.0f;
                    b->destU0 = b->destU3 = t;
                    b->destU1 = b->destU2 = b->destV2 = b->destV3 = 1.0f;
                    b->destV0 = b->destV1 = 0.0f;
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

void hudUpdateBeast(void *arg) {
    HudSelf *self = arg;

    {
        HudBeast *p = &self->beast0;
        HudSrc *A = self->x;
        HudBar *bar = p->bar;
        f32 t;
        f32 x;

        if (!(self->flags & 0x10)) {
            if (A->form != 0) {
                t = (1.0f / 15359.0f) * (f32)A->beast;
                x = 1.2f * (100.0f * t);
                bar->u0 = bar->u3 = 1.0f - t;
                bar->w = x;
                bar->x = (0x8F - (s32)x) << 16;
                if (A->form == 0x31 && !(self->flags & 8)) {
                    HUD_SET_ICON_ANIM(p->b, p->cmdBeast);
                    HUD_SET_ANIM(bar, p->unk1C);
                    self->flags |= 8;
                } else if (A->form == 0x21 && !(self->flags & 4)) {
                    HUD_SET_ICON_ANIM(p->b, p->cmdBeast);
                    HUD_SET_ICON_ANIM(p->c, p->unk24);
                    HUD_SET_ANIM(bar, p->unk40);
                    self->flags |= 4;
                }
            } else {
                if (A->beast <= 0x1E00) {
                    t = BE_SC(A->beast, 7680);
                    x = 1.2f * (100.0f * t);
                    bar->u0 = bar->u3 = 1.0f - t;
                    bar->w = x;
                    bar->x = (0x8F - (s32)x) << 16;
                    if (self->flags & 3) {
                        HUD_SET_ICON_ANIM(p->b, p->cmdEmpty);
                        HUD_SET_ANIM(bar, p->unk34);
                        self->flags &= ~3;
                    }
                } else if (A->beast < 0x3BFF) {
                    t = (1.0f / 7679.0f) * (f32)(A->beast - 0x1E00);
                    x = 1.2f * (100.0f * t);
                    bar->u0 = bar->u3 = 1.0f - t;
                    bar->w = x;
                    bar->x = (0x8F - (s32)x) << 16;
                    if (!(self->flags & 1)) {
                        HudBar *o = p->b;
                        HUD_SET_ANIM(o, p->cmdHalf);
                        CHK5(o);
                        HUD_SET_ICON_ANIM(p->c, p->unk1C);
                        HUD_SET_ANIM(bar, p->unk38);
                        self->flags |= 1;
                    }
                    if (self->flags & 2) {
                        HUD_SET_ICON_ANIM(p->b, p->cmdHalf);
                        HUD_SET_ANIM(bar, p->unk38);
                        self->flags &= ~2;
                        self->flags |= 1;
                    }
                } else if (!(self->flags & 2)) {
                    HudBar *o = p->b;
                    HUD_SET_ANIM(o, p->cmdFull);
                    CHK5(o);
                    HUD_SET_ICON_ANIM(p->c, p->unk20);
                    HUD_SET_ANIM(bar, p->unk3C);
                    bar->u0 = bar->u3 = 0.0f;
                    bar->w = 0x78;
                    bar->x = 0x17 << 16;
                    self->flags |= 2;
                }
                if (self->flags & 0xC) {
                    HUD_SET_ANIM(bar, p->unk34);
                    self->flags &= ~0xF;
                }
            }
        }
    }
    {
        HudBeast *p = &self->beast1;
        HudSrc *A = self->y;
        HudBar *bar = p->bar;
        f32 t;
        f32 x;

        if (!(self->flags & 0x400)) {
            if (A->form != 0) {
                t = (1.0f / 15359.0f) * (f32)A->beast;
                x = -1.2f * (100.0f * t);
                bar->u0 = bar->u3 = 1.0 - t;
                bar->w = x;
                bar->x = (0x1F1 - (s32)x) << 16;
                if (A->form == 0x31 && !(self->flags & 0x200)) {
                    HUD_SET_ICON_ANIM(p->b, p->cmdBeast);
                    HUD_SET_ANIM(bar, p->unk1C);
                    self->flags |= 0x200;
                } else if (A->form == 0x21 && !(self->flags & 0x100)) {
                    HUD_SET_ICON_ANIM(p->b, p->cmdBeast);
                    HUD_SET_ICON_ANIM(p->c, p->unk24);
                    HUD_SET_ANIM(bar, p->unk40);
                    self->flags |= 0x100;
                }
            } else {
                if (A->beast <= 0x1E00) {
                    t = BE_SC(A->beast, 7680);
                    x = -1.2f * (100.0f * t);
                    bar->u0 = bar->u3 = 1.0 - t;
                    bar->w = x;
                    bar->x = (0x1F1 - (s32)x) << 16;
                    if (self->flags & 0xC0) {
                        HUD_SET_ICON_ANIM(p->b, p->cmdEmpty);
                        HUD_SET_ANIM(bar, p->unk34);
                        self->flags &= ~0xC0;
                    }
                } else if (A->beast < 0x3BFF) {
                    t = (1.0f / 7679.0f) * (f32)(A->beast - 0x1E00);
                    x = -1.2f * (100.0f * t);
                    bar->u0 = bar->u3 = 1.0 - t;
                    bar->w = x;
                    bar->x = (0x1F1 - (s32)x) << 16;
                    if (!(self->flags & 0x40)) {
                        HudBar *o = p->b;
                        HUD_SET_ANIM(o, p->cmdHalf);
                        CHK5(o);
                        HUD_SET_ICON_ANIM(p->c, p->unk1C);
                        HUD_SET_ANIM(bar, p->unk38);
                        self->flags |= 0x40;
                    }
                    if (self->flags & 0x80) {
                        HUD_SET_ICON_ANIM(p->b, p->cmdHalf);
                        HUD_SET_ANIM(bar, p->unk38);
                        self->flags &= ~0x80;
                        self->flags |= 0x40;
                    }
                } else if (!(self->flags & 0x80)) {
                    HudBar *o = p->b;
                    HUD_SET_ANIM(o, p->cmdFull);
                    CHK5(o);
                    HUD_SET_ICON_ANIM(p->c, p->unk20);
                    HUD_SET_ANIM(bar, p->unk3C);
                    bar->u0 = bar->u3 = 0.0f;
                    bar->w = -0x78;
                    bar->x = 0x269 << 16;
                    self->flags |= 0x80;
                }
                if (self->flags & 0x300) {
                    HUD_SET_ANIM(bar, p->unk34);
                    self->flags &= ~0x3C0;
                }
            }
        }
    }
}

void hudUpdateCombo(void *arg0)
{
    s32 pad[2];
    HudSelf *self = arg0;
    HudCtr *p = (HudCtr *)((u8 *)self + 0xb8);
    hudUpdate(self, self->y, self->x, p, 0x20);
    p = (HudCtr *)((u8 *)self + 0xfc);
    hudUpdate(self, self->x, self->y, p, 0x800);
}

/* The last buttons a player pressed, newest at the end. */
typedef struct KeyLog {
    s32 player;
    s32 count;
    s32 idleTime;
    u32 held;
    u32 buttons[0x19];
} KeyLog;

void keyLogUpdate(u8 *arg0) {
    extern void keyLogPush(void *, s32);
    extern void keyLogDraw(void *);
    u32 held;
    s32 mask = 0xF0F7F;
    KeyLog *log = (KeyLog *)(arg0 + 0x140);
    s32 cnt = 0;
    u32 b10, b20, b40, b80;
    u32 pressed;
    u32 flags;
    u32 dir;

    held = padStates[log->player].held & mask;
    pressed = padStates[log->player].pressed & mask;
    held = inputMapButtons(saveData + (log->player << 4) + 0x914, held);
    pressed = inputMapButtons(saveData + (log->player << 4) + 0x914, pressed);
    if (log->idleTime >= 0x3C && pressed != 0) {
        memset(log->buttons, 0, sizeof(log->buttons));
        log->held = 0;
        log->count = 0;
    }
    if (pressed != 0) {
        log->idleTime = 0;
    } else if (log->idleTime <= 0x3C) {
        log->idleTime++;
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
            if (log->count == 0x19) {
                log->buttons[0x18] |= 0x40000000;
            } else {
                log->buttons[log->count - 1] |= 0x40000000;
            }
        }
        log->held = held;
    }
    keyLogDraw(log);
}

void keyLogPush(s32 *a, s32 v) {
    if (a[1] == 0x19) {
        a[4] = a[5];
        a[5] = a[6];
        a[6] = a[7];
        a[7] = a[8];
        a[8] = a[9];
        a[9] = a[10];
        a[10] = a[11];
        a[11] = a[12];
        a[12] = a[13];
        a[13] = a[14];
        a[14] = a[15];
        a[15] = a[16];
        a[16] = a[17];
        a[17] = a[18];
        a[18] = a[19];
        a[19] = a[20];
        a[20] = a[21];
        a[21] = a[22];
        a[22] = a[23];
        a[23] = a[24];
        a[24] = a[25];
        a[25] = a[26];
        a[26] = a[27];
        a[27] = a[28];
        a[28] = v;
        return;
    }
    a[4 + a[1]] = v;
    a[1] = a[1] + 1;
}

void keyLogDraw(u32 *arg0) {
    s8 a, b, c;
    int i;

    spriteBegin(0, 4);
    spriteCurSetTex(0, 0, 0);
    spriteCurSetPos(0, 0x168);
    spriteCurSetSize(0x280, 0x18);
    spriteCurSetColor(0x280F80);
    spriteCurClear();
    for (i = 0; i < 0x19; i++) {
        switch (arg0[i + 4] & 0x3FFFFFFF) {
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
        if (arg0[i + 4] & 0x80000000) {
            spriteBegin(0x68, 4);
            spriteCurSetTex(3, 0, 0);
            spriteCurSetPos(i * 0x18 + 0x14, 0x168);
            spriteCurSetSize(0x10, 0x10);
            spriteCurSetColor(0xFFFF00FF);
            spriteCurClear();
        } else if (arg0[i + 4] & 0x40000000) {
            spriteBegin(0x68, 4);
            spriteCurSetTex(3, 1, 0);
            spriteCurSetPos(i * 0x18 + 0x1C, 0x170);
            spriteCurSetSize(0x10, 0x10);
            spriteCurSetColor(0xFFFF00FF);
            spriteCurClear();
        }
    }
}

typedef struct InputLog {
    u8 pad0[0x74];
    s32 count;
    s32 idleTime;
    u32 buttons[0x19];
} InputLog;
extern void attackLogPush(s32 *, s32);
extern void attackLogDraw(void *);
extern void *memset(void *, int, u32);
void attackLogUpdate(void *arg0) {
    s32 temp_r3;
    u8 *temp_r31 = (u8 *)arg0 + 0x140;
    s32 var_r30 = 0;
    u8 *temp_r29 = ((u8 **)((u8 *)arg0 + 8))[*(s32 *)temp_r31];

    if (*(s32 *)(temp_r31 + 0x78) >= 0x3C && (*(u32 *)(temp_r29 + 0x120) & 0x80000000)) {
        memset(temp_r31 + 0x7C, 0, 0x64);
        *(s32 *)(temp_r31 + 0x74) = 0;
    }
    if (*(u32 *)(temp_r29 + 0x120) & 0x80000000) {
        if (*(u32 *)(temp_r29 + 0x134) & 0x800) {
            temp_r3 = *(s32 *)(temp_r29 + 0x12C);
            if (temp_r3 & 0x100) {
                var_r30 |= 1;
            }
            if (temp_r3 & 0x80) {
                var_r30 |= 2;
            }
            if (temp_r3 & 0x40) {
                var_r30 |= 4;
            }
            if (temp_r3 & 0x80000000) {
                var_r30 |= 8;
            }
            if (var_r30 & 0xFFFFFFF7) {
                attackLogPush((s32 *)temp_r31, var_r30);
            }
        }
        *(s32 *)(temp_r31 + 0x78) = 0;
    } else {
        temp_r3 = *(s32 *)(temp_r31 + 0x78);
        if (temp_r3 <= 0x3C) {
            *(s32 *)(temp_r31 + 0x78) = temp_r3 + 1;
        }
    }
    attackLogDraw(temp_r31);
}

void attackLogPush(s32 *a, s32 arg1) {
    if (a[0x74 / 4] == 0x19) {
        a[0x7C / 4] = a[0x80 / 4];
        a[0x80 / 4] = a[0x84 / 4];
        a[0x84 / 4] = a[0x88 / 4];
        a[0x88 / 4] = a[0x8C / 4];
        a[0x8C / 4] = a[0x90 / 4];
        a[0x90 / 4] = a[0x94 / 4];
        a[0x94 / 4] = a[0x98 / 4];
        a[0x98 / 4] = a[0x9C / 4];
        a[0x9C / 4] = a[0xA0 / 4];
        a[0xA0 / 4] = a[0xA4 / 4];
        a[0xA4 / 4] = a[0xA8 / 4];
        a[0xA8 / 4] = a[0xAC / 4];
        a[0xAC / 4] = a[0xB0 / 4];
        a[0xB0 / 4] = a[0xB4 / 4];
        a[0xB4 / 4] = a[0xB8 / 4];
        a[0xB8 / 4] = a[0xBC / 4];
        a[0xBC / 4] = a[0xC0 / 4];
        a[0xC0 / 4] = a[0xC4 / 4];
        a[0xC4 / 4] = a[0xC8 / 4];
        a[0xC8 / 4] = a[0xCC / 4];
        a[0xCC / 4] = a[0xD0 / 4];
        a[0xD0 / 4] = a[0xD4 / 4];
        a[0xD4 / 4] = a[0xD8 / 4];
        a[0xD8 / 4] = a[0xDC / 4];
        a[0xDC / 4] = arg1;
        return;
    }
    a[0x7C / 4 + a[0x74 / 4]] = arg1;
    a[0x74 / 4] = a[0x74 / 4] + 1;
}

void attackLogDraw(void *arg0) {
    InputLog *log = arg0;
    s32 i;

    spriteBegin(0, 4);
    spriteCurSetTex(0, 0, 0);
    spriteCurSetPos(0, 0x140);
    spriteCurSetSize(0x280, 0x28);
    spriteCurSetColor(0xA1480);
    spriteCurClear();
    for (i = 0; i < 0x19; i++) {
        if (log->buttons[i] & 8) {
            spriteBegin(0, 4);
            spriteCurSetTex(0, 0, 0);
            spriteCurSetPos(i * 0x18 + 0x14, 0x140);
            spriteCurSetSize(0x18, 0x28);
            spriteCurSetColor(0xA0A0A080);
            spriteCurClear();
        }
        if (log->buttons[i] & 2) {
            spriteBegin(0x67, 4);
            spriteCurSetTex(0, 0x16, 1);
            spriteCurSetPos(i * 0x18 + 0x14, 0x148);
            spriteCurSetSize(0x18, 0x18);
            spriteCurSetColor(-1);
            spriteCurClear();
        }
        if (log->buttons[i] & 1) {
            spriteBegin(0x67, 4);
            spriteCurSetTex(0, 0x11, 2);
            spriteCurSetPos(i * 0x18 + 0x14, 0x140);
            spriteCurSetSize(0x18, 0x18);
            spriteCurSetColor(-1);
            spriteCurClear();
        }
        if (log->buttons[i] & 4) {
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

void trainingInfoDraw(u8 *arg0) {
    s32 v, x, j, i;
    trainingInfoDraw_Ent *ents[2];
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
            textPutStringPtr(((s32 (*)[5])lbl_8017E328)[i][j]);
            v += 0x20;
        }
        x = 0x1D4;
    }
    ents[0] = (trainingInfoDraw_Ent *)(arg0 + 0xB8);
    ents[1] = (trainingInfoDraw_Ent *)(arg0 + 0xFC);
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
