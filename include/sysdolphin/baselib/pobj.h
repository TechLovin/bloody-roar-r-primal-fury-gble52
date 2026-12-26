#ifndef SYSDOLPHIN_BASELIB_POBJ_H
#define SYSDOLPHIN_BASELIB_POBJ_H

#include "common.h"
#include "dolphin/gx.h"
#include "dolphin/mtx.h"
#include "sysdolphin/baselib/aobj.h"
#include "sysdolphin/baselib/class.h"
#include "sysdolphin/baselib/jobj.h"
#include "sysdolphin/baselib/list.h"

/* One vertex attribute; the list ends with GX_VA_NULL. */
typedef struct HSD_VtxDescList {
    /* 0x00 */ GXAttr attr;
    /* 0x04 */ GXAttrType attr_type;
    /* 0x08 */ GXCompCnt comp_cnt;
    /* 0x0C */ GXCompType comp_type;
    /* 0x10 */ u8 frac;
    /* 0x12 */ u16 stride;
    /* 0x14 */ void *vertex;
} HSD_VtxDescList;

/* Vertex positions and normals of several shapes, which are blended by one value between two neighbours
 * (flag 1) or by a weight for each. */
typedef struct HSD_ShapeSet {
    /* 0x00 */ u16 flags;
    /* 0x02 */ u16 nb_shape;
    /* 0x04 */ s32 nb_vertex_index;
    /* 0x08 */ HSD_VtxDescList *vertex_desc;
    /* 0x0C */ u8 **vertex_idx_list;
    /* 0x10 */ s32 nb_normal_index;
    /* 0x14 */ HSD_VtxDescList *normal_desc;
    /* 0x18 */ u8 **normal_idx_list;
    /* 0x1C */ union {
        f32 *bp;
        f32 bl;
    } blend;
} HSD_ShapeSet;

typedef struct HSD_ShapeSetDesc {
    /* 0x00 */ u16 flags;
    /* 0x02 */ u16 nb_shape;
    /* 0x04 */ s32 nb_vertex_index;
    /* 0x08 */ HSD_VtxDescList *vertex_desc;
    /* 0x0C */ u8 **vertex_idx_list;
    /* 0x10 */ s32 nb_normal_index;
    /* 0x14 */ HSD_VtxDescList *normal_desc;
    /* 0x18 */ u8 **normal_idx_list;
} HSD_ShapeSetDesc;

/* The joints that move a vertex, with their weights. */
typedef struct HSD_Envelope {
    /* 0x00 */ struct HSD_Envelope *next;
    /* 0x04 */ HSD_JObj *jobj;
    /* 0x08 */ f32 weight;
} HSD_Envelope;

typedef struct HSD_EnvelopeDesc {
    /* 0x00 */ HSD_Joint *joint;
    /* 0x04 */ f32 weight;
} HSD_EnvelopeDesc;

/* Polygons. The type in the flags (0x3000) tells what u holds. */
typedef struct HSD_PObj {
    /* 0x00 */ HSD_Class parent;
    /* 0x04 */ struct HSD_PObj *next;
    /* 0x08 */ HSD_VtxDescList *verts;
    /* 0x0C */ u16 flags;
    /* 0x0E */ u16 n_display;
    /* 0x10 */ u8 *display;
    /* 0x14 */ union {
        HSD_JObj *jobj;
        HSD_ShapeSet *shape_set;
        HSD_SList *envelope_list;
    } u;
    /* 0x18 */ HSD_AObj *aobj;
} HSD_PObj;

typedef struct HSD_PObjDesc {
    /* 0x00 */ char *class_name;
    /* 0x04 */ struct HSD_PObjDesc *next;
    /* 0x08 */ HSD_VtxDescList *verts;
    /* 0x0C */ u16 flags;
    /* 0x0E */ u16 n_display;
    /* 0x10 */ u8 *display;
    /* 0x14 */ union {
        HSD_Joint *joint;
        HSD_ShapeSetDesc *shape_set;
        HSD_EnvelopeDesc **envelope_p;
    } u;
} HSD_PObjDesc;

typedef struct HSD_ShapeAnim {
    /* 0x00 */ struct HSD_ShapeAnim *next;
    /* 0x04 */ HSD_AObjDesc *aobjdesc;
} HSD_ShapeAnim;

typedef struct HSD_PObjInfo {
    /* 0x00 */ HSD_ClassInfo parent;
    /* 0x3C */ void (*disp)(HSD_PObj *pobj, Mtx vmtx, Mtx pmtx, u32 rendermode);
    /* 0x40 */ void (*setup_mtx)(HSD_PObj *pobj, Mtx vmtx, Mtx pmtx, u32 rendermode);
    /* 0x44 */ s32 (*load)(HSD_PObj *pobj, HSD_PObjDesc *desc);
    /* 0x48 */ HSD_ObjUpdateFunc update;
} HSD_PObjInfo;

#define HSD_POBJ_METHOD(o) ((HSD_PObjInfo *) ((HSD_Class *) (o))->class_info)

void HSD_PObjAddAnimAll(HSD_PObj *pobj, HSD_ShapeAnim *shapeanim);
void HSD_PObjReqAnimAllByFlags(HSD_PObj *pobj, u32 flags, f32 frame);
void PObjUpdateFunc(void *obj, s32 type, HSD_ObjData *val);
void HSD_PObjAnimAll(HSD_PObj *pobj);
HSD_SList *loadEnvelopeDesc(HSD_EnvelopeDesc **edesc_p);
HSD_ShapeSet *loadShapeSetDesc(HSD_ShapeSetDesc *desc);
s32 PObjLoad(HSD_PObj *pobj, HSD_PObjDesc *desc);
HSD_PObj *HSD_PObjLoadDesc(HSD_PObjDesc *desc);
void HSD_PObjRemoveAll(HSD_PObj *pobj);
HSD_PObj *HSD_PObjAlloc(void);
void HSD_PObjResolveRefsAll(HSD_PObj *pobj, HSD_PObjDesc *desc);
void pobjCountPolygons(HSD_PObj *pobj, s32 *vertices, s32 *polygons);
void HSD_ClearVtxDesc(void);
void HSD_PObjClearMtxMark(void *obj, u32 mark);
void PObjSetupMtx(HSD_PObj *pobj, Mtx vmtx, Mtx pmtx, u32 rendermode);

#endif
