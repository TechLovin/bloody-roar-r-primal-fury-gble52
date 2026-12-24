/* 0x800876F8-0x800885B4. Original file name unknown; boundaries from constant pools. */
#include "common.h"

extern u32 HSD_Rand();
s32 fn_800083E8(s32 n);
s32 fn_800876F8();
extern s32 fn_8001A3C4(s32, s32);
extern u32 lbl_801A8C34[];
extern s32 fn_8000CAD4(s32);
extern s32 fn_8000E06C(void *, s32);
extern s32 fn_8000E338(s32);
extern s32 fn_800A5AC4(s32, s32);
s32 *fn_80007F88(s32, void *, s32);
extern u8 lbl_801A8D78[];
void fn_8000709C(void);
void fn_800070DC(void);
u8 fn_80007108(void);
void fn_800072EC(void);
void fn_80007420(void);
void fn_80007564(void);
void *memset(void *, int, unsigned long);
s32 *fn_80007F88(s32 arg0, void *arg1, s32 arg2);
void fn_800082A8(void);
void fn_80008310(s32 a, s32 b);
s32 fn_800083E8(s32 arg0);
void fn_80009DF8(void);
void fn_8000AC94(s32 arg0);
void fn_8000AD30(void);
s32 fn_8000AD80(void *arg);
s32 fn_8000CAD4(s32 arg0);
s32 fn_8000E06C(void *arg0, s32 flags);
s32 fn_8000E338(s32 arg0);
s32 fn_8000EDFC(u32 arg0, u32 arg1);
void fn_8000FD54(s32 arg0);
void fn_800105A8(void);
s32 fn_8001A3C4(s32 arg0, s32 arg1);
extern void fn_8002E124(void *, s32);
void fn_80051E30(s32);
extern s32 fn_800083E8(s32);
extern void *memset(void *, int, u32);
void fn_8002E124(void *arg0, s32 arg1);
extern u32 HSD_Rand();
extern u32 HSD_Rand();
void fn_80068DC8(s32);
void fn_80051E30(s32 arg0);
extern s32 fn_8000CAD4(s32);
extern s32 fn_8000E06C(void *, s32);
s32 fn_8005A654(void);
extern void fn_80068DC8(s32);
void fn_80068DC8(s32 arg0);
void fn_8006BDA8(s32 arg0);
extern s32 fn_8001A3C4(s32, s32);
s32 fn_800876F8() {
    extern void fn_8000FD54(s32);
    extern void fn_800C9A68(void);
    extern void fn_8000AC94(s32);
    extern void fn_80007420(s32);
    extern void fn_8000709C(void);
    extern void fn_800A3C58(s32, s32);
    extern void fn_80087888(s32);
    extern u8 HSD_PadGetRawQueueCount(void);
    extern void fn_80009DF8(void);
    extern s32 fn_8000AD80(void *);
    extern void fn_800083E8(s32);
    extern void fn_80008310(s32, s32);
    extern void HSD_GObj_RunProcs(void);
    extern void fn_80007108(void);
    extern void fn_800072EC(void);
    extern void fn_800082A8(void);
    extern void fn_800070DC(void);
    extern void fn_80007564(void);
    extern void fn_8000AD30(void);
    extern void fn_800A3EA8(void);
    extern void fn_800C9A6C(void);
    extern void fn_800879F8(s32);
    extern void fn_800105A8(void);
    extern void fn_8000EDFC(s32, s32);
    u8 *g;
    s32 *cnt;
    s32 *res;
    s32 neg;

    fn_8000FD54(0);
    fn_800C9A68();
    fn_8000AC94(1);
    fn_80007420(0);
    fn_8000709C();
    fn_800A3C58(0x100, 0);
    g = lbl_801A8D78;
    res = (s32 *)(g + 0x4C);
    *res = 0;
    *(s32 *)(g + 0x50) = 0;
    fn_80087888(9);
    cnt = (s32 *)(g + 0x3C);
    while (*res >= 0) {
        *cnt = HSD_PadGetRawQueueCount();
        neg = -1;
        while ((u32)*cnt != 0) {
            fn_80009DF8();
            if (fn_8000AD80(lbl_801A8C34) < 0) {
                fn_800083E8(1);
                *res = neg;
            }
            fn_80008310(0, 5);
            HSD_GObj_RunProcs();
            fn_80008310(5, 0x19);
            *cnt = *cnt - 1;
        }
        fn_80007108();
        *cnt = 0;
        fn_80009DF8();
        if (fn_8000AD80(lbl_801A8C34) < 0) {
            fn_800083E8(1);
            *res = -1;
        }
        fn_80008310(0, 5);
        HSD_GObj_RunProcs();
        fn_80008310(5, 0x19);
        fn_800072EC();
    }
    fn_800082A8();
    fn_800070DC();
    fn_80007564();
    fn_8000AD30();
    fn_800A3EA8();
    fn_800C9A6C();
    fn_800879F8(9);
    fn_800105A8();
    fn_8000EDFC(0xFF, 0x10000);
    return *res;
}

extern u8 lbl_801874A8[];
extern u8 lbl_801AC8F0[];
void fn_80087A28(void);
void fn_8008B190(void);
void fn_8006BDA8(s32);
s32 fn_8005A654(void);
s32 fn_800885B4(void);
s32 fn_80088750(s32);
s32 fn_8005A654();
s32 fn_800885B4();
void fn_80087888(u32 arg0) {
    u8 *b = lbl_801874A8;
    s32 h;
    switch (arg0) {
    case 0:
        memset(lbl_801AC8F0, 0, 0x12);
        break;
    case 1:
        fn_80087A28();
        break;
    case 2:
        fn_8008B190();
        break;
    case 3:
        fn_80051E30(0);
        break;
    case 4:
        fn_8006BDA8(((u16)HSD_Rand() * 3) / 65536);
        break;
    case 5:
        fn_8002E124(0, ((u16)HSD_Rand() * 4) / 65536);
        break;
    case 6:
        fn_8005A654(0);
        break;
    case 7:
        fn_8000CAD4(0x2000);
        h = fn_8000E06C(lbl_801874A8, 0);
        fn_800A5AC4(fn_8001A3C4((s32)b + 0x14, 0x800), 0x69);
        fn_800A5AC4(fn_8001A3C4((s32)b + 0x24, 0x800), 0x68);
        fn_8000E338(h);
        fn_8000CAD4(0);
        fn_80068DC8(0);
        break;
    case 8:
        fn_800885B4(0);
        break;
    case 9:
        if (lbl_801A8C34[9] & 0x400) {
            fn_80088750(1);
        } else if (lbl_801A8C34[9] & 0x800) {
            fn_80088750(0);
        } else {
            fn_80088750(0);
        }
        break;
    }
}

void fn_8008B204(void);
void fn_800879F8(s32 arg0) {
    switch (arg0) {
    case 0:
    case 1:
        break;
    case 2:
        fn_8008B204();
        break;
    }
}

void fn_80087A28(void) {
    extern char fn_80087A98[];
    extern char lbl_80187508[];
    s32 *temp_r3;

    fn_800A5AC4(fn_8001A3C4((s32)lbl_80187508, 0x800), 0x69);
    temp_r3 = fn_80007F88(6, fn_80087A98, 8);
    if (temp_r3 != NULL) {
        memset(temp_r3, 0, 8);
        *temp_r3 = 0;
    }
}

s32 fn_80087A98(s32 *arg0, u32 arg1) {
    if (arg1 != 0) {
        if (arg1 & 1) {
            arg0[0] = 0xF0;
            return 1;
        }
        return 0;
    }
    switch (arg0[0]) {
    case 0:
        arg0[1] = 0;
        arg0[0] = 2;
        break;
    case 0xF0:
        arg0[0] = 0xF1;
        break;
    }
    return 0;
}
