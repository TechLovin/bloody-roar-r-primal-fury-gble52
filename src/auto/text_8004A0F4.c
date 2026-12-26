/* 0x8004A0F4-0x8004A6F8. Original file name unknown; boundaries from constant pools. */
#include "common.h"
#include "auto/text_80007778.h"
#include "auto/text_8000A300.h"
#include "auto/text_80013358.h"
#include "auto/text_80042844.h"
#include "auto/text_80022F58.h"
#include "auto/text_8004A0F4.h"
#include "sysdolphin/baselib/cobj.h"
#include "sysdolphin/baselib/gobj.h"
#include "sysdolphin/baselib/gobjgxlink.h"
#include "sysdolphin/baselib/gobjobject.h"
#include "sysdolphin/baselib/gobjplink.h"
#include "sysdolphin/baselib/lobj.h"
#include "dolphin/mtx.h"


void fightLightUpdate(FightWork *fight, s32 unused1);
void fightLightInit(FightWork *fight, s32 unused1);
void *fightLightCreate(struct FightWork *fight, s32 unused1) {
    s32 *p = taskCreate(0xF, fightLightTask, 0xC);
    if (p == NULL) {
        return NULL;
    }
    p[0] = 0;
    p[1] = unused1;
    p[2] = (s32)fight;
    fightLightInit(fight, unused1);
    return p;
}

s32 fightLightTask(s32 *task, u32 msg) {
    if (msg != 0) {
        if (msg & 1) {
            task[0] = 0xF0;
            return 1;
        }
        return 0;
    }
    switch (task[0]) {
    case 0:
        task[0]++;
    case 1:
        if (pauseState.active == 0) {
            fightLightUpdate((FightWork *) task[2], task[1]);
        }
        break;
    case 0xF0:
        task[0] = 0xF1;
    case 0xF1:
        taskDelete(task);
        break;
    }
    return 0;
}

void fightLightInit(FightWork *fight, s32 unused1) {
    s32 i;
    for (i = 0; i < 4; i++) {
        LightSlot *slot;
        fight->lights[i].flags = 0;
        fight->lights[i].x4 = 0;
        fight->lights[i].x6 = 0;
        fight->lights[i].blend = 0.0f;
        fight->lights[i].speed = 0.0f;
        fight->lights[i].gobj = 0;
        fight->lights[i].lobj = 0;
        slot = &fight->lights[i];
        slot->pos[0] = 0.0f;
        slot->pos[1] = 0.0f;
        slot->pos[2] = 0.0f;
    }
}

s32 lightUpdateBlend(FightWork *unused0, LightSlot *slot, s32 unused2) {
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

static inline void lightVecLerp(Vec *out, Vec *a, Vec *b, f32 u) {
    out->x = u * (a->x - b->x) + b->x;
    out->y = u * (a->y - b->y) + b->y;
    out->z = u * (a->z - b->z) + b->z;
}

/* Sets a slot's light color, blended between from and to while it's fading. */
static void set_slot_color(LightSlot *slot) {
    GXColor color;
    f32 rgb[3];

    if (0.0f != slot->speed) {
        lightVecLerp((Vec *)rgb, (Vec *)slot->to, (Vec *)slot->from, slot->blend);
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

void fightLightUpdate(FightWork *fight, s32 unused1) {
    f32 pos[3];
    s32 i;
    HSD_CObj *cobj;

    cobj = camGetCObj(0);
    for (i = 0; i < 4; i++) {
        if (fight->lights[i].flags & 1) {
            if (fight->lights[i].flags & 0x40) {
                void *mtx = HSD_CObjGetInvViewingMtxPtr(cobj);
                pos[0] = 0.1 * fight->lights[i].pos[0];
                pos[1] = 0.1 * fight->lights[i].pos[1];
                pos[2] = 0.1 * fight->lights[i].pos[2];
                PSMTXMultVec(mtx, (Vec *) pos, (Vec *) pos);
                HSD_LObjSetPosition(fight->lights[i].lobj, (Vec *) pos);
            }
            lightUpdateBlend(fight, &fight->lights[i], unused1);
            if (!(fight->lights[i].flags & 0x20)) {
                set_slot_color(&fight->lights[i]);
            }
        }
    }
}

LightSlot *fightLightSet(FightWork *fight, HSD_LObj *lobj, s32 i, s32 unused3) {
    LightSlot *slot;
    HSD_GObj *gobj;

    if (fight->lights[i].flags & 1) {
        HSD_GObjFree(fight->lights[i].gobj);
    }
    if (lobj == NULL) {
        fight->lights[i].flags = 0;
        return NULL;
    }
    gobj = GObj_Create(0x6000, 0xA, 0x80);
    gobjSetObj(gobj, gobjKindLObj, lobj);
    GObj_SetupGXLink(gobj, lightGXProc, 0, 0x80);
    fight->lights[i].flags = 0;
    fight->lights[i].x4 = 0;
    fight->lights[i].x6 = 0;
    fight->lights[i].blend = 0.0f;
    fight->lights[i].speed = 0.0f;
    fight->lights[i].gobj = 0;
    fight->lights[i].lobj = 0;
    slot = &fight->lights[i];
    slot->pos[0] = 0.0f;
    slot->pos[1] = 0.0f;
    slot->pos[2] = 0.0f;
    fight->lights[i].lobj = lobj;
    fight->lights[i].gobj = gobj;
    return slot;
}
