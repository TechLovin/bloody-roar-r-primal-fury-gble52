/* 0x800813F0-0x800876F8. Original file name unknown; boundaries from constant pools. */
#include "common.h"

typedef struct B87130_E { u32 f0; u32 f4; u8 p8[3]; u8 fB; u8 pC[8]; s32 f14; u8 p18[2]; s16 f1A; } B87130_E;
typedef struct B87130_O {
    u8 p0[0x20]; s32 f20; u8 p24[0x14]; struct B87130_O *f38; struct { u8 p[0x14]; s32 f14; } *f3C;
    u8 p40[0xDC]; u32 f11C; u32 f120; u32 f124; u32 f128; u32 f12C; u32 f130; u32 f134;
    u8 p138[0xC]; s16 f144; u8 p146[0x62]; f32 f1A8; u8 p1AC[0x6C]; s32 f218; u8 p21C[0x54];
    s32 f270; s32 f274; u8 p278[0x28]; s32 f2A0; u8 p2A4[8]; s32 f2AC; s32 f2B0; u8 p2B4[0xBA]; u16 f36E;
} B87130_O;
typedef struct B87130_A { u8 p0[0x10]; struct { u8 p[0x38]; B87130_O *o; } *f10; B87130_E *f14; } B87130_A;
typedef struct GSt { s32 pad0[4]; s32 f10; u8 pad14[0x40]; s32 f54; } GSt;
extern GSt lbl_801AAFF8;
typedef struct S836 { u32 f0; u8 pad4[0x20]; u16 f24; u8 pad26[0x12]; u8 *f38; u8 *f3c; u8 *f40; u8 *f44; u8 *f48; u8 *f4c; u8 *f50; u8 *f54; u8 *f58; } S836;
typedef struct LcgObj { s32 pad0[4]; s32 seed; } LcgObj;
extern s16 lbl_801AA1F8[];
void fn_8000885C(s32 arg0, s32 arg1, s32 arg2);
s32 fn_80022EF0(LcgObj *arg0);
s32 fn_8003625C(void *arg0);
void fn_80036294(u8 *arg0, s32 arg1);

unsigned int *fn_800813F0(int a, int b, unsigned int *c) { return c; }

void fn_800835BC(void *a, char *p) {
    s32 v = *(s32 *)(*(char **)((char *)a + 0x10) + 0x38);
    *(s32 *)(p + 0) = 0x1020;
    *(s32 *)(p + 4) = 0;
    *(s16 *)(p + 8) = 0;
    *(s8 *)(p + 0xA) = 0;
    *(s32 *)(p + 0xC) = v;
    *(s16 *)(p + 0x18) = 0;
    *(s16 *)(p + 0x1A) = 0;
    *(s16 *)(p + 0x1C) = 0;
    *(s16 *)(p + 0x1E) = 0;
    *(s16 *)(p + 0x20) = 0;
    *(s16 *)(p + 0x22) = 0;
    *(s16 *)(p + 0x24) = 0;
    *(s16 *)(p + 0x26) = 0;
    *(s16 *)(p + 0x28) = 0;
    *(s16 *)(p + 0x2A) = 0;
    *(s32 *)(p + 0x2C) = 0;
    *(s32 *)(p + 0x30) = 0;
    *(s32 *)(p + 0x34) = 0;
    *(s32 *)(p + 0x38) = 0;
    *(s32 *)(p + 0x3C) = 0;
    *(s32 *)(p + 0x40) = 0;
    *(s32 *)(p + 0x44) = 0;
    *(s32 *)(p + 0x48) = 0;
    *(s32 *)(p + 0x4C) = 0;
    *(s32 *)(p + 0x50) = 0;
    *(s32 *)(p + 0x54) = 0;
    *(s32 *)(p + 0x58) = 0;
}

extern char jumptable_80186C28[];
void fn_8008363C(void *unused, void **p) {
    char *t = jumptable_80186C28;
    p[0xB] = t + 0x528;
    p[0xC] = t + 0x448;
    p[0xD] = t + 0x458;
    p[0xE] = t + 0x498;
    p[0xF] = t + 0x4A8;
    p[0x10] = t + 0x4B8;
    p[0x11] = t + 0x4C8;
    p[0x12] = t + 0x4D8;
    p[0x13] = t + 0x4E8;
    p[0x14] = t + 0x4F8;
    p[0x15] = t + 0x508;
    p[0x16] = t + 0x518;
}

void *fn_800836A8(S836 *a, s32 mode) {
    switch (mode) {
    case 1:
        if (a->f24 & 1) { if (a->f0 & 0x2000) return (void *)0xFF; return 0; }
        return (void *)a->f38[*(s32 *)(*(u8 **)((u8 *)&lbl_801AAFF8 + 0x664) + 0x1c) >> 4];
    case 2:
        if (a->f24 & 2) { if (a->f0 & 0x2000) return (void *)0xFF; return 0; }
        return (void *)a->f3c[*(s32 *)(*(u8 **)((u8 *)&lbl_801AAFF8 + 0x664) + 0x1c) >> 4];
    case 4:
        if (a->f24 & 4) { if (a->f0 & 0x2000) return (void *)0xFF; return 0; }
        return (void *)a->f40[*(s32 *)(*(u8 **)((u8 *)&lbl_801AAFF8 + 0x664) + 0x1c) >> 4];
    case 8:
        if (a->f24 & 8) { if (a->f0 & 0x2000) return (void *)0xFF; return 0; }
        return (void *)a->f44[*(s32 *)(*(u8 **)((u8 *)&lbl_801AAFF8 + 0x664) + 0x1c) >> 4];
    case 0x10:
        if (a->f24 & 0x10) { if (a->f0 & 0x2000) return (void *)0xFF; return 0; }
        return (void *)a->f48[*(s32 *)(*(u8 **)((u8 *)&lbl_801AAFF8 + 0x664) + 0x1c) >> 4];
    case 0x20:
        if (a->f24 & 0x20) { if (a->f0 & 0x2000) return (void *)0xFF; return 0; }
        return (void *)a->f4c[*(s32 *)(*(u8 **)((u8 *)&lbl_801AAFF8 + 0x664) + 0x1c) >> 4];
    case 0x40:
        if (a->f24 & 0x40) { if (a->f0 & 0x2000) return (void *)0xFF; return 0; }
        return (void *)a->f50[*(s32 *)(*(u8 **)((u8 *)&lbl_801AAFF8 + 0x664) + 0x1c) >> 4];
    case 0x80:
        if (a->f24 & 0x80) { if (a->f0 & 0x2000) return (void *)0xFF; return 0; }
        return (void *)a->f54[*(s32 *)(*(u8 **)((u8 *)&lbl_801AAFF8 + 0x664) + 0x1c) >> 4];
    case 0x100:
        if (a->f24 & 0x100) { if (a->f0 & 0x2000) return (void *)0xFF; return 0; }
        return (void *)a->f58[*(s32 *)(*(u8 **)((u8 *)&lbl_801AAFF8 + 0x664) + 0x1c) >> 4];
    }
    return a;
}

int fn_8008399C(int param_1, int param_2)
{
    return 0;
}

void fn_80084D50(int param_1)
{
}

void fn_80085A34(int param_1)
{
    fn_8000885C(*(short *)(param_1 + 8), *(short *)(param_1 + 10), 0);
}

int fn_80086AC4(int *obj) {
    return 0;
}

static inline s32 B87130_getInputBits(B87130_O *p) {
    s32 bits = 0;
    u32 fl = p->f130;
    if (fl & 0x400000) {
        bits = 0x200;
        if (fl & 1) bits |= 1;
        if (fl & 2) bits |= 2;
        if (fl & 4) bits |= 4;
        if (fl & 8) bits |= 8;
    }
    return bits;
}

void fn_80087130(B87130_A *arg0, s32 arg1, s32 arg2) {
    extern u32 fn_800B3384();
    extern s32 fn_8003625C();
    extern u16 lbl_80186FFC[];
    extern f64 lbl_80200D38;
    extern f64 lbl_80200D50;
    B87130_O *p = arg0->f10->o;
    B87130_O *c = p->f38;
    B87130_E *e = arg0->f14;
    s32 var;
    s32 r27;
    if (lbl_801AA1F8[0] == 0) {
        if (arg2 != 0) {
            var = e->f14;
        } else {
            var = 0;
        }
        if (!(p->f120 & 0xC0000000)) {
            if ((c->f36E & 0x1A00) == 0x1A00) {
                var |= fn_800B3384(c, p, c->f3C->f14) & 3;
            }
            if (p->f120 & 0x8000) {
                if (!(p->f120 & 0x08000000) && (p->f120 & 0x30000) && (e->f4 & 0x40)) {
                    if (e->f1A & 1) {
                        var = 0x20;
                    }
                    e->f4 |= 0x20000000;
                    goto end;
                } else if ((e->f4 & 4) && p->f2AC > 0) {
                    if (e->f0 & 0x4000) {
                        var = 0x82;
                    } else {
                        var = 0x88;
                    }
                    e->f0 ^= 0x4000;
                    e->f4 |= 0x20000000;
                    goto end;
                } else if (e->f4 & 0x3800) {
                    r27 = (e->f4 >> 11) & 7;
                    if (!(c->f120 & 0x20000000) && p->f2B0 == 0x800) {
                        s32 cond;
                        e->fB++;
                        if (r27 == 5) {
                            cond = ((fn_80022EF0((LcgObj *)e) & 0xFF) < 0x40) ? 1 : 0;
                        } else {
                            cond = (r27 <= e->fB) ? 1 : 0;
                        }
                        if (cond != 0) {
                            u32 fl;
                            s32 v;
                            e->fB = 0;
                            v = 0;
                            fl = p->f130;
                            if (fl & 0x400000) {
                                v = 0x200;
                                if (fl & 1) v |= 1;
                                if (fl & 2) v |= 2;
                                if (fl & 4) v |= 4;
                                if (fl & 8) v |= 8;
                            }
                            var = v;
                            e->f4 |= 0x20000000;
                            goto end;
                        }
                    }
                    if (p->f120 & 0x100000) {
                        if (p->f134 & 0x10) {
                            if (!(e->f4 & 0x40000000)) {
                                s32 cond;
                                e->fB++;
                                e->f4 |= 0x40000000;
                                if (r27 == 5) {
                                    cond = ((fn_80022EF0((LcgObj *)e) & 0xFF) < 0x80) ? 1 : 0;
                                } else {
                                    cond = (r27 <= e->fB) ? 1 : 0;
                                }
                                if (cond != 0) {
                                    e->fB = 0;
                                    var = 0x30;
                                    e->f4 |= 0x20000000;
                                    goto end;
                                }
                            }
                        } else if (e->f4 & 0x40000000) {
                            e->f4 &= 0xBFFFFFFF;
                        }
                    }
                } else if (e->fB != 0) {
                    e->fB = 0;
                }
            }
            if ((c->f120 & 0x80000000) && (c->f12C & 0x20000) && c->f270 <= c->f218 * 2 && c->f274 <= 0) {
                if (p->f11C & 1) {
                    var |= 0x80;
                } else {
                    var |= 0x82;
                }
            }
        }
        {
            s32 sw = e->f4 & 0xC000;
            if (sw != 0) {
                switch (sw) {
                case 0x4000:
                    if (c->f20 == 0) fn_80036294((u8 *)c, 0x1E0);
                    break;
                case 0x8000:
                    if (p->f20 == 0) fn_80036294((u8 *)p, 0x1E0);
                    break;
                case 0xC000:
                    if (p->f20 == 0) fn_80036294((u8 *)p, 0x1E0);
                    if (c->f20 == 0) fn_80036294((u8 *)c, 0x1E0);
                    break;
                }
            }
        }
        if (e->f4 & 8) {
            if (e->f4 & 0x10000) {
                if (p->f20 / 16 != 3 && (e->f1A & 1)) {
                    var |= 0x2000;
                }
            } else if (p->f20 == 0 && fn_8003625C(p, 0) != 0 && (e->f1A & 1)) {
                var |= 0x40;
            }
        }
        if (e->f4 & 0x10) {
            if (e->f4 & 0x20) {
                if (!(p->f130 & 0x20000000)) {
                    p->f130 |= 0x20000000;
                }
            } else {
                if (p->f130 & 0x20000000) {
                    p->f130 &= 0xDFFFFFFF;
                }
                if (!(p->f130 & 0x10000000)) {
                    p->f130 |= 0x10000000;
                }
            }
        } else if (p->f130 & 0x30000000) {
            p->f130 &= 0xCFFFFFFF;
        }
        if (e->f4 & 0x380) {
            s32 lvl = (e->f4 >> 7) & 7;
            if ((p->f124 & 0x40000) && c->f144 >= lvl) {
                if ((p->f120 & 0x02000000) && (p->f120 & 0x8000) && p->f2A0 <= 0) {
                    e->f4 |= 0x80000000;
                    var |= 0x30;
                }
            }
            if ((0x80000400 & e->f4) == 0x80000400) {
                f32 f = p->f1A8;
                if (f > lbl_80200D38) {
                    if (f < lbl_80200D50 && (p->f124 & 0x4000)) {
                        if (p->f20 != 0) {
                            var = lbl_80186FFC[fn_80022EF0((LcgObj *)e) & 7];
                        } else {
                            var = lbl_80186FFC[fn_80022EF0((LcgObj *)e) & 3];
                        }
                    }
                } else {
                    e->f4 &= 0x7FFFFFFF;
                }
            }
        }
        var |= 0x400;
        if (e->f4 & 1) {
            var &= ~0x480;
        } else if ((e->f4 & 2) && !(var & 0x200)) {
            var &= ~0x80;
        }
end:
        e->f14 = var;
        e->f1A++;
    }
}
