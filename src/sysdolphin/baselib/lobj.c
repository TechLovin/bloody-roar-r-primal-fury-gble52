/* 0x8014070C-0x80142A5C. File name from an assert. */
#include "common.h"
#include "sysdolphin/baselib/aobj.h"
#include "sysdolphin/baselib/class.h"
#include "sysdolphin/baselib/cobj.h"
#include "sysdolphin/baselib/debug.h"
#include "sysdolphin/baselib/list.h"
#include "sysdolphin/baselib/lobj.h"
#include "sysdolphin/baselib/object.h"
#include "sysdolphin/baselib/wobj.h"
#include "dolphin/gx.h"
#include "dolphin/mtx.h"
#include "dolphin/os.h"

extern s32 lbl_801FF0D0;
extern M2C_UNK lbl_801FF0D8;
extern s32 lbl_801FF0E4;
extern s32 lbl_801FF0EC;
extern s32 lobjActiveCount;
extern s32 lobjMaskAlpha;
extern s32 lobjMaskAttnFunc;
extern s32 lobjMaskDiffuse;
extern s32 lobjMaskSpecular;
extern Vec lbl_8017B2D0;
extern Vec lbl_8017B2DC;

static HSD_LObj *lobjActive[9];

#define GXInitLightShininess(lobj, shininess) \
    (GXInitLightAttn(lobj, 0.0F, 0.0F, 1.0F, (shininess) / 2.0F, 0.0F, 1.0F - (shininess) / 2.0F))

static inline u8 HSD_LObjGetPriority(HSD_LObj *lobj) {
    extern u8 lbl_801FF0DC;
    if (lobj == NULL) {
        __assert(&lbl_801FF0DC, 0x164, &lbl_801FF0E4);
    }
    return lobj->priority;
}

static inline void HSD_LObjUnref(HSD_LObj *lobj) {
    if (lobj != NULL) {
        if (ref_DEC(lobj)) {
            hsdDelete(lobj);
        }
    }
}

void HSD_LObjSetFlags(HSD_LObj *lobj, u32 flags) {
    if (lobj != NULL) {
        lobj->flags |= flags;
    }
}
void HSD_LObjClearFlags(HSD_LObj *lobj, u32 flags) {
    if (lobj != NULL) {
        lobj->flags &= ~flags;
    }
}
s32 HSD_LObjGetLightMaskDiffuse(void) {
    return lobjMaskDiffuse;
}
s32 HSD_LObjGetLightMaskAttnFunc(void) {
    return lobjMaskAttnFunc;
}
s32 HSD_LObjGetLightMaskAlpha(void) {
    return lobjMaskAlpha;
}
s32 HSD_LObjGetLightMaskSpecular(void) {
    return lobjMaskSpecular;
}
s32 HSD_LObjGetNbActive(void) {
    return lobjActiveCount;
}
HSD_LObj *HSD_LObjGetActiveByID(s32 id) {
    s32 i = HSD_LightID2Index(id);
    if (i >= 0 && i < 9) {
        return lobjActive[i];
    }
    return NULL;
}
HSD_LObj *HSD_LObjGetActiveByIndex(s32 i) {
    if (i >= 0 && i < 8) {
        return lobjActive[i];
    }
    return NULL;
}
void LObjUpdateFunc(void *obj, s32 type, f32 *val) {
    HSD_LObj *lobj = obj;
    if (obj != NULL) {
        switch (type) {
        case 12:
            if (*val >= 0.5) {
                lobj->flags &= ~0x20;
            } else {
                lobj->flags |= 0x20;
            }
            break;
        case 13:
        case 19:
            if (lobj->flags & 0x40) {
                lobj->u.attn.a0 = *val;
            } else {
                lobj->u.spot.cutoff = *val;
            }
            break;
        case 14:
        case 20:
            if (lobj->flags & 0x40) {
                lobj->u.attn.a1 = *val;
            } else {
                lobj->u.spot.ref_dist = *val;
            }
            break;
        case 15:
        case 21:
            if (lobj->flags & 0x40) {
                lobj->u.attn.a2 = *val;
            } else {
                lobj->u.spot.ref_br = *val;
            }
            break;
        case 16:
            if (lobj->flags & 0x40) {
                lobj->u.attn.k0 = *val;
            }
            break;
        case 17:
            if (lobj->flags & 0x40) {
                lobj->u.attn.k1 = *val;
            }
            break;
        case 18:
            if (lobj->flags & 0x40) {
                lobj->u.attn.k2 = *val;
            }
            break;
        case 9:
            lobj->color.r = 255.0 * *val;
            break;
        case 10:
            lobj->color.g = 255.0 * *val;
            break;
        case 11:
            lobj->color.b = 255.0 * *val;
            break;
        case 22:
            lobj->color.a = 255.0 * *val;
            break;
        }
    }
}
void HSD_LObjAnimAll(HSD_LObj *lobj) {
    HSD_LObj *p;

    if (lobj != NULL) {
        for (p = lobj; p != NULL; p = p->next) {
            if (p != NULL) {
                HSD_AObjInterpretAnim(p->aobj, p, HSD_LOBJ_METHOD(p)->update);
                HSD_WObjInterpretAnim(HSD_LObjGetPositionWObj(p));
                HSD_WObjInterpretAnim(HSD_LObjGetInterestWObj(p));
            }
        }
    }
}
void HSD_LObjReqAnimAll(HSD_LObj *lobj, f32 frame) {
    HSD_LObj *p;
    if (lobj == NULL) {
        return;
    }
    for (p = lobj; p != NULL; p = p->next) {
        if (p != NULL) {
            HSD_AObjReqAnim(p->aobj, frame);
            HSD_WObjReqAnim(HSD_LObjGetPositionWObj(p), frame);
            HSD_WObjReqAnim(HSD_LObjGetInterestWObj(p), frame);
        }
    }
}
void HSD_LObjGetLightVector(HSD_LObj *lobj, Vec *dir) {
    Vec position = lbl_8017B2D0;
    Vec interest = lbl_8017B2DC;
    if (lobj != NULL) {
        HSD_LObjGetPosition(lobj, &position);
        HSD_LObjGetInterest(lobj, &interest);
        PSVECSubtract(&interest, &position, dir);
        PSVECNormalize(dir, dir);
    }
}
static inline void HSD_LObjSetHWColor(HSD_LObj *lobj, GXColor color) {
    lobj->hw_color = color;
}
void HSD_LObjSetup(HSD_LObj *lobj, GXColor color, f32 shininess) {
    if ((lobj->flags & 0x20) || (lobj->flags & 3) == 0) {
        return;
    }
    if (lobj->flags & 0x14) {
        if (lobj->hw_color.r != color.r || lobj->hw_color.g != color.g || lobj->hw_color.b != color.b || lobj->hw_color.a != color.a) {
            GXInitLightColor(&lobj->lightobj, color);
            HSD_LObjSetHWColor(lobj, color);
            lobj->flags |= 0x80;
        }
        if (lobj->flags & 0x80) {
            GXLoadLightObjImm(&lobj->lightobj, lobj->id);
            lobj->flags &= ~0x80;
        }
    }
    if (lobj->spec_id != 0) {
        if (lobj->shininess != shininess) {
            lobj->shininess = shininess;
            GXInitLightShininess(&lobj->spec_lightobj, shininess);
            lobj->flags |= 0x100;
        }
        if (lobj->flags & 0x100) {
            GXLoadLightObjImm(&lobj->spec_lightobj, lobj->spec_id);
            lobj->flags &= ~0x100;
        }
    }
}
void HSD_LObjSetupSpecularInit(Mtx pmtx) {
    s32 i;
    s32 num;
    HSD_LObj *lobj;
    Vec ncdir;
    Vec cdir;
    Vec half;
    Vec ldir;

    cdir.x = pmtx[0][3];
    cdir.y = pmtx[1][3];
    cdir.z = pmtx[2][3];
    PSVECNormalize(&cdir, &ncdir);
    num = HSD_LObjGetNbActive();
    for (i = 0; i < num; i++) {
        lobj = HSD_LObjGetActiveByIndex(i);
        if (lobj->spec_id != 0) {
            switch (lobj->flags & 3) {
            case 2:
            case 3:
                PSVECSubtract(&cdir, &lobj->lvec, &ldir);
                PSVECNormalize(&ldir, &ldir);
                PSVECAdd(&ldir, &ncdir, &half);
                break;
            case 1:
                PSVECAdd(&lobj->lvec, &ncdir, &half);
                break;
            default:
                __assert(&lbl_801FF0D0, 0x26B, &lbl_801FF0D8);
                break;
            }
            PSVECNormalize(&half, &half);
            GXInitLightDir(&lobj->spec_lightobj, half.x, half.y, half.z);
            lobj->flags |= 0x100;
        }
    }
}
void setup_spec_lightobj(HSD_LObj *lobj, Mtx vmtx, GXLightID spec_id) {
    lobj->spec_id = spec_id;
    if (spec_id != 0) {
        GXInitLightColor(&lobj->spec_lightobj, lobj->color);
        lobj->shininess = 50.0F;
        GXInitLightShininess(&lobj->spec_lightobj, lobj->shininess);
        switch (lobj->flags & 3) {
        case 2:
        case 3:
            HSD_LObjGetPosition(lobj, &lobj->lvec);
            PSMTXMultVec(vmtx, &lobj->lvec, &lobj->lvec);
            break;
        case 1:
            HSD_LObjGetLightVector(lobj, &lobj->lvec);
            PSMTXMultVecSR(vmtx, &lobj->lvec, &lobj->lvec);
            PSVECNormalize(&lobj->lvec, &lobj->lvec);
            break;
        default:
            __assert(&lbl_801FF0D0, 0x2AB, &lbl_801FF0D8);
            break;
        }
        lobj->flags |= 0x100;
        lobjMaskSpecular |= spec_id;
    }
}
void setup_point_lightobj(HSD_LObj *lobj, Mtx vmtx) {
    Vec position;
    GXInitLightColor(&lobj->lightobj, lobj->color);
    lobj->hw_color = lobj->color;
    HSD_LObjGetPosition(lobj, &position);
    PSMTXMultVec(vmtx, &position, &position);
    GXInitLightPos(&lobj->lightobj, position.x, position.y, position.z);
    GXInitLightPos(&lobj->spec_lightobj, position.x, position.y, position.z);
    if (lobj->flags & 0x40) {
        GXInitLightAttn(&lobj->lightobj, 1.0f, 0.0f, 0.0f, lobj->u.attn.k0, lobj->u.attn.k1, lobj->u.attn.k2);
    } else {
        f32 ref_br = lobj->u.spot.ref_br;
        f32 ref_dist = lobj->u.spot.ref_dist;
        GXDistAttnFn dist_func = lobj->u.spot.dist_func;
        GXInitLightDistAttn(&lobj->lightobj, ref_dist, ref_br, dist_func);
        GXInitLightSpot(&lobj->lightobj, 0.0f, GX_SP_OFF);
        GXInitLightDistAttn(&lobj->spec_lightobj, ref_dist, ref_br, dist_func);
    }
}
void setup_spot_lightobj(HSD_LObj *lobj, Mtx vmtx) {
    Vec position;
    Vec direction;
    HSD_LObjGetPosition(lobj, &position);
    PSMTXMultVec(vmtx, &position, &position);
    HSD_LObjGetLightVector(lobj, &direction);
    PSMTXMultVecSR(vmtx, &direction, &direction);
    PSVECNormalize(&direction, &direction);
    GXInitLightPos(&lobj->lightobj, position.x, position.y, position.z);
    GXInitLightPos(&lobj->spec_lightobj, position.x, position.y, position.z);
    GXInitLightDir(&lobj->lightobj, direction.x, direction.y, direction.z);
    if (lobj->flags & 0x40) {
        GXInitLightAttn(&lobj->lightobj, lobj->u.attn.a0, lobj->u.attn.a1, lobj->u.attn.a2, lobj->u.attn.k0, lobj->u.attn.k1, lobj->u.attn.k2);
    } else {
        f32 ref_br = lobj->u.spot.ref_br;
        f32 ref_dist = lobj->u.spot.ref_dist;
        GXSpotFn spot_func;
        GXDistAttnFn dist_func = lobj->u.spot.dist_func;
        f32 cutoff = lobj->u.spot.cutoff;
        spot_func = lobj->u.spot.spot_func;
        GXInitLightDistAttn(&lobj->lightobj, ref_dist, ref_br, dist_func);
        GXInitLightDistAttn(&lobj->spec_lightobj, ref_dist, ref_br, dist_func);
        GXInitLightSpot(&lobj->lightobj, cutoff, spot_func);
    }
}
static inline u32 get_light_flags(HSD_LObj *lobj) {
    return lobj->flags;
}
static inline void clear_active_lights(HSD_LObj **active_lights) {
    int i;
    for (i = 0; i < 9; i++) {
        active_lights[i] = NULL;
    }
}
static inline u32 get_light_type(HSD_LObj *lobj) {
    return lobj->flags & 3;
}
static inline void activate_light(HSD_LObj **active_lights, HSD_LObj *lobj) {
    s32 idx;
    if (get_light_type(lobj) == 0) {
        idx = 8;
        if (active_lights[8] != NULL) {
            return;
        }
    } else {
        idx = lobjActiveCount++;
    }
    active_lights[idx] = lobj;
    lobj->id = HSD_Index2LightID(idx);
}
static inline void setup_infinite_lightobj(HSD_LObj *lobj, Mtx vmtx) {
    Vec position;
    HSD_LObjGetPosition(lobj, &position);
    position.x *= 1048576.0f;
    position.y *= 1048576.0f;
    position.z *= 1048576.0f;
    PSMTXMultVec(vmtx, &position, &position);
    if (lobj->flags & 4) {
        GXInitLightPos(&lobj->lightobj, position.x, position.y, position.z);
        GXInitLightAttn(&lobj->lightobj, 1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f);
    }
    if (lobj->flags & 8) {
        GXInitLightPos(&lobj->spec_lightobj, position.x, position.y, position.z);
    }
}
static inline void setup_diffuse_lightobj(HSD_LObj *lobj) {
    GXInitLightColor(&lobj->lightobj, lobj->color);
    lobj->hw_color = lobj->color;
    lobj->flags |= 0x80;
    switch (get_light_type(lobj)) {
    case 1:
        break;
    case 2:
    case 3:
        lobjMaskAttnFunc |= lobj->id;
        break;
    default:
        __assert(&lbl_801FF0D0, 0x283, &lbl_801FF0D8);
        break;
    }
    if (lobj->flags & 4) {
        lobjMaskDiffuse |= lobj->id;
    }
    if (lobj->flags & 0x10) {
        lobjMaskAlpha |= lobj->id;
    }
}
void HSD_LObjSetupInit(u8 *cobj) {
    MtxPtr vmtx = (MtxPtr) (cobj + 0x54);
    int num = 0;
    HSD_SList *list;
    HSD_LObj *lobj;
    int i;
    int nb_active;
    HSD_LObj *active;

    lobjMaskDiffuse = 0;
    lobjMaskSpecular = 0;
    lobjMaskAttnFunc = 0;
    lobjMaskAlpha = 0;
    clear_active_lights(lobjActive);
    lobjActiveCount = 0;
    for (list = lobjCurrentList; num < 8 && list != NULL; list = list->next) {
        lobj = list->data;
        if (lobj != NULL && !(lobj->flags & 0x20)) {
            u32 diff_spec = get_light_flags(lobj) & 0x1C;
            u32 type = get_light_type(lobj);
            if (diff_spec == 0) {
                continue;
            }
            activate_light(lobjActive, lobj);
            num = lobjActiveCount;
            lobj->spec_id = 0;
            switch (type) {
            case 0:
                continue;
            case 1:
                setup_infinite_lightobj(lobj, vmtx);
                break;
            case 2:
                setup_point_lightobj(lobj, vmtx);
                break;
            case 3:
                setup_spot_lightobj(lobj, vmtx);
                break;
            }
            if (diff_spec & 0x14) {
                setup_diffuse_lightobj(lobj);
            } else if (diff_spec & 8) {
                setup_spec_lightobj(lobj, vmtx, lobj->id);
            }
        }
    }
    if (HSD_LObjGetActiveByID(0x100) == NULL) {
        for (; list != NULL; list = list->next) {
            lobj = list->data;
            if (lobj != NULL && !(lobj->flags & 0x20) && get_light_type(lobj) == 0 && (lobj->flags & 0x14)) {
                activate_light(lobjActive, lobj);
                break;
            }
        }
    }
    nb_active = HSD_LObjGetNbActive();
    for (i = 0; num < 8 && i < nb_active; i++) {
        active = lobj = HSD_LObjGetActiveByIndex(i);
        if (active != NULL && (lobj->flags & 8) && (lobj->flags & 0x14)) {
            setup_spec_lightobj(active, vmtx, HSD_Index2LightID(num++));
        }
    }
    for (i = 0; i < nb_active; i++) {
        lobj = HSD_LObjGetActiveByIndex(i);
        if (lobj != NULL) {
            HSD_LObjSetup(lobj, lobj->color, lobj->shininess);
        }
    }
}
static inline void ref_INC(void *o) {
    extern u8 lbl_801A6074[];
    extern u8 lbl_801A6080[];
    if (o != NULL) {
        HSD_OBJ(o)->ref_count++;
        if (HSD_OBJ(o)->ref_count == HSD_OBJ_NOREF) {
            __assert(lbl_801A6074, 0x5D, lbl_801A6080);
        }
    }
}
void HSD_LObjAddCurrent(HSD_LObj *lobj) {
    HSD_SList **pp;
    HSD_SList *n;
    if (lobj != NULL) {
        for (n = lobjCurrentList; n != NULL; n = n->next) {
            if (n->data == lobj) {
                HSD_LObjDeleteCurrent(lobj);
                break;
            }
        }
        ref_INC(lobj);
        for (pp = &lobjCurrentList; *pp != NULL; pp = &(*pp)->next) {
            u8 priority = HSD_LObjGetPriority(lobj);
            if (HSD_LObjGetPriority((*pp)->data) > priority) {
                break;
            }
        }
        *pp = HSD_SListAllocAndPrepend(*pp, lobj);
    }
}
void lobjAddCurrentAll(HSD_LObj *lobj) {
    for (; lobj != NULL; lobj = lobj->next) {
        HSD_LObjAddCurrent(lobj);
    }
}
void HSD_LObjDeleteCurrent(HSD_LObj *lobj) {
    HSD_SList **pp;
    s32 i;
    if (lobj != NULL) {
        for (pp = &lobjCurrentList; *pp != NULL; pp = &(*pp)->next) {
            if ((*pp)->data == lobj) {
                for (i = 0; i < 9; i++) {
                    if (lobj == lobjActive[i]) {
                        lobjActive[i] = NULL;
                    }
                }
                *pp = HSD_SListRemove(*pp);
                HSD_LObjUnref(lobj);
                break;
            }
        }
    }
}
void HSD_LObjDeleteCurrentAll(HSD_LObj *lobj) {
    if (lobj != NULL) {
        for (; lobj != NULL; lobj = lobj->next) {
            HSD_LObjDeleteCurrent(lobj);
        }
    } else {
        clear_active_lights(lobjActive);
        lobjActiveCount = 0;
        while (lobjCurrentList != NULL) {
            HSD_LObjUnref(lobjCurrentList->data);
            lobjCurrentList = HSD_SListRemove(lobjCurrentList);
        }
    }
}
void HSD_LObjSetCurrentAll(HSD_LObj *lobj) {
    HSD_LObjDeleteCurrentAll(NULL);
    HSD_LObjAddCurrent(lobj);
}
void lobjSetCurrentAll(HSD_LObj *lobj) {
    HSD_LObjDeleteCurrentAll(NULL);
    lobjAddCurrentAll(lobj);
}
HSD_LObj *HSD_LObjGetCurrentByType(u32 type) {
    HSD_SList *list = lobjCurrentList;
    u32 mask = type & 3;
    while (list != NULL) {
        if (mask == (((HSD_LObj *) list->data)->flags & 3)) {
            return list->data;
        }
        list = list->next;
    }
    return NULL;
}
s32 HSD_LightID2Index(GXLightID id) {
    s32 r;
    switch (id) {
    case 0x1: r = 0; break;
    case 0x2: r = 1; break;
    case 0x4: r = 2; break;
    case 0x8: r = 3; break;
    case 0x10: r = 4; break;
    case 0x20: r = 5; break;
    case 0x40: r = 6; break;
    case 0x80: r = 7; break;
    case 0x100: r = 8; break;
    default:
        __assert(&lbl_801FF0D0, 0x487, &lbl_801FF0D8);
        break;
    }
    return r;
}
GXLightID HSD_Index2LightID(u32 index) {
    switch (index) {
    case 0: return 1;
    case 1: return 2;
    case 2: return 4;
    case 3: return 8;
    case 4: return 0x10;
    case 5: return 0x20;
    case 6: return 0x40;
    case 7: return 0x80;
    case 8: return 0x100;
    default: return 0;
    }
}

void HSD_LObjRemoveAll(HSD_LObj *lobj) {
    HSD_LObj *next;

    while (lobj != NULL) {
        next = lobj->next;
        HSD_LObjDeleteCurrent(lobj);
        HSD_LObjUnref(lobj);
        lobj = next;
    }
}
void HSD_LObjSetColor(HSD_LObj *lobj, GXColor color) {
    lobj->color = color;
}
void HSD_LObjSetSpot(HSD_LObj *lobj, f32 cutoff, GXSpotFn spot_func) {
    if (lobj != NULL) {
        lobj->u.spot.cutoff = cutoff;
        lobj->u.spot.spot_func = spot_func;
    }
}
void HSD_LObjSetDistAttn(HSD_LObj *lobj, f32 ref_dist, f32 ref_br, GXDistAttnFn dist_func) {
    if (lobj != NULL) {
        lobj->u.spot.ref_dist = ref_dist;
        lobj->u.spot.ref_br = ref_br;
        lobj->u.spot.dist_func = dist_func;
    }
}
void HSD_LObjSetPosition(HSD_LObj *lobj, Vec *pos) {
    extern M2C_UNK lbl_801A60CC[];
    if (lobj == NULL) {
        __assert(&lbl_801FF0D0, 0x54E, &lbl_801FF0E4);
    }
    if (lobj->position == NULL) {
        lobj->position = HSD_WObjAlloc();
        if (lobj->position == NULL) {
            __assert(&lbl_801FF0D0, 0x551, lbl_801A60CC);
        }
    }
    HSD_WObjSetPosition(lobj->position, pos);
}
s32 HSD_LObjGetPosition(HSD_LObj *lobj, Vec *pos) {
    if (lobj != NULL && lobj->position != NULL) {
        HSD_WObjGetPosition(lobj->position, pos);
        return 1;
    }
    return 0;
}
void HSD_LObjSetInterest(HSD_LObj *lobj, Vec *pos) {
    extern M2C_UNK lbl_801A60DC[];
    if (lobj == NULL) {
        __assert(&lbl_801FF0D0, 0x572, &lbl_801FF0E4);
    }
    if (lobj->interest == NULL) {
        lobj->interest = HSD_WObjAlloc();
        if (lobj->interest == NULL) {
            __assert(&lbl_801FF0D0, 0x575, lbl_801A60DC);
        }
    }
    HSD_WObjSetPosition(lobj->interest, pos);
}
s32 HSD_LObjGetInterest(HSD_LObj *lobj, Vec *pos) {
    if (lobj != NULL && lobj->interest != NULL) {
        HSD_WObjGetPosition(lobj->interest, pos);
        return 1;
    }
    return 0;
}
HSD_LObj *HSD_LObjAlloc(void) {
    HSD_LObj *lobj;

    lobj = hsdNew(lobjDefaultClass ? lobjDefaultClass : HSD_CLASS_INFO(&hsdLObj));
    if (lobj == NULL) {
        __assert(&lbl_801FF0D0, 0x5BB, &lbl_801FF0EC);
    }
    return lobj;
}
HSD_WObj *HSD_LObjGetPositionWObj(HSD_LObj *lobj) {
    if (lobj != NULL) {
        return lobj->position;
    }
    return NULL;
}
HSD_WObj *HSD_LObjGetInterestWObj(HSD_LObj *lobj) {
    if (lobj != NULL) {
        return lobj->interest;
    }
    return NULL;
}
static inline void HSD_LObjSetAttnA(HSD_LObj *lobj, f32 a0, f32 a1, f32 a2) {
    if (lobj != NULL) {
        lobj->u.attn.a0 = a0;
        lobj->u.attn.a1 = a1;
        lobj->u.attn.a2 = a2;
    }
}
static inline void HSD_LObjSetAttnK(HSD_LObj *lobj, f32 k0, f32 k1, f32 k2) {
    if (lobj != NULL) {
        lobj->u.attn.k0 = k0;
        lobj->u.attn.k1 = k1;
        lobj->u.attn.k2 = k2;
    }
}
static inline void HSD_LObjSetAttn(HSD_LObj *lobj, f32 a0, f32 a1, f32 a2, f32 k0, f32 k1, f32 k2) {
    HSD_LObjSetAttnA(lobj, a0, a1, a2);
    HSD_LObjSetAttnK(lobj, k0, k1, k2);
}
static inline void HSD_LObjSetPositionWObj(HSD_LObj *lobj, HSD_WObj *wobj) {
    if (lobj != NULL) {
        HSD_WObjUnref(lobj->position);
        lobj->position = wobj;
    }
}
static inline void HSD_LObjSetInterestWObj(HSD_LObj *lobj, HSD_WObj *wobj) {
    if (lobj != NULL) {
        HSD_WObjUnref(lobj->interest);
        lobj->interest = wobj;
    }
}
s32 LObjLoad(HSD_LObj *lobj, HSD_LObjDesc *desc) {
    extern char lbl_801A6110[];
    extern M2C_UNK lbl_801FF0F0;

    HSD_LObjSetColor(lobj, desc->color);
    HSD_LObjSetFlags(lobj, desc->flags);
    switch (desc->flags & 3) {
    case 0:
        break;
    case 1:
        HSD_LObjSetPositionWObj(lobj, HSD_WObjLoadDesc(desc->position));
        break;
    case 2:
        HSD_LObjSetPositionWObj(lobj, HSD_WObjLoadDesc(desc->position));
        if (desc->attnflags & 1) {
            HSD_LObjSetFlags(lobj, 0x40);
            HSD_LObjSetAttnK(lobj, desc->u.attn->k0, desc->u.attn->k1, desc->u.attn->k2);
        } else {
            HSD_LObjSetDistAttn(lobj, desc->u.point->ref_dist, desc->u.point->ref_br, desc->u.point->dist_func);
        }
        break;
    case 3:
        HSD_LObjSetPositionWObj(lobj, HSD_WObjLoadDesc(desc->position));
        HSD_LObjSetInterestWObj(lobj, HSD_WObjLoadDesc(desc->interest));
        if (desc->attnflags != 0) {
            HSD_LObjSetFlags(lobj, 0x40);
            HSD_LObjSetAttn(lobj, desc->u.attn->a0, desc->u.attn->a1, desc->u.attn->a2, desc->u.attn->k0, desc->u.attn->k1, desc->u.attn->k2);
        } else {
            HSD_LObjSetDistAttn(lobj, desc->u.spot->ref_dist, desc->u.spot->ref_br, desc->u.spot->dist_func);
            HSD_LObjSetSpot(lobj, desc->u.spot->cutoff, desc->u.spot->spot_func);
        }
        break;
    default:
        OSReport(lbl_801A6110, desc->flags);
        HSD_Panic(&lbl_801FF0D0, 0x63F, &lbl_801FF0F0);
        break;
    }
    return 0;
}
HSD_LObj *HSD_LObjLoadDesc(HSD_LObjDesc *desc) {
    extern M2C_UNK lbl_801FF0F4;
    HSD_LObj *head;
    HSD_LObj **tail = &head;
    HSD_ClassInfo *info;
    s32 pad;

    while (desc != NULL) {
        if (desc->class_name == NULL || (info = hsdSearchClassInfo(desc->class_name)) == NULL) {
            *tail = HSD_LObjAlloc();
        } else {
            *tail = hsdNew(info);
            if (*tail == NULL) {
                __assert(&lbl_801FF0D0, 0x661, &lbl_801FF0F4);
            }
        }
        HSD_LOBJ_METHOD(*tail)->load(*tail, desc);
        desc = desc->next;
        tail = &(*tail)->next;
    }
    *tail = NULL;
    return head;
}
void HSD_LObjAddAnimAll(HSD_LObj *lobj, HSD_LightAnim *anim) {
    HSD_LObj *p;
    HSD_LightAnim *q;
    if (lobj == NULL) {
        return;
    }
    for (p = lobj, q = anim; p != NULL; p = p ? p->next : NULL, q = q ? q->next : NULL) {
        if (p != NULL && q != NULL) {
            if (p->aobj != NULL) {
                HSD_AObjRemove(p->aobj);
            }
            p->aobj = HSD_AObjLoadDesc(q->aobjdesc);
            HSD_WObjAddAnim(p != NULL ? p->position : NULL, q->position_anim);
            HSD_WObjAddAnim(p != NULL ? p->interest : NULL, q->interest_anim);
        }
    }
}
void LObjRelease(void *self) {
    HSD_LObj *lobj = self;
    s32 pad[2];

    HSD_AObjRemove(lobj->aobj);
    HSD_WObjUnref(HSD_LObjGetPositionWObj(lobj));
    HSD_WObjUnref(HSD_LObjGetInterestWObj(lobj));
    HSD_PARENT_INFO(&hsdLObj)->release(self);
}
void LObjAmnesia(HSD_ClassInfo *info) {
    if (info == lobjDefaultClass) {
        lobjDefaultClass = NULL;
    }
    if (info == HSD_CLASS_INFO(&hsdLObj)) {
        lobjCurrentList = NULL;
    }
    HSD_PARENT_INFO(&hsdLObj)->amnesia(info);
}
void LObjInfoInit(void) {
    hsdInitClassInfo(&hsdLObj, &hsdObj, (char *) &hsdLObj + 0x13C, (char *) &hsdLObj + 0x154, sizeof(HSD_LObjInfo), sizeof(HSD_LObj));
    HSD_CLASS_INFO(&hsdLObj)->release = LObjRelease;
    HSD_CLASS_INFO(&hsdLObj)->amnesia = LObjAmnesia;
    hsdLObj.load = LObjLoad;
    hsdLObj.update = LObjUpdateFunc;
}
