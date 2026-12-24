/* 0x8008FAB4-0x80090D44. Original file name unknown; boundaries from constant pools. */
#include "common.h"

s32 fn_8008ED30(void);
typedef struct Unk911F8 { struct Unk911F8 *prev; struct Unk911F8 *next; s32 a; u32 flags; s32 (*cb)(void); } Unk911F8;
s32 fn_8008F5E8(s32, s32, s32, s32);
s32 fn_8008FAE8();
extern u32 lbl_801A8C34[];
typedef struct ObjA3 {
    u8 pad0[2];
    u8 f2;
    u8 f3;
    u8 f4;
    u8 pad5;
    u8 f6;
    u8 f7;
    void (*f8)(void *, s32);
    u8 padC[4];
    void *f10;
} ObjA3;
extern u8 lbl_801A8D78[];
extern s16 lbl_801AA12C[];
void fn_8000709C(void);
void fn_800070DC(void);
u8 fn_80007108(void);
void fn_800072EC(void);
void fn_80007420(void);
void fn_80007564(void);
void fn_80008310(s32 a, s32 b);
void fn_80009DF8(void);
void fn_8000A300(void *arg0, s32 arg1, s8 arg2);
void fn_8000A33C(ObjA3 *o);
void fn_8008FAB4(void);
s32 fn_8000D294(void);
u32 fn_8000E92C(s32 arg0);
extern s16 lbl_801AA12C[];
s32 fn_8008ED30(void);
void fn_8008E5B0(void);
extern s32 fn_80091560(void);
extern s32 fn_800911F8(s32 arg0, Unk911F8 *arg1, u32 arg2, s32 (*arg3)(void));
s32 fn_8008ED30(void);
int fn_8008F00C(void);
extern s32 fn_80091560(void);
extern s32 fn_80091568(void);
extern s32 DVDGetDriveStatus(void);
s32 fn_8008F5E8(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void fn_8008FAB4(void) {
    if (fn_80091560() != 0U) {
        fn_80091568();
        fn_8000E92C(DVDGetDriveStatus());
    }
}

s32 fn_8008FAE8() {
    extern s32 fn_80007108();
    extern void fn_80007420(s32);
    extern void fn_8000709C(void);
    extern void fn_800072EC(void);
    extern void fn_800070DC(void);
    extern void fn_80007564(void);
    extern void fn_80008310(s32, s32);
    extern void fn_80009DF8(void);
    extern void fn_8000D294(s32);
    extern void fn_8008FBD0(void *, s32);
    extern void fn_800A3C58(s32, s32);
    extern void fn_800A3EA8(void);
    extern void HSD_GObj_RunProcs(void);
    struct { s32 w[7]; s32 a; s32 tail[10]; } s;
    s32 pad;

    pad = 0;
    s.a = 0;
    fn_800A3C58(0x100, 0);
    fn_80007420(0);
    fn_8000709C();
    *(s32 *)(lbl_801A8D78 + 0x4C) = 0;
    *(s32 *)(lbl_801A8D78 + 0x50) = 0;
    while (*(s32 *)(lbl_801A8D78 + 0x4C) >= 0) {
        *(s32 *)(lbl_801A8D78 + 0x3C) = fn_80007108();
        fn_8000D294(0);
        while (*(u32 *)(lbl_801A8D78 + 0x3C) != 0) {
            fn_80009DF8();
            fn_8008FBD0(&s, 0);
            fn_80008310(0, 5);
            HSD_GObj_RunProcs();
            fn_80008310(5, 0x19);
            *(s32 *)(lbl_801A8D78 + 0x3C) = *(s32 *)(lbl_801A8D78 + 0x3C) - 1;
        }
        fn_800072EC();
    }
    fn_800070DC();
    fn_80007564();
    fn_800A3EA8();
    return *(s32 *)(lbl_801A8D78 + 0x4C);
}

extern void fn_8008FD74(void);
extern s32 lbl_801FEEE0;
s32 fn_8008FBD0(u8 *arg0, u32 arg1) {
    if (arg1 != 0) {
        return 0;
    }
    switch (*(s32 *)(arg0 + 0x1C)) {
    case 0:
        *(s32 *)(arg0 + 0x20) = 0;
        fn_8008F00C();
        fn_8000A300(arg0, (s32)fn_8008FD74, 0xE);
        *(s16 *)(arg0 + 0x24) = 0;
        *(s16 *)(arg0 + 0x26) = 0;
        *(s16 *)(arg0 + 0x28) = 0;
        *(s16 *)(arg0 + 0x2A) = 0;
        *(s16 *)(arg0 + 0x2C) = 0;
        *(s16 *)(arg0 + 0x2E) = 0x40;
        *(s16 *)(arg0 + 0x30) = 0x40;
        *(s16 *)(arg0 + 0x32) = 0x40;
        *(s16 *)(arg0 + 0x34) = 0;
        *(s16 *)(arg0 + 0x36) = 0;
        *(s16 *)(arg0 + 0x38) = 0;
        *(s16 *)(arg0 + 0x3A) = lbl_801AA12C[4];
        *(s16 *)(arg0 + 0x3C) = lbl_801AA12C[6];
        *(s16 *)(arg0 + 0x3E) = lbl_801AA12C[5];
        *(s16 *)(arg0 + 0x44) = 0;
        *(s16 *)(arg0 + 0x46) = 0;
        *(s16 *)(arg0 + 0x42) = lbl_801FEEE0;
        *(s32 *)(arg0 + 0x1C) = *(s32 *)(arg0 + 0x1C) + 1;
        break;
    case 1:
        if (lbl_801A8C34[10] & 0x1000) {
            fn_8008F5E8(0x300, 6, 0x7F00, 0);
            *(s32 *)(arg0 + 0x1C) = 0xF0;
            *(s32 *)(arg0 + 0x20) = 0;
        }
        fn_8000A33C((ObjA3 *)arg0);
        break;
    case 0xF0:
        fn_8008E5B0();
        while (*(s16 *)(arg0 + 0x46)) {
            (*(s16 *)(arg0 + 0x46))--;
            fn_8008ED30();
        }
        lbl_801AA12C[4] = *(s16 *)(arg0 + 0x3A);
        lbl_801AA12C[6] = *(s16 *)(arg0 + 0x3C);
        lbl_801AA12C[5] = *(s16 *)(arg0 + 0x3E);
        *(s32 *)(arg0 + 0x1C) = -1;
        *(s32 *)(lbl_801A8D78 + 0x5C) = *(s32 *)(arg0 + 0x20);
        *(s32 *)(lbl_801A8D78 + 0x4C) = -1;
        break;
    }
    return 0;
}

void fn_8008FD74() {
}
