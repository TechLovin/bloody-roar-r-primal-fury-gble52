/* 0x801560B8-0x80156E5C. File name from an assert. */
#include "common.h"

extern void fn_801545D4(void *);
extern void fn_8013F5B0();
extern void fn_8014D598(void *);
extern void fn_801615F4(void *, int, void *);
extern void fn_801615F4(void *, int, void *);
extern void fn_801615F4(void *, int, void *);
typedef struct F170C { u8 pad[0x18]; u32 f18; } F170C;
typedef struct F170B { u8 pad[0x18]; F170C *f18; } F170B;
typedef struct F170A { u8 pad0[8]; u32 f8; u8 padC[0xC]; F170B *f18; } F170A;
extern s32 fn_8013F7BC(s32);
typedef struct N801546C0 {
    struct N801546C0 *next;
    int unk4;
    void *unk8;
    void *unkC;
    int unk10;
    int unk14;
    void *unk18;
} N801546C0;
void fn_801615F4(void *, int, void *);
typedef struct HdTgt { char pad[0x18]; struct Nd *node; } HdTgt;
typedef struct Hd { char pad0[8]; u32 flags; f32 val; char pad1[8]; HdTgt *tgt; } Hd;
typedef struct { char pad[4]; char a[0xC]; s32 unk10; } Src80156308;
typedef struct { char pad[0x1C]; u32 unk1C; } Dst80156308;
typedef struct Nd { u8 pad0[8]; struct Nd *next; struct Nd *parent; struct Nd *child; u32 flags; s32 val; } Nd;
void fn_8013F8EC(void *);
typedef struct Obj8013F8EC {
    char pad[0x14];
    void *unk14;
    void *unk18;
} Obj8013F8EC;
void fn_8015A960(void *, void *, void *, void *, int, int);
void fn_8013F8EC(void *);
void fn_8013F8EC(void *);
void fn_8013F8EC();
s32 fn_8013F7BC(s32);
void fn_8013F570(void *, f32);
void fn_8013F570(void *arg0, f32 farg0);
void fn_8013F5B0(s32 arg0, void *arg1, s32 arg2);
s32 fn_8013F7BC(s32 a0);
void fn_8013F8EC(Obj8013F8EC *arg0);
void fn_801562C0(void *);
extern void fn_80156744();
extern u32 fn_801553E8(s32);
void fn_8014D598(void *arg0);
extern void fn_8014D598(void *);
void fn_80152B90(s32 arg0, s32 arg1);
void fn_801545D4(void *arg0);
void fn_801546C0(void *arg0, f32 farg0);
void fn_8015472C(N801546C0 *a, N801546C0 *b);
void fn_801552C8(u32 arg0, s32 arg1);
u32 fn_801553E8(s32 a0);
void fn_80155530(u32 arg0);
typedef struct V3_6480 { s32 a, b, c; } V3_6480;
void fn_801546C0(void *, f32);
void fn_801560B8(void *arg0, f32 farg0) {
    if (arg0 != NULL) {
        fn_8013F570(M2C_FIELD(arg0, void **, 0x18), farg0);
        fn_801546C0(M2C_FIELD(arg0, void **, 0x1C), farg0);
    }
}

void fn_80156108(u32 *arg0, s32 *arg1) {
    u32 fn_8013F7BC(s32);
    void fn_8013F8EC();
    void fn_8015472C(s32, s32);
    if (arg0 != NULL && arg1 != NULL) {
        if (arg0[6] != 0) {
            fn_8013F8EC(arg0[6]);
        }
        arg0[6] = fn_8013F7BC(arg1[0]);
        fn_8015472C(arg0[7], arg1[1]);
    }
}

void fn_80156170(F170A *arg0, s32 arg1, f32 *arg2) {
    extern void fn_80152B90(void *, u32, f32);
    extern void fn_80156480(void *, void *);
    extern void fn_801564C8(void *, f32);
    extern void fn_8015659C(void *, f32);
    extern void fn_80156670(void *, f32);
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
            if (self->f18 == NULL) {
                fn_801615F4(&lbl_801FF298, 0x98, lbl_801A6F14);
            }
            temp = self->f18->f18;
            if (temp == NULL) {
                fn_801615F4(&lbl_801FF298, 0x9A, &lbl_801FF2A0);
            }
            if (temp->f18 == 0) {
                fn_801615F4(&lbl_801FF298, 0x9B, lbl_801A6F20);
            }
            fn_80152B90(sp14, temp->f18, *val);
            fn_80156480(self, sp14);
            self->f8 |= 1;
            break;
        case 5:
            fn_801564C8(self, *val);
            break;
        case 6:
            fn_8015659C(self, *val);
            break;
        case 7:
            fn_80156670(self, *val);
            break;
        }
    }
}

void fn_801562C0(void *arg0) {
    M2C_UNK fn_801545D4(s32);
    if (arg0 != NULL) {
        fn_8013F5B0(M2C_FIELD(arg0, s32 *, 0x18), arg0, M2C_FIELD(M2C_FIELD(arg0, void **, 0), s32 *, 0x40));
        fn_801545D4(M2C_FIELD(arg0, s32 *, 0x1C));
    }
}

void fn_80155530(u32);
void fn_801552C8(u32, s32);
extern void fn_80156480(void *, s32);
s32 fn_80156308(Dst80156308 *arg0, Src80156308 *arg1) {
    fn_80156480(arg0, (s32)arg1->a);
    if (arg0->unk1C != 0) {
        fn_80155530(arg0->unk1C);
    }
    arg0->unk1C = fn_801553E8(arg1->unk10);
    fn_801552C8(arg0->unk1C, arg1->unk10);
    return 0;
}

void fn_80156370(Dst80156308 *arg0, Src80156308 *arg1) {
    if (arg0 == NULL || arg1 == NULL) {
        return;
    }
    fn_80156480(arg0, (s32)arg1->a);
    if (arg0->unk1C != 0) {
        fn_80155530(arg0->unk1C);
    }
    arg0->unk1C = fn_801553E8(arg1->unk10);
    fn_801552C8(arg0->unk1C, arg1->unk10);
}

void **fn_801563E8(void **arg0) {
    extern u32 fn_8015B148();
    extern void **fn_8015B08C();
    extern void **fn_80156CE8();
    extern void fn_801615F4(void *, int, void *);
    extern char lbl_801FF298;
    extern char lbl_801FF2A4;
    void **var_r31;

    if (arg0 != NULL) {
        if ((*arg0 == NULL) || (fn_8015B148(*arg0) == 0U)) {
            var_r31 = fn_80156CE8();
        } else {
            var_r31 = fn_8015B08C();
            if (var_r31 == NULL) {
                fn_801615F4(&lbl_801FF298, 0x104, &lbl_801FF2A4);
            }
        }
        ((void (*)(void *, void *))((void **)*var_r31)[0x3C / 4])(var_r31, arg0);
        return var_r31;
    }
    return NULL;
}

void fn_80156480(void *arg0, s32 arg1_) {
    V3_6480 *arg1 = (V3_6480 *)arg1_;
    if (arg0 == NULL || arg1 == NULL) {
        return;
    }
    *(V3_6480 *)((char *)arg0 + 0xC) = *arg1;
    M2C_FIELD(arg0, u32 *, 8) |= 2;
    M2C_FIELD(arg0, u32 *, 8) &= ~1;
}

extern char lbl_801FF2AC, lbl_801FF2B4;
typedef V3_6480 V3_6744;
extern void fn_8014D598(void *);
extern void PSMTXMultVec(void *, void *, void *);
void fn_801564C8(Hd *h, f32 farg0) {
    Nd *o;
    if (h != NULL) {
        if (h->flags & 1) {
            if (h->tgt != NULL && (o = h->tgt->node) != NULL) {
                if (o != NULL) {
                    u32 fl;
                    s32 r;
                    if (o == NULL) {
                        fn_801615F4(&lbl_801FF2AC, 0x232, &lbl_801FF2B4);
                    }
                    fl = o->flags;
                    r = (!(fl & 0x800000) && (fl & 0x40));
                    if (r != 0) {
                        fn_8014D598(o);
                    }
                }
                PSMTXMultVec((char *)o + 0x44, &h->val, &h->val);
            }
            h->flags &= ~1;
        }
        h->val = farg0;
        h->flags |= 2;
    }
}

void fn_8015659C(Hd *h, f32 farg0) {
    Nd *o;
    if (h != NULL) {
        if (h->flags & 1) {
            if (h->tgt != NULL && (o = h->tgt->node) != NULL) {
                if (o != NULL) {
                    u32 fl;
                    s32 r;
                    if (o == NULL) {
                        fn_801615F4(&lbl_801FF2AC, 0x232, &lbl_801FF2B4);
                    }
                    fl = o->flags;
                    r = (!(fl & 0x800000) && (fl & 0x40));
                    if (r != 0) {
                        fn_8014D598(o);
                    }
                }
                PSMTXMultVec((char *)o + 0x44, &h->val, &h->val);
            }
            h->flags &= ~1;
        }
        *(f32 *)((char *)h + 0x10) = farg0;
        h->flags |= 2;
    }
}

void fn_80156670(Hd *h, f32 farg0) {
    Nd *o;
    if (h != NULL) {
        if (h->flags & 1) {
            if (h->tgt != NULL && (o = h->tgt->node) != NULL) {
                if (o != NULL) {
                    u32 fl;
                    s32 r;
                    if (o == NULL) {
                        fn_801615F4(&lbl_801FF2AC, 0x232, &lbl_801FF2B4);
                    }
                    fl = o->flags;
                    r = (!(fl & 0x800000) && (fl & 0x40));
                    if (r != 0) {
                        fn_8014D598(o);
                    }
                }
                PSMTXMultVec((char *)o + 0x44, &h->val, &h->val);
            }
            h->flags &= ~1;
        }
        *(f32 *)((char *)h + 0x14) = farg0;
        h->flags |= 2;
    }
}

void fn_80156744(Hd *h, V3_6744 *out) {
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
                    fn_801615F4(&lbl_801FF2AC, 0x232, &lbl_801FF2B4);
                }
                fl = o->flags;
                r = (!(fl & 0x800000) && (fl & 0x40));
                if (r != 0) {
                    fn_8014D598(o);
                }
            }
            PSMTXMultVec((char *)o + 0x44, &h->val, &h->val);
        }
        h->flags &= ~1;
    }
    *out = *(V3_6744 *)((char *)h + 0xC);
}

f32 fn_8015682C(Hd *h) {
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
                    fn_801615F4(&lbl_801FF2AC, 0x232, &lbl_801FF2B4);
                }
                fl = o->flags;
                r = (!(fl & 0x800000) && (fl & 0x40));
                if (r != 0) {
                    fn_8014D598(o);
                }
            }
            PSMTXMultVec((char *)o + 0x44, &h->val, &h->val);
        }
        h->flags &= ~1;
    }
    return h->val;
}

f32 fn_801568F0(Hd *h) {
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
                    fn_801615F4(&lbl_801FF2AC, 0x232, &lbl_801FF2B4);
                }
                fl = o->flags;
                r = (!(fl & 0x800000) && (fl & 0x40));
                if (r != 0) {
                    fn_8014D598(o);
                }
            }
            PSMTXMultVec((char *)o + 0x44, &h->val, &h->val);
        }
        h->flags &= ~1;
    }
    return *(f32 *)((char *)h + 0x10);
}

f32 fn_801569B4(Hd *h) {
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
                    fn_801615F4(&lbl_801FF2AC, 0x232, &lbl_801FF2B4);
                }
                fl = o->flags;
                r = (!(fl & 0x800000) && (fl & 0x40));
                if (r != 0) {
                    fn_8014D598(o);
                }
            }
            PSMTXMultVec((char *)o + 0x44, &h->val, &h->val);
        }
        h->flags &= ~1;
    }
    return *(f32 *)((char *)h + 0x14);
}

void fn_80156A78(Hd *h, f32 farg0) {
    Nd *o;
    if (h != NULL) {
        if (h->flags & 1) {
            if (h->tgt != NULL && (o = h->tgt->node) != NULL) {
                if (o != NULL) {
                    u32 fl;
                    s32 r;
                    if (o == NULL) {
                        fn_801615F4(&lbl_801FF2AC, 0x232, &lbl_801FF2B4);
                    }
                    fl = o->flags;
                    r = (!(fl & 0x800000) && (fl & 0x40));
                    if (r != 0) {
                        fn_8014D598(o);
                    }
                }
                PSMTXMultVec((char *)o + 0x44, &h->val, &h->val);
            }
            h->flags &= ~1;
        }
        *(f32 *)((char *)h + 0xC) += farg0;
    }
}

void fn_80156B48(Hd *h, f32 farg0) {
    Nd *o;
    if (h != NULL) {
        if (h->flags & 1) {
            if (h->tgt != NULL && (o = h->tgt->node) != NULL) {
                if (o != NULL) {
                    u32 fl;
                    s32 r;
                    if (o == NULL) {
                        fn_801615F4(&lbl_801FF2AC, 0x232, &lbl_801FF2B4);
                    }
                    fl = o->flags;
                    r = (!(fl & 0x800000) && (fl & 0x40));
                    if (r != 0) {
                        fn_8014D598(o);
                    }
                }
                PSMTXMultVec((char *)o + 0x44, &h->val, &h->val);
            }
            h->flags &= ~1;
        }
        *(f32 *)((char *)h + 0x10) += farg0;
    }
}

void fn_80156C18(Hd *h, f32 farg0) {
    Nd *o;
    if (h != NULL) {
        if (h->flags & 1) {
            if (h->tgt != NULL && (o = h->tgt->node) != NULL) {
                if (o != NULL) {
                    u32 fl;
                    s32 r;
                    if (o == NULL) {
                        fn_801615F4(&lbl_801FF2AC, 0x232, &lbl_801FF2B4);
                    }
                    fl = o->flags;
                    r = (!(fl & 0x800000) && (fl & 0x40));
                    if (r != 0) {
                        fn_8014D598(o);
                    }
                }
                PSMTXMultVec((char *)o + 0x44, &h->val, &h->val);
            }
            h->flags &= ~1;
        }
        *(f32 *)((char *)h + 0x14) += farg0;
    }
}

s32 fn_80156CE8(void) {
    extern void *fn_8015B08C();
    extern M2C_UNK fn_801615F4(M2C_UNK *, M2C_UNK, M2C_UNK *);
    extern char lbl_801A6ED0[];
    extern M2C_UNK lbl_801FF298;
    extern M2C_UNK lbl_801FF2A4;
    extern char *lbl_801FFF98;
    void *var_r31;

    var_r31 = fn_8015B08C(lbl_801FFF98 ? lbl_801FFF98 : lbl_801A6ED0);
    if (var_r31 == NULL) {
        fn_801615F4(&lbl_801FF298, 0x257, &lbl_801FF2A4);
    }
    return (s32)var_r31;
}

void fn_80156D44(void *self) {
    extern char lbl_801A6ED0[];
    extern void fn_80155530(void *);
    fn_80155530(*(void **)((char *)self + 0x1C));
    fn_8013F8EC(*(void **)((char *)self + 0x18));
    (*(void (**)(void *))(*(char **)(lbl_801A6ED0 + 0x14) + 0x30))(self);
}

extern char lbl_801A6ED0[];
extern u32 lbl_801FFF98;
void fn_80156D98(u32 self);
void fn_80156D98(u32 self) {
    if (self == lbl_801FFF98) {
        lbl_801FFF98 = 0;
    }
    (*(void (**)(u32))(*(char **)(lbl_801A6ED0 + 0x14) + 0x38))(self);
}

void fn_80156DE0(void) {
    extern char lbl_801A6ED0[];
    extern char lbl_801A71B0[];
    void fn_8015A960(void *, void *, void *, void *, int, int);
    void fn_80156D44(void *);
    void fn_80156D98(void *);
    void fn_80156308(void *);
    void fn_80156170(void *);
    fn_8015A960(lbl_801A6ED0, lbl_801A71B0, lbl_801A6ED0 + 0x84, lbl_801A6ED0 + 0x9C, 0x44, 0x20);
    *(void **)(lbl_801A6ED0 + 0x30) = fn_80156D44;
    *(void **)(lbl_801A6ED0 + 0x38) = fn_80156D98;
    *(void **)(lbl_801A6ED0 + 0x3C) = fn_80156308;
    *(void **)(lbl_801A6ED0 + 0x40) = fn_80156170;
}
