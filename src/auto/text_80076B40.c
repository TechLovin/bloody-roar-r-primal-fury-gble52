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
    s16 unk5C;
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
    u32 *unk10C;
    u8 pad110[0x34];
    s16 unk144;
    s16 unk146;
    u8 pad148[0xC];
    f32 unk154;
    u8 pad158[0x44];
    s32 unk19C;
    u8 pad1A0[0xA0];
    s32 unk240;
    s32 unk244;
    u8 pad248[8];
    s32 unk250;
    u8 pad254[8];
    s32 unk25C;
    s32 unk260;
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

/* Address of script data at an offset. */
static inline s32 scrGetData(ScrVm *vm, u32 offset) {
    return vm->owner->data + offset;
}

extern u32 *fn_8006CC18(void *, void *, s32 **, u32 *);
void fn_8001C7F0(u8 *p, s32 mode, s32 a, s32 b);
extern void fn_800B1C18(s16);
extern void fn_800B1A68(s16, u16);
extern void fn_800B1B6C(u32, f32, f32, f32);
u32 *fn_8006CC18(void *arg0, void *arg1, s32 **arg2, u32 *arg3);
u32 *fn_8006CDC0(void *arg0, void *arg1, s32 **arg2, s32 **arg3, u32 *arg4);
extern u32 *fn_8006CC18(void *, void *, s32 **, u32 *);
extern u32 *fn_8006CDC0(void *, void *, s32 **, s32 **, u32 *);
u32 *fn_80076B40(ScrVm *vm, ScrThread *thread, u32 *p) {
    extern void fn_800BB9A0(ScrModel *);
    extern void fn_800BBA1C(ScrModel *);
    extern void fn_800B7428(ScrModel *, s32, s32, s32);
    extern void fn_800BB1A8(ScrModel *, s32);
    extern void fn_800B764C(ScrModel *);
    extern void fn_800BB47C(ScrModel *, s32 *, s32, u32);
    extern void fn_800B7180(s32);
    extern void fn_800B7188(s32);
    extern void fn_800B7198(s32);
    extern void fn_800B71A8(ScrModel *, s32, s32);
    extern void fn_800B71C4(ScrModel *, s32, s32);
    extern void fn_800B71E0(ScrModel *, s32, s32);
    extern void fn_800B71F8(ScrModel *, s32, s32);
    extern void fn_800BBAFC(ScrModel *);
    extern void fn_800BBAB0(ScrModel *);
    extern void fn_800B70B4(ScrModel *, s32, s32, s32);
    extern void fn_800B6E70(ScrModel *, s32, s32, f32);
    extern void fn_800B6CD4(ScrModel *, s32, s32, s32);
    extern void fn_800B6DFC(ScrModel *, s32, s32, s32);
    extern void fn_800B6EA8(ScrModel *, s32, s32, s32);
    extern void fn_800B6F9C(ScrModel *, s32, s32);
    s32 *a;
    s32 *b;
    s32 *c;

    switch ((u8)(*p >> 16)) {
    case 0: {
        ScrModel *model;
        p = fn_8006CC18(vm, thread, &a, p);
        model = (ScrModel *)*a;
        fn_800BB9A0(model);
        break;
    }
    case 1: {
        ScrModel *model;
        p = fn_8006CC18(vm, thread, &a, p);
        model = (ScrModel *)*a;
        fn_800BBA1C(model);
        break;
    }
    case 2: {
        ScrModel *model;
        p = fn_8006CC18(vm, thread, &a, p);
        model = (ScrModel *)*a;
        fn_800B7428(model, vm->owner->data + p[1], p[0], 1);
        p += 2;
        break;
    }
    case 3: {
        ScrModel *model;
        p = fn_8006CDC0(vm, thread, &a, &b, p);
        model = (ScrModel *)*a;
        fn_800BB1A8(model, *b);
        break;
    }
    case 4: {
        ScrModel *model;
        p = fn_8006CC18(vm, thread, &a, p);
        model = (ScrModel *)*a;
        if (model != NULL) {
            fn_800B764C(model);
        }
        break;
    }
    case 8: {
        ScrModel *model;
        u32 flags;
        s32 arg = (u8)(*p >> 8);
        p = fn_8006CC18(vm, thread, &a, p);
        model = (ScrModel *)*a;
        flags = 0;
        if (arg & 1) {
            flags |= 0x10000;
        }
        if (arg & 8) {
            flags |= 0x80000;
        }
        fn_800BB47C(model, &model->unk104, vm->owner->data + p[0], flags | 0x4000);
        p += 1;
        break;
    }
    case 9: {
        ScrModel *model;
        u32 flags;
        s32 arg = (u8)(*p >> 8);
        p = fn_8006CC18(vm, thread, &a, p);
        model = (ScrModel *)*a;
        flags = 0x80000;
        if (arg & 1) {
            flags |= 0x10000;
        }
        if (arg & 8) {
            flags |= 0x80000;
        }
        fn_800BB47C(model, &model->unk108, vm->owner->data + p[0], flags | 0x4000);
        p += 1;
        break;
    }
    case 10: {
        ScrModel *model;
        s32 arg = (u8)(*p >> 8);
        if (arg > 2) {
            p = fn_8006CC18(vm, thread, &a, p);
            model = (ScrModel *)*a;
        }
        switch (arg) {
        case 0:
            fn_800B7180(p[1]);
            break;
        case 1:
            fn_800B7188(p[1]);
            break;
        case 2:
            fn_800B7198(p[1]);
            break;
        case 3:
            fn_800B71A8(model, p[0], p[1]);
            break;
        case 4:
            fn_800B71C4(model, p[0], p[1]);
            break;
        case 5:
            fn_800B71E0(model, p[0], p[1]);
            break;
        case 6:
            fn_800B71F8(model, p[0], p[1]);
            break;
        }
        p += 2;
        break;
    }
    case 11: {
        ScrModel *model;
        ScrMat *mat;
        p = fn_8006CC18(vm, thread, &a, p);
        model = (ScrModel *)*a;
        mat = &model->mats[p[0]];
        mat->unk10 = vm->owner->data + p[1];
        mat->unk68 = 0;
        mat->unk34 = -1.0f;
        mat->unk38 = 30.0f;
        mat->unk3C = 1.0f;
        p += 2;
        break;
    }
    case 12: {
        ScrModel *model;
        p = fn_8006CDC0(vm, thread, &a, &c, p);
        model = (ScrModel *)*a;
        model->mats[p[0]].unk38 = *(f32 *)c;
        p += 1;
        break;
    }
    case 13: {
        ScrModel *model;
        p = fn_8006CDC0(vm, thread, &a, &c, p);
        model = (ScrModel *)*a;
        model->mats[p[0]].unk3C = *(f32 *)c;
        p += 1;
        break;
    }
    case 14: {
        ScrModel *model;
        ScrMat *mat;
        s16 arg = (u8)(*p >> 8);
        p = fn_8006CC18(vm, thread, &a, p);
        model = (ScrModel *)*a;
        mat = &model->mats[p[0]];
        mat->unk66 = arg;
        mat->unk34 = 0.0f;
        p += 1;
        break;
    }
    case 18: {
        ScrModel *model;
        ScrMat *mat;
        s16 arg = (u8)(*p >> 8);
        p = fn_8006CC18(vm, thread, &a, p);
        model = (ScrModel *)*a;
        mat = &model->mats[(s16)(p[0] >> 16)];
        mat->unk5A = 0;
        mat->unk5C = arg;
        mat->unk5E = p[0];
        mat->unk60 = p[1] >> 16;
        mat->unk62 = p[1];
        mat->unk70 = *(f32 *)&p[2];
        mat->flags |= 0x400;
        p += 3;
        break;
    }
    case 19: {
        ScrModel *model;
        ScrMat *mat;
        f32 *key;
        s32 n;
        s16 arg = (u8)(*p >> 8);
        p = fn_8006CC18(vm, thread, &a, p);
        model = (ScrModel *)*a;
        mat = &model->mats[p[0]];
        mat->unk7C = (f32 *)(vm->owner->data + p[1]);
        mat->unk4 &= ~0x08000000;
        if (arg & 0x10) {
            mat->unk4 |= 0x1080000;
        } else {
            mat->unk4 |= 0x80000;
        }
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
        mat->unk68 = arg & 1;
        mat->unk6A = n;
        p += 2;
        break;
    }
    case 20: {
        ScrModel *model;
        s32 arg = (u8)(*p >> 8);
        p = fn_8006CC18(vm, thread, &a, p);
        model = (ScrModel *)*a;
        fn_800B70B4(model, p[0], vm->owner->data + p[1], arg);
        p += 2;
        break;
    }
    case 21: {
        ScrModel *model;
        ScrMat *mats;
        p = fn_8006CC18(vm, thread, &a, p);
        model = (ScrModel *)*a;
        mats = model->mats;
        mats[(s16)(p[0] >> 16)].flags |= 0x40;
        mats[(s16)(p[0] >> 16)].unk5A = p[0];
        p += 1;
        break;
    }
    case 22: {
        ScrModel *model;
        p = fn_8006CC18(vm, thread, &a, p);
        model = (ScrModel *)*a;
        if ((u8)(p[0] >> 8)) {
            fn_800BBAFC(model);
        } else {
            fn_800BBAB0(model);
        }
        break;
    }
    case 23: {
        ScrModel *model;
        ScrMat *mats;
        p = fn_8006CC18(vm, thread, &a, p);
        model = (ScrModel *)*a;
        mats = model->mats;
        mats[(s16)(p[0] >> 16)].flags |= 0x10;
        mats[(s16)(p[0] >> 16)].unk60 = p[0];
        p += 1;
        break;
    }
    case 40: {
        ScrModel *model;
        s32 arg = (u8)(*p >> 8);
        p = fn_8006CC18(vm, thread, &a, p);
        model = (ScrModel *)*a;
        fn_800B6E70(model, p[0], arg, *(f32 *)&p[1]);
        p += 2;
        break;
    }
    case 41: {
        ScrModel *model;
        s32 arg = (u8)(*p >> 8);
        p = fn_8006CC18(vm, thread, &a, p);
        model = (ScrModel *)*a;
        fn_800B6CD4(model, p[0], arg, vm->owner->data + p[1]);
        p += 2;
        break;
    }
    case 42: {
        ScrModel *model;
        s32 arg = (u8)(*p >> 8);
        p = fn_8006CC18(vm, thread, &a, p);
        model = (ScrModel *)*a;
        fn_800B6EA8(model, (s16)(p[0] >> 16), arg, (s16)p[0]);
        p += 1;
        break;
    }
    case 43: {
        ScrModel *model;
        s32 arg = (u8)(*p >> 8);
        p = fn_8006CC18(vm, thread, &a, p);
        model = (ScrModel *)*a;
        fn_800B6DFC(model, p[0], arg, vm->owner->data + p[1]);
        p += 2;
        break;
    }
    case 128: {
        ScrModel *model;
        p = fn_8006CC18(vm, thread, &a, p);
        model = (ScrModel *)*a;
        fn_800B6F9C(model, (s16)(p[0] >> 16), (u16)p[0]);
        p += 1;
        break;
    }
    }
    return p;
}

u32 *fn_800773BC(ScrVm *vm, ScrThread *thread, u32 *p) {
    extern f32 fn_800B0ED0(s32);
    extern u8 *fn_800B10FC(s32);
    extern void fn_800B1A68(s16, s16);
    extern void fn_800B1ACC(s16);
    extern void fn_800B1AE0(u8, f32, f32);
    extern void fn_800B1B6C(u8, f32, f32, f32);
    extern void fn_800B1C04(u8);
    extern void fn_800B1C18(s16);
    extern void fn_800B1C2C(s16);
    extern void fn_800B1C48(s16);
    extern s32 fn_800B1C64(s16);
    extern u8 fn_800B1C88(void);
    extern void fn_800B1CC0(void);
    extern s32 lbl_801FF5A0[2];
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
        other->unk146 += (u16)w;
        p += 1;
        break;
    case 0x80:
        p = fn_8006CDC0(vm, thread, &a, &b, p);
        *(f32 *)a = fn_800B0ED0(*b);
        thread->result = *(f32 *)a;
        break;
    case 0x81:
        if ((u8)w) {
            if (*other->unk10C & 4) {
                thread->result = 1;
            } else {
                thread->result = 0;
            }
        } else {
            if (*self->unk10C & 4) {
                thread->result = 1;
            } else {
                thread->result = 0;
            }
        }
        p += 1;
        break;
    case 0xA0:
        fn_800B1A68(p[1] >> 16, p[1]);
        p += 2;
        break;
    case 0xA1:
        fn_800B1AE0(w, *(f32 *)&p[1], *(f32 *)&p[2]);
        p += 3;
        break;
    case 0xA2:
        fn_800B1B6C(w, *(f32 *)&p[1], *(f32 *)&p[2], *(f32 *)&p[3]);
        p += 4;
        break;
    case 0xA3:
        fn_800B1C04(w);
        p += 1;
        break;
    case 0xA4:
        fn_800B1C18(w);
        p += 1;
        break;
    case 0xA5:
        fn_800B1C2C(w);
        p += 1;
        break;
    case 0xA6:
        fn_800B1C48(w);
        p += 1;
        break;
    case 0xA7:
        fn_800B1CC0();
        p += 1;
        break;
    case 0xA8:
        fn_800B1ACC(w);
        p += 1;
        break;
    case 0xA9:
        thread->result = thread->unk4C = fn_800B1C88();
        p += 1;
        break;
    case 0xAA:
        fn_800B1C48(~(s16)w);
        p += 1;
        break;
    case 0xAB:
        thread->result = fn_800B1C64(w);
        p += 1;
        break;
    case 0xC0:
        if ((u8)w) {
            if (scrAbs(0.0054931640625f * other->unk19C) > 90.0f) {
                thread->result = 1;
            } else {
                thread->result = 0;
            }
        } else {
            if (scrAbs(0.0054931640625f * self->unk19C) > 90.0f) {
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
            base = other->unk154;
        } else {
            model = self->model;
            base = self->unk154;
        }
        p = fn_8006CC18(vm, thread, &a, p);
        diff = *(f32 *)(fn_800B10FC(model->joints[3].unkA8) + 0x1C) - base;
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
        if (target->unk244 < target->unk240) {
            if (rate == 0) {
                rate = (target->unk260 * 4 + 0x3BFF) * 100 / 153590;
            }
            target->unk240 -= target->unk250 * rate / 100;
            if (target->unk244 > target->unk240) {
                target->unk240 = target->unk244;
            }
        }
        p += 1;
        break;
    }
    case 0xE1: {
        f32 dmg;
        s32 n;
        if ((s8)(s8)(w >> 8)) {
            dmg = other->unk25C;
        } else {
            dmg = self->unk25C;
        }
        dmg *= 1.3f;
        n = dmg;
        if (other->unk144 + other->unk146 < 2) {
            lbl_801FF5A0[self->index] = n;
        } else {
            lbl_801FF5A0[self->index] += n;
        }
        fn_8001C7F0((u8 *)self, (s8)*p, lbl_801FF5A0[self->index], lbl_801FF5A0[self->index]);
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
