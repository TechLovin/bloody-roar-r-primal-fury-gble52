/* 0x800C9C24-0x800CA500. Original file name, from an assert; boundaries from constant pools. */
#include "common.h"

typedef struct S9E4C {
    s32 count;
    s32 type;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    s32 items[1];
} S9E4C;
typedef struct S9E4C *A9E4C;
typedef struct Unk911F8 { struct Unk911F8 *prev; struct Unk911F8 *next; s32 a; u32 flags; s32 (*cb)(void); } Unk911F8;
extern char lbl_801A8760[];
extern void __assert(void *, int, void *);
void fn_800077F8();
s32 fn_80007DC4(s32 arg0, s32 arg1);
void fn_80008040(s32 arg0, s32 arg1);
extern void fn_800077F8(void *, s32);
extern s32 fn_800911F8(s32 arg0, Unk911F8 *arg1, u32 arg2, s32 (*arg3)(void));
extern void GXInitTexObj(void *, s32, u16, u16, u16, s32, s32, s32);
extern void GXLoadTexObj(void *, s32);
void fn_800C9C24(void) {
    s32 fn_80007DC4(M2C_UNK, M2C_UNK);
    s32 fn_80008040(M2C_UNK, M2C_UNK);
    extern s32 lbl_801FF834;
    extern s32 lbl_801FF838;
    extern s32 lbl_801FF83C;
    extern s32 lbl_801FF840;
    extern s32 lbl_801FF844;
    extern s32 lbl_801FF848;
    extern s32 lbl_801FF84C;
    extern s32 lbl_801FF850;
    extern s32 lbl_801FF854;
    extern s32 lbl_801FF858;
    extern s32 lbl_801FF85C;
    extern s32 lbl_801FF860;
    extern s32 lbl_801FF864;
    extern s32 lbl_801FF868;
    extern s32 lbl_801FF86C;
    extern s32 lbl_801FF870;
    extern s32 lbl_801FF874;
    lbl_801FF874 = fn_80008040(0x3C, 0x70);
    lbl_801FF870 = fn_80008040(0x18, 0x78);
    lbl_801FF86C = fn_80008040(0x10, 0x38);
    lbl_801FF868 = fn_80008040(0x10, 0x11C);
    lbl_801FF864 = fn_80008040(0x10, 0x48);
    lbl_801FF860 = fn_80008040(0x18, 0x58);
    lbl_801FF85C = fn_80008040(0x18, 0x70);
    lbl_801FF858 = fn_80008040(0x28, 0x90);
    lbl_801FF854 = fn_80007DC4(0x320, 0x18);
    lbl_801FF850 = fn_80007DC4(0x12C, 0x70);
    lbl_801FF84C = fn_80007DC4(0x78, 0x44);
    lbl_801FF848 = fn_80007DC4(0x8C, 0x70);
    lbl_801FF844 = fn_80007DC4(0x8C, 0x10);
    lbl_801FF840 = fn_80007DC4(0x78, 0xA4);
    lbl_801FF83C = fn_80007DC4(0x190, 0x48);
    lbl_801FF838 = fn_80007DC4(4, 0x14);
    lbl_801FF834 = fn_80007DC4(0x20, 0x40);
}

void fn_800C9D50(void) {
    M2C_UNK fn_800077F8(void *, s32);
    extern char lbl_801A8760[];
    extern s32 lbl_801FF834, lbl_801FF838, lbl_801FF83C, lbl_801FF840, lbl_801FF844, lbl_801FF848, lbl_801FF84C, lbl_801FF850, lbl_801FF854, lbl_801FF858, lbl_801FF85C, lbl_801FF860, lbl_801FF864, lbl_801FF868, lbl_801FF86C, lbl_801FF870, lbl_801FF874;
    fn_800077F8(lbl_801A8760, lbl_801FF874);
    fn_800077F8(lbl_801A8760, lbl_801FF870);
    fn_800077F8(lbl_801A8760, lbl_801FF86C);
    fn_800077F8(lbl_801A8760, lbl_801FF868);
    fn_800077F8(lbl_801A8760, lbl_801FF864);
    fn_800077F8(lbl_801A8760, lbl_801FF860);
    fn_800077F8(lbl_801A8760, lbl_801FF85C);
    fn_800077F8(lbl_801A8760, lbl_801FF858);
    fn_800077F8(lbl_801A8760, lbl_801FF854);
    fn_800077F8(lbl_801A8760, lbl_801FF850);
    fn_800077F8(lbl_801A8760, lbl_801FF84C);
    fn_800077F8(lbl_801A8760, lbl_801FF848);
    fn_800077F8(lbl_801A8760, lbl_801FF844);
    fn_800077F8(lbl_801A8760, lbl_801FF840);
    fn_800077F8(lbl_801A8760, lbl_801FF83C);
    fn_800077F8(lbl_801A8760, lbl_801FF838);
    fn_800077F8(lbl_801A8760, lbl_801FF834);
}

void fn_800C9E48(void) {

}

extern void GXInitTexObjCI(void *, s32, u16, u16, s32, s32, s32, s32, s32);
extern void GXInitTlutObj(void *, s32, s32, u16);
extern void GXLoadTlut(void *, s32);
extern char lbl_8019A930[];
extern char lbl_801FEE90[1];
void fn_800C9E4C(void *arg0, S9E4C *arg1, s32 arg2, s32 arg3) {
    extern void GXInitTexObj(void *, s32, u16, u16, s32, s32, s32, s32);
    char sp20[16];
    u32 type = arg1->type;

    switch (type) {
    case 8:
    case 9: {
        s32 *p = &arg1->items[arg1->count];
        type = (type == 8) ? 0x10 : 0x100;
        GXInitTlutObj(sp20, p[arg3], arg1->unk8, (u16)type);
        GXLoadTlut(sp20, 0);
        GXInitTexObjCI(arg0, arg1->items[arg2], (u16)arg1->unkC, (u16)arg1->unk10, arg1->type, 0, 0, 0, 0);
        break;
    }
    case 0: case 1: case 2: case 3: case 4: case 5: case 6: case 14:
        GXInitTexObj(arg0, arg1->items[arg2], (u16)arg1->unkC, (u16)arg1->unk10, arg1->type, 0, 0, 0);
        break;
    default:
        __assert(lbl_8019A930, 0x140, lbl_801FEE90);
        break;
    }
}

void fn_800C9F8C(s32 a0, s32 arg1, s32 arg2, s32 arg3) {
    struct S { s32 count; s32 type; s32 f8; s32 fc; s32 f10; s32 f14; s32 items[1]; };
    extern char lbl_8019A930[];
    extern char lbl_801FEE90[1];
    extern void GXInitTexObj(void *, s32, u16, u16, s32, s32, s32, s32);
    extern void GXInitTexObjCI(void *, s32, u16, u16, s32, s32, s32, s32, s32);
    extern void GXLoadTexObj(void *, s32);
    extern void GXInitTlutObj(void *, s32, s32, u16);
    extern void GXLoadTlut(void *, s32);
    extern void __assert(void *, s32, void *);
    char sp40[16];
    char sp20[32];
    s32 *base;
    s32 var;
    struct S *p = (struct S *)a0;

    switch (p->type) {
    case 8: case 9:
        base = &p->items[p->count];
        if ((u32)p->type == 8) {
            var = 0x10;
        } else {
            var = 0x100;
        }
        GXInitTlutObj(sp40, base[arg2], p->f8, var);
        GXLoadTlut(sp40, 0);
        GXInitTexObjCI(sp20, p->items[arg1], (u16)p->fc, (u16)p->f10, p->type, 0, 0, 0, 0);
        break;
    case 0: case 1: case 2: case 3: case 4: case 5: case 6: case 14:
        GXInitTexObj(sp20, p->items[arg1], (u16)p->fc, (u16)p->f10, p->type, 0, 0, 0);
        break;
    default:
        __assert(lbl_8019A930, 0x16C, lbl_801FEE90);
        break;
    }
    GXLoadTexObj(sp20, arg3);
}

extern void fn_800CA2C0(void *, void *);
extern void GXProject(void *, void *, void *, void *, void *, void *, f32, f32, f32);
s32 fn_800CA174(char *p, s32 arg1);
void fn_800CA234(f32 *d, f32 *s, s32 n);
void fn_800CA0D8(char *a, char *b, f32 *c) {
    char sp94[0x30];
    char sp54[0x40];
    char sp34[0x20];
    char sp14[0x20];
    HSD_CObjGetViewingMtx(b, sp94);
    fn_800CA234((f32 *)sp34, (f32 *)sp54, fn_800CA174(b, (s32)sp54));
    fn_800CA2C0(sp14, b);
    GXProject(sp94, sp34, sp14, a, a + 4, a + 8, c[0], c[1], c[2]);
}

extern void C_MTXFrustum(s32, f32, f32, f32, f32, f32, f32);
extern void C_MTXPerspective(s32, f32, f32, f32, f32);
extern void C_MTXOrtho(s32, f32, f32, f32, f32, f32, f32);
s32 fn_800CA174(char *p, s32 arg1) {
    s32 r;
    switch (*(u8 *)(p + 0x50)) {
    case 1:
        r = 0;
        C_MTXPerspective(arg1, *(f32 *)(p + 0x40), *(f32 *)(p + 0x44), *(f32 *)(p + 0x38), *(f32 *)(p + 0x3C));
        break;
    case 2:
        r = 0;
        C_MTXFrustum(arg1, *(f32 *)(p + 0x40), *(f32 *)(p + 0x44), *(f32 *)(p + 0x48), *(f32 *)(p + 0x4C), *(f32 *)(p + 0x38), *(f32 *)(p + 0x3C));
        break;
    case 3:
        r = 1;
        C_MTXOrtho(arg1, *(f32 *)(p + 0x40), *(f32 *)(p + 0x44), *(f32 *)(p + 0x48), *(f32 *)(p + 0x4C), *(f32 *)(p + 0x38), *(f32 *)(p + 0x3C));
        break;
    }
    return r;
}

extern void fn_800CA2C0(void *, void *);
extern void GXProject(void *, void *, void *, void *, void *, void *, f32, f32, f32);
extern f32 lbl_802013C8;
extern f32 lbl_802013CC;
void fn_800CA234(f32 *d, f32 *s, s32 n);
void fn_800CA234(f32 *d, f32 *s, s32 n) {
    switch (n) {
    case 0:
        d[0] = lbl_802013C8;
        d[1] = s[0];
        d[2] = s[2];
        d[3] = s[5];
        d[4] = s[6];
        d[5] = s[10];
        d[6] = s[11];
        break;
    case 1:
        d[0] = lbl_802013CC;
        d[1] = s[0];
        d[2] = s[3];
        d[3] = s[5];
        d[4] = s[7];
        d[5] = s[10];
        d[6] = s[11];
        break;
    }
}

void fn_800CA2C0(void *arg0, void *arg1) {
    extern f32 lbl_802013C8;
    extern f32 lbl_802013CC;
    M2C_FIELD(arg0, f32 *, 0) = (f32) M2C_FIELD(arg1, f32 *, 0xC);
    M2C_FIELD(arg0, f32 *, 4) = (f32) M2C_FIELD(arg1, f32 *, 0x14);
    M2C_FIELD(arg0, f32 *, 8) = (f32) M2C_FIELD(arg1, f32 *, 0x10);
    M2C_FIELD(arg0, f32 *, 0xC) = (f32) M2C_FIELD(arg1, f32 *, 0x18);
    M2C_FIELD(arg0, f32 *, 0x10) = (f32) lbl_802013C8;
    M2C_FIELD(arg0, f32 *, 0x14) = (f32) lbl_802013CC;
}

extern f32 lbl_802013D0;
extern void GXPeekZ(u32, u32, u32 *);
s32 fn_800CA2F4(char *p, f32 *c, u32 arg2) {
    char spB8[0x20];
    f32 sp98[8];
    char sp68[0x30];
    char sp28[0x40];
    f32 o[3];
    u32 sp18[2];
    s32 n;
    f32 t;
    s32 a, b, m;
    HSD_CObjGetViewingMtx((s32)p, sp68);
    switch (*(u8 *)(p + 0x50)) {
    case 1:
        n = 0;
        C_MTXPerspective((s32)sp28, *(f32 *)(p + 0x40), *(f32 *)(p + 0x44), *(f32 *)(p + 0x38), *(f32 *)(p + 0x3C));
        break;
    case 2:
        n = 0;
        C_MTXFrustum((s32)sp28, *(f32 *)(p + 0x40), *(f32 *)(p + 0x44), *(f32 *)(p + 0x48), *(f32 *)(p + 0x4C), *(f32 *)(p + 0x38), *(f32 *)(p + 0x3C));
        break;
    case 3:
        n = 1;
        C_MTXOrtho((s32)sp28, *(f32 *)(p + 0x40), *(f32 *)(p + 0x44), *(f32 *)(p + 0x48), *(f32 *)(p + 0x4C), *(f32 *)(p + 0x38), *(f32 *)(p + 0x3C));
        break;
    }
    fn_800CA234((f32 *)spB8, (f32 *)sp28, n);
    sp98[0] = *(f32 *)(p + 0xC);
    sp98[1] = *(f32 *)(p + 0x14);
    sp98[2] = *(f32 *)(p + 0x10);
    sp98[3] = *(f32 *)(p + 0x18);
    sp98[4] = lbl_802013C8;
    sp98[5] = lbl_802013CC;
    GXProject(sp68, spB8, sp98, &o[0], &o[1], &o[2], c[0], c[1], c[2]);
    if (o[0] < *(f32 *)(p + 0xC) || o[0] > *(f32 *)(p + 0x10)) {
        return 1;
    }
    if (o[1] < *(f32 *)(p + 0x14) || o[1] > *(f32 *)(p + 0x18)) {
        return 1;
    }
    GXPeekZ((s32)o[0], (s32)o[1], &sp18[1]);
    t = lbl_802013D0 * o[2];
    a = __cvt_fp2unsigned(t);
    if (sp18[1] < __cvt_fp2unsigned(t)) {
        b = sp18[1] - a;
        m = b >> 31;
        if ((u32)((m ^ b) - m) > arg2) {
            return 1;
        }
    }
    return 0;
}
