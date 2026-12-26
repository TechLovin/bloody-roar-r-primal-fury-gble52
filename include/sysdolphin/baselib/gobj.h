#ifndef SYSDOLPHIN_BASELIB_GOBJ_H
#define SYSDOLPHIN_BASELIB_GOBJ_H

#include "common.h"
#include "sysdolphin/baselib/objalloc.h"

typedef struct HSD_GObj HSD_GObj;
typedef struct HSD_GObjProc HSD_GObjProc;

typedef void (*GObj_RenderFunc)(HSD_GObj *gobj, u32 pass);

/* A game object. It is on one process list (p_link), sorted by p_priority, and
   can be on one drawing list (gx_link), sorted by render_priority. */
struct HSD_GObj {
    /* 0x00 */ u16 classifier;
    /* 0x02 */ u8 p_link;
    /* 0x03 */ u8 gx_link; /* 0xFF: not drawn */
    /* 0x04 */ u8 p_priority;
    /* 0x05 */ u8 render_priority;
    /* 0x06 */ u8 obj_kind; /* index into gobjRemoveFuncs, 0xFF: hsd_obj is empty */
    /* 0x07 */ u8 user_data_kind; /* 0xFF: user_data is empty */
    /* 0x08 */ HSD_GObj *next;
    /* 0x0C */ HSD_GObj *prev;
    /* 0x10 */ HSD_GObj *next_gx;
    /* 0x14 */ HSD_GObj *prev_gx;
    /* 0x18 */ HSD_GObjProc *proc;
    /* 0x1C */ GObj_RenderFunc render_cb;
    /* 0x20 */ u64 gxlink_prios; /* a camera's mask of the drawing lists it shows */
    /* 0x28 */ void *hsd_obj;
    /* 0x2C */ void *user_data;
    /* 0x30 */ void (*user_data_remove_func)(void *data);
};

/* A function called for a game object once per frame. */
struct HSD_GObjProc {
    /* 0x00 */ HSD_GObjProc *child; /* next one of the same game object */
    /* 0x04 */ HSD_GObjProc *next;
    /* 0x08 */ HSD_GObjProc *prev;
    /* 0x0C */ u8 s_link;
    /* 0x0D */ u8 flags_1 : 1;
    u8 flags_2 : 1;
    u8 stamp : 2; /* gobjProcStamp of the last run */
    u8 rest : 4;
    /* 0x10 */ HSD_GObj *gobj;
    /* 0x14 */ void (*on_invoke)(HSD_GObj *gobj);
};

/* Remove functions of the kinds of object a game object can hold. */
typedef struct HSD_GObjObjTable {
    /* 0x0 */ struct HSD_GObjObjTable *next;
    /* 0x4 */ u8 count;
    /* 0x8 */ void (**funcs)(void *obj);
} HSD_GObjObjTable;

typedef struct HSD_GObjLibInitDataType {
    /* 0x0 */ u8 p_link_max;
    /* 0x1 */ u8 gx_link_max;
    /* 0x2 */ u8 gproc_pri_max;
    /* 0x3 */ u8 unk3;
    /* 0x4 */ HSD_GObjObjTable *obj_tables;
} HSD_GObjLibInitDataType;

/* What a running process asked for on its own game object, done after it returns. */
typedef struct GObjRunState {
    /* 0x00 */ u8 flushing : 1;
    u8 free_gobj : 1;
    u8 remove_proc : 1;
    u8 move_gobj : 1;
    u8 rest : 4;
    /* 0x04 */ s32 where; /* arguments of the postponed gobjMovePLink */
    /* 0x08 */ u8 p_link;
    /* 0x09 */ u8 p_prio;
    /* 0x0C */ HSD_GObj *ref;
} GObjRunState;

extern HSD_ObjAllocData gobjProcAllocData;
extern GObjRunState gobjRunState;
extern HSD_GObjLibInitDataType HSD_GObjLibInitData;
extern void (**gobjRemoveFuncs)(void *obj);
extern HSD_GObj *gobjDrawCurrent;
extern HSD_GObj *gobjCameraCurrent;
extern HSD_GObj *gobjProcCurrent;
extern HSD_GObj **gobjGXLinkTails;
extern HSD_GObj **gobjGXLinkHeads;
extern HSD_GObj **gobjPLinkTails;
extern HSD_GObj **gobjPLinkHeads;
extern HSD_GObjProc *gobjProcNext;
extern s32 gobjProcPriority;
extern HSD_GObjProc *gobjProcRunning;
extern s32 gobjProcStamp;
extern HSD_GObjProc **gobjProcHeads;
extern HSD_GObjProc **gobjProcLinkTable;
extern u8 gobjKindFog;
extern u8 gobjKindJObj;
extern u8 gobjKindLObj;
extern u8 gobjKindCObj;

static inline void *HSD_GObjGetHSDObj(HSD_GObj *gobj) {
    return gobj->hsd_obj;
}

static inline void *HSD_GObjGetUserData(HSD_GObj *gobj) {
    return gobj->user_data;
}

void HSD_GObj_RunProcs(void);
void gobjRunGXLinks(HSD_GObj *camera, u32 passes);
void gobjRunCameras(void);
void HSD_GObj_LObjCallback(HSD_GObj *gobj, u32 pass);
void HSD_GObj_JObjCallback(HSD_GObj *gobj, u32 pass);
void gobjGetInitDefaults(HSD_GObjLibInitDataType *data);
void HSD_GObjInit(HSD_GObjLibInitDataType *data);

#endif
