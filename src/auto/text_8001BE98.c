/* 0x8001BE98-0x8001E430. Original file name unknown; boundaries from constant pools. */
#include "common.h"

extern u32 HSD_Rand();

#define F5A4(t, o) (*(t *)(a + (o)))

void chrClearThrow(void *);
void cmdClear(s16 *);
void chrClearSpAtk(u8 *);
extern f32 lbl_80200380;
extern f32 lbl_80200384;
extern f32 lbl_80200390;
typedef struct Own8001C { u8 pad0[0x120]; u32 f120; u8 pad124[0x10]; u32 f134; } Own8001C;
typedef struct Chr8001C { u8 pad0[4]; s32 f4; u8 pad8[0x30]; Own8001C *f38; u8 pad3C[4]; struct { u8 pad[0x18]; u32 f18; u32 f1C; } *f40; u8 pad44[0xC8]; u32 *f10C; u8 pad110[0x24]; u32 f134; u8 pad138[4]; s32 f13C; u8 pad140[0x12C]; s32 f26C; s32 f270; s32 f274; s32 f278; u8 pad27C[4]; s32 f280; u8 pad284[0x590]; s32 f814; } Chr8001C;
void fn_8002B078();
void chrDisableAttack(void *);
typedef struct Ent8001BF44 {
    u32 f0; u8 pad4[0x1C]; s32 f20; u8 pad24[0xFC]; u32 f120; u32 f124; u32 f128; u8 pad12C[8]; u32 f134; u8 pad138[4]; s32 f13C; s32 f140; u8 pad144[0x70]; f32 f1B4; f32 f1B8; u8 pad1BC[0x60]; s32 f21C; s32 f220; u8 pad224[4]; s32 f228; u8 pad22C[4]; s32 f230; u8 pad234[4]; s32 f238; u8 pad23C[0x2C]; s32 f268; s32 f26C; s32 f270; s32 f274; u8 pad278[0x14]; s32 f28C; s32 f290;
} Ent8001BF44;
typedef struct Slot8001C1B8 { char pad[0x34]; s32 a, b, c, d; } Slot8001C1B8;
typedef struct Glob8001C1B8 { char pad[0x664]; Slot8001C1B8 *slot; } Glob8001C1B8;
s32 taskSendAll(s32 n);
s32 sndRequest(s32, s32, s32, s32);
typedef struct Obj8001C104 { char pad[0x110]; f32 a, b, c; char pad2[8]; u32 flags; } Obj8001C104;
void gaugeSetMax(char *, int);
typedef struct GSt { s32 pad0[4]; s32 f10; u8 pad14[0x40]; s32 f54; } GSt;
extern GSt lbl_801AAFF8;
extern s32 dbgPrintf(const char *, ...);
extern u8 lbl_801A8D78[];
extern s16 lbl_801AA12C[];
extern s16 lbl_801AA1F8[];
extern s16 lbl_801AA188[];
s32 taskSendAll(s32 arg0);
s32 dbgPrintf(const char *fmt, ...);
void chrRumble(void *arg0, int arg1, int arg2);
void fn_8001C1B8(void *, s32, s32);
void chrDecideAction(void *arg0) {
    struct S { u8 pad[0x124]; u32 flags; u8 pad2[0x21C - 0x128]; s32 val; };
    s32 chrChooseAction(void *, s32);
    s32 inputCheckGuard(void *, s32);
    void inputResetGuard(void *);
    extern s32 lbl_801FF510;
    struct S *s = arg0;
    s32 temp_r31;
    s32 temp_r3;

    lbl_801FF510 = 0;
    temp_r31 = chrChooseAction(arg0, 0);
    if (lbl_801FF510 == 0 && inputCheckGuard(arg0, 0) != 0) {
        inputResetGuard(arg0);
    }
    temp_r3 = temp_r31 & 0x3FFF;
    if (temp_r31 >= 0 && s->val != temp_r3) {
        s->val = temp_r3;
        if (temp_r31 & 0x8000) {
            s->flags |= 0x40;
        } else {
            s->flags &= ~0x40;
        }
    }
}

void chrClearMotionRate();
s32 chrStartAction(Ent8001BF44 *o) {
    f32 z;
    if (o->f20 / 16 != 3 || !(o->f120 & 0x1000000)) {
        if (o->f0 & 0x800) {
            o->f0 &= ~0x800;
            o->f21C = o->f228;
        }
        if ((o->f0 & 0x1000) && (o->f124 & 0x10000000)) {
            o->f0 &= ~0x1000;
            o->f21C = o->f228;
        }
    }
    if (o->f21C < 0) {
        return 0;
    }
    if (o->f21C != o->f220) {
        if (o->f21C >= 0x90) {
            o->f124 &= 0xEFFFBFFC;
            o->f230 = (o->f21C - 0x90) & 0xFFF;
        }
        o->f124 &= 0xFFFC7FC7;
        o->f128 &= 0x91CFFE2E;
        o->f134 &= ~0x2010;
        if (o->f21C >= 0x2000) {
            o->f128 |= 0x100;
            o->f21C -= 0x2000;
        } else if (o->f21C >= 0x1000) {
            o->f128 |= 0x10000000;
        }
        chrClearMotionRate(o, 0);
        z = 0.0f;
        o->f1B4 = z;
        o->f1B8 = z;
        o->f13C = -1;
        o->f274 = -1;
        chrDisableAttack(o);
        o->f140 = 0;
        o->f270 = 0;
        o->f26C = 0;
        o->f268 = 0;
        o->f238 = 0;
        o->f28C = 0;
        o->f290 = -1;
        return 1;
    }
    return 0;
}

extern f32 lbl_80200380;
extern f32 lbl_80200384;
void chrClearMotionRate(void *arg0) {
    f32 z = 0.0f;
    *(f32 *)((char *)arg0 + 0x110) = z;
    *(f32 *)((char *)arg0 + 0x114) = z;
    *(f32 *)((char *)arg0 + 0x118) = z;
}

void chrSetMotionRate(Obj8001C104 *o, s32 arg1, f32 farg0, f32 farg1) {
    if (!(o->flags & 0x10)) {
        o->a = farg0;
        o->b = farg1;
        o->c = (o->b - o->a) / ((f32)arg1 / 60.0f);
    }
}

void chrSetMotionRateAdd(Obj8001C104 *o, s32 arg1, f32 farg0, f32 farg1) {
    if (!(o->flags & 0x10)) {
        o->a = farg0;
        o->b = farg1;
        o->c = (o->b - o->a) / ((f32)arg1 / 60.0f + (o->b - o->a));
    }
}

void fn_8001C1B8(void *arg0, s32 arg1, s32 arg2) {
    Slot8001C1B8 **p = &((Glob8001C1B8 *)&lbl_801AAFF8)->slot;
    (*p)->a = 0x14;
    (*p)->b = *(s32 *)((char *)arg0 + 4);
    (*p)->c = arg1;
    (*p)->d = arg2;
    taskSendAll(0x100);
}

s32 fn_8001C210(Chr8001C *o) {
    Slot8001C1B8 **p = &((Glob8001C1B8 *)&lbl_801AAFF8)->slot;
    (*p)->a = 0x15;
    (*p)->b = o->f4;
    taskSendAll(0x100);
    return (*p)->a;
}

void chrSetReversalDelay(void *arg0, s32 arg1) {
    M2C_FIELD(arg0, s32 *, 0x28C) = (s32) (arg1 << 8);
}

void chrSetReversalTime(void *arg0, s32 arg1) {
    if (arg1 < 0) {
        M2C_FIELD(arg0, s32 *, 0x290) = -1;
        return;
    }
    M2C_FIELD(arg0, s32 *, 0x290) = (s32) (arg1 << 8);
}

extern f32 lbl_80200390;
extern f32 lbl_80200380;
extern f32 lbl_80200384;
extern f32 lbl_80200390;

typedef struct Anim8001BE98 {
    u8 pad0[0xC];
    f32 unkC;
    u8 pad10[0xC];
    struct Anim8001BE98 *unk1C;
} Anim8001BE98;

typedef struct Chr8001C294 {
    u8 pad0[0x38];
    struct Chr8001C294 *unk38;
    u8 pad3C[0xD0];
    Anim8001BE98 *unk10C;
    f32 unk110;
    f32 unk114;
    f32 unk118;
    u8 pad11C[8];
    u32 unk124;
    u8 pad128[0x164];
    s32 unk28C;
    s32 unk290;
} Chr8001C294;

/* Seconds to the nearest frame. */
#define SEC_TO_FRAME(t) ((60.0f * (t) > 0.0f) ? (s32)(60.0f * (t) + 0.5f) : (s32)(60.0f * (t) - 0.5f))

/* The frame an animation is on at the given time. */
static inline s32 timeToFrame(f32 time) {
    s32 cur, frame;
    if (60.0f * time > 0.0f) {
        cur = 60.0f * time + 0.5f;
    } else {
        cur = 60.0f * time - 0.5f;
    }
    frame = cur - 1;
    if (cur - 1 < 0) {
        frame = 0;
    }
    return frame;
}

void chrSyncMotionToEnemy(Chr8001C294 *chr, s32 arg1) {
    s32 length, frames;
    Chr8001C294 *enemy = chr->unk38;
    Anim8001BE98 *anim = chr->unk10C;
    Anim8001BE98 *enemyAnim = enemy->unk10C;

    if (enemy->unk290 >= 0) {
        chr->unk124 |= 0x10;
        enemy = chr->unk38;
        length = enemy->unk290;
        frames = length;
        if (length == 0) {
            frames = timeToFrame(enemyAnim->unk1C->unkC) - timeToFrame(enemyAnim->unkC) + 1;
        }
        frames += enemy->unk28C + arg1;
        chr->unk110 = anim->unkC;
        chr->unk114 = anim->unk1C->unkC;
        chr->unk118 = (chr->unk114 - chr->unk110) / ((f32)frames / 60.0f);
    }
}

void chrSetRate(void *arg0, s32 arg1) {
    s32 temp_r5;
    s32 var_r6;

    temp_r5 = M2C_FIELD(arg0, s32 *, 0x120);
    var_r6 = 0x100;
    if ((temp_r5 & 0x80000000) && !(temp_r5 & 0x40000000) && ((s32) M2C_FIELD(arg0, s32 *, 0x21C) != 0xBE)) {
        var_r6 = M2C_FIELD(arg0, s32 *, 0x820);
    }
    if (arg1 != 0) {
        var_r6 = arg1;
    }
    M2C_FIELD(arg0, s32 *, 0x218) = var_r6;
    M2C_FIELD(M2C_FIELD(M2C_FIELD(arg0, void **, 0x30), void **, 0x18), s32 *, 0x2C) = var_r6;
}

void chrUpdateTimers(u8 *p) {
    s32 *w = (s32 *)p;
    f32 *f = (f32 *)p;
    u8 *q;
    s32 t;
    ((f32 *)w[0x43])[4] = 0.0166666666 * (f32)w[0x86] / 256.0;
    if (f[0x46] != 0.0f) {
        f32 *r = (f32 *)w[0x43];
        if (r[3] >= f[0x44] - 0.0001f && r[3] <= f[0x45]) {
            r[4] = r[4] * f[0x46];
        }
    }
    w[0x8E] = w[0x8E] + w[0x86];
    w[0x9A] = w[0x9A] + w[0x86];
    if (w[0x9C] > 0) {
        w[0x9C] = w[0x9C] - w[0x86];
        if (w[0x9C] < w[0x86]) {
            s32 *o;
            w[0x9C] = 0;
            o = (s32 *)w[0xE];
            if (!(o[0x48] & 0x400000) || !(o[0x48] & 0x10000000) || !(o[0x4D] & 0x20)) {
                w[0x4F] = 0;
            }
            if (w[8] / 16 == 3 && (w[0x48] & 0x1000000)) {
                w[0x4F] = -1;
            } else {
                w[0x4D] |= 0x800;
            }
        }
    }
    if (w[0x9B] > 0) {
        w[0x9B] = w[0x9B] - w[0x86];
        if (w[0x9B] <= 0) {
            w[0x9B] = 0;
            w[0x4F] = -1;
        }
    }
    if (w[0x9C] == 0 && w[0x9B] == 0) {
        if (w[0x9D] >= 0) {
            w[0x9D] = w[0x9D] + w[0x86];
        }
    }
    if (w[0xAA] > 0) {
        w[0x50] = -1;
        if ((w[0xAA] = w[0xAA] - w[0x86]) <= 0 || w[0x87] != 1) {
            w[0xAA] = 0;
            w[0x50] = 0;
        }
    }
    q = (u8 *)w[0xE];
    if (q != 0 && (*(s32 *)(q + 0x120) & 0x10400000) == 0x10400000 && *(s32 *)(q + 0x2B8) == 0 && w[0x4F] >= 0) {
        w[0x4F] = -1;
    }
    if ((w[0x4B] & 0x80000000) && w[0x9B] < 0xC00 && w[0x9D] <= w[0x86]) {
        w[0x4D] |= 0x4000;
    } else {
        w[0x4D] &= ~0x4000;
    }
    if (w[0xAB] > 0) {
        if (*(u16 *)(p + 0x370) & 0x27F) {
            w[0xAB] = w[0xAB] - w[0x86] * 2;
        }
        if ((w[0xAB] = w[0xAB] - w[0x86]) <= 0) {
            w[0xAB] = 0;
        }
        chrClearSpAtk(p);
        chrClearThrow(p);
    }
    if (w[0x205] > 0) {
        if ((w[0x205] = w[0x205] - w[0x86]) <= 0) {
            w[0x205] = 0;
            t = w[0x204];
            if (t >= 0 && (w[0x48] & 0x80000000)) {
                if ((t & 0xF00) == 0x200) {
                    sndRequest(0x300, t + (w[1] << 8), 0x7F00, 0);
                } else {
                    sndRequest(0x300, t, 0x7F00, 0);
                }
            }
        }
    }
    if (w[0x202] > 0) {
        if ((w[0x202] = w[0x202] - w[0x86]) <= 0) {
            w[0x202] = 0;
            t = w[0x201];
            if (t >= 0) {
                if ((t & 0xF00) == 0x200) {
                    sndRequest(0x300, t + (w[1] << 8), 0x7F00, 0);
                } else {
                    sndRequest(0x300, t, 0x7F00, 0);
                }
            }
        }
    }
}

void chrSetAttackPower(u8 *p, s32 mode, s32 a, s32 b) {
    switch (mode) {
    case 0:
        *(s32 *)(p + 0x27C) = a;
        *(s32 *)(p + 0x284) = b;
        break;
    case 1:
    case 2:
        *(s32 *)(p + 0x27C) = *(s32 *)(p + 0x27C) + a;
        *(s32 *)(p + 0x284) = *(s32 *)(p + 0x284) + b;
        break;
    case 3:
        if (*(s32 *)(p + 0x134) & 0x100) {
            a = (a * (*(s32 *)(p + 0x260) * 2 + 0x12BFB)) / 153590;
        } else {
            a = (a * (*(s32 *)(p + 0x260) * 4 + 0x1A3F9)) / 153590;
        }
        *(s32 *)(p + 0x27C) = a;
        *(s32 *)(p + 0x284) = b;
        break;
    }
    *(s16 *)(p + 0x790) = *(s16 *)(p + 0x790) + a;
    if (*(s32 *)(p + 0x12C) & 0x10000000) {
        *(s32 *)(*(u8 **)(p + 0x38) + 0x80C) = 0x10B;
    } else {
        *(s32 *)(*(u8 **)(p + 0x38) + 0x80C) = 0x100;
    }
    switch (*(s32 *)(p + 0x12C) & 0x38) {
    case 8:
        *(s32 *)(p + 0x810) = 0x110;
        return;
    case 16:
        *(s32 *)(p + 0x810) = 0x111;
        return;
    case 32:
        *(s32 *)(p + 0x810) = 0x112;
        return;
    case 0:
        *(s32 *)(p + 0x810) = 0x112;
        return;
    default:
        if (*(s32 *)(p + 0x27C) > 0x19) {
            *(s32 *)(p + 0x810) = 0x112;
            return;
        }
        if (*(s32 *)(p + 0x27C) > 0x14) {
            *(s32 *)(p + 0x810) = 0x111;
            return;
        }
        *(s32 *)(p + 0x810) = 0x110;
        return;
    }
}

void chrSetAttackAngle(Chr8001C *o, s32 a, s32 b) {
    o->f280 = a;
    if (*o->f10C & 4) {
        o->f278 = (-b << 16) >> 16;
    } else {
        o->f278 = (b << 16) >> 16;
    }
}

void chrSetAttackTime(Chr8001C *o, s32 a, s32 b, s32 c) {
    Own8001C *p;
    o->f13C = -1;
    chrDisableAttack(o);
    if (a == 0) {
        o->f274 = 0;
    } else {
        o->f274 = -1;
    }
    if (b < 0) {
        fn_8002B078(o);
        o->f270 = -1;
    } else {
        o->f270 = b << 8;
        if (o->f270 == 0) {
            o->f134 |= 0x800;
            p = o->f38;
            if (!(p->f120 & 0x400000) || !(p->f120 & 0x10000000) || !(p->f134 & 0x20)) {
                o->f13C = 0;
            }
        }
    }
    if (c < 0) {
        o->f26C = -1;
    } else {
        o->f26C = c << 8;
    }
    o->f814 = o->f270;
}

void chrClearTrail(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0x7F4) = -1;
    M2C_FIELD(arg0, s32 *, 0x7F8) = -1;
    M2C_FIELD(arg0, s32 *, 0x7FC) = -1;
    M2C_FIELD(arg0, s32 *, 0x800) = -1;
}

extern u32 lbl_801FF4FC;
extern void *lbl_801FF4F8;
extern void chrTrailColored();
extern void chrTrailClaw();
extern void chrTrailBolt();
extern void chrTrailPlain();
extern void chrTrailParticle();
extern void chrTrailGlow();
extern s32 hitHasJoint();
extern void chrJointEffect();
void chrMakeTrail(u8 *a, s32 b, s32 c) {
    s32 x, y, z;
    if (!(*(u32 *)((u8 *)lbl_801AA188 + 4) & 8)) return;
    if (F5A4(s32, 0x7F8) < 0) x = F5A4(s32, 0x270) / F5A4(s32, 0x218) - 4;
    else x = (F5A4(s32, 0x7F8) << 8) / F5A4(s32, 0x218);
    if (F5A4(s32, 0x7FC) < 0) y = F5A4(s32, 0x26C) / F5A4(s32, 0x218);
    else y = (F5A4(s32, 0x7FC) << 8) / F5A4(s32, 0x218);
    if (F5A4(s32, 0x800) < 0) z = 4;
    else z = (F5A4(s32, 0x800) << 8) / F5A4(s32, 0x218);
    switch (F5A4(s32, 0x7F4)) {
    case -1:
        /* the original has a body here that generates no code; its contents are unknown */
        (void)F5A4(s32, 0x7F4);
        break;
    case 6:
        switch (b) {
        case 10: chrTrailColored(a, 10, x, y, z, c); break;
        case 14: chrTrailColored(a, 14, x, y, z, c); break;
        case 17: chrTrailColored(a, 17, x, y, z, c); break;
        case 20: chrTrailColored(a, 20, x, y, z, c); break;
        }
        break;
    case 2:
    case 3:
        switch (b) {
        case 10: chrTrailClaw(a, 10, x, y, z, c); break;
        case 14: chrTrailClaw(a, 14, x, y, z, c); break;
        case 17: chrTrailClaw(a, 45, x, y, z, c); break;
        case 20: chrTrailClaw(a, 51, x, y, z, c); break;
        }
        break;
    case 4:
        switch (b) {
        case 10: chrTrailBolt(a, 10, x, y, z, c); break;
        case 14: chrTrailBolt(a, 14, x, y, z, c); break;
        case 17: chrTrailBolt(a, 45, x, y, z, c); break;
        case 20: chrTrailBolt(a, 51, x, y, z, c); break;
        }
        break;
    case 1:
        switch (b) {
        case 10: chrTrailPlain(a, 10, x, y, z, c); break;
        case 14: chrTrailPlain(a, 14, x, y, z, c); break;
        case 17: chrTrailPlain(a, 45, x, y, z, c); break;
        case 20: chrTrailPlain(a, 51, x, y, z, c); break;
        }
        break;
    case 7:
        switch (b) {
        case 10: chrTrailParticle(a, 10, x, y, z, c); break;
        case 14: chrTrailParticle(a, 14, x, y, z, c); break;
        case 17: chrTrailParticle(a, 45, x, y, z, c); break;
        case 20: chrTrailParticle(a, 51, x, y, z, c); break;
        }
        break;
    case 5:
        switch (b) {
        case 10: chrTrailGlow(a, 10, x, y, z, c); break;
        case 14: chrTrailGlow(a, 14, x, y, z, c); break;
        case 17: chrTrailGlow(a, 45, x, y, z, c); break;
        case 20: chrTrailGlow(a, 51, x, y, z, c); break;
        }
        break;
    }
    if (F5A4(u32, 0x818) & 0x40000) F5A4(u32, 0x12C) |= 0x20000;
    if (F5A4(u32, 0x818) & 0x400000) {
        if (hitHasJoint(a, 16) || hitHasJoint(a, 17) || hitHasJoint(a, 19) || hitHasJoint(a, 20))
            F5A4(u32, 0x12C) |= 0x20000;
    }
    if ((F5A4(u32, 0x12C) & 0x20000) && F5A4(s32, 0x21C) != 0x11F && !(F5A4(u32, 0x128) & 0x80)) {
        u32 t;
        chrJointEffect(a, b, 0, 0, 0);
        t = *(u32 *)(lbl_801A8D78 + 0x34);
        if (t == lbl_801FF4FC && a == lbl_801FF4F8) return;
        lbl_801FF4FC = t;
        lbl_801FF4F8 = a;
        sndRequest(0x300, 0x124, 0x7F00, 0);
    }
}

void chrPlayDamageVoice(void *arg0, s32 arg1, s32 arg2) {
    char *p = arg0;
    s32 v;
    s32 t;
    if (arg2 != 0) {
        if (!(*(u32 *)(p + 0x20) & 0xF)) {
            v = *(s32 *)(*(char **)(p + 0x40) + 0x8);
        } else {
            v = *(s32 *)(*(char **)(p + 0x40) + 0x14);
        }
        if (v >= 0) {
            if ((v & 0xF00) == 0x200) {
                sndRequest(0x300, v + (*(s32 *)(p + 4) << 8), 0x7F00, 5);
                return;
            }
            sndRequest(0x300, v, 0x7F00, 5);
        }
    } else {
        t = *(s32 *)(p + 0x130);
        if ((t & 0x08000000) && (arg1 & 0x04000000)) {
            if (!(*(u32 *)(p + 0x20) & 0xF)) {
                if (!(t & 0x80)) {
                    v = *(s32 *)(*(char **)(p + 0x40) + 0);
                    sndRequest(0x300, 0x11A, 0x7F00, 0);
                } else {
                    v = *(s32 *)(*(char **)(p + 0x40) + 4);
                    sndRequest(0x300, 0x11B, 0x7F00, 0);
                }
            } else {
                if (!(t & 0x80)) {
                    sndRequest(0x300, 0x11A, 0x7F00, 0);
                } else {
                    sndRequest(0x300, 0x11B, 0x7F00, 0);
                }
                v = *(s32 *)(*(char **)(p + 0x40) + 0xC);
            }
            if (v >= 0) {
                if ((v & 0xF00) == 0x200) {
                    sndRequest(0x300, v + (*(s32 *)(p + 4) << 8), 0x7F00, 5);
                    return;
                }
                sndRequest(0x300, v, 0x7F00, 5);
            }
        }
    }
}

s32 fn_8001D07C(void *arg0) {
    s32 temp_r4;

    temp_r4 = M2C_FIELD(arg0, s32 *, 0x20);
    if (!(temp_r4 & 0xF)) {
        return M2C_FIELD(M2C_FIELD(arg0, void **, 0x40), s32 *, 0x20);
    }
    if ((s32) (temp_r4 / 16) == 3) {
        return M2C_FIELD(M2C_FIELD(arg0, void **, 0x40), s32 *, 0x28);
    }
    return M2C_FIELD(M2C_FIELD(arg0, void **, 0x40), s32 *, 0x24);
}

s32 fn_8001D0BC(void *arg0) {
    s32 temp_r4;

    temp_r4 = M2C_FIELD(arg0, s32 *, 0x20);
    if (!(temp_r4 & 0xF)) {
        return M2C_FIELD(M2C_FIELD(arg0, void **, 0x40), s32 *, 0x20);
    }
    if ((s32) (temp_r4 / 16) == 3) {
        return M2C_FIELD(M2C_FIELD(arg0, void **, 0x40), s32 *, 0x28);
    }
    return M2C_FIELD(M2C_FIELD(arg0, void **, 0x40), s32 *, 0x24);
}

void chrPlayHyperVoice(Chr8001C *o) {
    s32 v;
    v = o->f40->f18;
    if ((v & 0xF00) == 0x200) {
        sndRequest(0x308, v + (o->f4 << 8), 0x7F00, 0);
    } else {
        sndRequest(0x308, o->f40->f18, 0x7F00, 0);
    }
    v = o->f40->f1C;
    if ((v & 0xF00) == 0x200) {
        sndRequest(0x308, v + (o->f4 << 8), 0x7F00, 0x14);
    } else {
        sndRequest(0x308, o->f40->f1C, 0x7F00, 0x14);
    }
}

s32 chrMapVoice(u8 *p, s32 arg1) {
    extern u32 HSD_Rand();

    if (!(*(s32 *)(p + 0x20) & 0xF)) {
        switch (arg1) {
        case 0x21F:
            arg1 = **(s32 **)(p + 0x40);
            break;
        case 0x21E:
            arg1 = (*(s32 **)(p + 0x40))[1];
            break;
        case 0x21D:
            arg1 = (*(s32 **)(p + 0x40))[2];
            break;
        case 0x21C:
            arg1 = (*(s32 **)(p + 0x40))[4];
            break;
        case 0x21A:
        case 0x21B:
            if ((HSD_Rand() >> 8) & 1) {
                arg1 = (*(s32 **)(p + 0x40))[0x2C / 4];
            } else {
                arg1 = (*(s32 **)(p + 0x40))[0x30 / 4];
            }
            break;
        }
    } else {
        switch (arg1) {
        case 0x21C:
        case 0x21D:
        case 0x21E:
        case 0x21F:
            arg1 = (*(s32 **)(p + 0x40))[3];
            break;
        }
    }
    return arg1;
}

void chrPrintAction(char *arg0, s32 unused) {
    dbgPrintf("RATE%03x NO%03x (O%03x,N%03x,T%03x)\n", *(s32 *)(arg0 + 0x218), *(s32 *)(arg0 + 0x21C), *(s32 *)(arg0 + 0x220), *(s32 *)(arg0 + 0x224), *(s32 *)(arg0 + 0x22C));
}

void chrPrintAttack(char *arg0, s32 unused) {
    dbgPrintf("ATK(%03x,%03x) FLAG%d\n", *(s32 *)(arg0 + 0x230), *(s32 *)(arg0 + 0x234), *(s32 *)(arg0 + 0x13C));
    dbgPrintf("CNT%03x TIME%03x DELAY%03x END%03x\n", *(s32 *)(arg0 + 0x268), *(s32 *)(arg0 + 0x26C), *(s32 *)(arg0 + 0x270), *(s32 *)(arg0 + 0x274));
    dbgPrintf("DIR%03x POW%03x ANG%03x DMG%03x\n", *(s32 *)(arg0 + 0x278), *(s32 *)(arg0 + 0x27C), *(s32 *)(arg0 + 0x280), *(s32 *)(arg0 + 0x284));
    dbgPrintf("REV%03x,%03x\n", *(s32 *)(arg0 + 0x28C), *(s32 *)(arg0 + 0x290));
}

void chrPrintTimers(char *arg0, s32 unused) {
    dbgPrintf("GURD%03x DOWN%03x DMG%03x UKEMI%03x CAN%03x\n", *(s32 *)(arg0 + 0x294), *(s32 *)(arg0 + 0x298), *(s32 *)(arg0 + 0x29C), *(s32 *)(arg0 + 0x2A0), *(s32 *)(arg0 + 0x2A4));
    dbgPrintf("GET%03x LEV%03x THROW%03x ETC%03x ACT%03x\n", *(s32 *)(arg0 + 0x2A8), *(s32 *)(arg0 + 0x2AC), *(s32 *)(arg0 + 0x2B0), *(s32 *)(arg0 + 0x2B4), *(s32 *)(arg0 + 0x238));
}

/* Names of the bits in the flag words at 0x120-0x134, lowest bit first. */
static char *afNames[64] = {
    "STAND", "FORWARD", "BACK", "DASH", "SIT", "FUSE", "UKEMI", "KIRI",
    "SPMDMG", "SLANT", "QUICK", "FLOAT", "JUMP", "FALL", "SMALL", "DAMAGE",
    "DOWNU", "DOWNO", "GETUP", "TURN", "TDOWN", "CANTACT", "ESCAPE", "BDEF",
    "BEAST", "UKI", "BUTT", "NDOWN", "DEF", "TFAIL", "THROW", "ATTACK",
};

static char *pfNames[64] = {
    "DEFOK", "BDEFOK", "BGUARD", "HIT", "REVERSAL", "GHIT", "COMBO", "FLOAT",
    "FALL", "ENEDMG", "DIRNOGRD", "ENEDWN", "ENEATK", "BDEF", "THROWOK", "BTNOMOVE",
    "NECKTURN", "ABSTURN", "AIR", "RINGOUT", "TURN", "ZOMBIE", "BACK", "BODY",
    "M_KABE", "GUARD", "DAMAGE", "ABSTURNR", "NORMAL", "DMG", "DEF", "OUT",
};

static char *nfNames[64] = {
    "KAMAE", "DISP", "TDMG", "3", "LEVERDIR", "GETUP", "HITEFT", "BREEFT",
    "HYPER", "9", "10", "JUMP", "FALL", "JSPD", "14", "MOVE",
    "ATTACK", "BUTTON", "COMBO", "19", "KABEHIT", "BODYTOUCH", "AGUARD", "DAMAGE",
    "GUARD", "AUTODIR", "ENEAUTO", "NJPTURN", "RINGOUT", "KABE", "TDOWN", "LEVER",
};

static char *kfNames[64] = {
    "REPLAY", "BDRIVE", "2", "POW_W", "POW_M", "POW_S", "LOW", "MIDDLE",
    "HIGH", "PUNCH", "KICK", "THROW", "OIUCHI", "SPECIAL", "NOGUARD", "TDOWN",
    "COUNTER", "BREAK", "COMBO", "DOWN", "YORO", "BUTT", "UKI", "FURI",
    "KORO", "REACH_L", "TATA", "HENSIN", "BEAST", "FREEZE", "CANCEL", "ATKCAN",
};

static char *dfNames[64] = {
    "F", "B", "R", "L", "W", "M", "S", "SPECIAL",
    "DOWN", "YORO", "BUTT", "UKI", "FURI", "KORO", "TATA", "NODIS",
    "A_LOW", "A_MIDDLE", "A_HIGH", "BREAK", "NBREAK", "OIUCHI", "TESCAPE", "MEKURI",
    "24", "25", "26", "COUNTER", "HITCNT", "HITCNT2", "OFFSET", "SPMDMG",
};

static char *efNames[64] = {
    "KABE", "KABEN", "KABEC", "ESCAPE", "COMNUKE", "RESCAPE", "HOKAN", "WARPHIP",
    "EASYCMD", "DISP", "BKOUT", "ATK", "SPOSE", "LEVERREV", "ATKCAN", "OFFBEAST",
    "HOPUP", "WARP", "FIX", "TAKEON", "RINGOUT", "TFAIL", "THROW", "TDOWN",
    "COMBO0", "COMBO1", "TESCAPE", "TIGER", "FLAG0", "FLAG1", "FLAG2", "FLAG3",
};

s32 chrGetAttackFlagName(s32 arg0) {
    return (s32)kfNames[arg0];
}

void chrPrintFlags(u8 *arg0, s32 arg1) {
    s32 i;
    u32 bits;
    switch (arg1) {
    case 0:
        dbgPrintf("AF");
        bits = *(u32 *)(arg0 + 0x120);
        for (i = 0; i < 0x20; i++) {
            if (bits & 1) dbgPrintf(" %s", afNames[i]);
            bits >>= 1;
        }
        dbgPrintf("\n");
        break;
    case 1:
        dbgPrintf("PF");
        bits = *(u32 *)(arg0 + 0x124);
        for (i = 0; i < 0x20; i++) {
            if (bits & 1) dbgPrintf(" %s", pfNames[i]);
            bits >>= 1;
        }
        dbgPrintf("\n");
        break;
    case 2:
        dbgPrintf("NF");
        bits = *(u32 *)(arg0 + 0x128);
        for (i = 0; i < 0x20; i++) {
            if (bits & 1) dbgPrintf(" %s", nfNames[i]);
            bits >>= 1;
        }
        dbgPrintf("\n");
        break;
    case 3:
        dbgPrintf("KF");
        bits = *(u32 *)(arg0 + 0x12C);
        for (i = 0; i < 0x20; i++) {
            if (bits & 1) dbgPrintf(" %s", kfNames[i]);
            bits >>= 1;
        }
        dbgPrintf("\n");
        break;
    case 4:
        dbgPrintf("DF");
        bits = *(u32 *)(arg0 + 0x130);
        for (i = 0; i < 0x20; i++) {
            if (bits & 1) dbgPrintf(" %s", dfNames[i]);
            bits >>= 1;
        }
        dbgPrintf("\n");
        break;
    case 5:
        dbgPrintf("EF");
        bits = *(u32 *)(arg0 + 0x134);
        for (i = 0; i < 0x20; i++) {
            if (bits & 1) dbgPrintf(" %s", efNames[i]);
            bits >>= 1;
        }
        dbgPrintf("\n");
        break;
    }
}

/* One hit of the combo shown by chrPrintCombo; times are in frames. */
typedef struct ComboHit8001D684 {
    s16 start;
    s16 active;
    s16 recover;
    s16 unk6;
    s16 total;
    s16 unkA;
} ComboHit8001D684;

typedef struct ComboLog8001D684 {
    ComboHit8001D684 hits[2][11];
    u32 flags[2][11];
} ComboLog8001D684;

typedef Anim8001BE98 Anim8001D684;

typedef struct Chr8001D684 {
    u8 pad0[4];
    s32 unk4;
    u8 pad8[0x100];
    void *unk108;
    Anim8001D684 *unk10C;
    u8 pad110[0x10];
    u32 unk120;
    u8 pad124[8];
    u32 unk12C;
    u8 pad130[0x13C];
    s32 unk26C;
    s32 unk270;
    s32 unk274;
    u8 pad278[4];
    s32 unk27C;
    u8 pad280[4];
    s32 unk284;
} Chr8001D684;

typedef struct Pad8001D684 {
    u8 pad0[0x28];
    u32 unk28;
    u8 pad2C[0x14];
} Pad8001D684;

/* Number of the last frame when a stretch has n frames. */
#define LAST_FRAME(n) ((n) - 1 < 0 ? 0 : (n) - 1)

/* Tenths of the damage left after n linked hits, at least one. */
#define DAMAGE_SCALE(n) (10 - ((n) >= 9 ? 9 : (n)))


static inline void printHitFlags(u32 flags) {
    if (flags & 0x40) {
        dbgPrintf("L");
    }
    if (flags & 0x80) {
        dbgPrintf("M");
    }
    if (flags & 0x100) {
        dbgPrintf("H");
    }
    if (flags & 0x20000) {
        dbgPrintf("G");
    }
    if (flags & 0x10000) {
        if (flags & 0x80000) {
            dbgPrintf("#1D");
        }
        if (flags & 0x100000) {
            dbgPrintf("#1Y");
        }
        if (flags & 0x200000) {
            dbgPrintf("#1B");
        }
        if (flags & 0x400000) {
            dbgPrintf("#1U");
        }
        if (flags & 0x800000) {
            dbgPrintf("#1F");
        }
        if (flags & 0x1000000) {
            dbgPrintf("#1K");
        }
        if (flags & 0x4000000) {
            dbgPrintf("#1T");
        }
    } else {
        if (flags & 0x80000) {
            dbgPrintf("#6D");
        }
        if (flags & 0x100000) {
            dbgPrintf("#6Y");
        }
        if (flags & 0x200000) {
            dbgPrintf("#6B");
        }
        if (flags & 0x400000) {
            dbgPrintf("#6U");
        }
        if (flags & 0x800000) {
            dbgPrintf("#6F");
        }
        if (flags & 0x1000000) {
            dbgPrintf("#6K");
        }
        if (flags & 0x4000000) {
            dbgPrintf("#6T");
        }
    }
    if (flags & 0x80000000) {
        dbgPrintf("#7C");
    }
}

/* Number of the last recorded hit and the frames since it. */
typedef struct ComboCount {
    s16 last;
    s16 wait;
} ComboCount;

/* Prints the frames and the damage of one hit. */
static inline void printComboHit(ComboHit8001D684 *hit, s16 *page, int i, int *streak, int stun, int *a, int *power) {
    int b;
    int length; /* frames of the previous hit from its active part on */

    if (!(*page & 1)) {
        *a = hit->unkA;
        b = hit->unk6;
        if (b == *a) {
            dbgPrintf("(%2d.#4%2d#3.#1%2d#3)#4%2d#3    ", hit->start, hit->active, hit->recover, b);
        } else {
            dbgPrintf("(%2d.#4%2d#3.#1%2d#3)#4%2d#3(%2d)", hit->start, hit->active, hit->recover, *a, b);
        }
    } else {
        dbgPrintf("(%2d.#4%2d#3.#2%2d#3)", hit->start, hit->active, hit->total);
        if (i != 0 && (length = hit[-1].active + hit[-1].total) - 1 + hit->start < stun) {
            (*streak)++;
            if (hit->unk6 != 0) {
                b = hit->unk6 * DAMAGE_SCALE(*streak) / 10;
                if (b == 0) {
                    b = 1;
                }
                *a = hit->unkA * DAMAGE_SCALE(*streak) / 10;
                if (*a == 0) {
                    *a = 1;
                }
            } else {
                b = *a = 0;
            }
            if (b == *a) {
                dbgPrintf("#6%2d    ", b);
            } else {
                dbgPrintf("#6%2d#3(%2d)", *a, b);
            }
        } else if (i != 0 && hit[-1].active > 1 && hit[-1].total + hit->start < stun) {
            (*streak)++;
            b = hit->unk6 * DAMAGE_SCALE(*streak) / 10;
            if (b == 0) {
                b = 1;
            }
            *a = hit->unkA * DAMAGE_SCALE(*streak) / 10;
            if (*a == 0) {
                *a = 1;
            }
            if (b == *a) {
                dbgPrintf("#1%2d    ", b);
            } else {
                dbgPrintf("#1%2d#3(%2d)", *a, b);
            }
        } else {
            *a = hit->unkA;
            b = hit->unk6;
            *streak = 0;
            if (b == *a) {
                dbgPrintf("#4%2d    ", b);
            } else {
                dbgPrintf("#4%2d#3(%2d)", *a, b);
            }
        }
    }
    *power = b;
}

static ComboHit8001D684 comboHits[2][11];
static u32 comboFlags[2][11];

void chrPrintCombo(void *arg0, s32 unused) {
    extern Pad8001D684 lbl_801A8C74[];
    static s16 comboPage[2];
    static s16 comboMode[2];
    static ComboCount comboCount[2];
    Chr8001D684 *chr = arg0;
    int i, streak, sum;
    int n;
    s32 start, active;
    s16 state;
    int id = chr->unk4;
    s16 *mode;
    int power, stun, damage;
    s32 w, h;

    if (chr->unk108 != NULL && chr->unk10C != NULL && chr->unk10C->unk1C != NULL) {
        if (lbl_801AA1F8[0] != 0 && (lbl_801A8C74[id].unk28 & 0x800)) {
            comboPage[id]++;
        }
        if (lbl_801AA1F8[0] == 0) {
            comboCount[id].wait++;
        }
        mode = &comboMode[id];
        state = *mode;
        if (state >= 0 && ((chr->unk274 == -1 && (chr->unk270 != 0 || chr->unk26C != 0)) || chr->unk274 == 0)) {
            if (state == 0) {
                comboCount[id].last = 0;
                n = 0;
            } else if (comboCount[id].last < 10) {
                n = ++comboCount[id].last;
            } else {
                n = comboCount[id].last;
            }
            start = comboHits[id][n].start = chr->unk270 / 256;
            active = comboHits[id][n].active = chr->unk26C / 256 - start;
            if (state == 2) {
                comboHits[id][n].total = comboHits[id][n].recover =
                    timeToFrame(chr->unk10C->unk1C->unkC) - timeToFrame(chr->unk10C->unkC) - start - active;
                comboHits[id][n - 1].total = comboHits[id][n - 1].recover -= active + (comboHits[id][n].recover + start);
            } else {
                comboHits[id][n].total = comboHits[id][n].recover = timeToFrame(chr->unk10C->unk1C->unkC) - start - active;
                if (n != 0) {
                    comboHits[id][n - 1].total = comboCount[id].wait - comboHits[id][n - 1].start - comboHits[id][n - 1].active;
                }
            }
            comboCount[id].wait = 0;
            comboHits[id][n].unkA = (s16)chr->unk27C;
            comboHits[id][n].unk6 = (s16)chr->unk284;
            comboFlags[id][n] = chr->unk12C;
        }
        dbgPrintf("  H  J  K Pw(  ) NG(BG) DM CT\n");
        sum = 0;
        stun = 0;
        streak = 0;
        for (i = 0; i <= comboCount[id].last; i++) {
            printComboHit(&comboHits[id][i], &comboPage[id], i, &streak, stun, &damage, &power);
            sum += damage;
            w = comboHits[id][i].unk6 / 2 + 5;
            h = comboHits[id][i].unk6 * 4 / 4 + 9;
            if (w < 10) {
                w = 10;
            }
            if (w > 24) {
                w = 24;
            }
            if (h < 13) {
                h = 13;
            }
            if (h > 120) {
                h = 120;
            }
            dbgPrintf(" %2d(%2d)", w, h);
            if (!(comboPage[id] & 1)) {
                power = comboHits[id][i].unk6;
            }
            w = power * 128 / 128 + 6;
            if (w < 16) {
                w = 16;
            }
            stun = w;
            dbgPrintf(" %2d", w);
            w = power * 153 / 128 + 6;
            if (w < 16) {
                w = 16;
            }
            dbgPrintf(" %2d", w);
            dbgPrintf(" ");
            printHitFlags(comboFlags[id][i]);
            dbgPrintf("\n");
        }
        dbgPrintf("         %3d\n", sum);
        if (!(chr->unk120 & 0x80000000)) {
            *mode = 0;
        } else if (chr->unk270 == 0 && chr->unk26C == 0) {
            if (chr->unk274 == -1) {
                *mode = 2;
            } else {
                *mode = 1;
            }
        } else {
            *mode = -1;
        }
    }
}

void chrUpdateLookTarget(void *arg0) {
    u8 *p = arg0;
    u8 *q;
    s32 v = 0;

    q = *(u8 **)(p + 0x38);
    if (q != 0) {
        q = *(u8 **)(q + 0x108);
        if (q != 0) {
            v = *(s32 *)(*(u8 **)(q + 0x38) + 0x4E0);
        }
    }
    *(s32 *)(*(u8 **)(*(u8 **)(p + 0x108) + 0x100) + 0x3090) = v;
    *(s32 *)(*(u8 **)(*(u8 **)(p + 0x108) + 0x100) + 0x3210) = v;
    if (*(u32 *)(p + 0x124) & 0x10000) {
        u8 *r = *(u8 **)(*(u8 **)(p + 0x108) + 0x38);
        *(u32 *)(r + 0x438) |= 1;
        *(s32 *)(*(u8 **)(*(u8 **)(p + 0x108) + 0x100) + 0x310) = v;
        return;
    }
    {
        u8 *r = *(u8 **)(*(u8 **)(p + 0x108) + 0x38);
        *(u32 *)(r + 0x438) &= ~1;
    }
}

s32 chrTakeCommand(u8 *p) {
    extern void cmdClear(void *);
    extern void chrClearSpAtk(void *);
    s16 t;
    if (*(u32 *)(p + 0x500) & 0x100000) {
        *(u32 *)(p + 0x134) |= 0x100;
    }
    if ((*(u32 *)(p + 0x124) & 0x800) && (*(u32 *)(p + 0x500) & 0x10)) {
        t = *(s16 *)(p + 0x504); *(s16 *)(p + 0x504) = -1; chrClearSpAtk(p); cmdClear(p); return t + 0x90;
    }
    if (*(u32 *)(p + 0x120) & 0x800) {
        if (*(u32 *)(p + 0x500) & 4) {
            t = *(s16 *)(p + 0x504); *(s16 *)(p + 0x504) = -1; chrClearSpAtk(p); cmdClear(p); return t + 0x90;
        }
        if (*(u32 *)(p + 0x500) & 8) {
            t = *(s16 *)(p + 0x504); *(s16 *)(p + 0x504) = -1; chrClearSpAtk(p); cmdClear(p); return t + 0x90;
        }
    } else if (*(u32 *)(p + 0x120) & 0x10) {
        if (*(u32 *)(p + 0x500) & 2) {
            t = *(s16 *)(p + 0x504); *(s16 *)(p + 0x504) = -1; chrClearSpAtk(p); cmdClear(p); return t + 0x90;
        }
    } else if (*(u32 *)(p + 0x500) & 1) {
        t = *(s16 *)(p + 0x504); *(s16 *)(p + 0x504) = -1; chrClearSpAtk(p); cmdClear(p); return t + 0x90;
    }
    *(u32 *)(p + 0x134) &= ~0x100;
    return -1;
}

#pragma push
#pragma inline_depth(0)
s32 chrStartHyper(void *arg0, int arg1) {
    u8 *p = (u8 *)arg0;
    u8 *q;
    if (*(s32 *)p & 0x10) {
        return 0;
    }
    if (*(s32 *)((u8 *)&lbl_801AAFF8 + 0x68C) != 0 && (*(s32 *)((u8 *)lbl_801AA12C + 0x54) & 0x800)) {
        return 0;
    }
    if (*(s32 *)((u8 *)&lbl_801AAFF8 + 0x68C) != 0 && (*(s32 *)((u8 *)lbl_801AA12C + 0x54) & 0x1000)) {
        return 0;
    }
    q = *(u8 **)(p + 0x38);
    if (*(s32 *)(q + 0x128) & 0x100) {
        return 0;
    }
    if (*(s32 *)(q + 0x128) & 0x810001) {
        return 0;
    }
    if (*(s32 *)(q + 0x7D8) & 0x8000) {
        return 0;
    }
    if (*(s32 *)(p + 0x134) & 0x800000) {
        return 0;
    }
    if (*(s32 *)(p + 0x128) & 0x10000) {
        return 0;
    }
    if (arg1 == 0) {
        if (!(*(u16 *)(p + 0x376) & 0x2000)) {
            if (!(*(u16 *)(p + 0x36E) & 0x200) || !(*(u16 *)(p + 0x376) & 0x40) || !(*(u16 *)(p + 0x36E) & 0x30)) {
                return 0;
            }
        }
        if (*(s32 *)(p + 0x818) & 8) {
            return 0;
        }
    }
    chrRumble(arg0, 0, 0x3C);
    gaugeSetMax((char *)arg0, 0);
    *(s32 *)(p + 0x818) = 8;
    chrPlayHyperVoice((Chr8001C *)arg0);
    return 1;
}
#pragma pop

s32 chrStartHyper(void *, int);
void chrRequestForm(char *self, int arg) {
    u16 h;
    u32 f;
    switch (arg) {
    case -1:
        if (*(s32 *)(self + 0x260) == 0x3BFF) {
            chrStartHyper(self, 1);
        } else {
            *(s32 *)(self + 0x818) = 4;
        }
        break;
    case 0:
        *(s32 *)(self + 0x818) = 4;
        break;
    case 1:
        *(s32 *)(self + 0x818) = 2;
        break;
    case 2:
        *(s32 *)(self + 0x818) = 4;
        break;
    case 3:
        *(s32 *)(self + 0x818) = 8;
        break;
    case 4:
        chrRumble(self, 0, 0x3C);
        h = *(u16 *)(self + 0x36E);
        if ((h & 0x200) && (h & 0x30) && !(*(u32 *)(self + 0x818) & 8)) {
            chrStartHyper(self, 1);
        } else {
            *(s32 *)(self + 0x818) = 4;
        }
        break;
    case 5:
        if (!(f = *(u32 *)(self + 0x818) & 8)) {
            h = *(u16 *)(self + 0x376);
            if ((h & 0x200) && (h & 0x30) && !f) {
                chrStartHyper(self, 1);
            }
        }
        break;
    }
}
