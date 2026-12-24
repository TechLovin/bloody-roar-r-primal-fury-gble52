/* 0x8003B800-0x8003D61C. Original file name unknown; boundaries from constant pools. */
#include "common.h"

typedef struct { u8 pad0[0x18]; s32 f18; } T18;
extern void fn_800A76F0(s16, s16);
extern void fn_800A73DC(u32);
void fn_8001E430(void *, s32);
extern void fn_80040EF0();
typedef struct { u16 flags; u16 pad; u16 pad2; s16 count; u8 pad3[0x10]; s32 field18; } Unk8003C55C;
void fn_8003C55C(void *arg0, s32 arg1);
s32 fn_8008F5E8(s32, s32, s32, s32);
typedef struct GSt { s32 pad0[4]; s32 f10; u8 pad14[0x40]; s32 f54; } GSt;
extern GSt lbl_801AAFF8;
void *fn_8006C780(s32 arg0, s32 arg1, s32 arg2);
extern u8 lbl_801A8D78[];
extern s16 lbl_801AA12C[];
extern s16 lbl_801AA1F8[];
typedef struct EVt { u8 pad[0x40]; void *f40; } EVt;
typedef struct EObj { EVt *vt; u8 pad4[0x10]; u32 f14; void *f18; u8 pad1C[0x68]; void *f84; } EObj;
typedef struct ESlot { u32 flags; u8 pad4[0xA4]; EObj *obj; void *link; } ESlot;
typedef struct EOwner { u32 flags; u8 pad4[0x2C]; void *f30; s32 count; ESlot *slots; } EOwner;
extern s16 lbl_801AA188[];
void *memset(void *, int, unsigned long);
s32 fn_8000F094(s32 arg0);

struct EOwner;
void fn_80011750(EOwner *p);
void fn_8001B6A4(int *p);
void fn_8001B820(void *arg0, int unused);
s32 fn_8001B978(void *arg0);
s32 fn_8001BD6C(void *arg0, s32 arg1);
void fn_8001BE00(void *arg0, s32 arg1);
void fn_8001BE98(void *arg0);
void fn_8001C42C(u8 *p);
void fn_8001CEF0(void *arg0, s32 arg1, s32 arg2);
void fn_8001DFAC(void *arg0);
void fn_8001E430(void *arg0, s32 arg1);
void fn_8001E7E4(u8 *p, s32 a, s32 b);
void fn_80021D74(void *unused, s32 unused2);
void fn_80021D90(void *arg0, s32 arg1);
void fn_800220C8(void *arg, s32 b);
extern s16 lbl_801AA12C[];
extern s16 lbl_801AA188[];
void fn_80022774(void *arg0, s32 arg1);
void fn_8002277C(void *arg0, int arg1);
void *fn_80022DCC(s32 *arg0);
s32 fn_80022E94(void *arg0, s32 arg1);
void fn_8002306C(u8 *arg0);
extern s32 fn_8003DED8(void *, s32);
extern void fn_8003E098();
extern void fn_80024750(s32);
extern void *fn_8003CD00(void *, s32);
extern void *fn_8003CE54(s32, s32, s32, s32, s32, s32, s32);
s32 fn_80024950(s32);
void fn_800244E0(s32 a, s32 b);
void fn_80024684(s32 arg0);
void fn_80024750(s32 unused);
s32 fn_80024858(void);
s32 fn_800248B4(void);
s32 fn_800248F0(void);
s32 fn_80024950(s32 arg0);
s32 fn_800249F4(s32 unused);
typedef struct PadInput8003B800 { u8 pad0[0x28]; u32 f28; u8 pad2C[0x14]; } PadInput8003B800;
extern PadInput8003B800 lbl_801A8C74[];
typedef struct Player8003B800 { u16 f0; s16 f2; s16 f4; s16 f6; s32 f8; s32 fc; s32 f10; s32 f14; s32 f18; u8 pad1C[0x154]; } Player8003B800;
typedef struct Game8003B800 { s32 f0; u8 pad4[8]; s32 fC; s32 f10; u8 pad14[0x90]; Player8003B800 players[4]; } Game8003B800;
s32 fn_80024BA8(s32 arg0);
void fn_80024BF0(u16 *arg0, s32 arg1);
void fn_8003C5F8(void *arg0, int arg1);
extern void fn_8003C6A4();
extern void *memset(void *, int, u32);
extern void fn_800A76F0(s16, s16);
extern void fn_800A73DC(u32);
s32 sprintf(char *s, const char *fmt, ...);
extern void fn_8003C42C(s32, s32);
void fn_80034198(void *arg0);
s32 fn_80034208(void *arg0_, s32 arg1);
void fn_800345F8(u8 *arg0, s32 arg1);
void fn_80034770(void *a_, s32 arg1);
void fn_800358AC(void *a_, s32 arg1);
void fn_80036224(void *arg0);
s32 fn_80036564(void *arg0, s32 arg1);
void fn_80036B00(char *arg0);
void fn_80036D40(char *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, char *arg5);
void fn_800393D8(u8 *arg0);
typedef struct F3A254Sub { char pad[0x2C4]; char *unk2C4; } F3A254Sub;
typedef struct F3A254Obj {
    char pad0[0x38]; F3A254Sub *unk38; char pad3C[0x6C]; f32 a8; char padAC[0xC]; f32 b8; char padBC[0xC]; f32 c8;
} F3A254Obj;
typedef struct F3A254Peer { char pad[0x108]; F3A254Obj *unk108; } F3A254Peer;
typedef struct F3A254 {
    char pad0[0x38]; F3A254Peer *unk38; char pad3C[0xCC]; F3A254Obj *unk108; char pad10C[0x28]; s32 unk134;
} F3A254;
void fn_80039448(s32 arg0);
void fn_80039488(void *arg0);
void fn_800394EC(char *arg0, s32 arg1);
void fn_80039694(void *self, int unused);
void fn_8003999C(void *arg0, s32 arg1);
void fn_80039CC0(void *arg0);
void fn_80039F24(u8 *arg0, s32 arg1);
void fn_8003A030(void *arg0);
void fn_8003A254(F3A254 *arg0);
void fn_8003AA6C(u8 *arg0);
void fn_8003AC74(void *arg0, int arg1);
void fn_8003AEAC(void *p, int unused);
void fn_8003B01C(void *arg0, int arg1);
void fn_8003B800(void *arg0, int arg1) {
    char *p = arg0;
    *(s32 *)(p + 0x14) = 0;
    *(s32 *)(p + 0x18) = 0;
    *(s16 *)(p + 0x10) = 1;
    *(s32 *)(p + 0x24) = 0;
    *(s32 *)(p + 0x20) = 0;
    *(s32 *)(p + 0x24) = 0;
    *(s32 *)(p + 0x28) = 0;
    *(s16 *)(p + 0x34) = 0;
    *(s16 *)(p + 0x2E) = 0;
    *(s16 *)(p + 0x30) = 0;
    *(s16 *)(p + 0x32) = 0x1E00;
    *(s32 *)(p + 0x38) = 0;
    *(s32 *)(p + 0x3C) = 0;
    *(s32 *)(p + 0x40) = 0;
    *(s32 *)(p + 0x44) = 0;
    *(s32 *)(p + 0x48) = 0;
    *(s32 *)(p + 0x4C) = 0;
    *(s32 *)(p + 0x50) = 0;
    *(s32 *)(p + 0x54) = 0;
    *(s32 *)(p + 0x58) = 0;
    *(s32 *)(p + 0x5C) = 0;
    fn_80040EF0(arg0, arg1);
}

extern char lbl_8017ED68[];
void fn_800A7B30(u32);
void fn_800A73DC(u32);
void fn_800A71CC(u8, u8);
void fn_800A76F0(s16, s16);
void fn_800A6BB0(const char *);
void fn_800A7A8C(u32);
void fn_8003B880(u16 *arg0, s32 arg1, s32 arg2, s32 arg3) {
    char buf[256];
    char *str = lbl_8017ED68;
    s32 n;
    s32 t;
    u16 flags = arg0[0];
    if (!(flags & 0x20)) {
        if (!(flags & 4)) {
            if (lbl_801AAFF8.f10 == 2) {
                fn_800A7B30(1);
                fn_800A73DC(0xFF8020FF);
                fn_800A71CC(0xE, 0xE);
                fn_800A76F0(arg1, arg2);
                fn_800A6BB0(str + 0x98);
                fn_800A7A8C(-2);
            }
        } else {
            t = *(s32 *)((char *)arg0 + 0x3C);
            n = t;
            if (t != 0) {
                if (n > 999) {
                    n = 999;
                }
                if (n == 1) {
                    sprintf(buf, str + 0xA4);
                } else {
                    sprintf(buf, str + 0xB4, n);
                }
                fn_800A7B30(1);
                fn_800A73DC(0xFF8020FF);
                fn_800A71CC(0xE, 0xE);
                fn_800A76F0(arg1, arg2);
                fn_800A6BB0(buf);
                fn_800A7A8C(-2);
            }
        }
    }
}

void fn_8003B9B0(u16 *arg0, s32 arg1, s32 arg2) {
    s32 pad[1];
    char buf[256];
    char *str = lbl_8017ED68;
    s32 n = ((s32 *)&lbl_801AAFF8)[0x12] + 1;
    u8 *p = *(u8 **)((u8 *)&lbl_801AAFF8 + 0x664);
    if (p != NULL) {
        s32 st = *(s32 *)(p + 8);
        if (!(*arg0 & 0x20) && !(st >= 7 && st < 0xD)) {
            switch (lbl_801AAFF8.f10) {
            case 2:
            case 6:
            case 9:
                if (fn_800248B4()) {
                    sprintf(buf, str + 0xC8);
                    fn_800A7B30(1);
                    fn_800A73DC(0x40FF40FF);
                    fn_800A71CC(0xE, 0xE);
                    fn_800A76F0(arg1, arg2);
                    fn_800A6BB0(buf);
                    fn_800A7A8C(-2);
                    return;
                }
                if (fn_80024858()) {
                    sprintf(buf, str + 0xD8);
                    fn_800A7B30(1);
                    fn_800A73DC(0x40FF40FF);
                    fn_800A71CC(0xC, 0xE);
                    fn_800A76F0(arg1, arg2);
                    fn_800A6BB0(buf);
                    fn_800A7A8C(-2);
                    return;
                }
                sprintf(buf, str + 0xE4, n);
                break;
            case 3:
            case 7:
            case 8:
                sprintf(buf, str + 0xF0, n);
                break;
            case 5:
                sprintf(buf, str + 0xE4, n);
                break;
            case 0:
            case 1:
            case 4:
            case 10:
            case 11:
            case 12:
            case 13:
            default:
                return;
            }
            fn_800A7B30(1);
            fn_800A73DC(0x40FF40FF);
            fn_800A71CC(0xE, 0xE);
            fn_800A76F0(arg1, arg2);
            fn_800A6BB0(buf);
            fn_800A7A8C(-2);
        }
    }
}

void fn_8003BBAC(u8 *arg0, s32 arg1, s32 arg2, s32 arg3) {
    extern s32 fn_800248B4();
    extern void fn_8003B9B0(void *, s32, s32, s32);
    extern void fn_800A6BB0(char *);
    extern void fn_800A71CC(s32, s32);
    extern void fn_800A73DC(s32);
    extern void fn_800A76F0(s16, s16);
    extern void sprintf(char *, char *, ...);
    extern char lbl_8017EF04[];
    extern char lbl_8017EF1C[];
    char sp14[0x108];
    s32 t;
    s32 mins;
    s32 secs;
    s32 hund;
    s32 st;

    if (!(*(u16 *)arg0 & 0x20) && *(s32 *)((u8 *)&lbl_801AAFF8 + 0xC) != 6) {
        fn_8003B9B0(arg0, arg1, arg2, 0);
        if (fn_800248B4() == 0
            && *(s32 *)((u8 *)&lbl_801AAFF8 + 0x10) != 2
            && *(s32 *)((u8 *)&lbl_801AAFF8 + 0x10) != 5
            && *(s32 *)((u8 *)&lbl_801AAFF8 + 0x10) != 9
            && *(u8 **)((u8 *)&lbl_801AAFF8 + 0x664) != NULL) {
            st = *(s32 *)(*(u8 **)((u8 *)&lbl_801AAFF8 + 0x664) + 8);
            switch (st) {
            case 6: case 7: case 8: case 9: case 10: case 11: case 12:
                break;
            default:
                t = *(s32 *)(arg0 + 0x58);
                if ((u32)t != 0) {
                    hund = ((t % 60) * 0x64) / 60;
                    mins = t / 60;
                    secs = mins % 60;
                    mins = mins / 60;
                    if (mins == 0) {
                        sprintf(sp14 + 8, lbl_8017EF04, secs, hund);
                    } else {
                        if (mins > 0x63) {
                            hund = 0x63;
                            mins = 0x63;
                            secs = 0x3B;
                        }
                        sprintf(sp14 + 8, lbl_8017EF1C, mins, secs, hund);
                    }
                    fn_800A73DC(-1);
                    fn_800A71CC(0xE, 0xE);
                    fn_800A76F0(arg1, arg2);
                    fn_800A6BB0(sp14 + 8);
                }
            }
        }
    }
}

#pragma push
#pragma opt_common_subs off
void fn_8003BD6C(void *arg0, int arg1, int arg2) {
    char *f = lbl_8017ED68;
    s32 *g = (s32 *)&lbl_801AAFF8;
    char buf2[0x100];
    char buf[0x100];
    s32 x, y;
    s32 t;
    s32 n;
    s32 late;
    s32 mode;
    if (g[5] != 0 && lbl_801AA1F8[0] != 0xF) {
    if (*(s16 *)((char *)arg0 + 4) == 0) { x = 0x18; y = 0x1c; } else { x = 0x178; y = 0x1c; }
    mode = *(s16 *)((char *)arg0 + 6);
    if (arg1 != 0) {
        switch (mode) {
        case 2:
            if (fn_80024950(0) != 1) mode = 1;
            break;
        case 0:
        case 1:
        case 3:
            mode = 1;
            break;
        }
    }
    n = ((T18 *)arg0)->f18;
    t = n % 60;
    late = t > 30;
    if (t <= 30) {
        switch (g[5]) {
        case 0: case 1: case 2: case 3: case 5: case 6:
            break;
        case 4:
            switch (mode) {
            case 1:
                if (g[4] == 2) {
                    fn_800A7B30(1); fn_800A73DC(0xFF8020FF); fn_800A71CC(14, 14); fn_800A76F0(x, y);
                    fn_800A6BB0(f + 0x1DC); fn_800A7A8C(-2);
                }
                break;
            case 2:
                if (fn_80024950(0) == 1) {
                    fn_8003BBAC(arg0, x, y, 0);
                } else {
                    n = *(s32 *)((char *)arg0 + 0x48) - *(s32 *)((char *)arg0 + 0x44);
                    if (n < 0) n = 0;
                    if (n > 9999) n = 9999;
                    if (n > 0) {
                        if (n == 1) sprintf(buf2, f + 0x134);
                        else sprintf(buf2, f + 0x140, n);
                        fn_800A7B30(1); fn_800A73DC(0xC0C040FF); fn_800A71CC(14, 14); fn_800A76F0(x, y);
                        fn_800A6BB0(buf2); fn_800A7A8C(-2);
                    }
                }
                break;
            case 0:
                if (g[4] == 2) {
                    fn_800A7B30(1); fn_800A73DC(0xC0C040FF); fn_800A71CC(14, 14); fn_800A76F0(x, y);
                    fn_800A6BB0(f + 0x88); fn_800A7A8C(-2);
                }
                break;
            case 3:
                if (n >= 0) {
                    fn_800A7B30(1); fn_800A73DC(0xC0C040FF); fn_800A71CC(14, 14); fn_800A76F0(x, y);
                    fn_800A6BB0(f + 0x88); fn_800A7A8C(-2);
                }
                break;
            }
            break;
        }
    }
    if (late != 0) {
        switch (g[5]) {
        case 0: case 1: case 2: case 3: case 5: case 6:
            break;
        case 4:
            switch (mode) {
            case 0:
                if (g[4] == 2) {
                    if (*(u16 *)arg0 & 0x10) {
                        fn_800A7B30(1); fn_800A73DC(0xFF4040FF); fn_800A71CC(14, 14); fn_800A76F0(x, y);
                        fn_800A6BB0(f + 0x1E8); fn_800A7A8C(-2);
                    } else {
                        fn_800A7B30(1); fn_800A73DC(0xFF8020FF); fn_800A71CC(14, 14); fn_800A76F0(x, y);
                        fn_800A6BB0(f + 0x1F4); fn_800A7A8C(-2);
                    }
                }
                break;
            case 1:
                if (g[4] == 2) {
                    fn_800A7B30(1); fn_800A73DC(0xFF8020FF); fn_800A71CC(14, 14); fn_800A76F0(x, y);
                    fn_800A6BB0(f + 0x1DC); fn_800A7A8C(-2);
                }
                break;
            case 2:
                if (fn_80024950(0) == 1) fn_8003BBAC(arg0, x, y, 0);
                else fn_8003B880(arg0, x, y, 0);
                break;
            case 3:
                n = ((T18 *)arg0)->f18;
                if (n >= 0) {
                    sprintf(buf, f + 0x1CC, n / 114);
                    fn_800A7B30(1); fn_800A73DC(0xFF8020FF); fn_800A71CC(14, 14); fn_800A76F0(x, y);
                    fn_800A6BB0(buf); fn_800A7A8C(-2);
                }
                break;
            }
            break;
        }
    }
    }
}
#pragma pop

void fn_8003C22C(void *arg0, int arg1) {
    char *p = arg0;
    s32 *g = (s32 *)&lbl_801AAFF8;
    if (*(s16 *)(p + 6) != 2) {
        fn_80021D74(arg0, 0);
        *(u16 *)p |= 2;
        *(u16 *)p &= ~0x40;
        if (arg1 == 0) {
            fn_8008F5E8(0x300, 6, 0x7F00, 0);
        }
        if (g[3] == 0) {
            fn_80024BF0(arg0, 0);
        }
        if (g[0x12] != 0) {
            *(u16 *)p |= 8;
        }
        *(s16 *)(p + 6) = 1;
        if (!(g[0] & 2)) {
            *(s16 *)(p + 6) = 2;
        }
        fn_8003B800(arg0, arg1);
        fn_800244E0(*(s16 *)(p + 4), 0);
    }
}

void fn_80041418(s32, s32);
void fn_8003C320(void *arg0, s32 arg1) {
    char *p = arg0;
    s32 *g = (s32 *)&lbl_801AAFF8;
    if (*(s16 *)(p + 6) != 2) {
        s32 t;
        fn_80021D74(arg0, 1);
        fn_800220C8(arg0, arg1);
        fn_8008F5E8(0x300, 6, 0x7F00, 0);
        *(s16 *)(p + 6) = 1;
        if (!(g[0] & 2)) {
            *(s16 *)(p + 6) = 2;
        }
        t = *(s32 *)(p + 0x58);
        *(s32 *)(p + 0x18) = 0;
        *(s32 *)(p + 0x38) = 0;
        *(s32 *)(p + 0x3C) = 0;
        *(s32 *)(p + 0x40) = 0;
        *(s32 *)(p + 0x44) = 0;
        *(s32 *)(p + 0x48) = 0;
        *(s32 *)(p + 0x4C) = 0;
        *(s32 *)(p + 0x50) = 0;
        *(s32 *)(p + 0x54) = *(s32 *)(p + 0x54) + 1;
        *(s32 *)(p + 0x58) = 0;
        *(s32 *)(p + 0x5C) = 0;
        *(s16 *)(p + 0x10) = *(s16 *)(p + 0x10) + 1;
        *(s32 *)(p + 0x58) = t;
        fn_800244E0(*(s16 *)(p + 4), 0);
        if (fn_80024950(1) < 2) {
            fn_80041418(-0x14, 1);
        }
    }
}

extern char lbl_801FE108;
void fn_80024684(s32);
void fn_8003C42C(s32 arg0, s32 arg1) {
    s32 r;
    s16 st = *(s16 *)(arg0 + 6);
    GSt *g = &lbl_801AAFF8;
    if (st != 0 && st != 3) {
        switch (g->f10) {
        case 2:
            r = fn_8003DED8((void *)arg0, 1);
            if (*(s8 *)lbl_801AA12C == 0) {
                if (r >= 0) {
                    fn_8003E098(r, arg0, &lbl_801FE108, 1);
                }
            } else if (r >= 0) {
                fn_8003E098(r, arg0, lbl_801AA12C, 1);
            }
            /* fallthrough */
        case 6:
        case 9:
            switch (arg1) {
            case 0:
                *(s16 *)(arg0 + 6) = 3;
                *(s32 *)(arg0 + 0x18) = -1;
                if (fn_80024950(0) != 0) {
                    *(s32 *)(arg0 + 0x18) = 0x474;
                }
                break;
            case 1:
                fn_8003C55C((void *)arg0, 1);
                break;
            }
            break;
        case 5:
            *(s16 *)(arg0 + 6) = 2;
            *(s32 *)(arg0 + 0x18) = 0;
            fn_80024684(1);
            break;
        case 0: case 1: case 3: case 4: case 7: case 8:
        case 10: case 11: case 12: case 13:
            break;
        }
    }
}

static inline u32 padTrigger8003B800(s32 idx) {
    return lbl_801A8C74[idx].f28;
}

static inline void clearEntry8003B800(Player8003B800 *p) {
    p->f0 &= 1;
    p->f6 = 0;
    p->f18 = 0;
}

static inline void resetEntry8003B800(void *arg0, s32 flag) {
    Player8003B800 *p = arg0;
    if (p->f6 != 0) {
        fn_800220C8(p, flag);
        fn_80021D90(p, flag);
        p->f0 &= 1;
        p->f6 = 0;
        p->f18 = 0;
        if (flag != 0) {
            p->f0 |= 0x10;
            if (fn_80024BA8(0) == 0) {
                fn_80024684(1);
            }
        }
    }
}

void fn_8003C55C(void *arg0, s32 arg1) {
    s32 flag = arg1;
    Unk8003C55C *p = arg0;
    s32 pad[2];
    if (p->count != 0) {
        fn_800220C8(p, flag);
        fn_80021D90(p, flag);
        p->flags &= 1;
        p->count = 0;
        p->field18 = 0;
        if (flag != 0) {
            p->flags |= 0x10;
            if (fn_80024BA8(0) == 0) {
                fn_80024684(1);
            }
        }
    }
}

void fn_8003C5F8(void *arg0, int arg1) {
    s32 *g = (s32 *)&lbl_801AAFF8;
    s32 pad[2];
    if (*(u16 *)arg0 & 1) {
        if ((g[0] & 1) || ((*(s16 *)((char *)arg0 + 6) != 3) && (fn_800249F4(0) == 1)) || (fn_800248B4() != 0) || (fn_800248F0() != 0)) {
            fn_8003BD6C(arg0, 1, arg1);
            return;
        }
        fn_8003BD6C(arg0, 0, arg1);
    }
}

void fn_8003C6A4(Player8003B800 *p) {
    Game8003B800 *g = (Game8003B800 *)&lbl_801AAFF8;
    s32 idx = p->f4;
    u16 fl;

    if (!(p->f0 & 1)) {
        return;
    }
    if (g->f0 & 0x40) {
        return;
    }
    switch (p->f6) {
    case 0:
        p->f18++;
        if ((p->f0 & 0x10) && p->f18 >= 0xB4) {
            p->f0 &= ~0x10;
        }
        if (fn_800249F4(0) == 1) {
            return;
        }
        if (lbl_801AA1F8[0] != 0) {
            return;
        }
        if (g->f0 & 1) {
            return;
        }
        if (g->fC == 0) {
            if (!(padTrigger8003B800(idx) & 0x1100)) {
                return;
            }
            fn_8002306C((u8 *)lbl_801AA12C);
        } else {
            if (!(padTrigger8003B800(idx) & 0x1000)) {
                return;
            }
        }
        switch (g->f10) {
        case 2:
            if (fn_800248B4() == 0 && fn_800248F0() == 0) {
                fn_8003C22C(p, 0);
            }
            break;
        case 3:
            fn_8003C22C(p, 0);
            fn_8003C22C(&g->players[p->f4 ^ 1], 1);
            break;
        case 4:
            if (g->fC == 0) {
                fn_8003C22C(p, 0);
            }
            break;
        case 5:
            if (g->fC == 0) {
                fn_8003C22C(p, 0);
            }
            break;
        case 6:
            if (g->fC == 0) {
                fn_8003C22C(p, 0);
            }
            break;
        case 7:
            if (g->fC == 0) {
                fn_8003C22C(p, 0);
            }
            break;
        case 8:
            fn_8003C22C(p, 0);
            fn_8003C22C(&g->players[p->f4 ^ 1], 1);
            break;
        case 9:
            if (g->fC == 0) {
                fn_8003C22C(p, 0);
            }
            break;
        case 13:
            fn_80024750(0);
            *(s32 *)(lbl_801A8D78 + 0x44) = 5;
            break;
        case 0:
        case 1:
        case 10:
        case 11:
        case 12:
            break;
        }
        break;
    case 1:
        if (g->f0 & 2) {
            p->f18++;
            break;
        }
        p->f6 = 2;
    case 2:
        if (g->fC == 3) {
            p->f14++;
        }
        p->f18++;
        break;
    case 3:
        if (g->f10 != 2 && g->f10 != 6 && g->f10 != 9) {
            resetEntry8003B800(p, 1);
            break;
        }
        if (fn_800248F0() != 0) {
            resetEntry8003B800(p, 1);
            break;
        }
        if (p->f18 < 0) {
            break;
        }
        if (lbl_801AA1F8[0] != 0) {
            break;
        }
        if (g->f0 & 1) {
            break;
        }
        fl = padTrigger8003B800(idx);
        if (fl & 0x100) {
            p->f18 = p->f18 / 0x72 * 0x72;
        }
        if (p->f18 < 0x460 && (fl & 0x1000)) {
            fn_8003C320(p, 0);
            break;
        }
        if (p->f18 != 0) {
            p->f18--;
        }
        if (p->f18 % 0x72 == 0x71) {
            fn_8008F5E8(0x300, 4, 0x7F00, 0);
        }
        if (p->f18 == 0) {
            resetEntry8003B800(p, 1);
        }
        break;
    case 4:
        p->f18--;
        if (p->f18 == 0) {
            resetEntry8003B800(p, 0);
        }
        break;
    }
}

void fn_8003CC08(s32 *p, s16 *q, s32 arg2) {
    p[0] = 1;
    p[2] = 0;
    p[3] = 0;
    p[8] = 0;
    p[10] = 0x64;
    p[11] = 0;
    p[12] = arg2;
    p[13] = 0;
    p[14] = 0;
    p[15] = 0;
    if (q != NULL) {
        p[1] = q[2];
        p[3] = q[4];
        p[4] = q[7];
        p[5] = q[2];
        p[6] = q[5];
        p[7] = q[6];
        p[0x47] = *(s32 *)((char *)q + 0x1C);
        p[10] = q[0x16];
        p[11] = (s32)q;
    }
    p[0x12] = 0;
    p[0x15] = 0;
    p[0x16] = 0;
    p[0x17] = 0;
    p[0x13] = 0;
    p[0x14] = 0;
    p[0x1E] = 0;
    p[0x21] = 0;
    p[0x22] = 0;
    p[0x23] = 0;
    p[0x1F] = 0;
    p[0x20] = 0;
    p[0x2A] = 0;
    p[0x2D] = 0;
    p[0x2E] = 0;
    p[0x2F] = 0;
    p[0x2B] = 0;
    p[0x2C] = 0;
    p[0x36] = 0;
    p[0x39] = 0;
    p[0x3A] = 0;
    p[0x3B] = 0;
    p[0x37] = 0;
    p[0x38] = 0;
    p[0x206] = 0;
    p[0x41] = 0;
    p[0x42] = 0;
    p[0x43] = 0;
}

void *fn_8003CD00(void *arg, s32 arg1) {
    extern void fn_8000F094(s32);
    extern void fn_80036D40(void *, s32, s32, s32, s32, void *);
    extern void fn_8003CC08(void *, void *, void *, s32);
    extern void *fn_8006C780(void *, s32, s32);
    extern void *memset(void *, int, u32);
    extern s32 lbl_801FE110;
    u8 sp10[0x100];
    s16 *arg0 = arg;
    s32 a1 = arg1;
    u8 *r31;
    u8 *r30;
    fn_80036D40(sp10, 1, arg0[5], 0, 0, &lbl_801FE110);
    if (arg0[5] == 0) {
        return NULL;
    }
    switch (arg0[2]) {
    case 0:
        fn_8000F094(0x04002000);
        break;
    case 1:
        fn_8000F094(0x08002000);
        break;
    case 2:
        fn_8000F094(0x10002000);
        break;
    case 3:
        fn_8000F094(0x20002000);
        break;
    }
    r30 = fn_8006C780(sp10, 0xD, 0);
    fn_8000F094(0);
    if (r30 == NULL) {
        return r30;
    }
    r31 = *(u8 **)(*(u8 **)(r30 + 0x18) + 0x50);
    memset(r31, 0, 0x82C);
    ((u8 **)((u8 *)&lbl_801AAFF8 + 0x668))[arg0[2]] = r31;
    *(u8 **)((u8 *)arg0 + 0x28) = r31;
    fn_8003CC08(r31, arg0, r30, a1);
    return r30;
}

void *fn_8003CE54(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6) {
    extern void fn_80036D40(void *, s32, s32, s32, s32, void *);
    extern void *fn_8006C780(void *, s32, s32);
    extern void fn_8003CC08(void *, s32, void *, s32);
    extern s32 lbl_801FE110;
    extern void *memset(void *, int, u32);
    u8 sp24[0x100];
    u8 *r24;
    u8 *r23;
    fn_80036D40(sp24, 1, arg2, 0, 0, &lbl_801FE110);
    if (arg2 == 0) {
        return NULL;
    }
    switch (arg0) {
    case 0:
        fn_8000F094(0x04002000);
        break;
    case 1:
        fn_8000F094(0x08002000);
        break;
    case 2:
        fn_8000F094(0x10002000);
        break;
    case 3:
        fn_8000F094(0x20002000);
        break;
    }
    r23 = fn_8006C780(sp24, 0xD, 0);
    fn_8000F094(0);
    if (r23 == NULL) {
        return r23;
    }
    r24 = *(u8 **)(*(u8 **)(r23 + 0x18) + 0x50);
    memset(r24, 0, 0x82C);
    ((u8 **)((u8 *)&lbl_801AAFF8 + 0x668))[arg0] = r24;
    fn_8003CC08(r24, 0, r23, 0);
    *(s32 *)(r24 + 4) = arg0;
    *(s32 *)(r24 + 0xC) = arg6;
    *(s32 *)(r24 + 0x10) = arg1;
    *(s32 *)(r24 + 0x14) = arg0;
    *(s32 *)(r24 + 0x18) = arg2;
    *(s32 *)(r24 + 0x1C) = arg3;
    *(s32 *)(r24 + 0x11C) = arg4;
    *(s32 *)(r24 + 0x28) = arg5;
    return r23;
}

void fn_8003CFB0(u8 *p, s32 arg1) {
    void fn_8003AA6C(u8 *, s32);
    void fn_8001B6A4(u8 *, s32);
    void fn_80036224(u8 *, s32);
    void fn_80034198(u8 *, s32);
    void fn_80022DCC(u8 *, s32);
    void fn_80022774(u8 *, s32);
    void fn_800415E4(u8 *, s32);
    void fn_800393D8(u8 *, s32);
    void fn_8001E430(u8 *, s32);
    if (arg1 == 0) {
        *(s32 *)(p + 0x20) = 0;
    } else if (*(u32 *)(p + 0x134) & 0x8000) {
        if (*(s32 *)(p + 0x20) / 16 == 3) {
            fn_8001E7E4(p, 0x33, 0);
        } else {
            *(s32 *)(p + 0x264) = 0;
            *(s32 *)(p + 0x260) = 0;
            *(s32 *)(p + 0x20) = 0;
        }
    }
    *(u32 *)p &= 0x206007;
    fn_8003AA6C(p, arg1);
    fn_8001B6A4(p, arg1);
    fn_80036224(p, arg1);
    fn_80034198(p, arg1);
    fn_80022DCC(p, arg1);
    if (!(*(u32 *)p & 4)) {
        fn_80022774(p, 0);
        fn_800415E4(p, 0);
        *(s32 *)(p + 0x24) = 0;
        if (lbl_801AAFF8.f10 == 8 || lbl_801AAFF8.f10 == 9) {
            *(s32 *)(p + 0x24) = ((s32 *)((u8 *)&lbl_801AAFF8 + 0x104))[*(s32 *)(p + 4) * 0x5C];
        }
    }
    fn_800393D8(p, arg1);
    if (*(s32 *)(p + 0x20) / 16 == 3) {
        fn_8001E7E4(p, 0x33, 0);
    } else {
        fn_8001E430(p, -1);
    }
    if (*(s32 *)(p + 0x24) + 1 >= *(s32 *)((u8 *)&lbl_801AAFF8 + 0x58)) {
        *(u32 *)p |= 0x4000;
    }
    *(f32 *)(p + 0x110) = 0.0f;
    *(f32 *)(p + 0x114) = 0.0f;
    *(f32 *)(p + 0x118) = 0.0f;
    *(s32 *)(p + 0x7F4) = -1;
    *(s32 *)(p + 0x7F8) = -1;
    *(s32 *)(p + 0x7FC) = -1;
    *(s32 *)(p + 0x800) = -1;
    *(s32 *)(p + 0x804) = -1;
    *(s32 *)(p + 0x808) = -1;
    *(s32 *)(p + 0x80C) = -1;
    *(s32 *)(p + 0x810) = -1;
    *(s32 *)(p + 0x814) = 0;
    *(u32 *)p |= 4;
}

extern void fn_80039694(void *, int);
extern void fn_8003B01C(void *, int);
extern void fn_8003AC74(void *, int);
extern void fn_8003AEAC(void *, int);
extern void fn_8001B820(void *, int);
extern void fn_8002277C(void *, int);
extern void fn_800415EC(void *, int);
extern s32 fn_8001B978();
void fn_8003D19C(u8 *arg0) {
    u32 *p;
    int i;
    for (i = 0; i < 4; i++) {
        p = *(u32 **)(arg0 + i * 0x30 + 0x48);
        if (p != NULL) {
            *p |= 1;
        }
    }
    fn_80039694(arg0, 0);
    fn_8003B01C(arg0, fn_80022E94(arg0, 0));
    fn_8003AC74(arg0, 0);
    fn_8003AEAC(arg0, 0);
    fn_8001B820(arg0, 0);
    fn_8002277C(arg0, 0);
    fn_800415EC(arg0, 0);
    fn_8001B978(arg0, 0);
    *(u32 *)arg0 &= ~0x200;
}

extern void fn_8001CEF0(void *, s32, s32);
extern s32 fn_80036564(void *, s32);
extern void fn_8003999C(void *, s32);
extern void fn_80042280(void *, s32);
void fn_8003D2A4(void *arg0) {
    M2C_UNK fn_8001BE98(void *, M2C_UNK);
    M2C_UNK fn_8001CEF0(void *, s32, s32);
    s32 fn_80036564(void *, M2C_UNK);
    M2C_UNK fn_8003999C(void *, M2C_UNK);
    M2C_UNK fn_80042280(void *, M2C_UNK);
    s32 temp_r31;
    s32 temp_r30;

    temp_r30 = M2C_FIELD(arg0, s32 *, 0x124);
    fn_8001BD6C(arg0, 0);
    fn_80042280(arg0, 0);
    temp_r31 = fn_80036564(arg0, 0);
    fn_8003999C(arg0, 0);
    fn_8001BE00(arg0, 0);
    fn_8001BE98(arg0, 0);
    fn_8001CEF0(arg0, temp_r30, temp_r31);
}

void fn_8003D338(u32 *arg0) {
    extern void fn_8001C42C(u32 *, s32);
    extern void fn_80036B00(u32 *, s32);
    extern void fn_80039448(u32 *, s32);
    extern void fn_80039CC0(u32 *, s32);
    extern void fn_8003A030(u32 *, s32);
    fn_8001C42C(arg0, 0);
    fn_80036B00(arg0, 0);
    fn_8003A030(arg0, 0);
    fn_80039CC0(arg0, 0);
    fn_80039448(arg0, 0);
    *arg0 &= ~0x400;
}

void fn_8003D3A4(void *p, s32 arg1) {
    typedef struct F3D3A4 {
        char pad0[4]; s32 unk4; char pad8[0x100]; u32 *unk108; char pad10C[0x1C]; u32 unk128; char pad12C[8]; u32 unk134;
    } F3D3A4;
    extern void fn_80039488();
    F3D3A4 *arg0 = p;
    s16 var_r4;
    if (arg1 == 0) {
        fn_80011750((void *)arg0->unk108);
        fn_80039488(p, 0);
        fn_800345F8(p, 0);
    } else {
        *arg0->unk108 &= ~1;
        var_r4 = 0;
        switch (arg0->unk4) {
        case 0: var_r4 = lbl_801AA188[0x14 / 2]; break;
        case 1: var_r4 = lbl_801AA188[0x16 / 2]; break;
        case 2: var_r4 = lbl_801AA188[0x18 / 2]; break;
        case 3: var_r4 = lbl_801AA188[0x1A / 2]; break;
        }
        if (!(var_r4 & 1)) {
            *arg0->unk108 |= 1;
        }
        if (arg0->unk128 & 2) {
            *arg0->unk108 |= 1;
        }
        if (arg0->unk134 & 0x400) {
            *arg0->unk108 |= 1;
        }
    }
}

extern s32 fn_80034208(void *, s32);
extern void fn_80034770(void *, s32);
extern void fn_800358AC(void *, s32);
void fn_8003D4C4(u8 *a) {
    extern void fn_8003A254();
    u8 *b = *(u8 **)(a + 0x38);
    if (b != 0 && *(u32 *)(b + 0x108) != 0) {
        if (!(*(u32 *)a & 0x400) && !(*(u32 *)b & 0x400)) {
            *(u32 *)a |= 0x400;
            *(u32 *)*(u8 **)(a + 0x38) |= 0x400;
            fn_80039F24(a, 0);
            fn_80039F24(*(u8 **)(a + 0x38), 0);
            fn_8003A254(a, 0);
            fn_8003A254(*(u8 **)(a + 0x38), 0);
            fn_80034208(a, 0);
            fn_80034770(a, 0);
            fn_800358AC(a, 0);
            if (*(u32 *)(a + 0x120) & 0x100) {
                if (!(*(u32 *)(a + 0x130) & 0x80000000)) {
                    *(u32 *)(a + 0x130) |= 0x80000000;
                }
            } else if (*(u32 *)(a + 0x130) & 0x80000000) {
                *(u32 *)(a + 0x130) &= 0x7FFFFFFF;
            }
            if (*(u32 *)(*(u8 **)(a + 0x38) + 0x120) & 0x100) {
                if (!(*(u32 *)(*(u8 **)(a + 0x38) + 0x130) & 0x80000000)) {
                    *(u32 *)(*(u8 **)(a + 0x38) + 0x130) |= 0x80000000;
                }
            } else if (*(u32 *)(*(u8 **)(a + 0x38) + 0x130) & 0x80000000) {
                *(u32 *)(*(u8 **)(a + 0x38) + 0x130) &= 0x7FFFFFFF;
            }
        }
    }
    fn_800394EC((char *)a, 0);
    fn_8001DFAC(a);
}

void fn_8003D618(void) {

}
