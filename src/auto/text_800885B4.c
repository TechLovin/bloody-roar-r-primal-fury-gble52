/* 0x800885B4-0x8008B190. Original file name unknown; boundaries from constant pools. */
#include "common.h"

void fn_800ABDBC(u16, f32 *, f32 *, s32, u32, s32, f32 *, u16, f32);
extern void *memcpy(void *, const void *, unsigned long);
extern void fn_800A76F0(s16, s16);
extern void fn_800A711C(u8, u8, u8);
extern void fn_800A73DC(u32);
extern void fn_800A6B0C(u32);
extern void fn_800A6CD8(s32, s32);
extern void fn_800A6050(s32);
extern void *memcpy(void *, const void *, u32);

static inline void cp8003F018(u32 n, void *src, void *dst) {
    memcpy(dst, src, n);
}

s32 fn_8008ED30(void);
s32 fn_8008F5E8(s32, s32, s32, s32);
void fn_800A5ED8(s32, s32);
void fn_800A5F34(s16 arg0, s32 arg1);
void fn_800A5F90(s8 a, s8 b, s8 c);
void fn_800A600C(s16 arg0, s16 arg1);
void fn_800A6038(s16 arg0, s16 arg1);
void fn_800A6218(void);
typedef struct Obj8008AF5C {
    u8 pad0[4];
    u32 unk4;
    u8 pad8[0x40];
    s32 unk48;
    s32 unk4C;
    u8 pad50[4];
    s32 unk54;
    u8 pad58[4];
    s32 unk5C;
    u8 pad60[4];
    s32 unk64;
    u8 pad68[4];
    s32 unk6C;
    u8 pad70[4];
    s32 unk74;
    u8 pad78[4];
    f32 unk7C;
    u8 pad80[4];
    f32 unk84;
    u8 pad88[4];
    f32 unk8C;
    u8 pad90[4];
    u8 unk94[0x40];
    s32 unkD4;
    s32 unkD8;
    s32 unkDC;
    u16 unkE0;
    u8 padE2[2];
    s32 unkE4;
    u8 unkE8;
    u8 unkE9;
    u8 unkEA;
    u8 unkEB;
    s32 unkEC;
    f32 unkF0;
    u8 padF4[4];
    u16 unkF8;
    u8 padFA[2];
    u8 unkFC[0x18];
    u8 unk114[0x10];
    s32 unk124;
    s32 unk128;
} Obj8008AF5C;
extern s32 fn_8001A3C4(s32, s32);
extern u32 lbl_801A8C34[];
extern s32 fn_8000CAD4(s32);
extern s32 fn_8000E06C(void *, s32);
extern s32 fn_8000E338(s32);
extern s32 fn_800A5AC4(s32, s32);
s32 *fn_80007F88(s32, void *, s32);
extern u8 lbl_801A8D78[];
extern s16 lbl_801AA1F8[];
extern s16 lbl_801AA188[];
void *memset(void *, int, unsigned long);
s32 *fn_80007EFC(s32 arg0, void *arg1, s32 arg2);
s32 *fn_80007F88(s32 arg0, void *arg1, s32 arg2);
void fn_800085D0();
s32 fn_8000CAD4(s32 arg0);
s32 fn_8000DE60(void *arg0, s32 flags);
s32 fn_8000E06C(void *arg0, s32 flags);
s32 fn_8000E338(s32 arg0);
s32 fn_8001A3C4(s32 arg0, s32 arg1);
void *memcpy(void *, const void *, unsigned long);
extern s16 lbl_801AA188[];
void *memcpy(void *, const void *, unsigned long);
extern void *memset(void *, int, u32);
extern void fn_800A76F0(s16, s16);
extern void fn_800A711C(u8, u8, u8);
extern void fn_800A73DC(u32);
extern void fn_800A6B0C(u32);
void fn_800A7B30(u32);
void fn_800A73DC(u32);
void fn_800A71CC(u8, u8);
void fn_800A76F0(s16, s16);
void fn_800A6BB0(const char *);
void fn_800A7A8C(u32);

#define memcpy(d, s, n) cp8003F018(n, s, d)

#undef memcpy

extern s32 fn_8000CAD4(s32);
extern s32 fn_8000E06C(void *, s32);
s32 *fn_80007EFC(s32, void *, s32);
extern s32 fn_8001A3C4(s32, s32);
s32 *fn_80089318(s32 *arg0, s32 arg1, s32 arg2, s32 arg3);
s32 fn_800885B4(void);
s32 fn_80088750(s32);
s32 fn_800885B4();
s32 fn_800885B4(void) {
    extern char fn_800885F0[];
    s32 *p = fn_80007F88(5, fn_800885F0, 0x10);
    *p = 0;
    return 0;
}

s32 fn_8008ECA8(s32 arg0, s32 arg1, s32 arg2);
s32 fn_8008ED30(void);
s32 fn_800885F0(s32 *arg0, u32 arg1) {
    extern char lbl_801876AC[];
    if (arg1 != 0) {
        return 0;
    }
    switch (arg0[0]) {
    case 0:
        arg0[2] = 0;
        arg0[1] = 0;
        arg0[3] = 0;
        arg0[0] = 1;
        break;
    case 1:
        arg0[3] = fn_8000DE60(lbl_801876AC, 0);
        if (arg0[3] >= 0) {
            arg0[1] = fn_8008ECA8(0x11, 2, 0);
            arg0[2] = arg0[2] + 1;
            fn_8000E338(arg0[3]);
            arg0[0] = 2;
        }
        break;
    case 2:
        if (*(u32 *)((u8 *)&lbl_801A8C34 + 0x28) & 0x100) {
            fn_8008F5E8(0x300, 0x225, 0x7F00, 0);
        } else if (*(u32 *)((u8 *)&lbl_801A8C34 + 0x28) & 0x200) {
            arg0[0] = 0xF0;
        }
        break;
    case 0xF0:
        while (arg0[2] != 0) {
            fn_8008ED30();
            arg0[2] = arg0[2] - 1;
        }
        arg0[0] = 0xF1;
        break;
    case 0xF1:
        arg0[0] = -1;
        fn_800085D0(arg0);
        break;
    }
    return 0;
}

s32 fn_80088750(s32 arg0) {
    extern char fn_8008882C[];
    extern char fn_80088CE4[];
    extern char lbl_801876C4[];
    extern char lbl_801876D8[];
    s32 t;
    s32 *p;

    switch (arg0) {
    case 0:
        p = fn_80007F88(5, fn_8008882C, 0x10);
        fn_8000CAD4(0x2000);
        t = fn_8000E06C(lbl_801876C4, 0);
        fn_800A5AC4(fn_8001A3C4((s32)lbl_801876D8, 0x800), 0x69);
        fn_8000E338(t);
        fn_8000CAD4(0);
        break;
    case 1:
        p = fn_80007F88(5, fn_80088CE4, 0x10);
        break;
    }
    p[0] = 0;
    p[1] = arg0;
    return 0;
}

extern u8 lbl_80187508[];
s32 fn_8008882C(s32 *arg0, u32 arg1) {
    extern void fn_800085D0(s32 *);
    extern void fn_800A5F34(s32, s32);
    extern void fn_800A5F90(s32, s32, s32);
    extern void fn_800A600C(s32, s32);
    extern void fn_800A6038(s32, s32);
    extern void fn_800A6050(u32);
    extern void fn_800A6218(void);
    extern void fn_800A6BB0(u8 *);
    extern void fn_800A71CC(s32, s32);
    extern void fn_800A73DC(s32);
    extern void fn_800A76F0(s32, s32);
    extern void fn_800A7A8C(s32);
    extern void fn_800A7B30(s32);
    u8 *base = lbl_80187508;
    u8 *str = NULL;
    if (arg1 != 0) {
        arg0[0] = 0xF0;
    }
    switch (arg0[0]) {
    case 0:
        arg0[2] = 0;
        arg0[0] = 1;
        break;
    case 1:
        if (lbl_801A8C34[10] & 0x100) {
            arg0[2] = arg0[2] >= 0x28 ? 0 : arg0[2] + 1;
        }
        if (lbl_801A8C34[10] & 0x200) {
            arg0[2] = arg0[2] <= 0 ? 0x28 : arg0[2] - 1;
        }
        switch ((u32)arg0[2]) {
        case 0: arg0[3] = 0; str = base + 0x1e0; break;
        case 1: arg0[3] = 1; str = base + 0x210; break;
        case 2: arg0[3] = 0; str = base + 0x248; break;
        case 3: arg0[3] = 1; str = base + 0x278; break;
        case 4: arg0[3] = 0; str = base + 0x2b0; break;
        case 5: arg0[3] = 1; str = base + 0x2e0; break;
        case 6: arg0[3] = 0; str = base + 0x2fc; break;
        case 7: arg0[3] = 1; str = base + 0x32c; break;
        case 8: arg0[3] = 0; str = base + 0x364; break;
        case 9: arg0[3] = 0; str = base + 0x3b8; break;
        case 10: arg0[3] = 1; str = base + 0x3ec; break;
        case 11: arg0[3] = 0; str = base + 0x410; break;
        case 12: arg0[3] = 1; str = base + 0x434; break;
        case 13: arg0[3] = 0; str = base + 0x458; break;
        case 14: arg0[3] = 1; str = base + 0x4b8; break;
        case 15: arg0[3] = 0; str = base + 0x4f0; break;
        case 16: arg0[3] = 1; str = base + 0x540; break;
        case 17: arg0[3] = 0; str = base + 0x578; break;
        case 18: arg0[3] = 1; str = base + 0x5c4; break;
        case 19: arg0[3] = 0; str = base + 0x5fc; break;
        case 20: arg0[3] = 1; str = base + 0x650; break;
        case 21: arg0[3] = 0; str = base + 0x694; break;
        case 22: arg0[3] = 1; str = base + 0x6e4; break;
        case 23: arg0[3] = 0; str = base + 0x724; break;
        case 24: arg0[3] = 1; str = base + 0x778; break;
        case 25: arg0[3] = 0; str = base + 0x7b8; break;
        case 26: arg0[3] = 1; str = base + 0x814; break;
        case 27: arg0[3] = 0; str = base + 0x858; break;
        case 28: arg0[3] = 1; str = base + 0x8ac; break;
        case 29: arg0[3] = 0; str = base + 0x8ec; break;
        case 30: arg0[3] = 1; str = base + 0x938; break;
        case 31: arg0[3] = 0; str = base + 0x978; break;
        case 32: arg0[3] = 1; str = base + 0x9d0; break;
        case 33: arg0[3] = 0; str = base + 0xa14; break;
        case 34: arg0[3] = 1; str = base + 0xa70; break;
        case 35: arg0[3] = 0; str = base + 0xac4; break;
        case 36: arg0[3] = 1; str = base + 0xb18; break;
        case 37: arg0[3] = 0; str = base + 0xb54; break;
        case 38: arg0[3] = 1; str = base + 0xba8; break;
        case 39: arg0[3] = 0; str = base + 0xbdc; break;
        case 40: arg0[3] = 1; str = base + 0xc30; break;
        }
        fn_800A73DC(-1);
        fn_800A7B30(0x13);
        fn_800A71CC(0x18, 0x18);
        fn_800A76F0(0x10, 0x96);
        if (str != NULL) {
            fn_800A6BB0(str);
        }
        if (arg0[3] == 0) {
            fn_800A71CC(0x18, 0x18);
            fn_800A76F0(0x10, 0x12C);
            fn_800A6BB0(base + 0xc74);
            fn_800A7A8C(-4);
            fn_800A7A8C(-0x31);
        } else {
            fn_800A71CC(0x18, 0x18);
            fn_800A76F0(0x10, 0x12C);
            fn_800A6BB0(base + 0xc90);
            fn_800A7A8C(-4);
            fn_800A7A8C(-0x31);
        }
        fn_800A5F34(0x69, 4);
        fn_800A5F90(0, 0, 0);
        fn_800A600C(0x140, 0xF0);
        fn_800A6050(0x841F00FF);
        fn_800A6038(0x280, 0x1E0);
        fn_800A6218();
        break;
    case 0xF0:
        arg0[0] = 0xF1;
        break;
    case 0xF1:
        arg0[0] = -1;
        fn_800085D0(arg0);
        break;
    }
    return 0;
}

s32 fn_80088CE4(s32 *arg0, u32 arg1) {
    extern void fn_800C4480(s32, s32, s32);
    extern void fn_800085D0(void);
    s32 saved;
    s32 pad[2];
    if (arg1 != 0) {
        *arg0 = 0xF0;
    }
    switch (*arg0) {
    case 0:
        arg0[2] = 0;
        *arg0 = 1;
        break;
    case 1:
        if (lbl_801A8C34[10] & 0x100) {
            arg0[2] = (arg0[2] >= 0x7D) ? 0 : arg0[2] + 1;
        }
        if (lbl_801A8C34[10] & 0x200) {
            arg0[2] = (arg0[2] <= 0) ? 0x7D : arg0[2] - 1;
        }
        if ((arg0[2] & 1) == 0) {
            saved = *(s32 *)(lbl_801A8D78 + 0x1368);
            *(s32 *)(lbl_801A8D78 + 0x1368) = 0;
        } else {
            saved = *(s32 *)(lbl_801A8D78 + 0x1368);
            *(s32 *)(lbl_801A8D78 + 0x1368) = 1;
        }
        switch ((u32)arg0[2]) {
        case 0x0: case 0x1: fn_800C4480(0, 0, 8); break;
        case 0x2: case 0x3: fn_800C4480(0, 1, 8); break;
        case 0x4: case 0x5: fn_800C4480(0, 2, 8); break;
        case 0x6: case 0x7: fn_800C4480(0, 3, 8); break;
        case 0x8: case 0x9: fn_800C4480(0, 4, 8); break;
        case 0xC: case 0xD: fn_800C4480(0, 6, 8); break;
        case 0xE: case 0xF: fn_800C4480(0, 7, 8); break;
        case 0x10: case 0x11: fn_800C4480(0, 0xE, 8); break;
        case 0x12: case 0x13: fn_800C4480(0, 0xF, 8); break;
        case 0x14: case 0x15: fn_800C4480(0, 0x10, 8); break;
        case 0x16: case 0x17: fn_800C4480(0, 0x11, 8); break;
        case 0x18: case 0x19: fn_800C4480(0, 0x12, 8); break;
        case 0x1A: case 0x1B: fn_800C4480(0, 0x13, 8); break;
        case 0x1C: case 0x1D: fn_800C4480(0, 0x14, 8); break;
        case 0x1E: case 0x1F: fn_800C4480(0, 0x15, 8); break;
        case 0x20: case 0x21: fn_800C4480(0, 0x16, 8); break;
        case 0x22: case 0x23: fn_800C4480(0, 0x17, 8); break;
        case 0x24: case 0x25: fn_800C4480(0, 0x18, 8); break;
        case 0x26: case 0x27: fn_800C4480(0, 0x19, 8); break;
        case 0x28: case 0x29: fn_800C4480(0, 0x1A, 8); break;
        case 0x2A: case 0x2B: fn_800C4480(0, 0x1B, 8); break;
        case 0x2C: case 0x2D: fn_800C4480(0, 0x1C, 8); break;
        case 0x2E: case 0x2F: fn_800C4480(0, 0x1D, 8); break;
        case 0x30: case 0x31: fn_800C4480(0, 0x1E, 8); break;
        case 0x32: case 0x33: fn_800C4480(0, 0x1F, 8); break;
        case 0x34: case 0x35: fn_800C4480(0, 0x20, 8); break;
        case 0x36: case 0x37: fn_800C4480(0, 0x21, 8); break;
        case 0x38: case 0x39: fn_800C4480(0, 0x22, 8); break;
        case 0x3A: case 0x3B: fn_800C4480(0, 0x23, 8); break;
        case 0x3C: case 0x3D: fn_800C4480(0, 0x24, 8); break;
        case 0x3E: case 0x3F: fn_800C4480(0, 0x25, 8); break;
        case 0x40: case 0x41: fn_800C4480(0, 0x26, 8); break;
        case 0x42: case 0x43: fn_800C4480(0, 0x27, 8); break;
        case 0x44: case 0x45: fn_800C4480(0, 0x28, 8); break;
        case 0x46: case 0x47: fn_800C4480(0, 0x29, 8); break;
        case 0x48: case 0x49: fn_800C4480(0, 0x2A, 8); break;
        case 0x4A: case 0x4B: fn_800C4480(0, 0x2B, 8); break;
        case 0x4C: case 0x4D: fn_800C4480(0, 0x2C, 8); break;
        case 0x4E: case 0x4F: fn_800C4480(0, 0x2D, 8); break;
        case 0x50: case 0x51: fn_800C4480(0, 0x2F, 8); break;
        case 0x52: case 0x53: fn_800C4480(0, 0x30, 8); break;
        case 0x54: case 0x55: fn_800C4480(0, 0x31, 8); break;
        case 0x56: case 0x57: fn_800C4480(0, 0x32, 8); break;
        case 0x58: case 0x59: fn_800C4480(0, 0x33, 8); break;
        case 0x5A: case 0x5B: fn_800C4480(0, 0x34, 8); break;
        case 0x5C: case 0x5D: fn_800C4480(0, 0x36, 8); break;
        case 0x5E: case 0x5F: fn_800C4480(0, 0x38, 8); break;
        case 0x60: case 0x61: fn_800C4480(0, 0x39, 8); break;
        case 0x62: case 0x63: fn_800C4480(0, 0x3A, 8); break;
        case 0x64: case 0x65: fn_800C4480(0, 0x3B, 8); break;
        case 0x66: case 0x67: fn_800C4480(0, 0x3C, 8); break;
        case 0x68: case 0x69: fn_800C4480(0, 0x3D, 8); break;
        case 0x6A: case 0x6B: fn_800C4480(0, 0x3E, 8); break;
        case 0x6C: case 0x6D: fn_800C4480(0, 0x3F, 8); break;
        case 0x6E: case 0x6F: fn_800C4480(0, 0x40, 8); break;
        case 0x70: case 0x71: fn_800C4480(0, 0x41, 8); break;
        case 0x72: case 0x73: fn_800C4480(0, 0x42, 8); break;
        case 0x74: case 0x75: fn_800C4480(0, 0x43, 8); break;
        case 0x76: case 0x77: fn_800C4480(0, 0x44, 8); break;
        case 0x78: case 0x79: fn_800C4480(0, 0x45, 8); break;
        case 0x7A: case 0x7B: fn_800C4480(0, 0x46, 8); break;
        case 0x7C: case 0x7D: fn_800C4480(0, 0x48, 8); break;
        }
        *(s32 *)(lbl_801A8D78 + 0x1368) = saved;
        break;
    case 0xF0:
        *arg0 = 0xF1;
        break;
    case 0xF1:
        *arg0 = -1;
        fn_800085D0();
        break;
    }
    return 0;
}

s32 fn_8008962C(s32 *arg0, u32 arg1);
s32 *fn_80089318(s32 *arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 *d;
    f32 *sf = (f32 *)arg0;
    if (arg3 == 0) {
        d = fn_80007F88(0x14, fn_8008962C, 0x14C);
    } else {
        d = fn_80007EFC(0x14, fn_8008962C, 0x14C);
    }
    if (d != NULL) {
        f32 *df = (f32 *)d;
        memset(d, 0, 0x14C);
        d[3] = arg1;
        d[1] = arg0[0] | arg0[1];
        d[0x44 / 4] = arg2;
        switch (d[1] & 0x7F) {
        case 1:
        case 4:
            d[0x4C / 4] = arg0[2];
            d[0x54 / 4] = arg0[3];
            d[0x64 / 4] = (u8)arg0[4];
            d[0x6C / 4] = (u8)arg0[5];
            d[0x74 / 4] = (u8)arg0[6];
            d[0x5C / 4] = arg0[7];
            d[0x48 / 4] = arg0[8];
            d[0xDC / 4] = (s32)(arg0 + 9);
            break;
        case 2:
        case 8:
            d[0x4C / 4] = arg0[2];
            d[0x54 / 4] = arg0[3];
            d[0x64 / 4] = (u8)arg0[4];
            d[0x6C / 4] = (u8)arg0[5];
            d[0x74 / 4] = (u8)arg0[6];
            d[0x5C / 4] = arg0[7];
            d[0x48 / 4] = arg0[8];
            d[0xD4 / 4] = arg0[9];
            d[0xD8 / 4] = arg0[10];
            break;
        case 0x10:
        case 0x20:
            *(u16 *)((u8 *)d + 0xE0) = arg0[2];
            d[0xE4 / 4] = arg0[3];
            *((u8 *)d + 0xE8) = arg0[4];
            *((u8 *)d + 0xE9) = arg0[5];
            *((u8 *)d + 0xEA) = arg0[6];
            d[0x4C / 4] = arg0[7];
            d[0x54 / 4] = arg0[8];
            d[0x64 / 4] = (s16)arg0[9];
            d[0x6C / 4] = (s16)arg0[10];
            d[0x5C / 4] = arg0[11];
            df[0xF0 / 4] = sf[12];
            df[0x7C / 4] = sf[13];
            df[0x84 / 4] = sf[14];
            df[0x8C / 4] = sf[15];
            d[0x48 / 4] = arg0[16];
            if (d[0x48 / 4] & 0x1000) {
                memcpy((u8 *)d + 0x94, arg0 + 0x11, 0x20);
            }
            break;
        case 0x40:
            *(u16 *)((u8 *)d + 0xF8) = arg0[2];
            df[0xFC / 4] = sf[3];
            df[0x100 / 4] = sf[4];
            df[0x104 / 4] = sf[5];
            df[0x114 / 4] = sf[6];
            df[0x118 / 4] = sf[7];
            d[0x5C / 4] = arg0[8];
            d[0x124 / 4] = arg0[9];
            d[0x128 / 4] = arg0[10];
            df[0x8C / 4] = sf[11];
            d[0x48 / 4] = (u16)arg0[12];
            if (*(u16 *)((u8 *)d + 0xF8) & 0x10) {
                memcpy((u8 *)d + 0x94, arg0 + 0xD, 0x20);
            }
            break;
        case 0x80:
            d[0xD4 / 4] = arg0[2];
            df[0x12C / 4] = sf[3];
            df[0x130 / 4] = sf[4];
            df[0x134 / 4] = sf[5];
            df[0x138 / 4] = sf[6];
            break;
        }
        return d;
    }
    return NULL;
}

extern void fn_800897FC(void *);
extern void fn_8008AF5C(void *);
extern f32 lbl_80200DA0;
s32 fn_8008962C(s32 *arg0, u32 arg1) {
    u32 flags;
    if (arg1 != 0) {
        if (arg1 & 1) {
            arg0[0] = 0xF0;
            return 1;
        }
        if (arg1 & 0x40000000) {
            arg0[0] = 0xF8;
            return 1;
        }
        if (arg1 & 0x80000000) {
            arg0[0] = 1;
            return 1;
        }
        return 0;
    }
    switch (arg0[0]) {
    case 0xF2:
    case 0xF3:
    case 0xF4:
    case 0xF5:
    case 0xF6:
    case 0xF7:
        break;
    case 0:
        arg0[0] = 1;
        break;
    case 1:
        if ((u32)arg0[5] == 0) {
            return 0;
        }
        if (lbl_801AA1F8[0] == 0 || (arg0[1] & 0x100)) {
            fn_800897FC(arg0);
        }
        flags = arg0[1];
        if (flags & 0x10) {
            if (!(*(u32 *)((u8 *)lbl_801AA188 + 4) & 4)) {
                return 0;
            }
        } else if (flags & 0x20) {
            if (!(*(u32 *)((u8 *)lbl_801AA188 + 4) & 0x10)) {
                return 0;
            }
        }
        if (flags & 0x10000) {
            return 0;
        }
        if (arg0[0x19] == 0 || arg0[0x1B] == 0) {
            if (lbl_80200DA0 == ((f32 *)arg0)[0x45] || lbl_80200DA0 == ((f32 *)arg0)[0x46]) {
                return 0;
            }
        }
        fn_8008AF5C(arg0);
        break;
    case 0xF0:
        arg0[0] = 0xF1;
    case 0xF1:
        *(s32 *)arg0[0x11] = 0;
        arg0[0] = -1;
        fn_800085D0(arg0);
        break;
    }
    return 0;
}

void fn_800897FC(void *arg0) {
    if (((int *)arg0)[1] & 0x8000) return;
}

void fn_8008AF5C(void *p) {
    Obj8008AF5C *arg0 = p;
    extern void fn_800A5ED8(u16, s32);
    extern void fn_800A5F34(u16, s32);
    extern void fn_800A5F90(u8, u8, u8);
    extern void fn_800A5FDC(s32);
    extern void fn_800A5FF8(u8);
    extern void fn_800A600C(s16, s16);
    extern void fn_800A6024(s16);
    extern void fn_800A6038(s16, s16);
    extern void fn_800A6050(s32);
    extern void fn_800A60AC(f32);
    extern void fn_800A60EC(f32, s32);
    extern void fn_800A6150(void *);
    extern void fn_800A6218(void);
    extern void fn_800A6B0C(s32);
    extern void fn_800A6CD8(s32, s32);
    extern void fn_800A711C(u8, u8, s8);
    extern void fn_800A73DC(s32);
    extern void fn_800A76F0(s16, s16);
    extern void fn_800A7A8C(s32);
    extern void fn_800A7B30(s32);
    extern void fn_800ABDBC(u16, void *, void *, s32, s32, s32, void *, u16, f32);
    switch (arg0->unk4 & 0x7F) {
    case 1:
        fn_800A76F0(arg0->unk4C >> 16, arg0->unk54 >> 16);
        fn_800A711C(arg0->unk64, arg0->unk6C, arg0->unk74);
        fn_800A73DC(arg0->unk5C);
        fn_800A7B30(arg0->unk48);
        fn_800A6B0C(arg0->unkDC);
        fn_800A7A8C(~arg0->unk48);
        break;
    case 2:
        fn_800A76F0(arg0->unk4C >> 16, arg0->unk54 >> 16);
        fn_800A711C(arg0->unk64, arg0->unk6C, arg0->unk74);
        fn_800A73DC(arg0->unk5C);
        fn_800A7B30(arg0->unk48);
        fn_800A6CD8(arg0->unkD4, arg0->unkD8);
        fn_800A7A8C(~arg0->unk48);
        break;
    case 0x80:
        break;
    case 0x10:
    case 0x20:
        if (arg0->unk4 & 0x20000) {
            fn_800A5F34(arg0->unkE0, arg0->unkE4);
        } else {
            fn_800A5ED8(arg0->unkE0, arg0->unkE4);
        }
        fn_800A5F90(arg0->unkE8, arg0->unkE9, arg0->unkEA);
        fn_800A5FF8(arg0->unkEB);
        fn_800A600C(arg0->unk4C / 65536, arg0->unk54 / 65536);
        fn_800A6038(arg0->unk64, arg0->unk6C);
        fn_800A6024(arg0->unkEC);
        fn_800A6050(arg0->unk5C);
        fn_800A60AC(arg0->unkF0);
        fn_800A60EC(arg0->unk7C, 0x200);
        fn_800A60EC(arg0->unk84, 0x400);
        fn_800A60EC(arg0->unk8C, 0x800);
        fn_800A6150(arg0->unk94);
        fn_800A5FDC(arg0->unk48);
        fn_800A6218();
        break;
    case 0x40:
        fn_800ABDBC(arg0->unkF8, arg0->unkFC, arg0->unk114, arg0->unk5C, arg0->unk124, arg0->unk128, arg0->unk94, arg0->unk48, arg0->unk8C);
        break;
    }
}
