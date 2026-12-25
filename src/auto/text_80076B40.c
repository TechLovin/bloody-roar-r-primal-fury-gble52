/* 0x80076B40-0x80077A1C. Original file name unknown; boundaries from constant pools. */
#include "common.h"

#define F8 ((w >> 8) & 0xFF)

typedef struct ScrMat {
    u32 flags;
    u32 unk4;
    u8 pad8[8];
    s32 unk10;
    u8 pad14[0x10];
    f32 unk24;
    f32 unk28;
    f32 unk2C;
    f32 unk30;
    f32 unk34;
    f32 unk38;
    f32 unk3C;
    u8 pad40[0x1A];
    s16 unk5A;
    u16 unk5C;
    s16 unk5E;
    s16 unk60;
    s16 unk62;
    s16 unk64;
    s16 unk66;
    s16 unk68;
    s16 unk6A;
    u8 pad6C[4];
    f32 unk70;
    u8 pad74[8];
    f32 *unk7C;
} ScrMat;

typedef struct ScrJoint {
    u8 pad0[0xA8];
    s32 unkA8;
    u8 padAC[8];
} ScrJoint;

typedef struct ScrModel {
    u8 pad0[0x38];
    ScrJoint *joints;
    u8 pad3C[0xC4];
    ScrMat *mats;
    s32 unk104;
    s32 unk108;
} ScrModel;

typedef struct ScrPlayer {
    u8 pad0[4];
    s32 index;
    u8 pad8[0x30];
    struct ScrPlayer *opponent;
    u8 pad3C[0xCC];
    ScrModel *model;
    u32 *motion;
    u8 pad110[0x34];
    s16 hitCount;
    s16 addedHits;
    u8 pad148[0xC];
    f32 groundY;
    u8 pad158[0x44];
    s32 angleDiff;
    u8 pad1A0[0xA0];
    s32 damage;
    s32 fixedDamage;
    u8 pad248[8];
    s32 maxLife;
    u8 pad254[8];
    s32 lastDamage;
    s32 beast;
} ScrPlayer;

typedef struct ScrOwner {
    u8 pad0[0x38];
    ScrPlayer *player;
    u8 pad3C[0x20];
    s32 data;
} ScrOwner;

typedef struct ScrVm {
    u8 pad0[0x10];
    ScrOwner *owner;
} ScrVm;

typedef struct ScrThread {
    u8 pad0[0x4C];
    s32 unk4C;
    u8 pad50[4];
    s32 result;
} ScrThread;

static inline f32 scrAbs(f32 v) {
    *(u32 *)&v &= 0x7FFFFFFF;
    return v;
}

/* 8-bit argument of a script command word. */
static inline s32 scrGetArg(u32 cmd) {
    return (cmd >> 8) & 0xFF;
}

/* Address of script data at an offset. */
static inline s32 scrGetData(ScrVm *vm, u32 offset) {
    return vm->owner->data + offset;
}

/* Restart flags of a material animation. */
static inline void scrSetMatLoop(ScrMat *mat, u8 mode) {
    mat->unk4 &= ~0x08000000;
    if (mode & 0x10) {
        mat->unk4 |= 0x1080000;
    } else {
        mat->unk4 |= 0x80000;
    }
}


extern u32 *scrGetOperand(void *, void *, s32 **, u32 *);
void chrSetAttackPower(u8 *p, s32 mode, s32 a, s32 b);
extern void fadeSetFlags(s16);
extern void fadeStart(s16, u16);
extern void fadeFromTo(u32, f32, f32, f32);
u32 *scrGetOperand(void *arg0, void *arg1, s32 **arg2, u32 *arg3);
u32 *scrGetTwoOperands(void *arg0, void *arg1, s32 **arg2, s32 **arg3, u32 *arg4);
extern u32 *scrGetOperand(void *, void *, s32 **, u32 *);
extern u32 *scrGetTwoOperands(void *, void *, s32 **, s32 **, u32 *);
u32 *scrOpBone(ScrVm *vm, ScrThread *thread, u32 *p) {
    extern void boneAlloc(ScrModel *);
    extern void boneFree(ScrModel *);
    extern void boneStartSwing(ScrModel *, s32, s32, s32);
    extern void boneUpdate(ScrModel *, s32);
    extern void boneFindParents(ScrModel *);
    extern void boneCreateShapes(ScrModel *, s32 *, s32, u32);
    extern void boneSetOptions(s32);
    extern void boneOptionsOr(s32);
    extern void boneOptionsClear(s32);
    extern void boneFlagsOr(ScrModel *, s32, s32);
    extern void boneFlagsClear(ScrModel *, s32, s32);
    extern void boneModeOr(ScrModel *, s32, s32);
    extern void boneModeClear(ScrModel *, s32, s32);
    extern void boneRequestReset(ScrModel *);
    extern void boneSetFlag2(ScrModel *);
    extern void boneSetCommands(ScrModel *, s32, s32, s32);
    extern void boneSetFloat(ScrModel *, s32, s32, f32);
    extern void boneSetVec(ScrModel *, s32, s32, s32);
    extern void boneSetInt(ScrModel *, s32, s32, s32);
    extern void boneSetShort(ScrModel *, s32, s32, s32);
    extern void boneClearRObj(ScrModel *, s32, s32);
    s32 *a;
    s32 *b;
    s32 *c;
    u32 w;
    s32 arg;
    ScrModel *model;
    u32 flags;
    u32 *cur;
    ScrMat *mat;
    ScrMat *mats;
    f32 *key;
    s32 n;
    s16 value;

    w = *p;
    switch ((u8)(w >> 16)) {
    case 0:
        p = scrGetOperand(vm, thread, &a, p);
        boneAlloc((ScrModel *)*a);
        break;
    case 1:
        p = scrGetOperand(vm, thread, &a, p);
        boneFree((ScrModel *)*a);
        break;
    case 2:
        p = scrGetOperand(vm, thread, &a, p);
        boneStartSwing((ScrModel *)*a, scrGetData(vm, p[1]), p[0], 1);
        p += 2;
        break;
    case 3:
        p = scrGetTwoOperands(vm, thread, &a, &b, p);
        boneUpdate((ScrModel *)*a, *b);
        break;
    case 4:
        p = scrGetOperand(vm, thread, &a, p);
        if ((ScrModel *)*a != NULL) {
            boneFindParents((ScrModel *)*a);
        }
        break;
    case 8:
        cur = p;
        arg = (u8)(w >> 8);
        p = scrGetOperand(vm, thread, &a, cur);
        model = (ScrModel *)*a;
        flags = 0;
        if (arg & 1) {
            flags |= 0x10000;
        }
        if (arg & 8) {
            flags |= 0x80000;
        }
        boneCreateShapes(model, &model->unk104, scrGetData(vm, p[0]), flags | 0x4000);
        p += 1;
        break;
    case 9:
        cur = p;
        arg = (u8)(w >> 8);
        p = scrGetOperand(vm, thread, &a, cur);
        model = (ScrModel *)*a;
        flags = 0x80000;
        if (arg & 1) {
            flags |= 0x10000;
        }
        if (arg & 8) {
            flags |= 0x80000;
        }
        boneCreateShapes(model, &model->unk108, scrGetData(vm, p[0]), flags | 0x4000);
        p += 1;
        break;
    case 10:
        arg = (u8)(w >> 8);
        if (arg > 2) {
            p = scrGetOperand(vm, thread, &a, p);
            model = (ScrModel *)*a;
        }
        switch (arg) {
        case 0:
            boneSetOptions(p[1]);
            break;
        case 1:
            boneOptionsOr(p[1]);
            break;
        case 2:
            boneOptionsClear(p[1]);
            break;
        case 4:
            boneFlagsOr(model, p[0], p[1]);
            break;
        case 5:
            boneFlagsClear(model, p[0], p[1]);
            break;
        case 7:
            boneModeOr(model, p[0], p[1]);
            break;
        case 8:
            boneModeClear(model, p[0], p[1]);
            break;
        }
        p += 2;
        break;
    case 11:
        p = scrGetOperand(vm, thread, &a, p);
        mat = &((ScrModel *)*a)->mats[p[0]];
        mat->unk10 = scrGetData(vm, p[1]);
        mat->unk68 = 0;
        mat->unk34 = -1.0f;
        mat->unk38 = 30.0f;
        mat->unk3C = 1.0f;
        p += 2;
        break;
    case 12:
        p = scrGetTwoOperands(vm, thread, &a, &c, p);
        *(f32 *)((u8 *)((ScrModel *)*a)->mats + p[0] * sizeof(ScrMat) + 0x38) = *(f32 *)c;
        p += 1;
        break;
    case 13:
        p = scrGetTwoOperands(vm, thread, &a, &c, p);
        *(f32 *)((u8 *)((ScrModel *)*a)->mats + p[0] * sizeof(ScrMat) + 0x3C) = *(f32 *)c;
        p += 1;
        break;
    case 14:
        p = scrGetOperand(vm, thread, &a, p);
        mat = &((ScrModel *)*a)->mats[p[0]];
        mat->unk66 = scrGetArg(w);
        mat->unk34 = 0.0f;
        p += 1;
        break;
    case 18:
        p = scrGetOperand(vm, thread, &a, p);
        arg = (s16)scrGetArg(w);
        mats = ((ScrModel *)*a)->mats;
        n = (s16)(p[0] >> 16);
        mats[n].unk5A = 0;
        mats[n].unk5C = arg;
        mats[n].unk5E = p[0];
        mats[n].unk60 = p[1] >> 16;
        mats[n].unk62 = p[1];
        mats[n].unk70 = *(f32 *)&p[2];
        mats[n].flags |= 0x400;
        p += 3;
        break;
    case 19:
        p = scrGetOperand(vm, thread, &a, p);
        mat = &((ScrModel *)*a)->mats[p[0]];
        value = scrGetArg(w);
        mat->unk7C = (f32 *)scrGetData(vm, p[1]);
        scrSetMatLoop(mat, value);
        key = mat->unk7C;
        mat->unk24 = key[0];
        mat->unk28 = key[1];
        mat->unk2C = key[2];
        mat->unk30 = key[3];
        for (n = 0; key[0] >= 0.0f; n++) {
            key += 4;
        }
        mat->unk5E = 0;
        mat->unk60 = 0;
        mat->unk62 = 0;
        mat->unk64 = 0;
        mat->unk68 = value & 1;
        mat->unk6A = n;
        p += 2;
        break;
    case 20:
        arg = (u8)(w >> 8);
        p = scrGetOperand(vm, thread, &a, p);
        boneSetCommands((ScrModel *)*a, p[0], scrGetData(vm, p[1]), arg);
        p += 2;
        break;
    case 21:
        p = scrGetOperand(vm, thread, &a, p);
        mats = ((ScrModel *)*a)->mats;
        mats[(s16)(p[0] >> 16)].flags |= 0x40;
        mats[(s16)(p[0] >> 16)].unk5A = p[0];
        p += 1;
        break;
    case 22:
        p = scrGetOperand(vm, thread, &a, p);
        model = (ScrModel *)*a;
        if ((u8)(p[0] >> 8)) {
            boneRequestReset(model);
        } else {
            boneSetFlag2(model);
        }
        break;
    case 23:
        p = scrGetOperand(vm, thread, &a, p);
        mats = ((ScrModel *)*a)->mats;
        mats[(s16)(p[0] >> 16)].flags |= 0x10;
        mats[(s16)(p[0] >> 16)].unk60 = p[0];
        p += 1;
        break;
    case 40:
        arg = (u8)(w >> 8);
        p = scrGetOperand(vm, thread, &a, p);
        boneSetFloat((ScrModel *)*a, p[0], arg, *(f32 *)&p[1]);
        p += 2;
        break;
    case 41:
        arg = (u8)(w >> 8);
        p = scrGetOperand(vm, thread, &a, p);
        boneSetVec((ScrModel *)*a, p[0], arg, scrGetData(vm, p[1]));
        p += 2;
        break;
    case 42:
        arg = (u8)(w >> 8);
        p = scrGetOperand(vm, thread, &a, p);
        boneSetShort((ScrModel *)*a, (s16)(p[0] >> 16), arg, (s16)p[0]);
        p += 1;
        break;
    case 43:
        arg = (u8)(w >> 8);
        p = scrGetOperand(vm, thread, &a, p);
        boneSetInt((ScrModel *)*a, p[0], arg, scrGetData(vm, p[1]));
        p += 2;
        break;
    case 128:
        p = scrGetOperand(vm, thread, &a, p);
        boneClearRObj((ScrModel *)*a, (s16)(p[0] >> 16), (u16)p[0]);
        p += 1;
        break;
    }
    return p;
}

u32 *scrOpFade(ScrVm *vm, ScrThread *thread, u32 *p) {
    extern f32 vecGetYawDeg(s32);
    extern u8 *jobjGetMtx(s32);
    extern void fadeStart(s16, s16);
    extern void fadeSetHold(s16);
    extern void fadeTo(u8, f32, f32);
    extern void fadeFromTo(u8, f32, f32, f32);
    extern void fadeSetLayer(u8);
    extern void fadeSetFlags(s16);
    extern void fadeFlagsOr(s16);
    extern void fadeFlagsAnd(s16);
    extern s32 fadeFlagsTest(s16);
    extern u8 fadeGetDone(void);
    extern void fadeRun(void);
    extern s32 scrAttackPower[2];
    extern u32 *lbl_801FF5A8;
    ScrPlayer *self;
    ScrPlayer *other;
    u32 w;
    s32 *b;
    s32 *a;

    w = *p;
    self = vm->owner->player;
    other = self->opponent;
    switch ((u8)(w >> 16)) {
    case 0x00:
        p += 3;
        break;
    case 0x01:
        p += 2;
        break;
    case 0x20:
        if (self != NULL && other != NULL) {
            ScrMat *mats = self->model->mats;
            ScrJoint *joints = other->model->joints;
            if (mats != NULL && joints != NULL) {
                mats[(u16)(p[1] >> 16)].unk10 = joints[(u16)p[1]].unkA8;
            }
        }
        p += 2;
        break;
    case 0x40:
        other->addedHits += (u16)w;
        p += 1;
        break;
    case 0x80:
        p = scrGetTwoOperands(vm, thread, &a, &b, p);
        *(f32 *)a = vecGetYawDeg(*b);
        thread->result = *(f32 *)a;
        break;
    case 0x81:
        if ((u8)w) {
            if (*other->motion & 4) {
                thread->result = 1;
            } else {
                thread->result = 0;
            }
        } else {
            if (*self->motion & 4) {
                thread->result = 1;
            } else {
                thread->result = 0;
            }
        }
        p += 1;
        break;
    case 0xA0:
        fadeStart(p[1] >> 16, p[1]);
        p += 2;
        break;
    case 0xA1:
        fadeTo(w, *(f32 *)&p[1], *(f32 *)&p[2]);
        p += 3;
        break;
    case 0xA2:
        fadeFromTo(w, *(f32 *)&p[1], *(f32 *)&p[2], *(f32 *)&p[3]);
        p += 4;
        break;
    case 0xA3:
        fadeSetLayer(w);
        p += 1;
        break;
    case 0xA4:
        fadeSetFlags(w);
        p += 1;
        break;
    case 0xA5:
        fadeFlagsOr(w);
        p += 1;
        break;
    case 0xA6:
        fadeFlagsAnd(w);
        p += 1;
        break;
    case 0xA7:
        fadeRun();
        p += 1;
        break;
    case 0xA8:
        fadeSetHold(w);
        p += 1;
        break;
    case 0xA9:
        thread->result = thread->unk4C = fadeGetDone();
        p += 1;
        break;
    case 0xAA:
        fadeFlagsAnd(~(s16)w);
        p += 1;
        break;
    case 0xAB:
        thread->result = fadeFlagsTest(w);
        p += 1;
        break;
    case 0xC0:
        if ((u8)w) {
            if (scrAbs(0.0054931640625f * other->angleDiff) > 90.0f) {
                thread->result = 1;
            } else {
                thread->result = 0;
            }
        } else {
            if (scrAbs(0.0054931640625f * self->angleDiff) > 90.0f) {
                thread->result = 1;
            } else {
                thread->result = 0;
            }
        }
        p += 1;
        break;
    case 0xC1: {
        ScrModel *model;
        f32 base;
        f32 diff;
        f64 range;
        if (F8) {
            model = other->model;
            base = other->groundY;
        } else {
            model = self->model;
            base = self->groundY;
        }
        p = scrGetOperand(vm, thread, &a, p);
        diff = *(f32 *)(jobjGetMtx(model->joints[3].unkA8) + 0x1C) - base;
        range = 0.1 * *(f32 *)a;
        if (diff - range > 0.0001f) {
            thread->result = 1;
        } else if (range - diff > 0.0001f) {
            thread->result = -1;
        } else {
            thread->result = 0;
        }
        break;
    }
    case 0xE0: {
        s32 rate = (s8)w;
        ScrPlayer *target;
        if (F8) {
            target = other;
        } else {
            target = self;
        }
        if (target->fixedDamage < target->damage) {
            if (rate == 0) {
                rate = (target->beast * 4 + 0x3BFF) * 100 / 153590;
            }
            target->damage -= target->maxLife * rate / 100;
            if (target->fixedDamage > target->damage) {
                target->damage = target->fixedDamage;
            }
        }
        p += 1;
        break;
    }
    case 0xE1: {
        f32 dmg;
        s32 n;
        if ((s8)(s8)(w >> 8)) {
            dmg = other->lastDamage;
        } else {
            dmg = self->lastDamage;
        }
        dmg *= 1.3f;
        n = dmg;
        if (other->hitCount + other->addedHits < 2) {
            scrAttackPower[self->index] = n;
        } else {
            scrAttackPower[self->index] += n;
        }
        chrSetAttackPower((u8 *)self, (s8)*p, scrAttackPower[self->index], scrAttackPower[self->index]);
        p += 1;
        break;
    }
    case 0xF0:
        p += 1;
        break;
    case 0xF1:
        p += 1;
        lbl_801FF5A8 = p;
        break;
    case 0xF2:
        lbl_801FF5A8 = NULL;
        p += 1;
        break;
    default:
        p += 1;
        break;
    }
    return p;
}
