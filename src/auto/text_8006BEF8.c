/* 0x8006BEF8-0x8006D608. Original file name unknown; boundaries from constant pools. */
#include "common.h"

typedef struct Fn6D1D8Slot {
    s32 unk0;
    u32 *unk4;
    u8 pad8[0x50];
    u32 *unk58;
    u8 pad5C[4];
} Fn6D1D8Slot;
typedef struct Fn6D1D8Ctx {
    u8 pad0[4];
    s32 unk4;
    u32 unk8;
    s32 unkC;
    s32 unk10;
    u32 *unk14;
    s32 unk18;
    s32 unk1C;
    s32 unk20;
    s32 unk24;
    s32 unk28;
    s32 unk2C;
} Fn6D1D8Ctx;
typedef struct Fn6D1D8Obj {
    u8 pad0[4];
    s32 unk4;
    u8 pad8[8];
    Fn6D1D8Ctx *unk10;
} Fn6D1D8Obj;
extern void fn_800A76F0(s16, s16);
extern void fn_800A73DC(u32);
extern void fn_800A6050(s32);
extern u32 *fn_8006CC18(void *, void *, s32 **, u32 *);
s32 fn_8008F5E8(s32, s32, s32, s32);
void fn_800A5F34(s16 arg0, s32 arg1);
void fn_800A5F90(s8 a, s8 b, s8 c);
void fn_800A600C(s16 arg0, s16 arg1);
void fn_800A6038(s16 arg0, s16 arg1);
void fn_800A6218(void);
typedef struct Obj6C { s32 f0, f4, f8, fC; void *f10; char *f14; char *f18; } Obj6C;
typedef struct Obj6D { s32 f0; s32 f4; } Obj6D;
typedef struct GSt { s32 pad0[4]; s32 f10; u8 pad14[0x40]; s32 f54; } GSt;
extern GSt lbl_801AAFF8;
extern s32 fn_8001A3C4(s32, s32);
extern u32 lbl_801A8C34[];
extern s32 fn_8000CAD4(s32);
extern s32 fn_8000E06C(void *, s32);
extern s32 fn_8000E338(s32);
extern s32 fn_800A5AC4(s32, s32);
void *fn_8006C780(s32 arg0, s32 arg1, s32 arg2);
extern void fn_8006C8D0(void *, s32, s32, s32);
extern s32 fn_8006D0BC();
extern void *fn_8000F478(s32, s32);
extern u32 fn_8000EEAC(u32 *);
extern char lbl_801A8760[];
extern int fn_80007870();
s32 *fn_80007F88(s32, void *, s32);
extern s32 fn_80008924(const char *, ...);
extern u8 lbl_801A8D78[];
extern s16 lbl_801AA12C[];
extern s16 lbl_801AA1F8[];
extern s16 lbl_801AA188[];
u8 fn_80007108(void);
void fn_800072EC(void);
void *memset(void *, int, unsigned long);
void fn_800077F8();
int fn_80007870();
s32 *fn_80007EFC(s32 arg0, void *arg1, s32 arg2);
s32 *fn_80007F88(s32 arg0, void *arg1, s32 arg2);
void fn_800082A8(void);
void fn_800085D0();
s32 fn_80008924(const char *fmt, ...);
void fn_80009DF8(void);
void fn_8000B278(void);
extern void fn_800077F8(void *, s32);
s32 fn_8000CAD4(s32 arg0);
s32 fn_8000E06C(void *arg0, s32 flags);
s32 fn_8000E338(s32 arg0);
u32 fn_8000EEAC(u32 *arg0);
void *fn_8000F478(s32 arg0, s32 flags);
s32 fn_8001A3C4(s32 arg0, s32 arg1);
extern s16 lbl_801AA12C[];
extern s16 lbl_801AA188[];
extern u8 lbl_801A8C74[];
extern void *memset(void *, int, u32);
extern void fn_800A76F0(s16, s16);
extern void fn_800A73DC(u32);
extern void fn_800B1A68(s16, u16);
extern void fn_800B1B6C(u32, f32, f32, f32);
void fn_800A7B30(u32);
void fn_800A73DC(u32);
void fn_800A71CC(u8, u8);
void fn_800A76F0(s16, s16);
void fn_800A6BB0(const char *);
void fn_800A7A8C(u32);
extern s32 fn_8000CAD4(s32);
extern s32 fn_8000E06C(void *, s32);
extern u8 lbl_801AA0EC[];
s32 fn_8006BEF8(void)
{
    extern u8 fn_800B1C88(void);
    extern void fn_800B1ACC(s32);
    u8 *gp = (u8 *)&lbl_801AAFF8;
    char *str = 0;
    s32 cnt = 0;
    s32 a = -1;
    s32 b = -1;
    u32 in = *(u32 *)(gp + 0x688);
    u32 *fl;
    u32 f;
    s32 *state;
    u8 *d;

    if (in == 0) {
        return 0;
    }
    fl = (u32 *)((u8 *)lbl_801AA12C + 0x24);
    f = *fl;
    if (!(f & 4)) {
        if (in & 2) {
            *fl |= 4;
            a = 0;
        }
    } else if (!(f & 8) && (f & 4)) {
        if (in & 4) {
            *fl |= 8;
            a = 1;
        }
    } else if (!(f & 1) && (f & 8)) {
        if (in & 8) {
            *fl |= 1;
            a = 2;
        }
    } else if (!(f & 2) && (f & 1)) {
        if (in & 0x10) {
            *fl |= 2;
            a = 3;
        }
    } else if (!(f & 0x10) && (f & 2)) {
        if (in & 0x20) {
            *fl |= 0x10;
            a = 4;
        }
    }
    if (in & 1) {
        s16 *cp = (s16 *)((u8 *)lbl_801AA12C + 0x58);
        s32 next = *cp;
        b = next;
        if (next >= 0) {
            next++;
            *cp = next;
            switch (b) {
            case 0: *(u32 *)((u8 *)lbl_801AA12C + 0x2c) |= 1; break;
            case 1: *(u32 *)((u8 *)lbl_801AA12C + 0x2c) |= 2; break;
            case 2: *(u32 *)((u8 *)lbl_801AA12C + 0x28) |= 2; break;
            case 3: *(u32 *)((u8 *)lbl_801AA12C + 0x28) |= 1; break;
            case 4: *(u32 *)((u8 *)lbl_801AA12C + 0x28) |= 4; break;
            case 5: *(u32 *)((u8 *)lbl_801AA12C + 0x28) |= 8; break;
            case 6: *(u32 *)((u8 *)lbl_801AA12C + 0x28) |= 0x20; break;
            case 7: *(u32 *)((u8 *)lbl_801AA12C + 0x28) |= 0x10; break;
            case 8: *(u32 *)((u8 *)lbl_801AA12C + 0x28) |= 0x40; break;
            case 9: *(u32 *)((u8 *)lbl_801AA12C + 0x28) |= 0x80; break;
            case 10: *(u32 *)((u8 *)lbl_801AA12C + 0x28) |= 0x100; break;
            case 11: *(u32 *)((u8 *)lbl_801AA12C + 0x28) |= 0x200; break;
            case 12: *(u32 *)((u8 *)lbl_801AA12C + 0x28) |= 0x400; break;
            case 13: *(u32 *)((u8 *)lbl_801AA12C + 0x28) |= 0x800; break;
            case 14: *(u32 *)((u8 *)lbl_801AA12C + 0x28) |= 0x1000; break;
            case 15: *(u32 *)((u8 *)lbl_801AA12C + 0x28) |= 0x2000; break;
            default:
                *cp = -1;
                b = -1;
                break;
            }
        }
    }
    if (a < 0 && b < 0) {
        return 0;
    }
    {
        s32 ioff;
        fn_8000CAD4(0x2000);
        ioff = fn_8000E06C("fpack/game0003.fpk", 0);
        fn_800A5AC4(fn_8001A3C4((s32)"game/0160.txg", 0x800), 0x69);
        fn_8000E338(ioff);
    }
    fn_8000CAD4(0);
    d = lbl_801A8D78;
    state = (s32 *)(d + 0x4c);
    *(s32 *)(d + 0x4c) = 0;
    *(s32 *)(d + 0x50) = 0;
    while (*state >= 0) {
        *(s32 *)(d + 0x3c) = 0;
        fn_80007108();
        fn_8000B278();
        fn_80009DF8();
        switch (*state) {
        case 0:
            *state = *state + 1;
            cnt = 0;
        case 1:
            if (a < 0) {
                *state = 0xb;
            } else {
                switch (a) {
                case 0: str = "You've unlocked GANESHA and\nthe INDIAN PALACE stage!\n"; break;
                case 1: str = "You've unlocked CRONOS and\nthe EVIL LABORATORY stage!\n"; break;
                case 2: str = "You've unlocked KOHRYU!\n"; break;
                case 3: str = "You've unlocked URANUS and\nthe CHAOS LABORATORY stage!\n"; break;
                default: a = 0; break;
                }
                if (cnt == 0) {
                    fn_8008F5E8(0x300, 1, 0x7f00, 0);
                    fn_800B1B6C(0, 255.0f, 0.0f, 12.0f);
                    fn_800B1B6C(1, 0.0f, 0.0f, 0.0f);
                    fn_800B1A68(0, 4);
                }
                if ((fn_800B1C88() & 1) && (lbl_801A8C34[10] & 0x100)) {
                    fn_8008F5E8(0x300, 6, 0x7f00, 0);
                    *state = 2;
                    cnt = 0;
                } else {
                    cnt++;
                }
            }
            break;
        case 2:
            if (cnt == 0) {
                fn_800B1B6C(0, 0.0f, 255.0f, 12.0f);
                fn_800B1B6C(1, 0.0f, 0.0f, 0.0f);
                fn_800B1ACC(0);
                fn_800B1A68(0, 0);
            }
            cnt++;
            if (fn_800B1C88() & 1) {
                *state = 0xb;
                cnt = 0;
            }
            break;
        case 0xb:
            if (b < 0) {
                *state = 0xf0;
            } else {
                switch (b) {
                case 0: str = "You've unlocked the MOVIE PLAYER!\n"; break;
                case 1: str = "You've unlocked COM BATTLE mode!\n"; break;
                case 2: str = "You've unlocked a CHEAT!\nPlay as a kid in KIDS MODE!\n"; break;
                case 3: str = "You've unlocked a CHEAT!\nGet a big head in KIDS MODE!\n"; break;
                case 4: str = "You've unlocked a CHEAT!\nGet super buff in KIDS MODE!\n"; break;
                case 5: str = "You've unlocked a CHEAT!\nEliminate all walls on the CHEATS menu!\n"; break;
                case 6: str = "You've unlocked a CHEAT!\nWeaken all walls on the CHEATS menu!\n"; break;
                case 7: str = "You've unlocked a CHEAT!\nBreak walls only in the FINAL ROUND!\n"; break;
                case 8: str = "You've unlocked a CHEAT!\nSlow down the action on the CHEATS menu!\n"; break;
                case 9: str = "You've unlocked a CHEAT!\nSpeed things up on the CHEATS menu!\n"; break;
                case 10: str = "You've unlocked a CHEAT!\nBetter play fast in NO BLOCKING MODE!\n"; break;
                case 11: str = "You've unlocked a CHEAT!\nAre you ready to play at MAX DIFFICULTY!?\n"; break;
                case 12: str = "You've unlocked a CHEAT!\nOne hit will knock you down\nin KNOCK DOWN BATTLE MODE!\n"; break;
                case 13: str = "You've unlocked a CHEAT!\nPlay as a human in HUMAN MODE!\n"; break;
                case 14: str = "You've unlocked a CHEAT!\nFight like an animal in BEAST MODE!\n"; break;
                case 15: str = "You've unlocked a CHEAT!\nGo wild and fight in HYPER MODE!\n"; break;
                default: b = 0; break;
                }
                if (cnt == 0) {
                    fn_8008F5E8(0x300, 1, 0x7f00, 0);
                    fn_800B1B6C(0, 255.0f, 0.0f, 12.0f);
                    fn_800B1B6C(1, 0.0f, 0.0f, 0.0f);
                    fn_800B1A68(0, 4);
                }
                if ((fn_800B1C88() & 1) && (lbl_801A8C34[10] & 0x100)) {
                    fn_8008F5E8(0x300, 6, 0x7f00, 0);
                    *state = 0xc;
                    cnt = 0;
                } else {
                    cnt++;
                }
            }
            break;
        case 0xc:
            if (cnt == 0) {
                fn_800B1B6C(0, 0.0f, 255.0f, 12.0f);
                fn_800B1B6C(1, 0.0f, 0.0f, 0.0f);
                fn_800B1ACC(0);
                fn_800B1A68(0, 0);
            }
            cnt++;
            if (fn_800B1C88() & 1) {
                *state = 0xf0;
            }
            break;
        case 0xf0:
            *state = 0xf1;
        case 0xf1:
            *state = -1;
            break;
        }
        if (*state > 0 && *state < 0xf0) {
            fn_800A73DC(-1);
            fn_800A7B30(0x13);
            fn_800A71CC(0x18, 0x18);
            fn_800A76F0(0x10, 0x96);
            if (str != 0) {
                fn_800A6BB0(str);
            }
            fn_800A71CC(0x16, 0x16);
            fn_800A76F0(0x10, 0x12c);
            fn_800A6BB0("Press the A Button.\n");
            fn_800A7A8C(-4);
            fn_800A7A8C(-0x31);
            fn_800A5F34(0x69, 4);
            fn_800A5F90(0, 0, 0);
            fn_800A600C(0x140, 0xf0);
            fn_800A6050(0x841f00ff);
            fn_800A6038(0x280, 0x1e0);
            fn_800A6218();
        }
        fn_800082A8();
        fn_800072EC();
    }
    return 1;
}

void *fn_8006C658(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    Obj6D *p = (Obj6D *)fn_80007F88(arg2, fn_8006D0BC, 0x2C);
    if (p == NULL) {
        return NULL;
    }
    p->f0 = 0;
    p->f4 = arg3;
    fn_8006C8D0(p, arg0, 0, arg1);
    return p;
}

s32 *fn_80007EFC(s32, void *, s32);
void *fn_8006C6EC(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    Obj6D *p = (Obj6D *)fn_80007EFC(arg2, fn_8006D0BC, 0x2C);
    if (p == NULL) {
        return NULL;
    }
    p->f0 = 0;
    p->f4 = arg3;
    fn_8006C8D0(p, arg0, 0, arg1);
    return p;
}

void *fn_8006C780(s32 arg0, s32 arg1, s32 arg2) {
    Obj6D *p = (Obj6D *)fn_80007F88(arg1, fn_8006D0BC, 0x2C);
    char *q;
    if (p == NULL) {
        return NULL;
    }
    p->f0 = 0;
    p->f4 = arg2;
    q = fn_8000F478(arg0, 0x10);
    if (q == NULL) {
        fn_800085D0(p);
        return NULL;
    }
    fn_8006C8D0(p, *(s32 *)(q + 0x3C), (s32)q, 0);
    return p;
}

void *fn_8006C828(s32 arg0, s32 arg1, s32 arg2) {
    Obj6D *p = (Obj6D *)fn_80007EFC(arg1, fn_8006D0BC, 0x2C);
    char *q;
    if (p == NULL) {
        return NULL;
    }
    p->f0 = 0;
    p->f4 = arg2;
    q = fn_8000F478(arg0, 0x10);
    if (q == NULL) {
        fn_800085D0(p);
        return NULL;
    }
    fn_8006C8D0(p, *(s32 *)(q + 0x3C), (s32)q, 0);
    return p;
}

void fn_8006CA4C(Obj6C *o, s32 a, s32 b, s32 c);
void fn_8006CA4C(Obj6C *o, s32, s32, s32);
void fn_8006C8D0(void *self, s32 arg1, s32 arg2, s32 arg3) {
    s32 *arg0 = (s32 *)self;
    s32 *p = (s32 *)(arg1 + arg3);
    s32 *q = arg0 + 2;
    s32 *r;
    s32 i;
    u32 j;
    arg0[10] = arg1;
    arg0[9] = arg2;
    fn_8006CA4C((Obj6C *)q, p[0], p[1], p[2]);
    for (i = 1; i < q[1]; i++) {
        *(s32 *)((char *)q[4] + i * 0x60 + 0x5c) = q[6] + q[3] * (q[1] - i) * 4;
    }
    r = (s32 *)q[4];
    for (j = 0; j < 0x17; j++) {
        r[j] = 0;
    }
    r[13] = (s32)arg0;
    r[15] = q[0];
    r[16] = q[1];
    r[17] = q[2];
    r[18] = q[3];
    r[19] = q[4];
    r[20] = q[5];
    r[21] = q[6];
    r[22] = q[7];
    r[23] = q[8];
    r[11] = 0x100;
    *(s32 *)((char *)q[4] + 0xb8) = (s32)(p + 4);
}

void fn_8006CA4C(Obj6C *o, s32 a, s32 b, s32 c) {
    o->f4 = a + 1;
    o->f8 = b;
    o->fC = c;
    o->f0 = o->f8 + ((u32)(o->f4 * 0x60) >> 2) + o->fC * (o->f4 - 1);
    o->f10 = (void *)fn_80007870(lbl_801A8760, o->f0 << 2);
    o->f14 = (char *)o->f10 + ((o->f4 * 0x60) & ~3);
    o->f18 = o->f14 + o->f8 * 4;
    memset(o->f10, 0, (o->f4 * 0x60) & ~3);
}

void fn_8006CB08(void *arg0, s32 arg1) {
    char *t = *(char **)((char *)arg0 + 0x10);
    if (*(s32 *)(t + 0x30) <= 0 && (*(s32 *)(t + 8) & 4)) {
        fn_80008924((const char *)arg1);
    }
}

void fn_8006CB4C(void) {

}

void fn_8006CB50(void) {

}

s32 fn_8006CB54(s32 c, s32 *out, s32 r5) {
    switch (c) {
    case 0x30: *out = (s32)lbl_801A8D78; break;
    case 0x32: *out = (s32)lbl_801A8C74; break;
    case 0x33: *out = (s32)lbl_801A8C34; break;
    case 0x34: *out = (s32)lbl_801AA0EC; break;
    case 0x39: *out = (s32)lbl_801AA12C; break;
    case 0x3A: *out = (s32)lbl_801AA188; break;
    case 0x3B: *out = (s32)lbl_801AA1F8; break;
    case 0x3C: *out = (s32)&lbl_801AAFF8; break;
    case 0x3E: *out = r5 + 4; r5 += 8; break;
    case 0x3F: r5 += 4; *out = r5; break;
    }
    return r5;
}

u32 *fn_8006CC18(void *arg0, void *arg1, s32 **arg2, u32 *arg3) {
    u32 v = arg3[0];
    u32 idx = v & 0xFF;
    if (v & 0x40) {
        idx = idx & 0x3F;
        if ((s32)idx < 0x18) {
            *(s32 *)arg2 = ((s32 *)arg1)[idx];
        } else if ((s32)idx < 0x30) {
            *(s32 *)arg2 = (*(s32 **)((u8 *)arg0 + 0x10) + idx)[-24];
        } else {
            fn_8006CB54(idx, (s32 *)arg2, (s32)(arg3 + 1));
        }
        *(s32 *)arg2 += arg3[1];
        arg3 += 2;
    } else if (idx & 0x80) {
        u32 w;
        s32 r5;
        idx = idx & 0x3F;
        if ((s32)idx < 0x18) {
            *(s32 *)arg2 = ((s32 *)arg1)[idx];
        } else if ((s32)idx < 0x30) {
            *(s32 *)arg2 = (*(s32 **)((u8 *)arg0 + 0x10) + idx)[-24];
        } else {
            fn_8006CB54(idx, (s32 *)arg2, (s32)(arg3 + 1));
        }
        w = arg3[1];
        if ((s32)(w & 0xFFFF) < 0x18) {
            r5 = ((s32 *)arg1)[w & 0xFFFF];
        } else {
            r5 = (*(s32 **)((u8 *)arg0 + 0x10) + (w & 0xFFFF))[-24];
        }
        r5 += (s32)w >> 16;
        arg3 += 2;
        *(s32 *)arg2 += r5;
    } else if ((s32)idx < 0x18) {
        *(s32 *)arg2 = (s32)((s32 *)arg1 + idx);
        arg3 += 1;
    } else if ((s32)idx < 0x30) {
        *(s32 *)arg2 = (s32)(*(s32 **)((u8 *)arg0 + 0x10) + (idx - 0x18));
        arg3 += 1;
    } else {
        arg3 = (u32 *)(fn_8006CB54(idx, (s32 *)arg2, (s32)arg3) + 4);
    }
    return arg3;
}

u32 *fn_8006CDC0(void *arg0, void *arg1, s32 **arg2, s32 **arg3, u32 *arg4) {
    u32 v = arg4[0];
    u32 idx = (v >> 8) & 0xFF;
    u32 w;
    s32 r5;
    if (idx & 0x40) {
        idx = idx & 0x3F;
        if ((s32)idx < 0x18) {
            *(s32 *)arg2 = ((s32 *)arg1)[idx];
        } else if ((s32)idx < 0x30) {
            *(s32 *)arg2 = (*(s32 **)((u8 *)arg0 + 0x10) + idx)[-24];
        } else {
            fn_8006CB54(idx, (s32 *)arg2, (s32)(arg4 + 1));
        }
        *(s32 *)arg2 += arg4[1];
        arg4 += 2;
        idx = arg4[0] >> 24;
    } else if (idx & 0x80) {
        idx = idx & 0x3F;
        if ((s32)idx < 0x18) {
            *(s32 *)arg2 = ((s32 *)arg1)[idx];
        } else if ((s32)idx < 0x30) {
            *(s32 *)arg2 = (*(s32 **)((u8 *)arg0 + 0x10) + idx)[-24];
        } else {
            fn_8006CB54(idx, (s32 *)arg2, (s32)(arg4 + 1));
        }
        w = arg4[1];
        if ((s32)(w & 0xFFFF) < 0x18) {
            r5 = ((s32 *)arg1)[w & 0xFFFF];
        } else {
            r5 = (*(s32 **)((u8 *)arg0 + 0x10) + (w & 0xFFFF))[-24];
        }
        r5 += (s32)w >> 16;
        arg4 += 2;
        *(s32 *)arg2 += r5;
        idx = arg4[0] >> 24;
    } else if ((s32)idx < 0x18) {
        *(s32 *)arg2 = (s32)((s32 *)arg1 + idx);
        idx = arg4[0] & 0xFF;
    } else if ((s32)idx < 0x30) {
        *(s32 *)arg2 = (s32)(*(s32 **)((u8 *)arg0 + 0x10) + (idx - 0x18));
        idx = arg4[0] & 0xFF;
    } else {
        arg4 = (u32 *)fn_8006CB54(idx, (s32 *)arg2, (s32)arg4);
        idx = arg4[1] >> 24;
        arg4 += 1;
    }
    if (idx & 0x40) {
        idx = idx & 0x3F;
        if ((s32)idx < 0x18) {
            *(s32 *)arg3 = ((s32 *)arg1)[idx];
        } else if ((s32)idx < 0x30) {
            *(s32 *)arg3 = (*(s32 **)((u8 *)arg0 + 0x10) + idx)[-24];
        } else {
            fn_8006CB54(idx, (s32 *)arg3, (s32)(arg4 + 1));
        }
        *(s32 *)arg3 += arg4[1];
        arg4 += 2;
    } else if (idx & 0x80) {
        idx = idx & 0x3F;
        if ((s32)idx < 0x18) {
            *(s32 *)arg3 = ((s32 *)arg1)[idx];
        } else if ((s32)idx < 0x30) {
            *(s32 *)arg3 = (*(s32 **)((u8 *)arg0 + 0x10) + idx)[-24];
        } else {
            fn_8006CB54(idx, (s32 *)arg3, (s32)(arg4 + 1));
        }
        w = arg4[1];
        if ((s32)(w & 0xFFFF) < 0x18) {
            r5 = ((s32 *)arg1)[w & 0xFFFF];
        } else {
            r5 = (*(s32 **)((u8 *)arg0 + 0x10) + (w & 0xFFFF))[-24];
        }
        r5 += (s32)w >> 16;
        arg4 += 2;
        *(s32 *)arg3 += r5;
    } else if ((s32)idx < 0x18) {
        *(s32 *)arg3 = (s32)((s32 *)arg1 + idx);
        arg4 += 1;
    } else if ((s32)idx < 0x30) {
        *(s32 *)arg3 = (s32)(*(s32 **)((u8 *)arg0 + 0x10) + (idx - 0x18));
        arg4 += 1;
    } else {
        arg4 = (u32 *)(fn_8006CB54(idx, (s32 *)arg3, (s32)arg4) + 4);
    }
    return arg4;
}

typedef struct O6D {
    s32 state;
    s32 f4;
    u8 pad8[0x10];
    u32 *f18;
    u8 pad1c[8];
    u32 *f24;
    s32 f28;
} O6D;
s32 fn_8006D474(u8 *arg0, s32 a1, u32 *arg2);
u32 *fn_8006D558(u8 *arg0, u32 *arg1, u32 *arg2);
u32 *fn_8006D558();
s32 fn_8006D0BC(O6D *p, s32 flags) {
    if (flags != 0) {
        fn_8006D474((u8 *)p + 8, p->f4, (u32 *)flags);
        if (flags & 1) {
            if (!(p->f18[2] & 8)) {
                p->state = 0xF0;
            }
            return 1;
        }
        if (flags & 0x200) {
            return 1;
        }
        return 0;
    }
    if (p->state != 0xF0 && fn_8006D1D8((u8 *)p + 8, p->f4) == 0) {
        p->state = 0xF0;
    }
    if (p->state == 0xF0) {
        fn_8006D558((u8 *)p + 8, (u32 *)p->f4);
        if (p->f24 != NULL && !(*p->f24 & 0x30000)) {
            fn_8000EEAC(p->f24);
        }
        p->f24 = NULL;
        p->f28 = 0;
        if (p->f18 != NULL) {
            fn_800077F8(lbl_801A8760, (s32)p->f18);
        }
        p->f18 = NULL;
        fn_800085D0(p);
    }
    return 0;
}

int fn_8006D1D8(Fn6D1D8Obj *obj) {
    extern u8 lbl_801856A8[];
    extern s16 lbl_801AA1F8[];
    s32 i;
    Fn6D1D8Slot *slot;
    s32 off;
    u8 *tbl;
    s16 *flag;
    u8 *base;
    u32 *h;
    Fn6D1D8Ctx *ctx;
    s32 count = 0;
    ctx = obj->unk10;
    tbl = lbl_801856A8;
    if (ctx->unk10 != 0) {
        ctx->unkC = 0;
        if (ctx->unk10 & 0x400) {
            ctx->unk20--;
            if (ctx->unk20 == 0) ctx->unkC = 0x400;
        }
        if (ctx->unk10 & 0x800) {
            ctx->unk24--;
            if (ctx->unk24 == 0) ctx->unkC = 0x800;
        }
        if (ctx->unk10 & 0x1000) {
            ctx->unk28--;
            if (ctx->unk28 == 0) ctx->unkC = 0x1000;
        }
        obj->unk10->unk4 = -0xFFFF;
        ctx = obj->unk10;
        base = (u8 *)ctx + 0x60;
        if (ctx->unkC != 0 && (h = ctx->unk14) != 0) {
            do {
                h = ((u32 *(*)(void *, void *, u32 *))*(u32 *)(tbl + ((*h >> 22) & 0x3FC)))(obj, base, h);
            } while (h != 0);
            obj->unk10->unkC = 0;
        }
    }
    ctx = obj->unk10;
    h = *(u32 **)((u8 *)ctx + 0x64);
    base = (u8 *)ctx + 0x60;
    if (h != 0) {
        ctx->unk4 = -0x1FFFF;
        do {
            h = ((u32 *(*)(void *, void *, u32 *))*(u32 *)(tbl + ((*h >> 22) & 0x3FC)))(obj, base, h);
        } while (h != 0);
    }
    flag = lbl_801AA1F8;
    i = 1;
    off = 0x60;
    for (; i < obj->unk4; i++, off += 0x60) {
        ctx = obj->unk10;
        slot = (Fn6D1D8Slot *)((u8 *)ctx + off);
        if ((ctx->unk8 & 1) && flag[0] != 0) {
            count++;
        } else {
            h = slot->unk58;
            if (h != 0) {
                count++;
                if (slot->unk0 <= 0 || (slot->unk0 -= ctx->unk2C, slot->unk0 / 256 <= 0)) {
                    obj->unk10->unk4 = i;
                    while ((h = ((u32 *(*)(void *, void *, u32 *))*(u32 *)(tbl + ((*h >> 22) & 0x3FC)))(obj, slot, h)) != 0) {
                        slot->unk58 = h;
                    }
                    if (slot->unk58 == 0) count--;
                }
            }
        }
        if (i != 1) {
            h = slot->unk4;
            if (h != 0) {
                obj->unk10->unk4 = i - 0x20000;
                do {
                    h = ((u32 *(*)(void *, void *, u32 *))*(u32 *)(tbl + ((*h >> 22) & 0x3FC)))(obj, slot, h);
                } while (h != 0);
            }
        }
    }
    obj->unk10->unk1C++;
    return count;
}

s32 fn_8006D474(u8 *arg0, s32 a1, u32 *arg2) {
    extern u8 lbl_801856A8[];
    u8 *s = *(u8 **)(arg0 + 0x10);
    u8 *p;
    s32 saved;
    s32 *sp;
    if (*(u32 *)(s + 8) & 0x10) {
        return 0;
    }
    *(u32 **)(s + 0x18) = arg2;
    *(s32 *)(s + 0xC) = 0;
    if (*(u32 *)(s + 0x10) & 0x100) {
        *(s32 *)(s + 0xC) = 0x100;
        s = *(u8 **)(arg0 + 0x10);
        p = s + 0x60;
        if ((arg2 = *(u32 **)(s + 0x14)) != NULL) {
            sp = (s32 *)(s + 4);
            saved = *sp;
            *sp = 0xFFFD0001;
            do {
                arg2 = ((u32 *(*)(u8 *, u8 *, u32 *))*(u32 *)(lbl_801856A8 + ((*arg2 >> 22) & 0x3FC)))(arg0, p, arg2);
            } while (arg2 != NULL);
            *(s32 *)(*(u8 **)(arg0 + 0x10) + 4) = saved;
            return 1;
        }
    }
    return 0;
}

typedef u32 *(*Fn8006D558)(u8 *, u8 *, u32 *);
extern Fn8006D558 lbl_801856A8[];
u32 *fn_8006D558(u8 *arg0, u32 *arg1, u32 *arg2) {
    u8 *s = *(u8 **)(arg0 + 0x10);
    u32 *r5 = arg2;
    *(s32 *)(s + 0xC) = 0;
    if (*(u32 *)(s + 0x10) & 0x200) {
        *(s32 *)(s + 0xC) = 0x200;
        *(s32 *)(*(u8 **)(arg0 + 0x10) + 4) = 0xFFFC0001;
        s = *(u8 **)(arg0 + 0x10);
        r5 = *(u32 **)(s + 0x14);
        if (r5 != NULL) {
            do {
                r5 = lbl_801856A8[*r5 >> 24](arg0, s + 0x60, r5);
            } while (r5 != NULL);
        }
    }
    return r5;
}
