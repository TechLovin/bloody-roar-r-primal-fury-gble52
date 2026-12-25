/* 0x8014683C-0x80149B84. File name from an assert. */
#include "common.h"
#include "dolphin/gx/GXVert.h"

typedef struct Node145A40 {
    struct Node145A40 *next;
    s32 f4;
    s32 f8;
    u8 pad[4];
    u8 flags;
    u8 f11;
    u8 f12;
    u8 pad2[3];
    s16 f16;
    s16 f18;
    s16 f1A;
    f32 f1C;
    f32 f20;
    f32 f24;
    f32 f28;
    f32 f2C;
} Node145A40;
extern void __assert(void *, int, void *);
typedef struct {
    u8 pad0[0x10];
    u8 flags;
    u8 pad11;
    u8 mode;
    u8 id;
    u8 pad14[6];
    u16 count;
    f32 a;
    f32 b;
    f32 c;
    f32 d;
    f32 e;
} Fn145DDC;
extern void HSD_FObjStopAnimAll(void *, s32, s32, f32);
extern void HSD_FObjInterpretAnimAll(void *, s32, s32, f32);
void *HSD_ObjAlloc(void *);
extern s32 HSD_AObjLoadDesc(s32);
typedef struct CpySrc { struct CpySrc *child; s32 f4; f32 f8; u8 c, d, e, padF; s32 f10; } CpySrc;
typedef struct CpyDst { struct CpyDst *child; s32 pad4; s32 f8; s32 fC; u8 f10; u8 pad11[2]; u8 f13, f14, f15; u8 pad16[2]; s16 f18; } CpyDst;
extern void *HSD_FObjAlloc(void);
void HSD_ObjAllocInit(void *, int, int);
typedef struct Obj8013F8EC {
    char pad[0x14];
    void *unk14;
    void *unk18;
} Obj8013F8EC;
void HSD_AObjReqAnim(void *, f32);
typedef struct N8014683C {
    s32 unk0;
    struct N8014683C *next;
    s32 pad[4];
    void *aobj;
} N8014683C;
typedef struct M8014683C {
    struct M8014683C *next;
    s32 aobjdesc;
} M8014683C;
extern f32 splGetHelmite(f32, f32, f32, f32, f32, f32);
extern f32 lbl_80201B78;
#pragma push
#pragma dont_inline on
#pragma pop
extern char fobjAllocData[];
void HSD_ObjFree(void *, s32);
void HSD_PObjAddAnimAll(N8014683C *a, M8014683C *b) {
    extern void HSD_AObjRemove(void *);
    N8014683C *p;
    M8014683C *q;
    if (a == NULL || b == NULL) {
        return;
    }
    for (p = a, q = b; p != NULL; p = p->next, q = (q != NULL) ? q->next : NULL) {
        if (p != NULL) {
            if (p->aobj != NULL) {
                HSD_AObjRemove(p->aobj);
            }
            p->aobj = (void *)HSD_AObjLoadDesc(q->aobjdesc);
        }
    }
}

void HSD_PObjReqAnimAllByFlags(N8014683C *arg0, u32 arg1, f32 farg0) {
    N8014683C *p;
    if (arg0 != NULL) {
        for (p = arg0; p != NULL; p = p->next) {
            if (p != NULL && (arg1 & 8) != 0) {
                HSD_AObjReqAnim(p->aobj, farg0);
            }
        }
    }
}

extern s32 *tbl;
typedef struct VtxFmt478C4 {
    int pad0;
    int idxType;
    int comp_cnt;
    int compType;
    u8 shift;
    u8 pad11;
    u16 stride;
    u8 *data;
} VtxFmt478C4;
typedef struct VtxSrc478C4 {
    char pad[0x14];
    VtxFmt478C4 *fmt;
    u8 **idx;
} VtxSrc478C4;
typedef struct {
    u8 pad0[4];
    s32 idxType;
    s32 comp_cnt;
} Fn80147538Idx;
typedef struct {
    u8 pad0[0xC];
    s32 type;
    u8 shift;
    u8 pad11;
    u16 stride;
    u8 *data;
} Fn80147538Fmt;
typedef struct {
    u8 pad0[8];
    void *info;
    u8 **tables;
} Fn80147538Obj;
typedef struct GXVtxEnt148 { s32 attr; s32 type; s32 unk8; s32 fmt; s32 unk10; s32 unk14; } GXVtxEnt148;
typedef struct GXVtxDesc148 { u8 pad0[8]; GXVtxEnt148 *ents; u16 pad0C; u16 count; u8 *data; } GXVtxDesc148;
extern void GXBegin(int, int, u16);
void hsdFreeMemPiece(void *, int);
typedef struct FnEnt {
    s32 type;
    s32 a;
    s32 b;
    s32 c;
    s32 pad[2];
} FnEnt;
typedef struct FnNode {
    u8 pad0[4];
    struct FnNode* next;
    FnEnt* ents;
    u8 pad1[2];
    u16 size;
    u8* data;
} FnNode;
extern void HSD_JObjSetupMatrixSub(void *);
typedef struct { u32 a; u32 b; u32 c; u32 d; } G9A28;
typedef struct {
    u8 pad[0x14];
    u32 flags;
    u8 pad18[0x2C];
    f32 mtx[3][4];
    u8 pad74[4];
    f32 (*envelopemtx)[4];
} O91E0b;
typedef struct { u8 pad[0x14]; u32 *f14; } O91E0;
extern u8 lbl_801FF130;
extern u8 lbl_801FF138;
extern void PSMTXConcat(void *, void *, void *);
extern void HSD_Panic(void *, s32, void *);
extern void OSReport(const char *, ...);
typedef struct F980Obj {
    struct F980Vt { u8 pad0[0x40]; void (*setup_mtx)(struct F980Obj *, s32, s32, s32); } *vt;
    u8 pad4[4];
    void *verts;
    u16 flags;
    u16 n_display;
    s32 display;
    u32 f14;
} F980Obj;
extern s32 HSD_MemAlloc(s32);
extern void *memcpy(void *, const void *, u32);
typedef struct E146 { u32 id; u32 pad; } E146;
typedef struct R146 { u16 pad0[3]; u16 cnt; } R146;
typedef struct N146 { struct N146 *next; R146 *res; } N146;
typedef struct O146 { struct O146 *next; N146 *list; } O146;
typedef struct { s32 id; s32 a; s32 b; s32 c; u8 d; u8 pad[7]; } Ent147468;
extern char hsdClass[];
void HSD_Free(void *);
void hsdInvalidateCache(s32 arg0);
void hsdInitClassInfo(void *, void *, void *, void *, int, int);
void HSD_PObjRemoveAll(void *);
u32 *_HSD_TObjGetCurrentByType(u32 *arg0, u32 arg1);
void HSD_StateSetCullMode(s32 arg0);
void PObjUpdateFunc(void *arg0, s32 arg1, f32 *arg2) {
    char *p;
    if (arg0 != NULL && (*(u16 *)((char *)arg0 + 0xC) & 0x3000) == 0x1000) {
        p = *(char **)((char *)arg0 + 0x14);
        if (*(u16 *)p & 2) {
            p = *(char **)(p + 0x1C);
            p += arg1 * 4;
            *(f32 *)(p - 8) = *arg2;
        } else {
            *(f32 *)(p + 0x1C) = *arg2;
        }
    }
}

void HSD_PObjAnimAll(void *arg0) {
    extern void HSD_AObjInterpretAnim();
    void *p;

    if (arg0 != NULL) {
        for (p = arg0; p != NULL; p = M2C_FIELD(p, void **, 4)) {
            if (p != NULL) {
                HSD_AObjInterpretAnim(M2C_FIELD(p, s32 *, 0x18), p, M2C_FIELD(M2C_FIELD(p, void **, 0), s32 *, 0x48));
            }
        }
    }
}

void *loadEnvelopeDesc(void **arg0) {
    extern M2C_UNK __assert(M2C_UNK *, M2C_UNK, M2C_UNK *);
    extern M2C_UNK lbl_801FF120;
    extern char lbl_801A6314[];
    extern void *hsdAllocMemPiece(int);
    extern void *HSD_SListAlloc(void);
    void *n;
    void *result = NULL;
    void **tail = &result;
    void *list;
    void **p;
    f32 *src;
    f32 pad[2];
    if (arg0 == NULL) {
        return NULL;
    }
    for (; *arg0 != NULL; arg0++) {
        list = NULL;
        p = &list;
        src = (f32 *)*arg0;
        for (; *(u32 *)src != 0; src += 2) {
            n = hsdAllocMemPiece(0xC);
            if (n == NULL) {
                __assert(&lbl_801FF120, 0x1A9, (M2C_UNK *)lbl_801A6314);
            }
            memset(n, 0, 0xC);
            *p = n;
            ((f32 *)*p)[2] = src[1];
            p = (void **)*p;
        }
        *tail = HSD_SListAlloc();
        ((void **)*tail)[1] = list;
        tail = (void **)*tail;
    }
    return result;
}

void *loadShapeSetDesc(u16 *arg0) {
    extern M2C_UNK __assert(M2C_UNK *, M2C_UNK, M2C_UNK *);
    extern M2C_UNK lbl_801FF120;
    extern char lbl_801A6320[];
    extern void *hsdAllocMemPiece(int);
    extern void *HSD_MemAlloc(int);
    u16 *n;
    int i;
    n = hsdAllocMemPiece(0x20);
    if (n == NULL) {
        __assert(&lbl_801FF120, 0x1E2, (M2C_UNK *)lbl_801A6320);
    }
    memset(n, 0, 0x20);
    n[0] = arg0[0];
    n[1] = arg0[1];
    *(u32 *)(n + 2) = *(u32 *)(arg0 + 2);
    *(u32 *)(n + 4) = *(u32 *)(arg0 + 4);
    *(u32 *)(n + 6) = *(u32 *)(arg0 + 6);
    *(u32 *)(n + 8) = *(u32 *)(arg0 + 8);
    *(u32 *)(n + 10) = *(u32 *)(arg0 + 10);
    *(u32 *)(n + 12) = *(u32 *)(arg0 + 12);
    if (n[0] & 2) {
        *(f32 **)(n + 14) = HSD_MemAlloc(n[1] * 4);
        for (i = 0; i < n[1]; i++) {
            (*(f32 **)(n + 14))[i] = 0.0f;
        }
    } else {
        *(f32 *)(n + 14) = 0.0f;
    }
    return n;
}

s32 PObjLoad(u8 *arg0, u8 *arg1) {
    extern M2C_UNK HSD_Panic(M2C_UNK *, M2C_UNK, M2C_UNK *);
    extern M2C_UNK lbl_801FF120;
    extern char lbl_801A632C[];
    extern void *HSD_PObjLoadDesc(void *);
    extern void *loadShapeSetDesc(void *);
    extern void *loadEnvelopeDesc(void *);
    extern void hsdInvalidateCache(s32);
    *(void **)(arg0 + 4) = HSD_PObjLoadDesc(*(void **)(arg1 + 4));
    *(u32 *)(arg0 + 8) = *(u32 *)(arg1 + 8);
    *(u16 *)(arg0 + 0xC) = *(u16 *)(arg1 + 0xC);
    *(u16 *)(arg0 + 0xE) = *(u16 *)(arg1 + 0xE);
    *(u32 *)(arg0 + 0x10) = *(u32 *)(arg1 + 0x10);
    switch (*(u16 *)(arg0 + 0xC) & 0x3000) {
    case 0:
        break;
    case 0x1000:
        *(void **)(arg0 + 0x14) = loadShapeSetDesc(*(void **)(arg1 + 0x14));
        break;
    case 0x2000:
        *(void **)(arg0 + 0x14) = loadEnvelopeDesc(*(void **)(arg1 + 0x14));
        break;
    default:
        HSD_Panic(&lbl_801FF120, 0x22A, (M2C_UNK *)lbl_801A632C);
        break;
    }
    hsdInvalidateCache(1);
    return 0;
}

void **HSD_PObjLoadDesc(void **arg0) {
    extern u32 hsdSearchClassInfo();
    extern void **hsdNew();
    extern void **HSD_PObjAlloc();
    extern M2C_UNK __assert(M2C_UNK *, M2C_UNK, M2C_UNK *);
    extern M2C_UNK lbl_801FF120;
    extern M2C_UNK lbl_801FF128;
    void **var_r31;

    if (arg0 != NULL) {
        if ((*arg0 == NULL) || (hsdSearchClassInfo(*arg0) == 0U)) {
            var_r31 = HSD_PObjAlloc();
        } else {
            var_r31 = hsdNew();
            if (var_r31 == NULL) {
                __assert(&lbl_801FF120, 0x247, &lbl_801FF128);
            }
        }
        ((void (*)(void *, void *))((void **)*var_r31)[0x44 / 4])(var_r31, arg0);
        return var_r31;
    }
    return NULL;
}

void HSD_PObjRemoveAll(void *arg0) {
    void **next;
    while (arg0 != NULL) {
        next = (void **) ((void **)arg0)[1];
        if (arg0 != NULL) {
            ((void (*)(void *))((void **)((void **)arg0)[0])[0x30 / 4])(arg0);
            ((void (*)(void *))((void **)((void **)arg0)[0])[0x34 / 4])(arg0);
        }
        arg0 = next;
    }
}

void *HSD_PObjAlloc(void) {
    extern void *hsdNew();
    extern M2C_UNK __assert(M2C_UNK *, M2C_UNK, M2C_UNK *);
    extern char hsdPObj[];
    extern M2C_UNK lbl_801FF120;
    extern M2C_UNK lbl_801FF128;
    extern char *pobjDefaultClass;
    void *var_r31;

    var_r31 = hsdNew(pobjDefaultClass ? pobjDefaultClass : hsdPObj);
    if (var_r31 == NULL) {
        __assert(&lbl_801FF120, 0x2A9, &lbl_801FF128);
    }
    return var_r31;
}

typedef struct S146 {
    u8 pad0[4];
    struct S146 *next;
    u8 pad8[4];
    u16 flags;
    u8 padE[6];
    u32 res;
} S146;
void resolveEnvelope(O146 *arg0, E146 **arg1) {
    extern void HSD_JObjUnrefThis(void *);
    extern void *HSD_IDGetDataFromTable(int, u32, int);
    extern M2C_UNK __assert(M2C_UNK *, M2C_UNK, M2C_UNK *);
    extern char hsdPObj[];
    extern M2C_UNK lbl_801FF120;
    char *base = hsdPObj;
    N146 *n;
    E146 *e;
    u16 *p;
    s32 pad[2];

    if (arg0 == NULL || arg1 == NULL) {
        return;
    }
    for (; arg0 != NULL && *arg1 != NULL; arg0 = arg0->next, arg1++) {
        for (n = arg0->list, e = *arg1; n != NULL && e->id != 0; n = n->next, e++) {
            HSD_JObjUnrefThis(n->res);
            n->res = HSD_IDGetDataFromTable(0, e->id, 0);
            if (n->res == NULL) {
                __assert(&lbl_801FF120, 0x2CA, (M2C_UNK *)(base + 0xA0));
            }
            if (n->res != NULL) {
                p = &n->res->cnt;
                *p = *p + 1;
                if (*p == 0) {
                    __assert((M2C_UNK *)(base + 0xAC), 0x9E, (M2C_UNK *)(base + 0xB8));
                }
            }
        }
    }
}

void HSD_PObjResolveRefsAll(S146 *arg0, S146 *arg1) {
    extern void resolveEnvelope(u32, u32);
    extern void HSD_JObjUnrefThis(u32);
    extern u32 HSD_IDGetDataFromTable(int, u32, int);
    extern M2C_UNK __assert(M2C_UNK *, M2C_UNK, M2C_UNK *);
    extern char hsdPObj[];
    extern M2C_UNK lbl_801FF120;
    char *base = hsdPObj;
    u16 *p;
    s32 pad[2];
    while (arg0 != NULL && arg1 != NULL) {
        if (arg0 != NULL && arg1 != NULL) {
            switch (arg0->flags & 0x3000) {
            case 0x2000:
                resolveEnvelope(arg0->res, arg1->res);
                break;
            case 0:
                HSD_JObjUnrefThis(arg0->res);
                arg0->res = 0;
                if (arg1->res != 0) {
                    arg0->res = HSD_IDGetDataFromTable(0, arg1->res, 0);
                    if (arg0->res == 0) {
                        __assert(&lbl_801FF120, 0x2E5, (M2C_UNK *)(base + 0xE0));
                    }
                    if (arg0->res != 0) {
                        p = (u16 *)(arg0->res + 6);
                        *p = *p + 1;
                        if (*p == 0) {
                            __assert((M2C_UNK *)(base + 0xAC), 0x9E, (M2C_UNK *)(base + 0xB8));
                        }
                    }
                }
                break;
            }
        }
        arg0 = arg0->next;
        arg1 = arg1->next;
    }
}

void pobjCountPolygons(s32 arg, s32* out0, s32* out1) {
    FnNode* node = (FnNode*)arg;
    s32 s0 = 0;
    s32 s1 = 0;
    s32 acc;
    s32 mul;
    s32 t;
    for (; node != NULL; node = node->next) {
        FnEnt* e = node->ents;
        u8* d;
        s32 i;
        s32 lim;
        acc = 0;
        for (; (t = e->type) != 0xFF; e++) {
            switch (e->a) {
            case 2:
                acc += 1;
                break;
            case 3:
                acc += 2;
                break;
            case 1:
                if ((u32)(t - 0xB) <= 1) {
                    switch (e->c) {
                    case 0:
                    case 3:
                        mul = 2;
                        break;
                    case 1:
                    case 4:
                        mul = 3;
                        break;
                    case 2:
                    case 5:
                        mul = 4;
                        break;
                    }
                } else {
                    switch (e->c) {
                    case 0:
                    case 1:
                        mul = 1;
                        break;
                    case 2:
                    case 3:
                        mul = 2;
                        break;
                    case 4:
                        mul = 4;
                        break;
                    default:
                        goto next;
                    }
                }
                switch (t) {
                case 0:
                    acc += 1;
                    break;
                case 9:
                    if (e->b == 0) {
                        acc += mul * 2;
                    } else {
                        acc += mul * 3;
                    }
                    break;
                case 10:
                    if (e->b == 0) {
                        acc += mul * 3;
                    }
                    break;
                case 11:
                case 12:
                    acc += mul;
                    break;
                case 13:
                case 14:
                case 15:
                case 16:
                case 17:
                case 18:
                case 19:
                case 20:
                    if (e->b == 0) {
                        acc += mul;
                    } else {
                        acc += mul * 2;
                    }
                    break;
                default:
                    goto next;
                }
                break;
            }
        }
        d = node->data;
        lim = node->size << 5;
        if (d != NULL) {
            i = 0;
            while (i < lim) {
                u8 b = d[i];
                s32 op;
                i++;
                op = b & 0xF8;
                if (op != 0) {
                    u32 len = (d[i] << 8) + d[i + 1];
                    s0 += len;
                    i += len * acc + 2;
                    switch (op) {
                    case 0x90:
                        s1 += len / 3;
                        break;
                    case 0x98:
                    case 0xA0:
                        s1 += len - 2;
                        break;
                    case 0x80:
                        s1 += len >> 1;
                        break;
                    }
                }
            }
        }
    next:;
    }
    if (out0 != NULL) {
        *out0 = s0;
    }
    if (out1 != NULL) {
        *out1 = s1;
    }
}

void HSD_ClearVtxDesc(void) {
    M2C_UNK GXClearVtxDesc();
    extern s32 pobjArrayDesc;
    extern s32 pobjVtxDesc;
    GXClearVtxDesc();
    pobjArrayDesc = 0;
    pobjVtxDesc = 0;
}

void setupArrayDesc(u8 *arg0) {
    extern void GXSetArray(s32, s32, u8);
    extern u8 *pobjArrayDesc;
    u8 *p;
    if (pobjArrayDesc != arg0) {
        p = arg0;
        while (*(s32 *)p != 0xFF) {
            if (*(s32 *)(p + 4) != 1) {
                GXSetArray(*(s32 *)p, *(s32 *)(p + 0x14), (u8)*(u16 *)(p + 0x12));
            }
            p += 0x18;
        }
        pobjArrayDesc = arg0;
    }
}

extern void GXSetVtxDesc(s32, s32);
extern void GXClearVtxDesc(void);
extern void GXSetVtxAttrFmt(s32, s32, s32, s32, u8);
void setupVtxDesc(u8 *arg0) {
    extern u8 *pobjVtxDesc;
    s32 *p;
    if (pobjVtxDesc != *(u8 **)(arg0 + 8)) {
        GXClearVtxDesc();
        p = *(s32 **)(arg0 + 8);
        while (p[0] != 0xFF) {
            GXSetVtxDesc(p[0], p[1]);
            if (p[0] >= 9 || p[0] < 0) {
                GXSetVtxAttrFmt(0, p[0], p[2], p[3], *(u8 *)(p + 4));
            }
            p += 6;
        }
        pobjVtxDesc = *(u8 **)(arg0 + 8);
    }
}

void setupShapeAnimArrayDesc(s32 *p) {
    extern void GXSetArray(s32, s32, u8);
    extern s32 pobjArrayDesc;
    while (p[0] != 0xFF) {
        if (p[1] != 1 && p[0] != 0x19 && (p[0] >= 0x19 || p[0] >= 0xB || p[0] < 9)) {
            GXSetArray(p[0], p[5], (u8)*(u16 *)((u8 *)p + 0x12));
        }
        p += 6;
    }
    pobjArrayDesc = 0;
}

void setupShapeAnimVtxDesc(void *arg0) {
    extern u8 *pobjVtxDesc;
    Ent147468 *e;
    s32 id;
    GXClearVtxDesc();
    e = *(Ent147468 **)((char *)arg0 + 8);
    while ((id = e->id) != 0xFF) {
        switch (id) {
        case 9:
        case 10:
        case 0x19:
            GXSetVtxDesc(*(u32 *)e, 1);
            GXSetVtxAttrFmt(0, *(u32 *)e, e->b, 4, 0);
            break;
        case 0: case 1: case 2: case 3: case 4: case 5: case 6: case 7: case 8:
            GXSetVtxDesc(*(u32 *)e, e->a);
            break;
        default:
            GXSetVtxDesc(*(u32 *)e, e->a);
            GXSetVtxAttrFmt(0, *(u32 *)e, e->b, e->c, e->d);
            break;
        }
        e++;
    }
    pobjVtxDesc = 0;
}

void get_shape_vertex_xyz(Fn80147538Obj *obj, int a, int b, f32 *out) {
    extern char lbl_801FF120;
    extern u8 lbl_801A63B8[];
    extern u8 lbl_801A63E8[];
    extern void __assert(void *, int, void *);
    extern void HSD_Panic(void *, s32, void *);
    Fn80147538Idx *idx = obj->info;
    u8 *tbl = (u8 *)obj->tables[a];
    u32 i;
    Fn80147538Fmt *fmt;
    s32 type;
    u8 *p;
    s32 sh;
    int pad[4];

    if (idx->idxType == 3) {
        i = (tbl[b * 2] << 8) + tbl[b * 2 + 1];
    } else {
        i = tbl[b];
    }
    if (idx->comp_cnt != 1) {
        __assert(&lbl_801FF120, 0x438, lbl_801A63B8);
    }
    fmt = obj->info;
    p = fmt->data + i * fmt->stride;
    type = fmt->type;
    if (type == 4) {
        memcpy(out, p, 0xC);
        return;
    }
    sh = 1 << fmt->shift;
    switch (type) {
    case 0:
        out[0] = (f32)p[0] / (f32)sh;
        out[1] = (f32)p[1] / (f32)sh;
        out[2] = (f32)p[2] / (f32)sh;
        break;
    case 1:
        out[0] = (f32)((s8 *)p)[0] / (f32)sh;
        out[1] = (f32)((s8 *)p)[1] / (f32)sh;
        out[2] = (f32)((s8 *)p)[2] / (f32)sh;
        break;
    case 2:
        out[0] = (f32)((u16 *)p)[0] / (f32)sh;
        out[1] = (f32)((u16 *)p)[1] / (f32)sh;
        out[2] = (f32)((u16 *)p)[2] / (f32)sh;
        break;
    case 3:
        out[0] = (f32)((s16 *)p)[0] / (f32)sh;
        out[1] = (f32)((s16 *)p)[1] / (f32)sh;
        out[2] = (f32)((s16 *)p)[2] / (f32)sh;
        break;
    default:
        HSD_Panic(&lbl_801FF120, 0x463, lbl_801A63E8);
        break;
    }
}

void get_shape_normal_xyz(VtxSrc478C4 *src, int a, int b, f32 *out) {
    extern char lbl_801FF120;
    extern char lbl_801A6404[];
    extern char lbl_801A6434[];
    VtxFmt478C4 *idx = src->fmt;
    u8 *tbl = src->idx[a];
    u32 i;
    u8 *p;
    int d;
    int pad[4];
    if (idx->idxType == 3) {
        i = (tbl[b * 2] << 8) + tbl[b * 2 + 1];
    } else {
        i = tbl[b];
    }
    if (idx->comp_cnt != 0) {
        __assert(&lbl_801FF120, 0x477, lbl_801A6404);
    }
    p = src->fmt->data + i * src->fmt->stride;
    if (src->fmt->compType == 4) {
        memcpy(out, p, 12);
        return;
    }
    d = 1 << src->fmt->shift;
    switch (src->fmt->compType) {
    case 0:
        out[0] = (f32)p[0] / (f32)d;
        out[1] = (f32)p[1] / (f32)d;
        out[2] = (f32)p[2] / (f32)d;
        break;
    case 1:
        out[0] = (f32)((s8 *)p)[0] / (f32)d;
        out[1] = (f32)((s8 *)p)[1] / (f32)d;
        out[2] = (f32)((s8 *)p)[2] / (f32)d;
        break;
    case 2:
        out[0] = (f32)((u16 *)p)[0] / (f32)d;
        out[1] = (f32)((u16 *)p)[1] / (f32)d;
        out[2] = (f32)((u16 *)p)[2] / (f32)d;
        break;
    case 3:
        out[0] = (f32)((s16 *)p)[0] / (f32)d;
        out[1] = (f32)((s16 *)p)[1] / (f32)d;
        out[2] = (f32)((s16 *)p)[2] / (f32)d;
        break;
    default:
        HSD_Panic(&lbl_801FF120, 0x4A2, lbl_801A6434);
        break;
    }
}

void get_shape_nbt_xyz(void *arg0, int arg1, int arg2, f32 *arg3) {
    extern void __assert(void *, int, void *);
    extern void HSD_Panic(void *, int, void *);
    extern void *memcpy(void *, const void *, unsigned long);
    extern char lbl_801FF120;
    extern char hsdPObj[];
    typedef struct { s32 f0; s32 attr_type; s32 comp_cnt; s32 comp_type; u8 frac; u8 pad11; u16 stride; u8 *vertex; } Fmt;
    typedef struct { char pad[0x14]; Fmt *f14; u8 **aobj; } Obj;
    Obj *obj = (Obj *)arg0;
    char *tbl = hsdPObj;
    u8 *base = obj->aobj[arg1];
    Fmt *fmt;
    s32 type;
    u32 idx;
    u8 *src;
    s32 scale;
    int i;

    if (*(s32 *)obj->f14 != 0x19) {
        __assert(&lbl_801FF120, 0x4AF, tbl + 0x184);
    }
    if (obj->f14->attr_type == 3) {
        idx = (base[arg2 * 2] << 8) + base[arg2 * 2 + 1];
    } else {
        idx = base[arg2];
    }
    if (obj->f14->comp_cnt != 0) {
        __assert(&lbl_801FF120, 0x4B8, tbl + 0x13C);
    }
    fmt = obj->f14;
    src = fmt->vertex + idx * fmt->stride;
    type = fmt->comp_type;
    if (type == 4) {
        memcpy(arg3, src, 0x24);
        return;
    }
    scale = 1 << fmt->frac;
    switch (type) {
    case 0:
        for (i = 0; i < 9; i++) {
            arg3[i] = (f32)((u8 *)src)[i] / (f32)scale;
        }
        break;
    case 1:
        for (i = 0; i < 9; i++) {
            arg3[i] = (f32)((s8 *)src)[i] / (f32)scale;
        }
        break;
    case 2:
        for (i = 0; i < 9; i++) {
            arg3[i] = (f32)((u16 *)src)[i] / (f32)scale;
        }
        break;
    case 3:
        for (i = 0; i < 9; i++) {
            arg3[i] = (f32)((s16 *)src)[i] / (f32)scale;
        }
        break;
    default:
        HSD_Panic(&lbl_801FF120, 0x4D7, tbl + 0x16C);
        break;
    }
}

extern char lbl_801A6478[];
typedef struct F48848Obj {
    u16 flags;
    u16 cols;
    s32 rows;
    u8 pad8[8];
    s32 n2;
    s32 *aux;
    s32 pad18;
    union { f32 t; f32 *w; } u;
} F48848Obj;

static inline int nextShapeIndex(F48848Obj *o, int idx) {
    return idx + 1 < o->cols - 1 ? idx + 1 : o->cols - 1;
}
void interpretShapeAnimDisplayList(GXVtxDesc148 *desc, f32 *pos, f32 *nrm) {
    int k;
    u8 *p;
    int limit;
    int total;
    int n;
    int off;
    int j;

    total = 0;
    limit = desc->count << 5;
    p = desc->data;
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
                GXVtxEnt148 *e = &desc->ents[k];
                u32 idx;
                if (e->attr == 0xFF) {
                    break;
                }
                idx = p[off++];
                switch (e->attr) {
                case 0: case 1: case 2: case 3: case 4: case 5: case 6: case 7: case 8:
                    GXMatrixIndex1u8(idx);
                    break;
                case 9: {
                    f32 *v;
                    if (e->type == 3) {
                        idx = (idx << 8) | p[off++];
                    }
                    v = pos + (u16)idx * 3;
                    GXPosition3f32(v[0], v[1], v[2]);
                    break;
                }
                case 10: {
                    f32 *v;
                    if (e->type == 3) {
                        idx = (idx << 8) | p[off++];
                    }
                    v = nrm + (u16)idx * 3;
                    GXNormal3f32(v[0], v[1], v[2]);
                    break;
                }
                case 25: {
                    f32 *v;
                    if (e->type == 3) {
                        idx = (idx << 8) | p[off++];
                    }
                    v = nrm + (u16)(idx * 3) * 3;
                    GXNormal3f32(v[0], v[1], v[2]);
                    GXNormal3f32(v[3], v[4], v[5]);
                    GXNormal3f32(v[6], v[7], v[8]);
                    break;
                }
                case 13: case 14: case 15: case 16: case 17: case 18: case 19: case 20:
                    if (e->type == 3) {
                        GXTexCoord1x16((idx << 8) | p[off++]);
                    } else {
                        GXTexCoord1x8(idx);
                    }
                    break;
                case 11: case 12:
                    if (e->type == 3) {
                        GXColor1x16((idx << 8) | p[off++]);
                    } else if (e->type == 2) {
                        GXColor1x8(idx);
                    } else {
                        switch (e->fmt) {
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
                    if (e->type == 3) {
                        off++;
                    }
                    OSReport("attr(%d) is not supported by sysdolphin\n", e->attr);
                    break;
                }
            }
        }
        total += off;
        p += off;
    }
}

void drawShapeAnim(void *arg0) {
    extern s32 HSD_MemAlloc(s32);
    extern void __assert(void *, int, void *);
    extern char hsdPObj[];
    extern char lbl_801FF120;
    extern f32 *pobjShapePositions;
    extern f32 *pobjShapeNormals;
    extern u32 pobjShapePositionsMax;
    extern u32 pobjShapeNormalsMax;
    F48848Obj *o = *(F48848Obj **)((char *)arg0 + 0x14);
    int i;
    int j;
    int k;
    int mode;
    char *str = hsdPObj;
#define IPOS(x) ((int)(x) < 0 ? 0 : (int)(x))
#define FPOS(x) (0.0 > (x) ? 0.0 : (x))
#define FCLAMP(x) (FPOS(x) < 1.0 ? FPOS(x) : 1.0)
#define IMIN(a, b) ((a) < (b) ? (a) : (b))

    if (pobjShapePositionsMax == 0) {
        pobjShapePositionsMax = 0x7D0;
        pobjShapePositions = (f32 *)HSD_MemAlloc(pobjShapePositionsMax * 0xC);
    }
    if (pobjShapePositionsMax < (u32)o->rows) {
        __assert(&lbl_801FF120, 0x569, str + 0x244);
    }
    if (o->aux != 0 && pobjShapeNormalsMax == 0) {
        pobjShapeNormalsMax = 0x7D0;
        pobjShapeNormals = (f32 *)HSD_MemAlloc(pobjShapeNormalsMax * 0xC);
    }
    if (o->aux != 0) {
        if (*o->aux == 10) {
            if (pobjShapeNormalsMax < (u32)o->n2) {
                __assert(&lbl_801FF120, 0x572, str + 0x278);
            }
            mode = 0;
        } else {
            if (pobjShapeNormalsMax < (u32)(o->n2 * 3)) {
                __assert(&lbl_801FF120, 0x575, str + 0x2AC);
            }
            mode = 1;
        }
    }
    if (o->flags & 1) {
        f32 fr;
        i = IMIN(IPOS(o->u.t), o->cols - 1);
        fr = FCLAMP(o->u.t - (f32)i);
        for (k = 0; k < o->rows; k++) {
            f32 p[3], q[3];
            get_shape_vertex_xyz((void *)o, i, k, p);
            get_shape_vertex_xyz((void *)o, IMIN(i + 1, o->cols - 1), k, q);
            (pobjShapePositions + k * 3)[0] = fr * (q[0] - p[0]) + p[0];
            (pobjShapePositions + k * 3)[1] = fr * (q[1] - p[1]) + p[1];
            (pobjShapePositions + k * 3)[2] = fr * (q[2] - p[2]) + p[2];
        }
        if (o->n2 != 0) {
            if (mode != 0) {
                for (k = 0; k < o->n2; k++) {
                    f32 a[9], b[9];
                    int row = k * 9;
                    int m;
                    get_shape_nbt_xyz(o, i, k, a);
                    get_shape_nbt_xyz(o, IMIN(i + 1, o->cols - 1), k, b);
                    for (m = 0; m < 9; m++) {
                        (pobjShapeNormals + row)[m] = fr * (b[m] - a[m]) + a[m];
                    }
                }
            } else {
                for (k = 0; k < o->n2; k++) {
                    f32 p[3], q[3];
                    get_shape_normal_xyz((void *)o, i, k, p);
                    get_shape_normal_xyz((void *)o, IMIN(i + 1, o->cols - 1), k, q);
                    (pobjShapeNormals + k * 3)[0] = fr * (q[0] - p[0]) + p[0];
                    (pobjShapeNormals + k * 3)[1] = fr * (q[1] - p[1]) + p[1];
                    (pobjShapeNormals + k * 3)[2] = fr * (q[2] - p[2]) + p[2];
                }
            }
        }
    } else {
        f32 *wt = o->u.w;
        for (i = 0; i < o->rows; i++) {
            get_shape_vertex_xyz((void *)o, 0, i, pobjShapePositions + i * 3);
            for (j = 0; j < o->cols; j++) {
                f32 p[3];
                f32 w = FPOS(wt[j]);
                get_shape_vertex_xyz((void *)o, j + 1, i, p);
                (pobjShapePositions + i * 3)[0] += p[0] * w;
                (pobjShapePositions + i * 3)[1] += p[1] * w;
                (pobjShapePositions + i * 3)[2] += p[2] * w;
            }
        }
        if (o->n2 != 0) {
            if (mode != 0) {
                for (i = 0; i < o->n2; i++) {
                    int row = i * 9;
                    get_shape_nbt_xyz(o, 0, i, pobjShapeNormals + row);
                    for (j = 0; j < o->cols; j++) {
                        f32 a[9];
                        int m;
                        f32 w = FPOS(wt[j]);
                        get_shape_nbt_xyz(o, j + 1, i, a);
                        for (m = 0; m < 9; m++) {
                            (pobjShapeNormals + row)[m] += w * a[m];
                        }
                    }
                }
            } else {
                for (i = 0; i < o->n2; i++) {
                    get_shape_normal_xyz((void *)o, 0, i, pobjShapeNormals + i * 3);
                    for (j = 0; j < o->cols; j++) {
                        f32 p[3];
                        f32 w = FPOS(wt[j]);
                        get_shape_normal_xyz((void *)o, j + 1, i, p);
                        (pobjShapeNormals + i * 3)[0] += p[0] * w;
                        (pobjShapeNormals + i * 3)[1] += p[1] * w;
                        (pobjShapeNormals + i * 3)[2] += p[2] * w;
                    }
                }
            }
        }
    }
    interpretShapeAnimDisplayList((GXVtxDesc148 *)arg0, pobjShapePositions, pobjShapeNormals);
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

extern void GXLoadPosMtxImm(s32, s32);
extern void GXLoadNrmMtxImm(void *, s32);
extern void GXSetCurrentMtx(s32);
extern void GXLoadTexMtxImm(void *, s32, s32);
extern void HSD_MtxInverseTranspose(s32, void *);
extern s32 HSD_JObjGetCurrent(void);
static inline BOOL HasTObjOfType(u32 type) {
    return _HSD_TObjGetCurrentByType(NULL, type) != NULL;
}

static inline s32 GetSetupFlags(O91E0b *jobj) {
    s32 flags = 0;
    if (jobj->flags & 0x80) flags |= 1;
    if (HasTObjOfType(1)) flags |= 3;
    if (HasTObjOfType(2)) flags |= 5;
    return flags;
}

void SetupRigidModelMtx(s32 arg0, s32 arg1, s32 arg2) {
    extern u32 HSD_JObjGetCurrent(void);
    extern s32 perfStat[];
    char sp20[0x30];
    s32 var_r30;
    void *obj;
    u32 mark;
    u32 *p = (u32 *)HSD_JObjGetCurrent();
    HSD_PObjGetMtxMark(0, &obj, &mark);
    if (obj != p || mark != 1) {
        GXSetCurrentMtx(0);
        GXLoadPosMtxImm(arg2, 0);
        perfStat[3]++;
        var_r30 = GetSetupFlags((O91E0b *)p);
        if (var_r30 & 1) {
            HSD_MtxInverseTranspose(arg2, sp20);
            if (p[5] & 0x80) {
                GXLoadNrmMtxImm(sp20, 0);
                perfStat[3]++;
            }
            if (var_r30 & 6) {
                GXLoadTexMtxImm(sp20, 0x1E, 0);
                perfStat[3]++;
            }
        }
    }
}

static inline BOOL HSD_JObjMtxIsDirty(O91E0b *jobj) {
    if (jobj == NULL) {
        __assert(&lbl_801FF130, 0x232, &lbl_801FF138);
    }
    return !(jobj->flags & 0x800000) && (jobj->flags & 0x40);
}

static inline void HSD_JObjSetupMatrix(O91E0b *jobj) {
    if (jobj != NULL) {
        BOOL dirty = HSD_JObjMtxIsDirty(jobj);
        if (dirty) {
            HSD_JObjSetupMatrixSub(jobj);
        }
    }
}

void SetupSharedVtxModelMtx(O91E0 *arg0, void *arg1, s32 arg2) {
    extern s32 perfStat[];
    char sp84[0x30];
    char sp54[0x30];
    char sp24[0x30];
    void *obj;
    u32 mark;
    s32 var_r30 = 0;
    u32 *p = (u32 *)HSD_JObjGetCurrent();
    HSD_PObjGetMtxMark(0, &obj, &mark);
    if (obj != p && mark != 1) {
        var_r30 |= 1;
    }
    HSD_PObjGetMtxMark(1, &obj, &mark);
    if (obj != arg0->f14 && mark != 1) {
        var_r30 |= 2;
    }
    if (var_r30 != 0) {
        var_r30 |= GetSetupFlags((O91E0b *)p);
        if ((var_r30 | 1) != 0) {
            GXSetCurrentMtx(0);
            GXLoadPosMtxImm(arg2, 0);
            perfStat[3] = perfStat[3] + 1;
            if (var_r30 & 1) {
                HSD_MtxInverseTranspose(arg2, sp84);
                if (p[5] & 0x80) {
                    GXLoadNrmMtxImm(sp84, 0);
                    perfStat[3] = perfStat[3] + 1;
                }
                if (var_r30 & 6) {
                    GXLoadTexMtxImm(sp84, 0x1E, 0);
                    perfStat[3] = perfStat[3] + 1;
                }
            }
        }
        if ((var_r30 | 2) != 0) {
            HSD_JObjSetupMatrix((O91E0b *)arg0->f14);
            PSMTXConcat(arg1, (char *)arg0->f14 + 0x44, sp24);
            GXLoadPosMtxImm((s32)sp24, 3);
            perfStat[3] = perfStat[3] + 1;
            if (var_r30 & 1) {
                HSD_MtxInverseTranspose((s32)sp24, sp54);
                if (p[5] & 0x80) {
                    GXLoadNrmMtxImm(sp54, 3);
                    perfStat[3] = perfStat[3] + 1;
                }
                if (var_r30 & 6) {
                    GXLoadTexMtxImm(sp54, 0x21, 0);
                    perfStat[3] = perfStat[3] + 1;
                }
            }
        }
    }
}

typedef struct ShapeSet {
    u16 flags;
    u16 nb_shape;
    u8 pad4[0x18];
    union {
        f32 *bp;
        f32 bl;
    } blend;
} ShapeSet;

typedef struct Envelope {
    struct Envelope *next;
    O91E0b *jobj;
    f32 weight;
} Envelope;

typedef struct EnvelopeList {
    struct EnvelopeList *next;
    Envelope *data;
} EnvelopeList;

typedef struct PObj {
    void *info;
    struct PObj *next;
    void *verts;
    u16 flags;
    u16 n_display;
    u8 *display;
    union {
        void *jobj;
        ShapeSet *shape_set;
        EnvelopeList *envelope_list;
    } u;
    void *aobj;
} PObj;

extern void *_HSD_mkEnvelopeModelNodeMtx(void *, void *);
extern s32 HSD_Index2PosNrmMtx(s32);
extern s32 HSD_Index2TexMtx(s32);
extern void HSD_MtxScaledAdd(f32 a[3][4], f32 b[3][4], f32 c[3][4], f32 t);
extern void HSD_PerfCountEnvelopeBlending(int);

extern s32 perfStat[];

static inline void HSD_PerfCountMtxLoad(int count) {
    perfStat[3] += count;
}

static inline void LoadPosMtx(void *mtx, s32 id) {
    GXLoadPosMtxImm((s32)mtx, id);
    HSD_PerfCountMtxLoad(1);
}

static inline void LoadNrmMtx(void *mtx, s32 id) {
    GXLoadNrmMtxImm(mtx, id);
    HSD_PerfCountMtxLoad(1);
}

static inline void LoadTexMtx(void *mtx, s32 id, s32 type) {
    GXLoadTexMtxImm(mtx, id, type);
    HSD_PerfCountMtxLoad(1);
}

void SetupEnvelopeModelMtx(PObj *pobj, f32 (*vmtx)[4]) {
    extern char hsdPObj[];
    extern u8 lbl_801FF120;
    extern u8 lbl_801FF140;
    char *base = hsdPObj;
    O91E0b *jobj;
    EnvelopeList *list;
    f32 node_mtx[3][4];
    f32 mtx[3][4];
    f32 tmp[3][4];
    int i;
    f32 (*right)[4];
    s32 flags;

    jobj = (O91E0b *)HSD_JObjGetCurrent();
    HSD_PObjClearMtxMark(NULL, 2);
    flags = GetSetupFlags(jobj);
    right = _HSD_mkEnvelopeModelNodeMtx(jobj, node_mtx);
    for (i = 0, list = pobj->u.envelope_list; i < 10 && list != NULL; list = list->next, i++) {
        Envelope *env = list->data;
        s32 mtx_id = HSD_Index2PosNrmMtx(i);
        f32 (*mtxp)[4];
        s32 blend_num = 0;

        if (env == NULL) {
            __assert(&lbl_801FF120, 0x717, base + 0x4C);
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
                O91E0b *jp;
                if (env->jobj == NULL) {
                    __assert(&lbl_801FF120, 0x72B, base + 0x2E4);
                }
                jp = env->jobj;
                HSD_JObjSetupMatrix(jp);
                if (jp->mtx == NULL) {
                    __assert(&lbl_801FF120, 0x72E, &lbl_801FF140);
                }
                if (jp->envelopemtx == NULL) {
                    __assert(&lbl_801FF120, 0x72F, base + 0x2F4);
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
            HSD_MtxInverseTranspose((s32)tmp, mtx);
            if (jobj->flags & 0x80) {
                LoadNrmMtx(mtx, mtx_id);
            }
            if (flags & 6) {
                LoadTexMtx(mtx, HSD_Index2TexMtx(i), 0);
            }
        }
    }
}

void PObjSetupMtx(void *arg0) {
    M2C_UNK SetupRigidModelMtx();
    M2C_UNK SetupSharedVtxModelMtx();
    M2C_UNK SetupEnvelopeModelMtx();
    s32 temp_r0;

    temp_r0 = M2C_FIELD(arg0, u16 *, 0xC) & 0x3000;
    switch (temp_r0) {                              /* irregular */
    case 0x0:
        if ((u32) M2C_FIELD(arg0, u32 *, 0x14) == 0U) {
            SetupRigidModelMtx();
            return;
        }
        SetupSharedVtxModelMtx();
        return;
    case 0x1000:
        SetupRigidModelMtx();
        return;
    case 0x2000:
        SetupEnvelopeModelMtx();
        return;
    }
}

extern void GXCallDisplayList(s32, s32);
extern char lbl_801A65CC[];
#pragma push
#pragma dont_inline on
void HSD_PObjDisp(F980Obj *obj, s32 a, s32 b, s32 c) {
    extern char lbl_801FF120;
    switch (obj->flags & 0xC000) {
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
    obj->vt->setup_mtx(obj, a, b, c);
    if ((obj->flags & 0x3000) == 0x1000) {
        setupShapeAnimArrayDesc(obj->verts);
        setupShapeAnimVtxDesc(obj);
        if (obj->f14 == 0) {
            __assert(&lbl_801FF120, 0x778, lbl_801A65CC);
        }
        drawShapeAnim(obj);
        return;
    }
    setupArrayDesc(obj->verts);
    setupVtxDesc((u8 *)obj);
    GXCallDisplayList(obj->display, obj->n_display << 5);
}

#pragma pop

static inline void freeShapeSet(ShapeSet *shape_set) {
    if (shape_set != NULL) {
        hsdFreeMemPiece(shape_set, sizeof(ShapeSet));
    }
}

static inline void freeEnvelope(Envelope *env) {
    if (env != NULL) {
        hsdFreeMemPiece(env, sizeof(Envelope));
    }
}

static inline void removeShapeSet(ShapeSet *shape_set) {
    if (shape_set != NULL) {
        if (shape_set->flags & 2) {
            HSD_Free(shape_set->blend.bp);
        }
        freeShapeSet(shape_set);
    }
}

static inline void removeEnvelopeList(EnvelopeList *list) {
    extern void HSD_JObjUnrefThis(void *);
    extern void *HSD_SListRemove(void *);
    Envelope *next;
    Envelope *env;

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

void PObjRelease(PObj *pobj) {
    extern void HSD_AObjRemove(void *);
    extern void HSD_JObjUnrefThis(void *);
    extern char hsdPObj[];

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
    (*(void (**)(void *))(*(char **)(hsdPObj + 0x14) + 0x30))(pobj);
}

void PObjAmnesia(void *self) {
    extern char hsdPObj[];
    extern u32 pobjDefaultClass;
    extern s32 pobjShapePositions;
    extern s32 pobjShapeNormals;
    extern s32 pobjShapePositionsMax;
    extern s32 pobjShapeNormalsMax;
    extern u8 *pobjArrayDesc;
    extern u8 *pobjVtxDesc;
    if ((u32)self == pobjDefaultClass) {
        pobjDefaultClass = 0;
    }
    if ((u32)self == (u32)hsdPObj) {
        pobjShapePositions = 0;
        pobjShapePositionsMax = 0;
        pobjShapeNormals = 0;
        pobjShapeNormalsMax = 0;
        pobjArrayDesc = 0;
        pobjVtxDesc = 0;
    }
    (*(void (**)(void *))(*(char **)(hsdPObj + 0x14) + 0x38))(self);
}

void PObjInfoInit(void) {
    extern char hsdPObj[];
    extern char hsdClass[];
    void hsdInitClassInfo(void *, void *, void *, void *, int, int);
    extern void PObjRelease(void);
    extern void HSD_PObjDisp(void);
    extern void PObjSetupMtx(void);
    extern void PObjLoad(void);
    extern void PObjUpdateFunc(void);
    hsdInitClassInfo(hsdPObj, hsdClass, hsdPObj + 0x318, hsdPObj + 0x330, 0x4C, 0x1C);
    *(void **)(hsdPObj + 0x30) = PObjRelease;
    *(void **)(hsdPObj + 0x38) = PObjAmnesia;
    *(void **)(hsdPObj + 0x3C) = HSD_PObjDisp;
    *(void **)(hsdPObj + 0x40) = PObjSetupMtx;
    *(void **)(hsdPObj + 0x44) = PObjLoad;
    *(void **)(hsdPObj + 0x48) = PObjUpdateFunc;
}
