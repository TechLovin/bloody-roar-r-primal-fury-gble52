#ifndef SYSDOLPHIN_BASELIB_MOBJ_H
#define SYSDOLPHIN_BASELIB_MOBJ_H

#include "common.h"

typedef struct List8013F2B8 {
    char pad[8];
    struct List8013F2B8 *next;
} List8013F2B8;
typedef struct Obj8013DFF8 {
    s32 unk0;
    s32 rendermode;
    s32 tobj;
    s32 mat;
    s32 pe;
    void *aobj;
} Obj8013DFF8;

void HSD_MObjSetCurrent(s32 arg0);
void HSD_MObjAddAnim(Obj8013DFF8 *arg0, Obj8013DFF8 *arg1);
void HSD_MObjReqAnimByFlags(void *arg0, s32 arg1, f32 arg2);
void HSD_MObjAnim(void *arg0);
s32 MObjLoad(s32* arg0, s32* arg1);
void **HSD_MObjLoadDesc(void **arg0);
s32 MObjMakeTExp(char *a, char *list, s32 *err);
void MObjSetupTev(void *arg0, s32 arg1, s32 arg2);
void HSD_MObjUnset(void);
void HSD_MObjRemove(void **arg0);
void *HSD_MObjAlloc(void);
void *HSD_MaterialAlloc(void);
void HSD_MObjAddShadowTexture(void *arg0);
void HSD_MObjDeleteShadowTexture(List8013F2B8 *arg0);
void MObjRelease(void *self);
void MObjAmnesia(void *self);

#endif
