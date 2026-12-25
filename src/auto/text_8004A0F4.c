/* 0x8004A0F4-0x8004A6F8. Original file name unknown; boundaries from constant pools. */
#include "common.h"

typedef struct LightSlot {
    /* 0x00 */ u32 flags;
    /* 0x04 */ s16 x4;
    /* 0x06 */ s16 x6;
    /* 0x08 */ f32 blend;
    /* 0x0C */ f32 speed;
    /* 0x10 */ f32 pos[3];
    /* 0x1C */ f32 to[3];
    /* 0x28 */ f32 from[3];
    /* 0x34 */ s32 gobj;
    /* 0x38 */ s32 lobj;
} LightSlot; /* size 0x3C */

typedef struct LightSet {
    /* 0x00 */ u8 pad[0x58];
    /* 0x58 */ LightSlot slots[4];
} LightSet;

extern u8 lbl_8020000A;
extern void lightGXProc(void *, u32);
extern s32 GObj_Create(s32, s32, s32);
extern void gobjSetObj(s32, s32, s32);
extern void GObj_SetupGXLink(s32, void *, s32, s32);
extern s16 lbl_801AA1F8[];
s32 *taskCreate(s32 arg0, void *arg1, s32 arg2);
void taskDelete();
void lightGXProc(void *arg0, u32 arg1);
void HSD_LObjSetPosition(void *, s32 *);
extern void *fightLightCreate(u8 *, s32);
extern s32 camGetCObj();
extern void *HSD_CObjGetInvViewingMtxPtr();
s32 camGetCObj();
extern void fightLightUpdate();
void *fightLightCreate(u8 *arg0, s32 arg1) {
    extern void fightLightTask();
    extern void fightLightInit();
    s32 *p = taskCreate(0xF, fightLightTask, 0xC);
    if (p == NULL) {
        return NULL;
    }
    p[0] = 0;
    p[1] = arg1;
    p[2] = (s32)arg0;
    fightLightInit(arg0, arg1);
    return p;
}

s32 fightLightTask(s32 *arg0, u32 arg1) {
    if (arg1 != 0) {
        if (arg1 & 1) {
            arg0[0] = 0xF0;
            return 1;
        }
        return 0;
    }
    switch (arg0[0]) {
    case 0:
        arg0[0]++;
    case 1:
        if (lbl_801AA1F8[0] == 0) {
            fightLightUpdate(arg0[2], arg0[1]);
        }
        break;
    case 0xF0:
        arg0[0] = 0xF1;
    case 0xF1:
        taskDelete(arg0);
        break;
    }
    return 0;
}

void fightLightInit(LightSet *set) {
    s32 i;
    for (i = 0; i < 4; i++) {
        LightSlot *slot;
        set->slots[i].flags = 0;
        set->slots[i].x4 = 0;
        set->slots[i].x6 = 0;
        set->slots[i].blend = 0.0f;
        set->slots[i].speed = 0.0f;
        set->slots[i].gobj = 0;
        set->slots[i].lobj = 0;
        slot = &set->slots[i];
        slot->pos[0] = 0.0f;
        slot->pos[1] = 0.0f;
        slot->pos[2] = 0.0f;
    }
}

s32 lightUpdateBlend(arg0, slot) void *arg0; LightSlot *slot; {
    extern void HSD_GObjFree(s32);
    if (!(slot->flags & 1)) {
        return 0;
    }
    if (slot->speed < 0.0f) {
        slot->blend += slot->speed;
        if (slot->blend <= 0.0f) {
            slot->blend = 0.0f;
            if (slot->flags & 2) {
                slot->speed = -slot->speed;
            } else if (slot->flags & 4) {
                slot->blend = 1.0f;
            } else {
                slot->speed = 0.0f;
                slot->flags |= 0x20;
                slot->flags &= ~1;
                HSD_GObjFree(slot->gobj);
                return -1;
            }
        }
    } else if (slot->speed > 0.0f) {
        slot->blend += slot->speed;
        if (slot->blend >= 1.0f) {
            slot->blend = 1.0f;
            if (slot->flags & 2) {
                slot->speed = -slot->speed;
            } else if (slot->flags & 4) {
                slot->blend = 0.0f;
            } else {
                slot->speed = 0.0f;
                slot->flags |= 0x20;
                slot->flags &= ~1;
                HSD_GObjFree(slot->gobj);
                return -1;
            }
        }
    }
    return 1;
}

typedef struct LightColor {
    u8 r, g, b, a;
} LightColor;

typedef struct LightVec {
    f32 x, y, z;
} LightVec;

static inline void lightVecLerp(LightVec *out, LightVec *a, LightVec *b, f32 u) {
    out->x = u * (a->x - b->x) + b->x;
    out->y = u * (a->y - b->y) + b->y;
    out->z = u * (a->z - b->z) + b->z;
}

/* Sets a slot's light color, blended between from and to while it's fading. */
static void set_slot_color(LightSlot *slot) {
    extern void HSD_LObjSetColor(s32, LightColor);
    LightColor color;
    f32 rgb[3];

    if (0.0f != slot->speed) {
        lightVecLerp((LightVec *)rgb, (LightVec *)slot->to, (LightVec *)slot->from, slot->blend);
        color.r = 255.0f * rgb[0];
        color.g = 255.0f * rgb[1];
        color.b = 255.0f * rgb[2];
        color.a = 0;
    } else {
        color.r = 255.0f * slot->to[0];
        color.g = 255.0f * slot->to[1];
        color.b = 255.0f * slot->to[2];
        color.a = 0;
    }
    HSD_LObjSetColor(slot->lobj, color);
}

extern void *HSD_CObjGetInvViewingMtxPtr(s32);
void fightLightUpdate(LightSet *set, s32 arg1) {
    extern void PSMTXMultVec(void *, f32 *, f32 *);
    f32 pos[3];
    s32 i;
    s32 cobj;

    cobj = camGetCObj(0);
    for (i = 0; i < 4; i++) {
        if (set->slots[i].flags & 1) {
            if (set->slots[i].flags & 0x40) {
                void *mtx = HSD_CObjGetInvViewingMtxPtr(cobj);
                pos[0] = 0.1 * set->slots[i].pos[0];
                pos[1] = 0.1 * set->slots[i].pos[1];
                pos[2] = 0.1 * set->slots[i].pos[2];
                PSMTXMultVec(mtx, pos, pos);
                HSD_LObjSetPosition((void *)set->slots[i].lobj, (s32 *)pos);
            }
            lightUpdateBlend(set, &set->slots[i], arg1);
            if (!(set->slots[i].flags & 0x20)) {
                set_slot_color(&set->slots[i]);
            }
        }
    }
}

void *fightLightSet(LightSet *set, u32 lobj, s32 i) {
    extern void HSD_GObjFree(s32);
    extern void gobjSetObj(s32, u8, s32);
    LightSlot *slot;
    s32 gobj;

    if (set->slots[i].flags & 1) {
        HSD_GObjFree(set->slots[i].gobj);
    }
    if (lobj == 0) {
        set->slots[i].flags = 0;
        return NULL;
    }
    gobj = GObj_Create(0x6000, 0xA, 0x80);
    gobjSetObj(gobj, lbl_8020000A, lobj);
    GObj_SetupGXLink(gobj, lightGXProc, 0, 0x80);
    set->slots[i].flags = 0;
    set->slots[i].x4 = 0;
    set->slots[i].x6 = 0;
    set->slots[i].blend = 0.0f;
    set->slots[i].speed = 0.0f;
    set->slots[i].gobj = 0;
    set->slots[i].lobj = 0;
    slot = &set->slots[i];
    slot->pos[0] = 0.0f;
    slot->pos[1] = 0.0f;
    slot->pos[2] = 0.0f;
    set->slots[i].lobj = lobj;
    set->slots[i].gobj = gobj;
    return slot;
}
