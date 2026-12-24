/* 0x801458F8-0x8014683C. File name from an assert. */
#include "common.h"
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
extern void __assert(void *, int, void *);
void *HSD_ObjAlloc(void *);
extern s32 HSD_AObjLoadDesc(s32);
typedef struct CpySrc { struct CpySrc *child; s32 f4; f32 f8; u8 c, d, e, padF; s32 f10; } CpySrc;
typedef struct CpyDst { struct CpyDst *child; s32 pad4; s32 f8; s32 fC; u8 f10; u8 pad11[2]; u8 f13, f14, f15; u8 pad16[2]; s16 f18; } CpyDst;
extern void *HSD_FObjAlloc(void);
void __assert(void *, int, void *);
void HSD_AObjRemove(void *);
void HSD_ObjAllocInit(void *, int, int);
typedef struct Obj8013F8EC {
    char pad[0x14];
    void *unk14;
    void *unk18;
} Obj8013F8EC;
void HSD_AObjRemove(void *);
void HSD_AObjRemove(void *);
void HSD_AObjRemove();
s32 HSD_AObjLoadDesc(s32);
void HSD_AObjReqAnim(void *, f32);
void HSD_AObjReqAnim(void *arg0, f32 farg0);
s32 HSD_AObjLoadDesc(s32 a0);
typedef struct N8014683C {
    s32 unk0;
    struct N8014683C *next;
    s32 pad[4];
    void *unk18;
} N8014683C;
typedef struct M8014683C {
    struct M8014683C *next;
    s32 unk4;
} M8014683C;
void HSD_AObjRemove(Obj8013F8EC *arg0);
void *HSD_FObjGetAllocData(void) {
    extern char lbl_801F99F8[];
    return lbl_801F99F8;
}
void HSD_FObjInitAllocData(void) {
    extern char lbl_801F99F8[];
    void HSD_ObjAllocInit(void *, int, int);
    HSD_ObjAllocInit(lbl_801F99F8, 0x30, 4);
}
void HSD_FObjRemove(u32 arg0) {
    M2C_UNK HSD_FObjFree();
    if (arg0 != 0U) {
        HSD_FObjFree();
    }
}
void HSD_FObjRemoveAll(void **arg0) {
    void HSD_FObjRemove(u32);
    void HSD_FObjFree(s32);
    u32 *a;
    u32 *b;
    u32 *c;
    if (arg0 != NULL) {
        a = *(u32 **)arg0;
        if (a != NULL) {
            b = (u32 *)*a;
            if (b != NULL) {
                c = (u32 *)*b;
                if (c != NULL) {
                    HSD_FObjRemoveAll((void **)*c);
                    HSD_FObjRemove((u32)c);
                }
                if (b != NULL) {
                    HSD_FObjFree((s32)b);
                }
            }
            if (a != NULL) {
                HSD_FObjFree((s32)a);
            }
        }
        if (arg0 != NULL) {
            HSD_FObjFree((s32)arg0);
        }
    }
}
typedef struct HSD_FObj {
    struct HSD_FObj *next;
    u8 *ad;
    u8 *ad_head;
    u32 length;
    u8 flags;
    u8 op;
    u8 op_intrp;
    u8 obj_type;
    u8 frac_value;
    u8 frac_slope;
    u16 nb_pack;
    s16 startframe;
    u16 fterm;
    f32 time;
    f32 p0;
    f32 p1;
    f32 d0;
    f32 d1;
} HSD_FObj;
u32 HSD_FObjSetState(void *arg0, u32 state) {
    HSD_FObj *fobj = arg0;
    if (fobj != NULL) {
        fobj->flags = (fobj->flags & 0xF0) | (state & 0xF);
    }
    return state;
}
u32 HSD_FObjGetState(void *arg0) {
    HSD_FObj *fobj = arg0;
    if (fobj == NULL) {
        return 0;
    }
    return fobj->flags & 0xF;
}
void HSD_FObjReqAnimAll(Node145A40 *p, f32 arg) {
    if (p != NULL) {
        while (p != NULL) {
            if (p != NULL) {
                p->f4 = p->f8;
                p->f1C = (f32)p->f18 + arg;
                p->f11 = 0;
                p->f12 = 0;
                p->flags &= ~0x40;
                p->f16 = 0;
                p->f1A = 0;
                p->f20 = 0.0f;
                p->f24 = 0.0f;
                p->f28 = 0.0f;
                p->f2C = 0.0f;
                if (p != NULL) {
                    p->flags = (p->flags & 0xF0) | 1;
                }
            }
            p = p->next;
        }
    }
}
void HSD_FObjStopAnimAll(void *arg0, s32 arg1, s32 arg2, f32 farg0) {
    extern void HSD_FObjInterpretAnim(void *, s32, s32, f32);

    for (; arg0 != NULL; arg0 = *(void **)arg0) {
        if (arg0 != NULL) {
            if (*(u8 *)((char *)arg0 + 0x12) == 6) {
                HSD_FObjInterpretAnim(arg0, arg1, arg2, farg0);
            }
            if (arg0 != NULL) {
                *(u8 *)((char *)arg0 + 0x10) &= 0xF0;
            }
        }
    }
}
f32 parseFloat(u8 **p, u8 mode) {
    s32 v;
    f32 n;
    s32 d;
    u8 *q;
    if (mode == 0) {
        v = *(*p)++;
        v |= *(*p)++ << 8;
        v |= *(*p)++ << 16;
        v |= *(*p)++ << 24;
        return *(f32 *)&v;
    }
    d = 1 << (mode & 0x1F);
    switch (mode & 0xE0) {
    case 0x60:
        q = *p;
        n = (s8)*q;
        *p = q + 1;
        break;
    case 0x80:
        q = *p;
        n = *q;
        *p = q + 1;
        break;
    case 0x20:
        q = *p;
        n = (s32)((((s8)q[1]) << 8) | q[0]);
        *p = q + 2;
        break;
    case 0x40:
        q = *p;
        n = (s32)((q[1] << 8) | q[0]);
        *p = q + 2;
        break;
    default:
        return 0.0f;
    }
    return n / (f32)d;
}
s32 parsePackInfo(u8 **arg0) {
    s32 var_r5;
    s32 var_r6;
    u8 *temp_r4;
    u8 *temp_r4_4;
    u8 temp_r4_2;
    u8 temp_r4_3;

    temp_r4 = *arg0;
    var_r6 = 3;
    *arg0 = temp_r4 + 1;
    temp_r4_2 = *temp_r4;
    var_r5 = ((temp_r4_2 >> 4U) & 7) + 1;
    if (!(temp_r4_2 & 0x80)) {
        return var_r5;
    }
    do {
        temp_r4_4 = *arg0;
        *arg0 = temp_r4_4 + 1;
        temp_r4_3 = *temp_r4_4;
        var_r5 += (temp_r4_3 & 0x7F) << var_r6;
        var_r6 += 7;
    } while (temp_r4_3 & 0x80);
    return var_r5;
}
void FObjLaunchKeyData(void *arg0) {
    u8 *p = (u8 *)arg0;
    if (!(p[0x10] & 0x40)) {
        return;
    }
    p[0x12] = p[0x11];
    p[0x10] &= ~0x40;
    p[0x10] |= 0x80;
    *(f32 *)(p + 0x20) = *(f32 *)(p + 0x24);
}
extern f32 splGetHelmite(f32, f32, f32, f32, f32, f32);
extern f32 lbl_80201B78;
void FObjUpdateAnim(Fn145DDC *p, s32 arg1, void (*cb)(s32, u8, f32 *)) {
    f32 w[2];
    f32 v;
    if (cb == NULL) return;
    switch (p->mode) {
    case 6:
        if (p->flags & 0x80) {
            v = p->b;
            p->flags &= ~0x80;
            break;
        }
        return;
    case 1:
        v = (p->a >= (f32)p->count) ? p->c : p->b;
        break;
    case 2:
        if (p->flags & 0x20) {
            p->flags &= ~0x20;
            if (p->count != 0) {
                p->d = (p->c - p->b) / (f32)p->count;
            } else {
                p->d = lbl_80201B78;
                p->b = p->c;
            }
        }
        v = p->d * p->a + p->b;
        break;
    case 3:
    case 4:
    case 5:
        if (p->count != 0) {
            v = splGetHelmite(1.0 / p->count, p->a, p->b, p->c, p->d, p->e);
        } else {
            v = p->c;
        }
        break;
    default:
        break;
    }
    cb(arg1, p->id, &v);
}
static inline u32 FObjLoadWait(HSD_FObj *fobj) {
    u32 st = HSD_FObjGetState(fobj);
    u32 wait;
    s32 shift;
    u8 data;

    if (!(st == 3)) {
        __assert("fobj.c", 0x16C, "st == FOBJ_LOAD_WAIT");
    }
    if ((u32)(fobj->ad - fobj->ad_head) >= fobj->length) {
        return 6;
    }
    wait = 0;
    shift = 0;
    do {
        data = *fobj->ad++;
        wait |= (data & 0x7F) << shift;
        shift += 7;
    } while (data & 0x80);
    fobj->fterm = wait;
    fobj->flags |= 0x20;
    HSD_FObjSetState(fobj, 2);
    return 2;
}
static inline u32 FObjAnimCON(HSD_FObj *fobj) {
    u32 st = HSD_FObjGetState(fobj);

    if (!(st == 1 || st == 2)) {
        __assert("fobj.c", 0x17F, "st == FOBJ_LOAD_DATA0 || st == FOBJ_LOAD_DATA");
    }
    fobj->p0 = fobj->p1;
    fobj->p1 = parseFloat(&fobj->ad, fobj->frac_value);
    if (fobj->op_intrp != 5) {
        fobj->d0 = fobj->d1;
        fobj->d1 = 0.0f;
    }
    return HSD_FObjSetState(fobj, st == 1 ? 3 : 4);
}
static inline u32 FObjAnimLIN(HSD_FObj *fobj) {
    u32 st = HSD_FObjGetState(fobj);

    if (!(st == 1 || st == 2)) {
        __assert("fobj.c", 0x193, "st == FOBJ_LOAD_DATA0 || st == FOBJ_LOAD_DATA");
    }
    fobj->p0 = fobj->p1;
    fobj->p1 = parseFloat(&fobj->ad, fobj->frac_value);
    if (fobj->op_intrp != 5) {
        fobj->d0 = fobj->d1;
        fobj->d1 = 0.0f;
    }
    return HSD_FObjSetState(fobj, st == 1 ? 3 : 4);
}
static inline u32 FObjAnimSPL0(HSD_FObj *fobj) {
    u32 st = HSD_FObjGetState(fobj);

    if (!(st == 1 || st == 2)) {
        __assert("fobj.c", 0x1A7, "st == FOBJ_LOAD_DATA0 || st == FOBJ_LOAD_DATA");
    }
    fobj->p0 = fobj->p1;
    fobj->d0 = fobj->d1;
    fobj->p1 = parseFloat(&fobj->ad, fobj->frac_value);
    fobj->d1 = 0.0f;
    return HSD_FObjSetState(fobj, st == 1 ? 3 : 4);
}
static inline u32 FObjAnimSPL(HSD_FObj *fobj) {
    u32 st = HSD_FObjGetState(fobj);

    if (!(st == 1 || st == 2)) {
        __assert("fobj.c", 0x1B9, "st == FOBJ_LOAD_DATA0 || st == FOBJ_LOAD_DATA");
    }
    fobj->p0 = fobj->p1;
    fobj->p1 = parseFloat(&fobj->ad, fobj->frac_value);
    fobj->d0 = fobj->d1;
    fobj->d1 = parseFloat(&fobj->ad, fobj->frac_slope);
    return HSD_FObjSetState(fobj, st == 1 ? 3 : 4);
}
static inline u32 FObjAnimSLP(HSD_FObj *fobj) {
    u32 st = HSD_FObjGetState(fobj);

    if (!(st == 1 || st == 2)) {
        __assert("fobj.c", 0x1CC, "st == FOBJ_LOAD_DATA0 || st == FOBJ_LOAD_DATA");
    }
    fobj->d0 = fobj->d1;
    fobj->d1 = parseFloat(&fobj->ad, fobj->frac_slope);
    return HSD_FObjGetState(fobj);
}
static inline u32 FObjAnimKEY(HSD_FObj *fobj) {
    u32 st = HSD_FObjGetState(fobj);

    if (!(st == 1 || st == 2)) {
        __assert("fobj.c", 0x1E9, "st == FOBJ_LOAD_DATA0 || st == FOBJ_LOAD_DATA");
    }
    FObjLaunchKeyData(fobj);
    fobj->p1 = parseFloat(&fobj->ad, fobj->frac_value);
    fobj->flags |= 0x40;
    return HSD_FObjSetState(fobj, st == 1 ? 3 : 4);
}
static inline u32 FObjLoadData(HSD_FObj *fobj) {
    if ((u32)(fobj->ad - fobj->ad_head) >= fobj->length) {
        return 6;
    }
    fobj->op_intrp = fobj->op;
    if (fobj->nb_pack == 0) {
        fobj->op = *fobj->ad & 0xF;
        fobj->nb_pack = parsePackInfo(&fobj->ad);
    }
    fobj->nb_pack--;
    switch (fobj->op) {
    case 1:
        return FObjAnimCON(fobj);
    case 2:
        return FObjAnimLIN(fobj);
    case 3:
        return FObjAnimSPL0(fobj);
    case 4:
        return FObjAnimSPL(fobj);
    case 5:
        return FObjAnimSLP(fobj);
    case 6:
        return FObjAnimKEY(fobj);
    }
    return 0;
}
#pragma push
void HSD_FObjInterpretAnim(void *arg0, s32 arg1, s32 arg2, f32 farg0) {
    extern char lbl_801A6280[];
    extern char lbl_801FF110;
    extern f64 lbl_80201B98;
    typedef struct {
        u8 pad0[4];
        u8 *cur;
        u8 *base;
        u32 size;
        u8 flags;
        u8 cmd;
        u8 prev;
        u8 pad13;
        u8 m0;
        u8 m1;
        u16 cnt;
        u8 pad18[2];
        u16 dur;
        f32 time;
        f32 f20;
        f32 f24;
        f32 f28;
        f32 f2C;
    } N;
    typedef void (*CB)(s32, u8, f32 *);
    N *p = arg0;
    char *str = lbl_801A6280;
    f32 zero = lbl_80201B78;
    f32 carry = lbl_80201B78;
    u32 s;
    s32 st;
    s32 k;
    u32 v;
    s32 sh;
    u8 b;

    if (p != NULL) {
        s = HSD_FObjGetState(p);
    } else {
        s = 0;
    }
    if (s == 0) return;
    p->time = p->time + farg0;
    if (p->time < lbl_80201B98) return;
    while (1) {
        switch (s) {
        case 6:
            p->time = p->time + carry;
            if (p->flags & 0x40) {
                p->prev = p->cmd;
                p->flags &= ~0x40;
                p->flags |= 0x80;
                p->f20 = p->f24;
            }
            FObjUpdateAnim((void *)p, arg1, (CB)arg2);
            return;
        default:
            if ((u32)(p->cur - p->base) >= p->size) {
                s = 6;
                break;
            }
            p->prev = p->cmd;
            if (p->cnt == 0) {
                p->cmd = *p->cur & 0xF;
                p->cnt = parsePackInfo(&p->cur);
            }
            p->cnt = p->cnt - 1;
            switch (p->cmd) {
            case 1:
            case 2:
                st = (p != NULL) ? (p->flags & 0xF) : 0;
                k = ((u32)(st - 1) <= 1) ? 1 : 0;
                if (k == 0) __assert(&lbl_801FF110, p->cmd == 1 ? 0x17F : 0x193, str + 0x18);
                p->f20 = p->f24;
                p->f24 = parseFloat(&p->cur, p->m0);
                if (p->prev != 5) {
                    p->f28 = p->f2C;
                    p->f2C = zero;
                }
                s = (st == 1) ? 3 : 4;
                if (p != NULL) p->flags = (p->flags & 0xF0) | (s & 0xF);
                break;
            case 3:
                st = (p != NULL) ? (p->flags & 0xF) : 0;
                k = ((u32)(st - 1) <= 1) ? 1 : 0;
                if (k == 0) __assert(&lbl_801FF110, 0x1A7, str + 0x18);
                p->f20 = p->f24;
                p->f28 = p->f2C;
                p->f24 = parseFloat(&p->cur, p->m0);
                p->f2C = zero;
                s = HSD_FObjSetState((u8 *)p, (st == 1) ? 3 : 4);
                break;
            case 4:
                st = (p != NULL) ? (p->flags & 0xF) : 0;
                k = ((u32)(st - 1) <= 1) ? 1 : 0;
                if (k == 0) __assert(&lbl_801FF110, 0x1B9, str + 0x18);
                p->f20 = p->f24;
                p->f24 = parseFloat(&p->cur, p->m0);
                p->f28 = p->f2C;
                p->f2C = parseFloat(&p->cur, p->m1);
                s = HSD_FObjSetState((u8 *)p, (st == 1) ? 3 : 4);
                break;
            case 5:
                st = (p != NULL) ? (p->flags & 0xF) : 0;
                k = ((u32)(st - 1) <= 1) ? 1 : 0;
                if (k == 0) __assert(&lbl_801FF110, 0x1CC, str + 0x18);
                p->f28 = p->f2C;
                p->f2C = parseFloat(&p->cur, p->m1);
                s = HSD_FObjGetState(p);
                break;
            case 6:
                st = (p != NULL) ? (p->flags & 0xF) : 0;
                k = ((u32)(st - 1) <= 1) ? 1 : 0;
                if (k == 0) __assert(&lbl_801FF110, 0x1E9, str + 0x18);
                FObjLaunchKeyData(p);
                p->f24 = parseFloat(&p->cur, p->m0);
                p->flags |= 0x40;
                s = HSD_FObjSetState((u8 *)p, (st == 1) ? 3 : 4);
                break;
            default:
                s = 0;
                break;
            }
            break;
        case 3:
            if (p->flags & 0x80) FObjUpdateAnim((void *)p, arg1, (CB)arg2);
            st = (p != NULL) ? (p->flags & 0xF) : 0;
            if (st != 3) __assert(&lbl_801FF110, 0x16C, str);
            if ((u32)(p->cur - p->base) >= p->size) {
                s = 6;
                break;
            }
            v = 0;
            sh = 0;
            do {
                b = *p->cur++;
                v |= (b & 0x7F) << sh;
                sh += 7;
            } while (b & 0x80);
            p->dur = v;
            p->flags |= 0x20;
            if (p != NULL) p->flags = (p->flags & 0xF0) | 2;
            s = 2;
            break;
        case 4:
            if ((f32)p->dur <= p->time) {
                s = 3;
                carry = (f32)p->dur;
                p->time = p->time - (f32)p->dur;
                if (p != NULL) p->flags = (p->flags & 0xF0) | 3;
                break;
            }
            FObjUpdateAnim((void *)p, arg1, (CB)arg2);
            if (p != NULL) {
                p->flags = (p->flags & 0xF0) | 5;
                return;
            }
            return;
        case 5:
            s = 4;
            if (p != NULL) p->flags = (p->flags & 0xF0) | 4;
            break;
        case 0:
            return;
        }
    }
}
#pragma pop
void HSD_FObjInterpretAnimAll(void *arg0, s32 arg1, s32 arg2, f32 farg0) {
    void *p;
    for (p = arg0; p != NULL; p = *(void **)p) {
        HSD_FObjInterpretAnim(p, arg1, arg2, farg0);
    }
}
CpyDst *HSD_FObjLoadDesc(CpySrc *src) {
    CpyDst *dst;
    CpyDst *child;
    CpySrc *sc;
    if (src != NULL) {
        dst = HSD_FObjAlloc();
        sc = src->child;
        if (sc != NULL) {
            child = HSD_FObjAlloc();
            child->child = HSD_FObjLoadDesc(sc->child);
            child->f18 = (s16)sc->f8;
            child->f13 = sc->c;
            child->f14 = sc->d;
            child->f15 = sc->e;
            child->f8 = sc->f10;
            child->fC = sc->f4;
            child->f10 = 0;
        } else {
            child = NULL;
        }
        dst->child = child;
        dst->f18 = (s16)src->f8;
        dst->f13 = src->c;
        dst->f14 = src->d;
        dst->f15 = src->e;
        dst->f8 = src->f10;
        dst->fC = src->f4;
        dst->f10 = 0;
        return dst;
    }
    return NULL;
}
void *HSD_FObjAlloc(void) {
    extern char lbl_801F99F8[];
    extern char lbl_801FF110;
    extern char lbl_801FF118;
    void *p = (void *)HSD_ObjAlloc(lbl_801F99F8);
    if (p == 0) {
        __assert(&lbl_801FF110, 0x2F3, &lbl_801FF118);
    }
    memset(p, 0, 0x30);
    return p;
}
extern char lbl_801F99F8[];
void HSD_ObjFree(void *, s32);
void HSD_FObjFree(s32 arg0) {
    extern char lbl_801F99F8[];
    void HSD_ObjFree(void *, s32);
    HSD_ObjFree(lbl_801F99F8, arg0);
}