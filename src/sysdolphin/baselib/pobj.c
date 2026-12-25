/* 0x8014683C-0x80149B84. File name from an assert. */
#include "common.h"
#include "sysdolphin/baselib/aobj.h"
#include "sysdolphin/baselib/class.h"
#include "sysdolphin/baselib/debug.h"
#include "sysdolphin/baselib/displayfunc.h"
#include "sysdolphin/baselib/fobj.h"
#include "sysdolphin/baselib/id.h"
#include "sysdolphin/baselib/initialize.h"
#include "sysdolphin/baselib/jobj.h"
#include "sysdolphin/baselib/list.h"
#include "sysdolphin/baselib/memory.h"
#include "sysdolphin/baselib/mtx.h"
#include "sysdolphin/baselib/objalloc.h"
#include "sysdolphin/baselib/perf.h"
#include "sysdolphin/baselib/pobj.h"
#include "sysdolphin/baselib/spline.h"
#include "sysdolphin/baselib/state.h"
#include "sysdolphin/baselib/tobj.h"
#include "sysdolphin/baselib/util.h"
#include "dolphin/gx.h"
#include "dolphin/gx/GXVert.h"
#include "dolphin/mtx.h"
#include "dolphin/os.h"
#include "string.h"

extern char hsdPObj[];
extern f32 *pobjShapeNormals;
extern f32 *pobjShapePositions;
extern HSD_ClassInfo *pobjDefaultClass;
extern HSD_VtxDescList *pobjArrayDesc;
extern HSD_VtxDescList *pobjVtxDesc;
extern s32 lbl_801FF120;
extern s32 lbl_801FF128;
extern u8 lbl_801FF130;
extern u8 lbl_801FF138;
extern s32 perfStat[];
extern u32 pobjShapeNormalsMax;
extern u32 pobjShapePositionsMax;

void HSD_PObjAddAnimAll(HSD_PObj *pobj, HSD_ShapeAnim *shapeanim) {
    HSD_PObj *p;
    HSD_ShapeAnim *sa;
    if (pobj == NULL || shapeanim == NULL) {
        return;
    }
    for (p = pobj, sa = shapeanim; p != NULL; p = p->next, sa = (sa != NULL) ? sa->next : NULL) {
        if (p != NULL) {
            if (p->aobj != NULL) {
                HSD_AObjRemove(p->aobj);
            }
            p->aobj = HSD_AObjLoadDesc(sa->aobjdesc);
        }
    }
}

void HSD_PObjReqAnimAllByFlags(HSD_PObj *pobj, u32 flags, f32 frame) {
    HSD_PObj *p;
    if (pobj != NULL) {
        for (p = pobj; p != NULL; p = p->next) {
            if (p != NULL && (flags & 8) != 0) {
                HSD_AObjReqAnim(p->aobj, frame);
            }
        }
    }
}

void PObjUpdateFunc(void *obj, s32 type, f32 *val) {
    HSD_PObj *pobj = obj;
    if (pobj != NULL && (pobj->flags & 0x3000) == 0x1000) {
        HSD_ShapeSet *shape_set = pobj->u.shape_set;
        if (shape_set->flags & 2) {
            shape_set->blend.bp[type - 2] = *val;
        } else {
            shape_set->blend.bl = *val;
        }
    }
}

void HSD_PObjAnimAll(HSD_PObj *pobj) {
    HSD_PObj *p;

    if (pobj != NULL) {
        for (p = pobj; p != NULL; p = p->next) {
            if (p != NULL) {
                HSD_AObjInterpretAnim(p->aobj, p, HSD_POBJ_METHOD(p)->update);
            }
        }
    }
}

HSD_SList *loadEnvelopeDesc(HSD_EnvelopeDesc **edesc_p) {
    extern char lbl_801A6314[];
    HSD_Envelope *env;
    HSD_SList *list = NULL;
    HSD_SList **list_p = &list;
    HSD_Envelope *env_list;
    HSD_Envelope **env_p;
    HSD_EnvelopeDesc *edesc;
    f32 pad[2];
    if (edesc_p == NULL) {
        return NULL;
    }
    for (; *edesc_p != NULL; edesc_p++) {
        env_list = NULL;
        env_p = &env_list;
        edesc = *edesc_p;
        for (; edesc->joint != NULL; edesc++) {
            env = hsdAllocMemPiece(sizeof(HSD_Envelope));
            if (env == NULL) {
                __assert(&lbl_801FF120, 0x1A9, lbl_801A6314);
            }
            memset(env, 0, sizeof(HSD_Envelope));
            *env_p = env;
            (*env_p)->weight = edesc->weight;
            env_p = &(*env_p)->next;
        }
        *list_p = HSD_SListAlloc();
        (*list_p)->data = env_list;
        list_p = &(*list_p)->next;
    }
    return list;
}

HSD_ShapeSet *loadShapeSetDesc(HSD_ShapeSetDesc *desc) {
    extern char lbl_801A6320[];
    HSD_ShapeSet *shape_set;
    int i;
    shape_set = hsdAllocMemPiece(sizeof(HSD_ShapeSet));
    if (shape_set == NULL) {
        __assert(&lbl_801FF120, 0x1E2, lbl_801A6320);
    }
    memset(shape_set, 0, sizeof(HSD_ShapeSet));
    shape_set->flags = desc->flags;
    shape_set->nb_shape = desc->nb_shape;
    shape_set->nb_vertex_index = desc->nb_vertex_index;
    shape_set->vertex_desc = desc->vertex_desc;
    shape_set->vertex_idx_list = desc->vertex_idx_list;
    shape_set->nb_normal_index = desc->nb_normal_index;
    shape_set->normal_desc = desc->normal_desc;
    shape_set->normal_idx_list = desc->normal_idx_list;
    if (shape_set->flags & 2) {
        shape_set->blend.bp = (f32 *) HSD_MemAlloc(shape_set->nb_shape * sizeof(f32));
        for (i = 0; i < shape_set->nb_shape; i++) {
            shape_set->blend.bp[i] = 0.0f;
        }
    } else {
        shape_set->blend.bl = 0.0f;
    }
    return shape_set;
}

s32 PObjLoad(HSD_PObj *pobj, HSD_PObjDesc *desc) {
    extern char lbl_801A632C[];
    pobj->next = HSD_PObjLoadDesc(desc->next);
    pobj->verts = desc->verts;
    pobj->flags = desc->flags;
    pobj->n_display = desc->n_display;
    pobj->display = desc->display;
    switch (pobj->flags & 0x3000) {
    case 0:
        break;
    case 0x1000:
        pobj->u.shape_set = loadShapeSetDesc(desc->u.shape_set);
        break;
    case 0x2000:
        pobj->u.envelope_list = loadEnvelopeDesc(desc->u.envelope_p);
        break;
    default:
        HSD_Panic(&lbl_801FF120, 0x22A, lbl_801A632C);
        break;
    }
    hsdInvalidateCache(1);
    return 0;
}

HSD_PObj *HSD_PObjLoadDesc(HSD_PObjDesc *desc) {
    HSD_PObj *pobj;
    HSD_ClassInfo *info;

    if (desc != NULL) {
        if (desc->class_name == NULL || (info = hsdSearchClassInfo(desc->class_name)) == NULL) {
            pobj = HSD_PObjAlloc();
        } else {
            pobj = hsdNew(info);
            if (pobj == NULL) {
                __assert(&lbl_801FF120, 0x247, &lbl_801FF128);
            }
        }
        HSD_POBJ_METHOD(pobj)->load(pobj, desc);
        return pobj;
    }
    return NULL;
}

void HSD_PObjRemoveAll(HSD_PObj *pobj) {
    HSD_PObj *next;
    while (pobj != NULL) {
        next = pobj->next;
        hsdDelete(pobj);
        pobj = next;
    }
}

HSD_PObj *HSD_PObjAlloc(void) {
    HSD_PObj *pobj = hsdNew(pobjDefaultClass != NULL ? pobjDefaultClass : HSD_CLASS_INFO(hsdPObj));
    if (pobj == NULL) {
        __assert(&lbl_801FF120, 0x2A9, &lbl_801FF128);
    }
    return pobj;
}

static inline void iref_INC(void *o, char *strings) {
    HSD_OBJ(o)->ref_count_individual++;
    if (HSD_OBJ(o)->ref_count_individual == 0) {
        __assert(strings + 0xAC, 0x9E, strings + 0xB8);
    }
}

void resolveEnvelope(HSD_SList *list, HSD_EnvelopeDesc **edesc_p) {
    char *strings = hsdPObj;
    HSD_Envelope *env;
    HSD_EnvelopeDesc *edesc;

    if (list == NULL || edesc_p == NULL) {
        return;
    }
    for (; list != NULL && *edesc_p != NULL; list = list->next, edesc_p++) {
        for (env = list->data, edesc = *edesc_p; env != NULL && edesc->joint != NULL; env = env->next, edesc++) {
            HSD_JObjUnrefThis(env->jobj);
            env->jobj = HSD_IDGetDataFromTable(NULL, (u32) edesc->joint, NULL);
            if (env->jobj == NULL) {
                __assert(&lbl_801FF120, 0x2CA, strings + 0xA0);
            }
            if (env->jobj != NULL) {
                iref_INC(env->jobj, strings);
            }
        }
    }
}

void HSD_PObjResolveRefsAll(HSD_PObj *pobj, HSD_PObjDesc *desc) {
    /* keeps the function from being inlined */
    extern void resolveEnvelope(HSD_SList *list, HSD_EnvelopeDesc **edesc_p);
    char *strings = hsdPObj;
    while (pobj != NULL && desc != NULL) {
        if (pobj != NULL && desc != NULL) {
            switch (pobj->flags & 0x3000) {
            case 0x2000:
                resolveEnvelope(pobj->u.envelope_list, desc->u.envelope_p);
                break;
            case 0:
                HSD_JObjUnrefThis(pobj->u.jobj);
                pobj->u.jobj = NULL;
                if (desc->u.joint != NULL) {
                    pobj->u.jobj = HSD_IDGetDataFromTable(NULL, (u32) desc->u.joint, NULL);
                    if (pobj->u.jobj == NULL) {
                        __assert(&lbl_801FF120, 0x2E5, strings + 0xE0);
                    }
                    if (pobj->u.jobj != NULL) {
                        iref_INC(pobj->u.jobj, strings);
                    }
                }
                break;
            }
        }
        pobj = pobj->next;
        desc = desc->next;
    }
}

void pobjCountPolygons(HSD_PObj *pobj, s32 *vertices, s32 *polygons) {
    s32 nb_vertices = 0;
    s32 nb_polygons = 0;
    s32 vtx_size;
    s32 comp_size;
    s32 attr;
    for (; pobj != NULL; pobj = pobj->next) {
        HSD_VtxDescList *desc = pobj->verts;
        u8 *dl;
        s32 i;
        s32 size;
        vtx_size = 0;
        for (; (attr = desc->attr) != 0xFF; desc++) {
            switch (desc->attr_type) {
            case 2:
                vtx_size += 1;
                break;
            case 3:
                vtx_size += 2;
                break;
            case 1:
                if ((u32)(attr - 0xB) <= 1) {
                    switch (desc->comp_type) {
                    case 0:
                    case 3:
                        comp_size = 2;
                        break;
                    case 1:
                    case 4:
                        comp_size = 3;
                        break;
                    case 2:
                    case 5:
                        comp_size = 4;
                        break;
                    }
                } else {
                    switch (desc->comp_type) {
                    case 0:
                    case 1:
                        comp_size = 1;
                        break;
                    case 2:
                    case 3:
                        comp_size = 2;
                        break;
                    case 4:
                        comp_size = 4;
                        break;
                    default:
                        goto next;
                    }
                }
                switch (attr) {
                case 0:
                    vtx_size += 1;
                    break;
                case 9:
                    if (desc->comp_cnt == 0) {
                        vtx_size += comp_size * 2;
                    } else {
                        vtx_size += comp_size * 3;
                    }
                    break;
                case 10:
                    if (desc->comp_cnt == 0) {
                        vtx_size += comp_size * 3;
                    }
                    break;
                case 11:
                case 12:
                    vtx_size += comp_size;
                    break;
                case 13:
                case 14:
                case 15:
                case 16:
                case 17:
                case 18:
                case 19:
                case 20:
                    if (desc->comp_cnt == 0) {
                        vtx_size += comp_size;
                    } else {
                        vtx_size += comp_size * 2;
                    }
                    break;
                default:
                    goto next;
                }
                break;
            }
        }
        dl = pobj->display;
        size = pobj->n_display << 5;
        if (dl != NULL) {
            i = 0;
            while (i < size) {
                u8 b = dl[i];
                s32 op;
                i++;
                op = b & 0xF8;
                if (op != 0) {
                    u32 len = (dl[i] << 8) + dl[i + 1];
                    nb_vertices += len;
                    i += len * vtx_size + 2;
                    switch (op) {
                    case 0x90:
                        nb_polygons += len / 3;
                        break;
                    case 0x98:
                    case 0xA0:
                        nb_polygons += len - 2;
                        break;
                    case 0x80:
                        nb_polygons += len >> 1;
                        break;
                    }
                }
            }
        }
    next:;
    }
    if (vertices != NULL) {
        *vertices = nb_vertices;
    }
    if (polygons != NULL) {
        *polygons = nb_polygons;
    }
}

void HSD_ClearVtxDesc(void) {
    GXClearVtxDesc();
    pobjArrayDesc = NULL;
    pobjVtxDesc = NULL;
}

void setupArrayDesc(HSD_VtxDescList *desc_list) {
    HSD_VtxDescList *desc;
    if (pobjArrayDesc != desc_list) {
        desc = desc_list;
        while (desc->attr != GX_VA_NULL) {
            if (desc->attr_type != GX_DIRECT) {
                GXSetArray(desc->attr, desc->vertex, desc->stride);
            }
            desc++;
        }
        pobjArrayDesc = desc_list;
    }
}

void setupVtxDesc(HSD_PObj *pobj) {
    HSD_VtxDescList *desc;
    if (pobjVtxDesc != pobj->verts) {
        GXClearVtxDesc();
        desc = pobj->verts;
        while (desc->attr != GX_VA_NULL) {
            GXSetVtxDesc(desc->attr, desc->attr_type);
            if (desc->attr >= GX_VA_POS || desc->attr < GX_VA_PNMTXIDX) {
                GXSetVtxAttrFmt(GX_VTXFMT0, desc->attr, desc->comp_cnt, desc->comp_type, desc->frac);
            }
            desc++;
        }
        pobjVtxDesc = pobj->verts;
    }
}

void setupShapeAnimArrayDesc(HSD_VtxDescList *desc) {
    while (desc->attr != GX_VA_NULL) {
        if (desc->attr_type != GX_DIRECT && desc->attr != GX_VA_NBT && (desc->attr >= GX_VA_NBT || desc->attr >= GX_VA_CLR0 || desc->attr < GX_VA_POS)) {
            GXSetArray(desc->attr, desc->vertex, desc->stride);
        }
        desc++;
    }
    pobjArrayDesc = NULL;
}

void setupShapeAnimVtxDesc(HSD_PObj *pobj) {
    HSD_VtxDescList *desc;
    GXClearVtxDesc();
    desc = pobj->verts;
    while (desc->attr != GX_VA_NULL) {
        switch (desc->attr) {
        case 9:
        case 10:
        case 0x19:
            GXSetVtxDesc(desc->attr, GX_DIRECT);
            GXSetVtxAttrFmt(GX_VTXFMT0, desc->attr, desc->comp_cnt, GX_F32, 0);
            break;
        case 0: case 1: case 2: case 3: case 4: case 5: case 6: case 7: case 8:
            GXSetVtxDesc(desc->attr, desc->attr_type);
            break;
        default:
            GXSetVtxDesc(desc->attr, desc->attr_type);
            GXSetVtxAttrFmt(GX_VTXFMT0, desc->attr, desc->comp_cnt, desc->comp_type, desc->frac);
            break;
        }
        desc++;
    }
    pobjVtxDesc = NULL;
}

void get_shape_vertex_xyz(HSD_ShapeSet *shape_set, int shape_id, int arrayidx, f32 *out) {
    extern u8 lbl_801A63B8[];
    extern u8 lbl_801A63E8[];
    HSD_VtxDescList *desc = shape_set->vertex_desc;
    u8 *idx_list = shape_set->vertex_idx_list[shape_id];
    u32 idx;
    HSD_VtxDescList *fmt;
    s32 type;
    u8 *src;
    s32 scale;
    int pad[4];

    if (desc->attr_type == 3) {
        idx = (idx_list[arrayidx * 2] << 8) + idx_list[arrayidx * 2 + 1];
    } else {
        idx = idx_list[arrayidx];
    }
    if (desc->comp_cnt != 1) {
        __assert(&lbl_801FF120, 0x438, lbl_801A63B8);
    }
    fmt = shape_set->vertex_desc;
    src = (u8 *) fmt->vertex + idx * fmt->stride;
    type = fmt->comp_type;
    if (type == 4) {
        memcpy(out, src, 0xC);
        return;
    }
    scale = 1 << fmt->frac;
    switch (type) {
    case 0:
        out[0] = (f32)src[0] / (f32)scale;
        out[1] = (f32)src[1] / (f32)scale;
        out[2] = (f32)src[2] / (f32)scale;
        break;
    case 1:
        out[0] = (f32)((s8 *)src)[0] / (f32)scale;
        out[1] = (f32)((s8 *)src)[1] / (f32)scale;
        out[2] = (f32)((s8 *)src)[2] / (f32)scale;
        break;
    case 2:
        out[0] = (f32)((u16 *)src)[0] / (f32)scale;
        out[1] = (f32)((u16 *)src)[1] / (f32)scale;
        out[2] = (f32)((u16 *)src)[2] / (f32)scale;
        break;
    case 3:
        out[0] = (f32)((s16 *)src)[0] / (f32)scale;
        out[1] = (f32)((s16 *)src)[1] / (f32)scale;
        out[2] = (f32)((s16 *)src)[2] / (f32)scale;
        break;
    default:
        HSD_Panic(&lbl_801FF120, 0x463, lbl_801A63E8);
        break;
    }
}

void get_shape_normal_xyz(HSD_ShapeSet *shape_set, int shape_id, int arrayidx, f32 *out) {
    extern char lbl_801A6404[];
    extern char lbl_801A6434[];
    HSD_VtxDescList *desc = shape_set->normal_desc;
    u8 *idx_list = shape_set->normal_idx_list[shape_id];
    u32 idx;
    u8 *src;
    int scale;
    int pad[4];
    if (desc->attr_type == 3) {
        idx = (idx_list[arrayidx * 2] << 8) + idx_list[arrayidx * 2 + 1];
    } else {
        idx = idx_list[arrayidx];
    }
    if (desc->comp_cnt != 0) {
        __assert(&lbl_801FF120, 0x477, lbl_801A6404);
    }
    src = (u8 *) shape_set->normal_desc->vertex + idx * shape_set->normal_desc->stride;
    if (shape_set->normal_desc->comp_type == 4) {
        memcpy(out, src, 12);
        return;
    }
    scale = 1 << shape_set->normal_desc->frac;
    switch (shape_set->normal_desc->comp_type) {
    case 0:
        out[0] = (f32)src[0] / (f32)scale;
        out[1] = (f32)src[1] / (f32)scale;
        out[2] = (f32)src[2] / (f32)scale;
        break;
    case 1:
        out[0] = (f32)((s8 *)src)[0] / (f32)scale;
        out[1] = (f32)((s8 *)src)[1] / (f32)scale;
        out[2] = (f32)((s8 *)src)[2] / (f32)scale;
        break;
    case 2:
        out[0] = (f32)((u16 *)src)[0] / (f32)scale;
        out[1] = (f32)((u16 *)src)[1] / (f32)scale;
        out[2] = (f32)((u16 *)src)[2] / (f32)scale;
        break;
    case 3:
        out[0] = (f32)((s16 *)src)[0] / (f32)scale;
        out[1] = (f32)((s16 *)src)[1] / (f32)scale;
        out[2] = (f32)((s16 *)src)[2] / (f32)scale;
        break;
    default:
        HSD_Panic(&lbl_801FF120, 0x4A2, lbl_801A6434);
        break;
    }
}

void get_shape_nbt_xyz(HSD_ShapeSet *shape_set, int shape_id, int arrayidx, f32 *out) {
    char *strings = hsdPObj;
    u8 *idx_list = shape_set->normal_idx_list[shape_id];
    HSD_VtxDescList *desc;
    s32 type;
    u32 idx;
    u8 *src;
    s32 scale;
    int i;

    if (shape_set->normal_desc->attr != 0x19) {
        __assert(&lbl_801FF120, 0x4AF, strings + 0x184);
    }
    if (shape_set->normal_desc->attr_type == 3) {
        idx = (idx_list[arrayidx * 2] << 8) + idx_list[arrayidx * 2 + 1];
    } else {
        idx = idx_list[arrayidx];
    }
    if (shape_set->normal_desc->comp_cnt != 0) {
        __assert(&lbl_801FF120, 0x4B8, strings + 0x13C);
    }
    desc = shape_set->normal_desc;
    src = (u8 *) desc->vertex + idx * desc->stride;
    type = desc->comp_type;
    if (type == 4) {
        memcpy(out, src, 0x24);
        return;
    }
    scale = 1 << desc->frac;
    switch (type) {
    case 0:
        for (i = 0; i < 9; i++) {
            out[i] = (f32)((u8 *)src)[i] / (f32)scale;
        }
        break;
    case 1:
        for (i = 0; i < 9; i++) {
            out[i] = (f32)((s8 *)src)[i] / (f32)scale;
        }
        break;
    case 2:
        for (i = 0; i < 9; i++) {
            out[i] = (f32)((u16 *)src)[i] / (f32)scale;
        }
        break;
    case 3:
        for (i = 0; i < 9; i++) {
            out[i] = (f32)((s16 *)src)[i] / (f32)scale;
        }
        break;
    default:
        HSD_Panic(&lbl_801FF120, 0x4D7, strings + 0x16C);
        break;
    }
}

void interpretShapeAnimDisplayList(HSD_PObj *pobj, f32 *pos, f32 *nrm) {
    int k;
    u8 *p;
    int limit;
    int total;
    int n;
    int off;
    int j;

    total = 0;
    limit = pobj->n_display << 5;
    p = pobj->display;
    while (total + 3 < limit) {
        u8 cmd = p[0];
        n = (p[1] << 8) | p[2];
        off = 3;
        if ((cmd & 0xF8) == 0) {
            break;
        }
        GXBegin(cmd & 0xF8, cmd & 7, n);
        for (j = 0; j < n; j++) {
            for (k = 0;; k++) {
                HSD_VtxDescList *desc = &pobj->verts[k];
                u32 idx;
                if (desc->attr == 0xFF) {
                    break;
                }
                idx = p[off++];
                switch (desc->attr) {
                case 0: case 1: case 2: case 3: case 4: case 5: case 6: case 7: case 8:
                    GXMatrixIndex1u8(idx);
                    break;
                case 9: {
                    f32 *v;
                    if (desc->attr_type == 3) {
                        idx = (idx << 8) | p[off++];
                    }
                    v = pos + (u16)idx * 3;
                    GXPosition3f32(v[0], v[1], v[2]);
                    break;
                }
                case 10: {
                    f32 *v;
                    if (desc->attr_type == 3) {
                        idx = (idx << 8) | p[off++];
                    }
                    v = nrm + (u16)idx * 3;
                    GXNormal3f32(v[0], v[1], v[2]);
                    break;
                }
                case 25: {
                    f32 *v;
                    if (desc->attr_type == 3) {
                        idx = (idx << 8) | p[off++];
                    }
                    v = nrm + (u16)(idx * 3) * 3;
                    GXNormal3f32(v[0], v[1], v[2]);
                    GXNormal3f32(v[3], v[4], v[5]);
                    GXNormal3f32(v[6], v[7], v[8]);
                    break;
                }
                case 13: case 14: case 15: case 16: case 17: case 18: case 19: case 20:
                    if (desc->attr_type == 3) {
                        GXTexCoord1x16((idx << 8) | p[off++]);
                    } else {
                        GXTexCoord1x8(idx);
                    }
                    break;
                case 11: case 12:
                    if (desc->attr_type == 3) {
                        GXColor1x16((idx << 8) | p[off++]);
                    } else if (desc->attr_type == 2) {
                        GXColor1x8(idx);
                    } else {
                        switch (desc->comp_type) {
                        case 0: case 3:
                            GXColor1u16((idx << 8) | p[off++]);
                            break;
                        case 1: case 4:
                            GXColor3u8(idx, p[off], p[off + 1]);
                            off += 2;
                            break;
                        case 2: case 5:
                            GXColor4u8(idx, p[off], p[off + 1], p[off + 2]);
                            off += 3;
                            break;
                        }
                    }
                    break;
                default:
                    if (desc->attr_type == 3) {
                        off++;
                    }
                    OSReport("attr(%d) is not supported by sysdolphin\n", desc->attr);
                    break;
                }
            }
        }
        total += off;
        p += off;
    }
}

void drawShapeAnim(HSD_PObj *pobj) {
    HSD_ShapeSet *shape_set = pobj->u.shape_set;
    int i;
    int j;
    int k;
    int mode;
    char *strings = hsdPObj;
#define IPOS(x) ((int)(x) < 0 ? 0 : (int)(x))
#define FPOS(x) (0.0 > (x) ? 0.0 : (x))
#define FCLAMP(x) (FPOS(x) < 1.0 ? FPOS(x) : 1.0)
#define IMIN(a, b) ((a) < (b) ? (a) : (b))

    if (pobjShapePositionsMax == 0) {
        pobjShapePositionsMax = 0x7D0;
        pobjShapePositions = (f32 *)HSD_MemAlloc(pobjShapePositionsMax * 0xC);
    }
    if (pobjShapePositionsMax < (u32)shape_set->nb_vertex_index) {
        __assert(&lbl_801FF120, 0x569, strings + 0x244);
    }
    if (shape_set->normal_desc != NULL && pobjShapeNormalsMax == 0) {
        pobjShapeNormalsMax = 0x7D0;
        pobjShapeNormals = (f32 *)HSD_MemAlloc(pobjShapeNormalsMax * 0xC);
    }
    if (shape_set->normal_desc != NULL) {
        if (shape_set->normal_desc->attr == GX_VA_NRM) {
            if (pobjShapeNormalsMax < (u32)shape_set->nb_normal_index) {
                __assert(&lbl_801FF120, 0x572, strings + 0x278);
            }
            mode = 0;
        } else {
            if (pobjShapeNormalsMax < (u32)(shape_set->nb_normal_index * 3)) {
                __assert(&lbl_801FF120, 0x575, strings + 0x2AC);
            }
            mode = 1;
        }
    }
    if (shape_set->flags & 1) {
        f32 fr;
        i = IMIN(IPOS(shape_set->blend.bl), shape_set->nb_shape - 1);
        fr = FCLAMP(shape_set->blend.bl - (f32)i);
        for (k = 0; k < shape_set->nb_vertex_index; k++) {
            f32 p[3], q[3];
            get_shape_vertex_xyz(shape_set, i, k, p);
            get_shape_vertex_xyz(shape_set, IMIN(i + 1, shape_set->nb_shape - 1), k, q);
            (pobjShapePositions + k * 3)[0] = fr * (q[0] - p[0]) + p[0];
            (pobjShapePositions + k * 3)[1] = fr * (q[1] - p[1]) + p[1];
            (pobjShapePositions + k * 3)[2] = fr * (q[2] - p[2]) + p[2];
        }
        if (shape_set->nb_normal_index != 0) {
            if (mode != 0) {
                for (k = 0; k < shape_set->nb_normal_index; k++) {
                    f32 a[9], b[9];
                    int row = k * 9;
                    int m;
                    get_shape_nbt_xyz(shape_set, i, k, a);
                    get_shape_nbt_xyz(shape_set, IMIN(i + 1, shape_set->nb_shape - 1), k, b);
                    for (m = 0; m < 9; m++) {
                        (pobjShapeNormals + row)[m] = fr * (b[m] - a[m]) + a[m];
                    }
                }
            } else {
                for (k = 0; k < shape_set->nb_normal_index; k++) {
                    f32 p[3], q[3];
                    get_shape_normal_xyz(shape_set, i, k, p);
                    get_shape_normal_xyz(shape_set, IMIN(i + 1, shape_set->nb_shape - 1), k, q);
                    (pobjShapeNormals + k * 3)[0] = fr * (q[0] - p[0]) + p[0];
                    (pobjShapeNormals + k * 3)[1] = fr * (q[1] - p[1]) + p[1];
                    (pobjShapeNormals + k * 3)[2] = fr * (q[2] - p[2]) + p[2];
                }
            }
        }
    } else {
        f32 *wt = shape_set->blend.bp;
        for (i = 0; i < shape_set->nb_vertex_index; i++) {
            get_shape_vertex_xyz(shape_set, 0, i, pobjShapePositions + i * 3);
            for (j = 0; j < shape_set->nb_shape; j++) {
                f32 p[3];
                f32 w = FPOS(wt[j]);
                get_shape_vertex_xyz(shape_set, j + 1, i, p);
                (pobjShapePositions + i * 3)[0] += p[0] * w;
                (pobjShapePositions + i * 3)[1] += p[1] * w;
                (pobjShapePositions + i * 3)[2] += p[2] * w;
            }
        }
        if (shape_set->nb_normal_index != 0) {
            if (mode != 0) {
                for (i = 0; i < shape_set->nb_normal_index; i++) {
                    int row = i * 9;
                    get_shape_nbt_xyz(shape_set, 0, i, pobjShapeNormals + row);
                    for (j = 0; j < shape_set->nb_shape; j++) {
                        f32 a[9];
                        int m;
                        f32 w = FPOS(wt[j]);
                        get_shape_nbt_xyz(shape_set, j + 1, i, a);
                        for (m = 0; m < 9; m++) {
                            (pobjShapeNormals + row)[m] += w * a[m];
                        }
                    }
                }
            } else {
                for (i = 0; i < shape_set->nb_normal_index; i++) {
                    get_shape_normal_xyz(shape_set, 0, i, pobjShapeNormals + i * 3);
                    for (j = 0; j < shape_set->nb_shape; j++) {
                        f32 p[3];
                        f32 w = FPOS(wt[j]);
                        get_shape_normal_xyz(shape_set, j + 1, i, p);
                        (pobjShapeNormals + i * 3)[0] += p[0] * w;
                        (pobjShapeNormals + i * 3)[1] += p[1] * w;
                        (pobjShapeNormals + i * 3)[2] += p[2] * w;
                    }
                }
            }
        }
    }
    interpretShapeAnimDisplayList(pobj, pobjShapePositions, pobjShapeNormals);
}

typedef struct MtxMark {
    void *obj;
    u32 mark;
} MtxMark;

static MtxMark mtx_mark[2]; /* lbl_801F9A28 */

static inline void HSD_PObjSetMtxMark(int idx, void *obj, u32 mark) {
    mtx_mark[idx].obj = obj;
    mtx_mark[idx].mark = mark;
}

static inline void HSD_PObjGetMtxMark(int idx, void **obj, u32 *mark) {
    *obj = mtx_mark[idx].obj;
    *mark = mtx_mark[idx].mark;
}

void HSD_PObjClearMtxMark(void *obj, u32 mark) {
    HSD_PObjSetMtxMark(0, obj, mark);
    HSD_PObjSetMtxMark(1, obj, mark);
}

static inline BOOL HasTObjOfType(u32 type) {
    return _HSD_TObjGetCurrentByType(NULL, type) != NULL;
}

static inline s32 GetSetupFlags(HSD_JObj *jobj) {
    s32 flags = 0;
    if (jobj->flags & 0x80) flags |= 1;
    if (HasTObjOfType(1)) flags |= 3;
    if (HasTObjOfType(2)) flags |= 5;
    return flags;
}

void SetupRigidModelMtx(HSD_PObj *pobj, Mtx vmtx, Mtx pmtx) {
    Mtx nmtx;
    s32 flags;
    void *obj;
    u32 mark;
    HSD_JObj *jobj = HSD_JObjGetCurrent();
    HSD_PObjGetMtxMark(0, &obj, &mark);
    if (obj != jobj || mark != 1) {
        GXSetCurrentMtx(0);
        GXLoadPosMtxImm(pmtx, 0);
        perfStat[3]++;
        flags = GetSetupFlags(jobj);
        if (flags & 1) {
            HSD_MtxInverseTranspose(pmtx, nmtx);
            if (jobj->flags & 0x80) {
                GXLoadNrmMtxImm(nmtx, 0);
                perfStat[3]++;
            }
            if (flags & 6) {
                GXLoadTexMtxImm(nmtx, 0x1E, 0);
                perfStat[3]++;
            }
        }
    }
}

static inline BOOL HSD_JObjMtxIsDirty(HSD_JObj *jobj) {
    if (jobj == NULL) {
        __assert(&lbl_801FF130, 0x232, &lbl_801FF138);
    }
    return !(jobj->flags & 0x800000) && (jobj->flags & 0x40);
}

static inline void HSD_JObjSetupMatrix(HSD_JObj *jobj) {
    if (jobj != NULL) {
        BOOL dirty = HSD_JObjMtxIsDirty(jobj);
        if (dirty) {
            HSD_JObjSetupMatrixSub(jobj);
        }
    }
}

void SetupSharedVtxModelMtx(HSD_PObj *pobj, Mtx vmtx, Mtx pmtx) {
    Mtx nmtx;
    Mtx shared_nmtx;
    Mtx shared_mtx;
    void *obj;
    u32 mark;
    s32 flags = 0;
    HSD_JObj *jobj = HSD_JObjGetCurrent();
    HSD_PObjGetMtxMark(0, &obj, &mark);
    if (obj != jobj && mark != 1) {
        flags |= 1;
    }
    HSD_PObjGetMtxMark(1, &obj, &mark);
    if (obj != pobj->u.jobj && mark != 1) {
        flags |= 2;
    }
    if (flags != 0) {
        flags |= GetSetupFlags(jobj);
        if ((flags | 1) != 0) {
            GXSetCurrentMtx(0);
            GXLoadPosMtxImm(pmtx, 0);
            perfStat[3] = perfStat[3] + 1;
            if (flags & 1) {
                HSD_MtxInverseTranspose(pmtx, nmtx);
                if (jobj->flags & 0x80) {
                    GXLoadNrmMtxImm(nmtx, 0);
                    perfStat[3] = perfStat[3] + 1;
                }
                if (flags & 6) {
                    GXLoadTexMtxImm(nmtx, 0x1E, 0);
                    perfStat[3] = perfStat[3] + 1;
                }
            }
        }
        if ((flags | 2) != 0) {
            HSD_JObjSetupMatrix(pobj->u.jobj);
            PSMTXConcat(vmtx, pobj->u.jobj->mtx, shared_mtx);
            GXLoadPosMtxImm(shared_mtx, 3);
            perfStat[3] = perfStat[3] + 1;
            if (flags & 1) {
                HSD_MtxInverseTranspose(shared_mtx, shared_nmtx);
                if (jobj->flags & 0x80) {
                    GXLoadNrmMtxImm(shared_nmtx, 3);
                    perfStat[3] = perfStat[3] + 1;
                }
                if (flags & 6) {
                    GXLoadTexMtxImm(shared_nmtx, 0x21, 0);
                    perfStat[3] = perfStat[3] + 1;
                }
            }
        }
    }
}

static inline void HSD_PerfCountMtxLoad(int count) {
    perfStat[3] += count;
}

static inline void LoadPosMtx(Mtx mtx, s32 id) {
    GXLoadPosMtxImm(mtx, id);
    HSD_PerfCountMtxLoad(1);
}

static inline void LoadNrmMtx(Mtx mtx, s32 id) {
    GXLoadNrmMtxImm(mtx, id);
    HSD_PerfCountMtxLoad(1);
}

static inline void LoadTexMtx(Mtx mtx, s32 id, s32 type) {
    GXLoadTexMtxImm(mtx, id, type);
    HSD_PerfCountMtxLoad(1);
}

void SetupEnvelopeModelMtx(HSD_PObj *pobj, Mtx vmtx) {
    extern u8 lbl_801FF140;
    char *strings = hsdPObj;
    HSD_JObj *jobj;
    HSD_SList *list;
    Mtx node_mtx;
    Mtx mtx;
    Mtx tmp;
    int i;
    MtxPtr right;
    s32 flags;

    jobj = HSD_JObjGetCurrent();
    HSD_PObjClearMtxMark(NULL, 2);
    flags = GetSetupFlags(jobj);
    right = _HSD_mkEnvelopeModelNodeMtx(jobj, node_mtx);
    for (i = 0, list = pobj->u.envelope_list; i < 10 && list != NULL; list = list->next, i++) {
        HSD_Envelope *env = list->data;
        s32 mtx_id = HSD_Index2PosNrmMtx(i);
        MtxPtr mtxp;
        s32 blend_num = 0;

        if (env == NULL) {
            __assert(&lbl_801FF120, 0x717, strings + 0x4C);
        }
        if (env->weight >= 1.0f) {
            HSD_JObjSetupMatrix(env->jobj);
            if (right != NULL) {
                PSMTXConcat(env->jobj->mtx, env->jobj->envelopemtx, mtx);
                mtxp = mtx;
            } else {
                mtxp = env->jobj->mtx;
            }
        } else {
            mtx[0][0] = mtx[0][1] = mtx[0][2] = mtx[0][3] =
            mtx[1][0] = mtx[1][1] = mtx[1][2] = mtx[1][3] =
            mtx[2][0] = mtx[2][1] = mtx[2][2] = mtx[2][3] = 0.0f;
            while (env != NULL) {
                HSD_JObj *jp;
                if (env->jobj == NULL) {
                    __assert(&lbl_801FF120, 0x72B, strings + 0x2E4);
                }
                jp = env->jobj;
                HSD_JObjSetupMatrix(jp);
                if (jp->mtx == NULL) {
                    __assert(&lbl_801FF120, 0x72E, &lbl_801FF140);
                }
                if (jp->envelopemtx == NULL) {
                    __assert(&lbl_801FF120, 0x72F, strings + 0x2F4);
                }
                PSMTXConcat(jp->mtx, jp->envelopemtx, tmp);
                HSD_MtxScaledAdd(tmp, mtx, mtx, env->weight);
                env = env->next;
                blend_num++;
            }
            mtxp = mtx;
        }
        HSD_PerfCountEnvelopeBlending(blend_num);
        if (right != NULL) {
            PSMTXConcat(mtxp, right, mtx);
        }
        PSMTXConcat(vmtx, mtxp, tmp);
        LoadPosMtx(tmp, mtx_id);
        if (flags & 1) {
            HSD_MtxInverseTranspose(tmp, mtx);
            if (jobj->flags & 0x80) {
                LoadNrmMtx(mtx, mtx_id);
            }
            if (flags & 6) {
                LoadTexMtx(mtx, HSD_Index2TexMtx(i), 0);
            }
        }
    }
}

void PObjSetupMtx(HSD_PObj *pobj, Mtx vmtx, Mtx pmtx, u32 rendermode) {
    /* keep the functions from being inlined */
    void SetupRigidModelMtx(HSD_PObj *pobj, Mtx vmtx, Mtx pmtx);
    void SetupSharedVtxModelMtx(HSD_PObj *pobj, Mtx vmtx, Mtx pmtx);
    void SetupEnvelopeModelMtx(HSD_PObj *pobj, Mtx vmtx);

    switch (pobj->flags & 0x3000) {
    case 0:
        if (pobj->u.jobj == NULL) {
            SetupRigidModelMtx(pobj, vmtx, pmtx);
            return;
        }
        SetupSharedVtxModelMtx(pobj, vmtx, pmtx);
        return;
    case 0x1000:
        SetupRigidModelMtx(pobj, vmtx, pmtx);
        return;
    case 0x2000:
        SetupEnvelopeModelMtx(pobj, vmtx);
        return;
    }
}

extern char lbl_801A65CC[];
#pragma push
#pragma dont_inline on
void HSD_PObjDisp(HSD_PObj *pobj, Mtx vmtx, Mtx pmtx, u32 rendermode) {
    switch (pobj->flags & 0xC000) {
    case 0:
        HSD_StateSetCullMode(0);
        break;
    case 0x4000:
        HSD_StateSetCullMode(1);
        break;
    case 0x8000:
        HSD_StateSetCullMode(2);
        break;
    case 0xC000:
        return;
    }
    HSD_POBJ_METHOD(pobj)->setup_mtx(pobj, vmtx, pmtx, rendermode);
    if ((pobj->flags & 0x3000) == 0x1000) {
        setupShapeAnimArrayDesc(pobj->verts);
        setupShapeAnimVtxDesc(pobj);
        if (pobj->u.shape_set == NULL) {
            __assert(&lbl_801FF120, 0x778, lbl_801A65CC);
        }
        drawShapeAnim(pobj);
        return;
    }
    setupArrayDesc(pobj->verts);
    setupVtxDesc(pobj);
    GXCallDisplayList(pobj->display, pobj->n_display << 5);
}
#pragma pop

static inline void freeShapeSet(HSD_ShapeSet *shape_set) {
    if (shape_set != NULL) {
        hsdFreeMemPiece(shape_set, sizeof(HSD_ShapeSet));
    }
}

static inline void freeEnvelope(HSD_Envelope *env) {
    if (env != NULL) {
        hsdFreeMemPiece(env, sizeof(HSD_Envelope));
    }
}

static inline void removeShapeSet(HSD_ShapeSet *shape_set) {
    if (shape_set != NULL) {
        if (shape_set->flags & 2) {
            HSD_Free(shape_set->blend.bp);
        }
        freeShapeSet(shape_set);
    }
}

static inline void removeEnvelopeList(HSD_SList *list) {
    HSD_Envelope *next;
    HSD_Envelope *env;

    while (list != NULL) {
        env = list->data;
        while (env != NULL) {
            next = env->next;
            HSD_JObjUnrefThis(env->jobj);
            freeEnvelope(env);
            env = next;
        }
        list = HSD_SListRemove(list);
    }
}

void PObjRelease(void *self) {
    HSD_PObj *pobj = self;

    if (pobj->aobj != NULL) {
        HSD_AObjRemove(pobj->aobj);
    }
    switch (pobj->flags & 0x3000) {
    case 0x1000:
        removeShapeSet(pobj->u.shape_set);
        break;
    case 0x2000:
        removeEnvelopeList(pobj->u.envelope_list);
        break;
    case 0:
        HSD_JObjUnrefThis(pobj->u.jobj);
        break;
    }
    HSD_PARENT_INFO(hsdPObj)->release(self);
}

void PObjAmnesia(HSD_ClassInfo *info) {
    if (info == pobjDefaultClass) {
        pobjDefaultClass = NULL;
    }
    if (info == HSD_CLASS_INFO(hsdPObj)) {
        pobjShapePositions = NULL;
        pobjShapePositionsMax = 0;
        pobjShapeNormals = NULL;
        pobjShapeNormalsMax = 0;
        pobjArrayDesc = NULL;
        pobjVtxDesc = NULL;
    }
    HSD_PARENT_INFO(hsdPObj)->amnesia(info);
}

void PObjInfoInit(void) {
    hsdInitClassInfo(hsdPObj, &hsdClass, hsdPObj + 0x318, hsdPObj + 0x330, sizeof(HSD_PObjInfo), sizeof(HSD_PObj));
    HSD_CLASS_INFO(hsdPObj)->release = PObjRelease;
    HSD_CLASS_INFO(hsdPObj)->amnesia = PObjAmnesia;
    ((HSD_PObjInfo *) hsdPObj)->disp = HSD_PObjDisp;
    ((HSD_PObjInfo *) hsdPObj)->setup_mtx = PObjSetupMtx;
    ((HSD_PObjInfo *) hsdPObj)->load = PObjLoad;
    ((HSD_PObjInfo *) hsdPObj)->update = PObjUpdateFunc;
}
