/* 0x801560B8-0x80156E5C. File name from an assert. */
#include "common.h"
#include "sysdolphin/baselib/aobj.h"
#include "sysdolphin/baselib/class.h"
#include "sysdolphin/baselib/debug.h"
#include "sysdolphin/baselib/jobj.h"
#include "sysdolphin/baselib/robj.h"
#include "sysdolphin/baselib/spline.h"
#include "sysdolphin/baselib/wobj.h"
#include "dolphin/mtx.h"

typedef struct F170C { u8 pad[0x18]; u32 f18; } F170C;
typedef struct F170B { u8 pad[0x18]; F170C *f18; } F170B;
typedef struct F170A { u8 pad0[8]; u32 flags; u8 padC[0xC]; F170B *aobj; } F170A;
typedef struct N801546C0 {
    struct N801546C0 *next;
    int unk4;
    void *unk8;
    void *unkC;
    int unk10;
    int unk14;
    void *unk18;
} N801546C0;
typedef struct HdTgt { char pad[0x18]; struct Nd *node; } HdTgt;
typedef struct Hd { char pad0[8]; u32 flags; f32 val; char pad1[8]; HdTgt *tgt; } Hd;
typedef struct { char pad[4]; char a[0xC]; s32 robjdesc; } Src80156308;
typedef struct { char pad[0x1C]; u32 robj; } Dst80156308;
typedef struct Nd { u8 pad0[8]; struct Nd *next; struct Nd *parent; struct Nd *child; u32 flags; s32 val; } Nd;
void HSD_AObjRemove(void *);
typedef struct Obj8013F8EC {
    char pad[0x14];
    void *unk14;
    void *unk18;
} Obj8013F8EC;
void HSD_AObjRemove(void *);
void HSD_AObjRemove(void *);
void HSD_AObjRemove();
void HSD_AObjRemove(Obj8013F8EC *arg0);
extern void HSD_WObjGetPosition();
void HSD_RObjAddAnimAll(N801546C0 *a, N801546C0 *b);
typedef struct V3_6480 { s32 a, b, c; } V3_6480;
void HSD_WObjReqAnim(void *arg0, f32 farg0) {
    if (arg0 != NULL) {
        HSD_AObjReqAnim(M2C_FIELD(arg0, void **, 0x18), farg0);
        HSD_RObjReqAnimAll(M2C_FIELD(arg0, void **, 0x1C), farg0);
    }
}

void HSD_WObjAddAnim(u32 *arg0, s32 *arg1) {
    void HSD_AObjRemove();
    void HSD_RObjAddAnimAll(s32, s32);
    if (arg0 != NULL && arg1 != NULL) {
        if (arg0[6] != 0) {
            HSD_AObjRemove(arg0[6]);
        }
        arg0[6] = HSD_AObjLoadDesc(arg1[0]);
        HSD_RObjAddAnimAll(arg0[7], arg1[1]);
    }
}

void WObjUpdateFunc(F170A *arg0, s32 arg1, f32 *arg2) {
    extern void HSD_WObjSetPositionX(void *, f32);
    extern void HSD_WObjSetPositionY(void *, f32);
    extern void HSD_WObjSetPositionZ(void *, f32);
    extern char lbl_801A6F14[];
    extern char lbl_801A6F20[];
    extern char lbl_801FF298;
    extern char lbl_801FF2A0;
    u8 sp14[0xC];
    F170C *temp;
    f32 *val = arg2;
    F170A *self = arg0;

    if (self != NULL) {
        switch (arg1) {
        case 4:
            if (*val < 0.0) {
                *val = 0.0f;
            }
            if (1.0 < *val) {
                *val = 1.0f;
            }
            if (self->aobj == NULL) {
                __assert(&lbl_801FF298, 0x98, lbl_801A6F14);
            }
            temp = self->aobj->f18;
            if (temp == NULL) {
                __assert(&lbl_801FF298, 0x9A, &lbl_801FF2A0);
            }
            if (temp->f18 == 0) {
                __assert(&lbl_801FF298, 0x9B, lbl_801A6F20);
            }
            splArcLengthPoint(sp14, temp->f18, *val);
            HSD_WObjSetPosition(self, (s32) sp14);
            self->flags |= 1;
            break;
        case 5:
            HSD_WObjSetPositionX(self, *val);
            break;
        case 6:
            HSD_WObjSetPositionY(self, *val);
            break;
        case 7:
            HSD_WObjSetPositionZ(self, *val);
            break;
        }
    }
}

void HSD_WObjInterpretAnim(void *arg0) {
    if (arg0 != NULL) {
        HSD_AObjInterpretAnim(M2C_FIELD(arg0, s32 *, 0x18), arg0, M2C_FIELD(M2C_FIELD(arg0, void **, 0), s32 *, 0x40));
        HSD_RObjAnimAll((void *) M2C_FIELD(arg0, s32 *, 0x1C));
    }
}

s32 WObjLoad(Dst80156308 *arg0, Src80156308 *arg1) {
    HSD_WObjSetPosition(arg0, (s32)arg1->a);
    if (arg0->robj != 0) {
        HSD_RObjRemoveAll(arg0->robj);
    }
    arg0->robj = HSD_RObjLoadDesc(arg1->robjdesc);
    HSD_RObjResolveRefsAll(arg0->robj, arg1->robjdesc);
    return 0;
}

void HSD_WObjInit(Dst80156308 *arg0, Src80156308 *arg1) {
    if (arg0 == NULL || arg1 == NULL) {
        return;
    }
    HSD_WObjSetPosition(arg0, (s32)arg1->a);
    if (arg0->robj != 0) {
        HSD_RObjRemoveAll(arg0->robj);
    }
    arg0->robj = HSD_RObjLoadDesc(arg1->robjdesc);
    HSD_RObjResolveRefsAll(arg0->robj, arg1->robjdesc);
}

void **HSD_WObjLoadDesc(void **arg0) {
    extern char lbl_801FF298;
    extern char lbl_801FF2A4;
    void **var_r31;

    if (arg0 != NULL) {
        if ((*arg0 == NULL) || (hsdSearchClassInfo((s32) *arg0) == 0U)) {
            var_r31 = (void **) HSD_WObjAlloc();
        } else {
            var_r31 = (void **) hsdNew();
            if (var_r31 == NULL) {
                __assert(&lbl_801FF298, 0x104, &lbl_801FF2A4);
            }
        }
        ((void (*)(void *, void *))((void **)*var_r31)[0x3C / 4])(var_r31, arg0);
        return var_r31;
    }
    return NULL;
}

void HSD_WObjSetPosition(void *arg0, s32 arg1_) {
    V3_6480 *arg1 = (V3_6480 *)arg1_;
    if (arg0 == NULL || arg1 == NULL) {
        return;
    }
    *(V3_6480 *)((char *)arg0 + 0xC) = *arg1;
    M2C_FIELD(arg0, u32 *, 8) |= 2;
    M2C_FIELD(arg0, u32 *, 8) &= ~1;
}

extern char lbl_801FF2AC;
extern char lbl_801FF2B4;
typedef V3_6480 V3_6744;
void HSD_WObjSetPositionX(Hd *h, f32 farg0) {
    Nd *o;
    if (h != NULL) {
        if (h->flags & 1) {
            if (h->tgt != NULL && (o = h->tgt->node) != NULL) {
                if (o != NULL) {
                    u32 fl;
                    s32 r;
                    if (o == NULL) {
                        __assert(&lbl_801FF2AC, 0x232, &lbl_801FF2B4);
                    }
                    fl = o->flags;
                    r = (!(fl & 0x800000) && (fl & 0x40));
                    if (r != 0) {
                        HSD_JObjSetupMatrixSub(o);
                    }
                }
                PSMTXMultVec((f32 (*)[4]) ((char *)o + 0x44), (Vec *) &h->val, (Vec *) &h->val);
            }
            h->flags &= ~1;
        }
        h->val = farg0;
        h->flags |= 2;
    }
}

void HSD_WObjSetPositionY(Hd *h, f32 farg0) {
    Nd *o;
    if (h != NULL) {
        if (h->flags & 1) {
            if (h->tgt != NULL && (o = h->tgt->node) != NULL) {
                if (o != NULL) {
                    u32 fl;
                    s32 r;
                    if (o == NULL) {
                        __assert(&lbl_801FF2AC, 0x232, &lbl_801FF2B4);
                    }
                    fl = o->flags;
                    r = (!(fl & 0x800000) && (fl & 0x40));
                    if (r != 0) {
                        HSD_JObjSetupMatrixSub(o);
                    }
                }
                PSMTXMultVec((f32 (*)[4]) ((char *)o + 0x44), (Vec *) &h->val, (Vec *) &h->val);
            }
            h->flags &= ~1;
        }
        *(f32 *)((char *)h + 0x10) = farg0;
        h->flags |= 2;
    }
}

void HSD_WObjSetPositionZ(Hd *h, f32 farg0) {
    Nd *o;
    if (h != NULL) {
        if (h->flags & 1) {
            if (h->tgt != NULL && (o = h->tgt->node) != NULL) {
                if (o != NULL) {
                    u32 fl;
                    s32 r;
                    if (o == NULL) {
                        __assert(&lbl_801FF2AC, 0x232, &lbl_801FF2B4);
                    }
                    fl = o->flags;
                    r = (!(fl & 0x800000) && (fl & 0x40));
                    if (r != 0) {
                        HSD_JObjSetupMatrixSub(o);
                    }
                }
                PSMTXMultVec((f32 (*)[4]) ((char *)o + 0x44), (Vec *) &h->val, (Vec *) &h->val);
            }
            h->flags &= ~1;
        }
        *(f32 *)((char *)h + 0x14) = farg0;
        h->flags |= 2;
    }
}

void HSD_WObjGetPosition(Hd *h, V3_6744 *out) {
    Nd *o;
    if (h == NULL || out == NULL) {
        return;
    }
    if (h->flags & 1) {
        if (h->tgt != NULL && (o = h->tgt->node) != NULL) {
            if (o != NULL) {
                u32 fl;
                s32 r;
                if (o == NULL) {
                    __assert(&lbl_801FF2AC, 0x232, &lbl_801FF2B4);
                }
                fl = o->flags;
                r = (!(fl & 0x800000) && (fl & 0x40));
                if (r != 0) {
                    HSD_JObjSetupMatrixSub(o);
                }
            }
            PSMTXMultVec((f32 (*)[4]) ((char *)o + 0x44), (Vec *) &h->val, (Vec *) &h->val);
        }
        h->flags &= ~1;
    }
    *out = *(V3_6744 *)((char *)h + 0xC);
}

f32 HSD_WObjGetPositionX(Hd *h) {
    Nd *o;
    if (h == NULL) {
        return 3.4028235e38f;
    }
    if (h->flags & 1) {
        if (h->tgt != NULL && (o = h->tgt->node) != NULL) {
            if (o != NULL) {
                u32 fl;
                s32 r;
                if (o == NULL) {
                    __assert(&lbl_801FF2AC, 0x232, &lbl_801FF2B4);
                }
                fl = o->flags;
                r = (!(fl & 0x800000) && (fl & 0x40));
                if (r != 0) {
                    HSD_JObjSetupMatrixSub(o);
                }
            }
            PSMTXMultVec((f32 (*)[4]) ((char *)o + 0x44), (Vec *) &h->val, (Vec *) &h->val);
        }
        h->flags &= ~1;
    }
    return h->val;
}

f32 HSD_WObjGetPositionY(Hd *h) {
    Nd *o;
    if (h == NULL) {
        return 3.4028235e38f;
    }
    if (h->flags & 1) {
        if (h->tgt != NULL && (o = h->tgt->node) != NULL) {
            if (o != NULL) {
                u32 fl;
                s32 r;
                if (o == NULL) {
                    __assert(&lbl_801FF2AC, 0x232, &lbl_801FF2B4);
                }
                fl = o->flags;
                r = (!(fl & 0x800000) && (fl & 0x40));
                if (r != 0) {
                    HSD_JObjSetupMatrixSub(o);
                }
            }
            PSMTXMultVec((f32 (*)[4]) ((char *)o + 0x44), (Vec *) &h->val, (Vec *) &h->val);
        }
        h->flags &= ~1;
    }
    return *(f32 *)((char *)h + 0x10);
}

f32 HSD_WObjGetPositionZ(Hd *h) {
    Nd *o;
    if (h == NULL) {
        return 3.4028235e38f;
    }
    if (h->flags & 1) {
        if (h->tgt != NULL && (o = h->tgt->node) != NULL) {
            if (o != NULL) {
                u32 fl;
                s32 r;
                if (o == NULL) {
                    __assert(&lbl_801FF2AC, 0x232, &lbl_801FF2B4);
                }
                fl = o->flags;
                r = (!(fl & 0x800000) && (fl & 0x40));
                if (r != 0) {
                    HSD_JObjSetupMatrixSub(o);
                }
            }
            PSMTXMultVec((f32 (*)[4]) ((char *)o + 0x44), (Vec *) &h->val, (Vec *) &h->val);
        }
        h->flags &= ~1;
    }
    return *(f32 *)((char *)h + 0x14);
}

void wobjAddPositionX(Hd *h, f32 farg0) {
    Nd *o;
    if (h != NULL) {
        if (h->flags & 1) {
            if (h->tgt != NULL && (o = h->tgt->node) != NULL) {
                if (o != NULL) {
                    u32 fl;
                    s32 r;
                    if (o == NULL) {
                        __assert(&lbl_801FF2AC, 0x232, &lbl_801FF2B4);
                    }
                    fl = o->flags;
                    r = (!(fl & 0x800000) && (fl & 0x40));
                    if (r != 0) {
                        HSD_JObjSetupMatrixSub(o);
                    }
                }
                PSMTXMultVec((f32 (*)[4]) ((char *)o + 0x44), (Vec *) &h->val, (Vec *) &h->val);
            }
            h->flags &= ~1;
        }
        *(f32 *)((char *)h + 0xC) += farg0;
    }
}

void wobjAddPositionY(Hd *h, f32 farg0) {
    Nd *o;
    if (h != NULL) {
        if (h->flags & 1) {
            if (h->tgt != NULL && (o = h->tgt->node) != NULL) {
                if (o != NULL) {
                    u32 fl;
                    s32 r;
                    if (o == NULL) {
                        __assert(&lbl_801FF2AC, 0x232, &lbl_801FF2B4);
                    }
                    fl = o->flags;
                    r = (!(fl & 0x800000) && (fl & 0x40));
                    if (r != 0) {
                        HSD_JObjSetupMatrixSub(o);
                    }
                }
                PSMTXMultVec((f32 (*)[4]) ((char *)o + 0x44), (Vec *) &h->val, (Vec *) &h->val);
            }
            h->flags &= ~1;
        }
        *(f32 *)((char *)h + 0x10) += farg0;
    }
}

void wobjAddPositionZ(Hd *h, f32 farg0) {
    Nd *o;
    if (h != NULL) {
        if (h->flags & 1) {
            if (h->tgt != NULL && (o = h->tgt->node) != NULL) {
                if (o != NULL) {
                    u32 fl;
                    s32 r;
                    if (o == NULL) {
                        __assert(&lbl_801FF2AC, 0x232, &lbl_801FF2B4);
                    }
                    fl = o->flags;
                    r = (!(fl & 0x800000) && (fl & 0x40));
                    if (r != 0) {
                        HSD_JObjSetupMatrixSub(o);
                    }
                }
                PSMTXMultVec((f32 (*)[4]) ((char *)o + 0x44), (Vec *) &h->val, (Vec *) &h->val);
            }
            h->flags &= ~1;
        }
        *(f32 *)((char *)h + 0x14) += farg0;
    }
}

s32 HSD_WObjAlloc(void) {
    extern char hsdWObj[];
    extern M2C_UNK lbl_801FF298;
    extern M2C_UNK lbl_801FF2A4;
    extern char *wobjDefaultClass;
    void *var_r31;

    var_r31 = (void *) hsdNew(wobjDefaultClass ? wobjDefaultClass : hsdWObj);
    if (var_r31 == NULL) {
        __assert(&lbl_801FF298, 0x257, &lbl_801FF2A4);
    }
    return (s32)var_r31;
}

void WObjRelease(void *self) {
    extern char hsdWObj[];
    HSD_RObjRemoveAll((u32) (*(void **)((char *)self + 0x1C)));
    HSD_AObjRemove(*(void **)((char *)self + 0x18));
    (*(void (**)(void *))(*(char **)(hsdWObj + 0x14) + 0x30))(self);
}

extern char hsdWObj[];
extern u32 wobjDefaultClass;
void WObjAmnesia(u32 self) {
    if (self == wobjDefaultClass) {
        wobjDefaultClass = 0;
    }
    (*(void (**)(u32))(*(char **)(hsdWObj + 0x14) + 0x38))(self);
}

void WObjInfoInit(void) {
    extern char hsdWObj[];
    extern char hsdObj[];
    void WObjLoad(void *);
    void WObjUpdateFunc(void *);
    hsdInitClassInfo(hsdWObj, hsdObj, hsdWObj + 0x84, hsdWObj + 0x9C, 0x44, 0x20);
    *(void **)(hsdWObj + 0x30) = WObjRelease;
    *(void **)(hsdWObj + 0x38) = WObjAmnesia;
    *(void **)(hsdWObj + 0x3C) = WObjLoad;
    *(void **)(hsdWObj + 0x40) = WObjUpdateFunc;
}
