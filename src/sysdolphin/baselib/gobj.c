/* sysdolphin/baselib/gobj.c: 0x80163388-0x80163B40. HAL sysdolphin. GUESS: the file name; Melee has these functions in gobj.c and two files after it. */
#include "common.h"
#include "sysdolphin/baselib/cobj.h"
#include "sysdolphin/baselib/gobj.h"
#include "sysdolphin/baselib/gobjobject.h"
#include "sysdolphin/baselib/gobjplink.h"
#include "sysdolphin/baselib/gobjproc.h"
#include "sysdolphin/baselib/jobj.h"
#include "sysdolphin/baselib/lobj.h"
#include "sysdolphin/baselib/memory.h"
#include "sysdolphin/baselib/objalloc.h"

u8 gobjKindCObj;
u8 gobjKindLObj;
u8 gobjKindJObj;
u8 gobjKindFog;
HSD_GObjProc **gobjProcLinkTable;
HSD_GObjProc **gobjProcHeads;
s32 gobjProcStamp;
HSD_GObjProc *gobjProcRunning;
s32 gobjProcPriority;
HSD_GObjProc *gobjProcNext;
HSD_GObj **gobjPLinkHeads;
HSD_GObj **gobjPLinkTails;
HSD_GObj **gobjGXLinkHeads;
HSD_GObj **gobjGXLinkTails;
HSD_GObj *gobjProcCurrent;
HSD_GObj *gobjCameraCurrent;
HSD_GObj *gobjDrawCurrent;
void (**gobjRemoveFuncs)(void *obj);
HSD_GObjLibInitDataType HSD_GObjLibInitData;

void HSD_GObj_RunProcs(void) {
    s32 i;
    HSD_GObjProc *proc;

    gobjProcStamp++;
    if (gobjProcStamp > 2) {
        gobjProcStamp = 0;
    }
    for (i = 0; i <= (s32)HSD_GObjLibInitData.gproc_pri_max; i++) {
        gobjProcPriority = i;
        for (proc = gobjProcHeads[i]; proc != NULL; proc = gobjProcNext) {
            gobjProcNext = proc->next;
            if (proc->stamp != gobjProcStamp) {
                proc->stamp = gobjProcStamp;
                if (!proc->flags_1 && !proc->flags_2) {
                    gobjProcCurrent = proc->gobj;
                    gobjProcRunning = proc;
                    proc->on_invoke(proc->gobj);
                    gobjProcNext = proc->next;
                    if (*(u32 *)&gobjRunState != 0) {
                        gobjRunState.flushing = 1;
                        if (gobjRunState.free_gobj) {
                            HSD_GObjFree(proc->gobj);
                        } else {
                            if (gobjRunState.move_gobj) {
                                gobjMovePLink(gobjRunState.where, proc->gobj, gobjRunState.p_link, gobjRunState.p_prio, gobjRunState.ref);
                            }
                            if (gobjRunState.remove_proc) {
                                HSD_GObjProc_RemoveProc(proc);
                            }
                        }
                        *(u32 *)&gobjRunState = 0;
                    }
                    gobjProcCurrent = NULL;
                    gobjProcRunning = NULL;
                }
            }
        }
    }
}

static s32 gobjRenderPassTable[4] = { 1, 4, 2, 0 };

s32 gobjGetRenderPass(s32 pass) {
    return gobjRenderPassTable[pass];
}

void gobjRunGXLinks(HSD_GObj *camera, u32 passes) {
    HSD_GObj *old;
    s32 off;
    s32 i;
    u64 bits;
    HSD_GObj *gobj;

    i = 0;
    while (passes != 0) {
        if (passes & 1) {
            bits = camera->gxlink_prios;
            off = 0;
            while (bits != 0) {
                if (bits & 1) {
                    /* needs the byte offset: gobjGXLinkHeads[n] gives other registers */
                    gobj = *(HSD_GObj **)((u8 *)gobjGXLinkHeads + off);
                    while (gobj != NULL) {
                        if (gobj->render_cb != NULL) {
                            old = gobjDrawCurrent;
                            gobjDrawCurrent = gobj;
                            gobj->render_cb(gobj, i);
                            gobjDrawCurrent = old;
                        }
                        gobj = gobj->next_gx;
                    }
                }
                off += 4;
                bits >>= 1;
            }
        }
        passes >>= 1;
        i++;
    }
}

void gobjRunCameras(void) {
    HSD_GObj *old;
    HSD_GObj *gobj;

    for (gobj = gobjGXLinkHeads[HSD_GObjLibInitData.gx_link_max + 1]; gobj != NULL; gobj = gobj->next_gx) {
        if (gobj->render_cb != NULL) {
            old = gobjCameraCurrent;
            gobjCameraCurrent = gobj;
            gobj->render_cb(gobj, 0);
            gobjCameraCurrent = old;
        }
    }
}

void HSD_GObj_LObjCallback(HSD_GObj *gobj, u32 pass) {
    lobjSetCurrentAll(gobj->hsd_obj);
    HSD_CObjGetCurrent();
    HSD_LObjSetupInit();
}

void HSD_GObj_JObjCallback(HSD_GObj *gobj, u32 pass) {
    s32 gobjGetRenderPass(s32); /* keeps it from being inlined */
    void *jobj;

    jobj = gobj->hsd_obj;
    HSD_JObjDispAll(jobj, 0, gobjGetRenderPass(pass), 0);
}

void gobjUnrefCObj(void *arg0) {
    s32 var_r0;
    u16 temp_r4;
    void *temp_r4_2;
    void *temp_r4_3;

    if (arg0 != NULL) {
        temp_r4 = M2C_FIELD(arg0, u16 *, 4);
        var_r0 = temp_r4 == 0xFFFF;
        switch (var_r0) {
        case 0:
            M2C_FIELD(arg0, u16 *, 4) = (u16) (temp_r4 - 1);
            var_r0 = temp_r4 == 0;
            break;
        default:
            break;
        }
        if ((var_r0 != 0) && (arg0 != NULL)) {
            temp_r4_2 = M2C_FIELD(arg0, void **, 0);
            M2C_FIELD(temp_r4_2, M2C_UNK (**)(void *, void *), 0x30)(arg0, temp_r4_2);
            temp_r4_3 = M2C_FIELD(arg0, void **, 0);
            M2C_FIELD(temp_r4_3, M2C_UNK (**)(void *, void *), 0x34)(arg0, temp_r4_3);
        }
    }
}

void gobjUnrefFog(void *arg0) {
    s32 var_r0;
    u16 temp_r4;
    void *temp_r4_2;
    void *temp_r4_3;

    if (arg0 != NULL) {
        temp_r4 = M2C_FIELD(arg0, u16 *, 4);
        var_r0 = temp_r4 == 0xFFFF;
        switch (var_r0) {
        case 0:
            M2C_FIELD(arg0, u16 *, 4) = (u16) (temp_r4 - 1);
            var_r0 = temp_r4 == 0;
            break;
        default:
            break;
        }
        if ((var_r0 != 0) && (arg0 != NULL)) {
            temp_r4_2 = M2C_FIELD(arg0, void **, 0);
            M2C_FIELD(temp_r4_2, M2C_UNK (**)(void *, void *), 0x30)(arg0, temp_r4_2);
            temp_r4_3 = M2C_FIELD(arg0, void **, 0);
            M2C_FIELD(temp_r4_3, M2C_UNK (**)(void *, void *), 0x34)(arg0, temp_r4_3);
        }
    }
}

u8 gobjAddObjTable(HSD_GObjLibInitDataType *data, HSD_GObjObjTable *table);

static void (*gobjLibRemoveFuncs[4])(void *obj) = {
    gobjUnrefCObj, (void (*)(void *)) HSD_LObjRemoveAll, (void (*)(void *)) HSD_JObjRemoveAll, gobjUnrefFog,
};
static HSD_GObjObjTable gobjLibRemoveTable = { NULL, 4, gobjLibRemoveFuncs };

void gobjInitObjKinds(HSD_GObjLibInitDataType *data) {
    u8 v;

    v = gobjAddObjTable(data, &gobjLibRemoveTable);
    gobjKindCObj = v++;
    gobjKindLObj = v++;
    gobjKindJObj = v++;
    gobjKindFog = v;
}

u8 gobjAddObjTable(HSD_GObjLibInitDataType *data, HSD_GObjObjTable *table) {
    HSD_GObjObjTable **p = &data->obj_tables;
    u8 sum = 0;
    while (*p != NULL) {
        sum += (*p)->count;
        p = &(*p)->next;
    }
    *p = table;
    (*p)->next = NULL;
    return sum;
}

static HSD_GObjLibInitDataType gobjInitDefaults = { 63, 63, 2, 0, NULL };

void gobjGetInitDefaults(HSD_GObjLibInitDataType *data) {
    *data = gobjInitDefaults;
}

#pragma push
#pragma dont_inline on
void HSD_GObjInit(HSD_GObjLibInitDataType *data) {
    s32 i, n;
    HSD_GObjObjTable *p;
    gobjInitObjKinds(data);
    HSD_GObjLibInitData = *data;
    gobjPLinkHeads = (HSD_GObj **) HSD_MemAlloc((data->p_link_max + 1) * 4);
    gobjPLinkTails = (HSD_GObj **) HSD_MemAlloc((data->p_link_max + 1) * 4);
    for (i = 0; i < data->p_link_max + 1; i++) {
        gobjPLinkHeads[i] = gobjPLinkTails[i] = NULL;
    }
    gobjGXLinkHeads = (HSD_GObj **) HSD_MemAlloc((data->gx_link_max + 2) * 4);
    gobjGXLinkTails = (HSD_GObj **) HSD_MemAlloc((data->gx_link_max + 2) * 4);
    for (i = 0; i < data->gx_link_max + 2; i++) {
        gobjGXLinkHeads[i] = gobjGXLinkTails[i] = NULL;
    }
    gobjProcHeads = (HSD_GObjProc **) HSD_MemAlloc((data->gproc_pri_max + 1) * 4);
    for (i = 0; i < data->gproc_pri_max + 1; i++) {
        gobjProcHeads[i] = NULL;
    }
    gobjProcLinkTable = (HSD_GObjProc **) HSD_MemAlloc((data->p_link_max + 1) * ((data->gproc_pri_max + 1) * 4));
    for (i = 0; i < (data->gproc_pri_max + 1) * (data->p_link_max + 1); i++) {
        gobjProcLinkTable[i] = NULL;
    }
    HSD_ObjAllocInit(&gobjAllocData, sizeof(HSD_GObj), 4);
    HSD_ObjAllocInit(&gobjProcAllocData, sizeof(HSD_GObjProc), 4);
    n = 0;
    for (p = data->obj_tables; p != NULL; p = p->next) {
        n += p->count;
    }
    if (n != 0) {
        gobjRemoveFuncs = (void (**)(void *)) HSD_MemAlloc(n * 4);
        n = 0;
        for (p = data->obj_tables; p != NULL; p = p->next) {
            for (i = 0; i < p->count; i++, n++) {
                gobjRemoveFuncs[n] = p->funcs[i];
            }
        }
    } else {
        gobjRemoveFuncs = NULL;
    }
    gobjProcStamp = 0;
    gobjProcCurrent = NULL;
    gobjProcRunning = NULL;
    *(u32 *)&gobjRunState = 0;
    gobjCameraCurrent = NULL;
    gobjDrawCurrent = NULL;
}
#pragma pop

/* defined last: before their first use, MWCC addresses them from one base */
GObjRunState gobjRunState;
HSD_ObjAllocData gobjProcAllocData;
HSD_ObjAllocData gobjAllocData;
