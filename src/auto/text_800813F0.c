/* 0x800813F0-0x800876F8. Original file name unknown; boundaries from constant pools. */
#include "common.h"

typedef struct B87130_E { u32 f0; u32 f4; u8 p8[3]; u8 fB; u8 pC[8]; s32 f14; u8 p18[2]; s16 f1A; } B87130_E;
typedef struct B87130_O {
    s32 f0; s32 f4; u8 p8[0x18]; s32 f20; u8 p24[0x14]; struct B87130_O *f38; struct { u8 p[0x14]; s32 f14; } *f3C;
    u8 p40[0xDC]; u32 f11C; u32 f120; u32 f124; u32 f128; u32 f12C; u32 f130; u32 f134;
    u8 p138[0xC]; s16 f144; u8 p146[0x62]; f32 f1A8; u8 p1AC[0x6C]; s32 f218; u8 p21C[0x54];
    s32 f270; s32 f274; u8 p278[0x28]; s32 f2A0; u8 p2A4[8]; s32 f2AC; s32 f2B0; u8 p2B4[0xBA]; u16 f36E;
} B87130_O;
typedef struct B87130_A { u8 p0[0x10]; struct { u8 p[0x38]; B87130_O *o; } *f10; B87130_E *f14; } B87130_A;
typedef struct GSt664 { u8 pad0[0x1C]; s32 f1C; } GSt664;
typedef struct GSt { s32 pad0[4]; s32 f10; u8 pad14[0x40]; s32 f54; u8 pad58[0x60C]; GSt664 *f664; } GSt;
extern GSt lbl_801AAFF8;
/* Debug menu state, set up by fn_800B16DC and drawn by its callback. */
typedef struct DbgMenu {
    u8 p0[8]; s16 x; s16 y; s32 fC; u32 page; u32 flags; s32 value; s32 col; s32 row; u8 p24[0x60];
    f32 *f84; u8 p88[0xC]; u8 *bytes; s16 *shorts; void *params; f32 *floats; void (*draw)(int);
} DbgMenu;
typedef struct S836 { u32 f0; u8 pad4[0x20]; u16 f24; u8 pad26[0xA]; f32 *f30; s16 *f34; u8 *f38; u8 *f3c; u8 *f40; u8 *f44; u8 *f48; u8 *f4c; u8 *f50; u8 *f54; u8 *f58; } S836;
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

extern void fn_800B16DC(void *, void (*)(int), s32, s32);
extern s32 fn_800B178C(void *, s32, s32);
extern s32 fn_800B1810(void *, s32, s32);
extern s32 fn_800B1894(void *, s32, s32);
extern s32 fn_800B199C(void *, u32, u32);
extern s32 fn_800B19CC(void *, u32, u32);
extern s32 fn_800B19FC(void *, u32, u32);
extern s32 fn_800B1A2C(void *);
extern u32 lbl_801A8C34[];

/* One frame of the debug menu: page selection, or editing the open page. */
static inline void DbgMenu_update(DbgMenu *m, S836 *e) {
    if (!(m->flags & 1)) {
        fn_800B1A2C(m);
        if (fn_800B178C(&m->page, 1, 0x10) != 0) {
            m->row = 0;
            m->col = 0;
            m->flags &= ~2;
        }
        if (fn_800B199C(&m->flags, 0x100, 1) != 0) {
            m->value = 0;
        }
        if (fn_800B19CC(&m->flags, 0x200, 1) != 0) {
            m->page = -1;
        }
    } else {
        switch (m->page) {
        case 0:
            m->floats = e->f30;
            fn_800B19FC(&m->flags, 0x100, 2);
            if (m->flags & 2) {
                m->value = m->floats[m->col];
                fn_800B1810(&m->value, 1, 0);
                m->floats[m->col] = m->value;
                fn_800B19CC(&m->flags, 0x200, 2);
            } else {
                fn_800B1894(&m->col, 1, 3);
                fn_800B19CC(&m->flags, 0x200, 1);
            }
            break;
        case 1:
            m->shorts = e->f34;
            fn_800B19FC(&m->flags, 0x100, 2);
            if (m->flags & 2) {
                m->value = ((s16 (*)[2])m->shorts)[m->row][m->col];
                fn_800B1810(&m->value, 1, 0);
                ((s16 (*)[2])m->shorts)[m->row][m->col] = m->value;
                fn_800B19CC(&m->flags, 0x200, 2);
            } else {
                fn_800B178C(&m->row, 1, 0x10);
                fn_800B1894(&m->col, 1, 2);
                fn_800B19CC(&m->flags, 0x200, 1);
            }
            break;
        case 2:
            m->bytes = e->f38;
            goto edit_bytes;
        case 3:
            m->bytes = e->f3c;
            goto edit_bytes;
        case 4:
            m->bytes = e->f40;
            goto edit_bytes;
        case 5:
            m->bytes = e->f44;
            goto edit_bytes;
        case 6:
            m->bytes = e->f48;
            goto edit_bytes;
        case 7:
            m->bytes = e->f4c;
            goto edit_bytes;
        case 8:
            m->bytes = e->f50;
            goto edit_bytes;
        case 9:
            m->bytes = e->f54;
            goto edit_bytes;
        case 10:
            m->bytes = e->f58;
        edit_bytes:
            fn_800B19FC(&m->flags, 0x100, 2);
            if (m->flags & 2) {
                m->value = m->bytes[m->col];
                fn_800B1894(&m->value, 1, 0x100);
                m->bytes[m->col] = m->value;
                fn_800B19CC(&m->flags, 0x200, 2);
            } else {
                if (lbl_801A8C34[8] & 8) {
                    if (m->col >= 8) {
                        m->col -= 8;
                    }
                } else if (lbl_801A8C34[8] & 4) {
                    if (m->col <= 7) {
                        m->col += 8;
                    }
                }
                fn_800B1894(&m->col, 1, 0x10);
                fn_800B19CC(&m->flags, 0x200, 1);
            }
            break;
        case 11:
            m->params = e;
            if (fn_800B199C(&m->flags, 0x100, 2) != 0) {
                switch (m->value) {
                case 0: e->f0 ^= 0x200; break;
                case 1: e->f0 ^= 0x20; break;
                case 2: e->f0 ^= 0x800; break;
                case 3: e->f0 ^= 0x1000; break;
                case 4: e->f0 ^= 0x2000; break;
                }
                m->flags &= ~2;
            }
            fn_800B1894(&m->value, 1, 5);
            fn_800B19CC(&m->flags, 0x200, 1);
            break;
        case 12:
            m->shorts = (s16 *)&e->f24;
            if (fn_800B199C(&m->flags, 0x100, 2) != 0) {
                switch (m->value) {
                case 0: e->f24 ^= 1; break;
                case 1: e->f24 ^= 2; break;
                case 2: e->f24 ^= 4; break;
                case 3: e->f24 ^= 8; break;
                case 4: e->f24 ^= 0x10; break;
                case 5: e->f24 ^= 0x20; break;
                case 6: e->f24 ^= 0x40; break;
                case 7: e->f24 ^= 0x80; break;
                case 8: e->f24 ^= 0x100; break;
                }
                m->flags &= ~2;
            }
            fn_800B1894(&m->value, 1, 9);
            fn_800B19CC(&m->flags, 0x200, 1);
            break;
        case 13:
            m->value = lbl_801AAFF8.f664->f1C;
            fn_800B1894(&m->value, 1, 0x100);
            lbl_801AAFF8.f664->f1C = m->value;
            fn_800B19CC(&m->flags, 0x300, 1);
            break;
        case 14:
            if (m->flags & 2) {
                if (m->col == 0) {
                    m->flags &= ~1;
                }
                m->flags &= ~2;
            } else {
                fn_800B1894(&m->col, 1, 2);
                fn_800B19FC(&m->flags, 0x100, 2);
                fn_800B19CC(&m->flags, 0x200, 1);
            }
            break;
        default:
            m->page = -1;
            break;
        }
        fn_800B1A2C(m);
    }
}

s32 fn_80086AC4(B87130_A *arg0) {
    extern void fn_800B16DC(void *, void (*)(int), s32, s32);
    extern s32 fn_800B178C(void *, s32, s32);
    extern s32 fn_800B1810(void *, s32, s32);
    extern s32 fn_800B1894(void *, s32, s32);
    extern s32 fn_800B199C(void *, u32, u32);
    extern s32 fn_800B19CC(void *, u32, u32);
    extern s32 fn_800B19FC(void *, u32, u32);
    extern s32 fn_800B1A2C(void *);
    extern void fn_800072EC(void);
    extern u8 fn_80007108(void);
    extern void fn_80009DF8(void);
    extern u32 lbl_801A8C34[];
    DbgMenu menu;
    DbgMenu *m = &menu;
    B87130_O *o = arg0->f10->o;
    S836 *e = (S836 *)arg0->f14;

    fn_800B16DC(m, fn_80085A34, o->f4 * 0x140 + 8, 0x3C);
    m->f84 = e->f30;
    while (1) {
        if (!(m->flags & 1)) {
            fn_800B1A2C(m);
            if (fn_800B178C(&m->page, 1, 0x10) != 0) {
                m->row = 0;
                m->col = 0;
                m->flags &= ~2;
            }
            if (fn_800B199C(&m->flags, 0x100, 1) != 0) {
                m->value = 0;
            }
            if (fn_800B19CC(&m->flags, 0x200, 1) != 0) {
                m->page = -1;
            }
        } else {
            switch (m->page) {
            case 0:
                m->floats = e->f30;
                fn_800B19FC(&m->flags, 0x100, 2);
                if (m->flags & 2) {
                    m->value = m->floats[m->col];
                    fn_800B1810(&m->value, 1, 0);
                    m->floats[m->col] = m->value;
                    fn_800B19CC(&m->flags, 0x200, 2);
                } else {
                    fn_800B1894(&m->col, 1, 3);
                    fn_800B19CC(&m->flags, 0x200, 1);
                }
                break;
            case 1:
                m->shorts = e->f34;
                fn_800B19FC(&m->flags, 0x100, 2);
                if (m->flags & 2) {
                    m->value = ((s16 (*)[2])m->shorts)[m->row][m->col];
                    fn_800B1810(&m->value, 1, 0);
                    ((s16 (*)[2])m->shorts)[m->row][m->col] = m->value;
                    fn_800B19CC(&m->flags, 0x200, 2);
                } else {
                    fn_800B178C(&m->row, 1, 0x10);
                    fn_800B1894(&m->col, 1, 2);
                    fn_800B19CC(&m->flags, 0x200, 1);
                }
                break;
            case 2:
                m->bytes = e->f38;
                goto edit_bytes;
            case 3:
                m->bytes = e->f3c;
                goto edit_bytes;
            case 4:
                m->bytes = e->f40;
                goto edit_bytes;
            case 5:
                m->bytes = e->f44;
                goto edit_bytes;
            case 6:
                m->bytes = e->f48;
                goto edit_bytes;
            case 7:
                m->bytes = e->f4c;
                goto edit_bytes;
            case 8:
                m->bytes = e->f50;
                goto edit_bytes;
            case 9:
                m->bytes = e->f54;
                goto edit_bytes;
            case 10:
                m->bytes = e->f58;
            edit_bytes:
                fn_800B19FC(&m->flags, 0x100, 2);
                if (m->flags & 2) {
                    m->value = m->bytes[m->col];
                    fn_800B1894(&m->value, 1, 0x100);
                    m->bytes[m->col] = m->value;
                    fn_800B19CC(&m->flags, 0x200, 2);
                } else {
                    if (lbl_801A8C34[8] & 8) {
                        if (m->col >= 8) {
                            m->col -= 8;
                        }
                    } else if (lbl_801A8C34[8] & 4) {
                        if (m->col <= 7) {
                            m->col += 8;
                        }
                    }
                    fn_800B1894(&m->col, 1, 0x10);
                    fn_800B19CC(&m->flags, 0x200, 1);
                }
                break;
            case 11:
                m->params = e;
                if (fn_800B199C(&m->flags, 0x100, 2) != 0) {
                    switch (m->value) {
                    case 0: e->f0 ^= 0x200; break;
                    case 1: e->f0 ^= 0x20; break;
                    case 2: e->f0 ^= 0x800; break;
                    case 3: e->f0 ^= 0x1000; break;
                    case 4: e->f0 ^= 0x2000; break;
                    }
                    m->flags &= ~2;
                }
                fn_800B1894(&m->value, 1, 5);
                fn_800B19CC(&m->flags, 0x200, 1);
                break;
            case 12:
                m->shorts = (s16 *)&e->f24;
                if (fn_800B199C(&m->flags, 0x100, 2) != 0) {
                    switch (m->value) {
                    case 0: e->f24 ^= 1; break;
                    case 1: e->f24 ^= 2; break;
                    case 2: e->f24 ^= 4; break;
                    case 3: e->f24 ^= 8; break;
                    case 4: e->f24 ^= 0x10; break;
                    case 5: e->f24 ^= 0x20; break;
                    case 6: e->f24 ^= 0x40; break;
                    case 7: e->f24 ^= 0x80; break;
                    case 8: e->f24 ^= 0x100; break;
                    }
                    m->flags &= ~2;
                }
                fn_800B1894(&m->value, 1, 9);
                fn_800B19CC(&m->flags, 0x200, 1);
                break;
            case 13:
                m->value = lbl_801AAFF8.f664->f1C;
                fn_800B1894(&m->value, 1, 0x100);
                lbl_801AAFF8.f664->f1C = m->value;
                fn_800B19CC(&m->flags, 0x300, 1);
                break;
            case 14:
                if (m->flags & 2) {
                    if (m->col == 0) {
                        m->flags &= ~1;
                    }
                    m->flags &= ~2;
                } else {
                    fn_800B1894(&m->col, 1, 2);
                    fn_800B19FC(&m->flags, 0x100, 2);
                    fn_800B19CC(&m->flags, 0x200, 1);
                }
                break;
            default:
                m->page = -1;
                break;
            }
            fn_800B1A2C(m);
        }
        fn_800072EC();
        if (m->page == -1) {
            return 1;
        }
        fn_80007108();
        fn_80009DF8();
    }
}

static inline s32 B87130_getInputBits(B87130_O *p) {
    s32 bits = 0;
    if (p->f130 & 0x400000) {
        bits = 0x200;
        if (p->f130 & 1) bits |= 1;
        if (p->f130 & 2) bits |= 2;
        if (p->f130 & 4) bits |= 4;
        if (p->f130 & 8) bits |= 8;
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
    s32 cnt;
    s32 cond;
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
                    cnt = (e->f4 >> 11) & 7;
                    if (!(c->f120 & 0x20000000) && p->f2B0 == 0x800) {
                        e->fB++;
                        if (cnt == 5) {
                            cond = ((fn_80022EF0((LcgObj *)e) & 0xFF) < 0x40) ? 1 : 0;
                        } else {
                            cond = (cnt <= e->fB) ? 1 : 0;
                        }
                        if (cond != 0) {
                            e->fB = 0;
                            var = B87130_getInputBits(p);
                            e->f4 |= 0x20000000;
                            goto end;
                        }
                    }
                    if (p->f120 & 0x100000) {
                        if (p->f134 & 0x10) {
                            if (!(e->f4 & 0x40000000)) {
                                e->fB++;
                                e->f4 |= 0x40000000;
                                if (cnt == 5) {
                                    cond = ((fn_80022EF0((LcgObj *)e) & 0xFF) < 0x80) ? 1 : 0;
                                } else {
                                    cond = (cnt <= e->fB) ? 1 : 0;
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
        if (e->f4 & 0xC000) {
            switch (e->f4 & 0xC000) {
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
            if ((e->f4 & ((1 << 31) | (1 << 10))) == ((1 << 31) | (1 << 10))) {
                if (p->f1A8 > lbl_80200D38) {
                    if (p->f1A8 < lbl_80200D50 && (p->f124 & 0x4000)) {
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
