/* 0x8005A7A4-0x8005AD58. Original file name unknown; boundaries from constant pools. */
#include "common.h"

typedef struct Fn8005AB14Obj {
    u8 unk0, unk1, unk2, unk3;
    s16 unk4, unk6, unk8, unkA, unkC, unkE, unk10, unk12, unk14, unk16, unk18, unk1A, unk1C;
    s32 unk20, unk24, unk28, unk2C;
    s16 unk30, unk32, unk34, unk36, unk38, unk3A, unk3C, unk3E, unk40, unk42, unk44, unk46;
    s16 unk48, unk4A, unk4C, unk4E, unk50, unk52;
    s32 unk54;
    s16 unk58, unk5A;
} Fn8005AB14Obj;
void fn_8008E818(s32 arg0);
s32 OSGetSoundMode(void);
typedef struct Node24 { s32 a; struct Node24 *b; struct Node24 *c; s32 d; s32 e; s32 f; } Node24;
void fn_8005AC58(u8 *arg0);
void fn_8005ACF0(void *arg0);
void fn_8005AB14(Fn8005AB14Obj *arg0);
extern char lbl_801AA480[];
extern s32 lbl_801FF580;
extern s32 fn_800E7D4C(s32, s32, s32);
extern s32 fn_8009E680(s32);
s32 fn_8005B840(s32 arg0);
s32 fn_8005BEE8(s32 arg0);
s32 fn_8005C084(s32 arg0);
s32 fn_800C5ED8();
s32 fn_800876F8();
s32 fn_8008FAE8();
s32 fn_800E8D34();
s32 fn_80095BF8(s32 arg0);
s32 fn_80095E40(u32 arg0);
s32 fn_8008E274(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
s32 fn_8008F5B4(s32 arg0);
void fn_800AFAA4(s32 arg0);
void fn_800AFAB8(s32 arg0);
extern u8 lbl_801A8D78[];
extern s16 lbl_801AA12C[];
void fn_80006680(void);
void fn_800066A8(void);
void fn_800066C8(s32 arg0);
void fn_80006718(void);
extern s16 lbl_801AA188[];
void fn_800080FC(void);
void fn_8000984C(void);
u8 *fn_80009974(u8 *arg0);
u8 *fn_80009974(u8 *arg0);
void fn_8000A1C4(u8 arg0, s32 arg1);
void fn_8000AB60(void);
void fn_8000AFAC(void);
void fn_8000B80C(s32 arg0);
void fn_8000B850();
void fn_8000C1BC(s32 arg0, s32 arg1);
void fn_8000C874(s32 arg0);
void fn_8000DAB0(s32 arg0);
void fn_8000DDBC(s32 n);
void fn_8000EBC4(s32 arg0);
void fn_80010120(void);
void fn_80016CD0(Node24 *p, int n);
extern s16 lbl_801AA12C[];
extern s16 lbl_801AA188[];
void fn_80022F58(s32 arg0);
void fn_8002306C(u8 *arg0);
void fn_800371D8(s32 arg0, s32 arg1, s32 arg2);
s32 fn_80037284(s32 arg0);
void fn_80038488();
s32 fn_800384B0(s32 arg0);
void fn_8003A81C(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void fn_8003DE6C(s32 arg0);
void fn_8003E358(s32 *arg0, s32 arg1);
extern u32 OSGetTick();
void main(void) {
    s32 *state;
    u8 *g;
    s16 *p;
    s32 v;
    fn_80006680();
    fn_8000984C();
    fn_800066C8(0xE00000);
    fn_8000AFAC();
    fn_8000B80C(OSGetTick());
    fn_8000AB60();
    fn_80006718();
    fn_800080FC();
    fn_8000B850(0);
    fn_8000C1BC(0, 0);
    fn_8000DDBC(8);
    fn_8000C874(200);
    fn_8000DAB0(0x10);
    fn_8008E274(1, 100, 100, 0);
    fn_8000EBC4(200);
    fn_80010120();
    fn_80016CD0((void *)lbl_801AA480, 8);
    fn_8005AB14((void *)lbl_801AA12C);
    fn_8005ACF0(lbl_801AA188);
    fn_80038488(0);
    fn_800371D8(4, 0x11, 0xB);
    fn_8003E358(0, 0);
    fn_8008F5B4(0x13);
    fn_800AFAB8(0);
    fn_800AFAA4(0x100);
    p = lbl_801AA188;
    p[0] = 0;
    p[0x12] = 0;
    p[0x13] = 0;
    p[6] = 1;
    p[7] = 1;
    fn_8005B840(0);
    fn_800E7D4C(0x17, 1, 0);
    fn_800E7D4C(0, 1, 0);
    fn_80022F58(0);
    fn_80022F58(1);
    g = lbl_801A8D78;
    state = (s32 *)(g + 0x44);
    *state = 2;
    *(s32 *)(g + 0x5C) = 0;
    while ((v = *state) != 10) {
        switch (v) {
        case 0:
            fn_80022F58(1);
            *state = 1;
            break;
        case 1:
            *state = 2;
            break;
        case 2:
            lbl_801FF580 ^= 1;
            if (lbl_801FF580 != 0) {
                if (fn_800E7D4C(0x12, 2, 0) > 0) {
                    *state = 3;
                    break;
                }
            } else {
                if (fn_800E7D4C(0x13, 2, 0) > 0) {
                    *state = 3;
                    break;
                }
            }
            *state = 3;
            break;
        case 3:
            fn_8005BEE8(0);
            break;
        case 4:
            fn_8005BEE8(1);
            break;
        case 5:
        case 6:
            fn_8005C084(-1);
            if (*(u32 *)(g + 0x1370) & 0x20) {
                *state = 3;
            }
            break;
        case 9:
            fn_80022F58(1);
            switch (*(u32 *)(g + 0x48)) {
            case 0:
                fn_80037284(0);
                fn_80037284(1);
                fn_80095E40(0);
                fn_80009974(0);
                break;
            case 1:
                fn_8009E680(0);
                break;
            case 2:
                fn_800C5ED8(0);
                break;
            case 4:
                fn_800876F8(0);
                break;
            case 6:
                fn_800384B0(0);
                fn_80095BF8(0);
                break;
            case 7:
                fn_800384B0(1);
                fn_80095BF8(1);
                break;
            case 8:
                fn_800384B0(2);
                fn_80095BF8(3);
                break;
            case 9:
                fn_80037284(0);
                fn_80037284(1);
                fn_80095E40(0x10);
                fn_80009974(0);
                break;
            case 10:
                fn_8008FAE8(0);
                fn_800E8D34(0);
                *state = 0;
                break;
            }
            break;
        }
    }
    fn_800066A8();
    exit(0);
}

void fn_8005AB14(Fn8005AB14Obj *arg0) {
    arg0->unk0 = 0;
    arg0->unk1 = 0;
    arg0->unk2 = 0;
    arg0->unk3 = 0;
    arg0->unk4 = 3;
    arg0->unk6 = 1;
    arg0->unk8 = 0x64;
    arg0->unkA = 0x64;
    arg0->unkC = 0x64;
    arg0->unkE = 1;
    arg0->unk10 = 1;
    arg0->unk12 = 1;
    arg0->unk14 = 1;
    arg0->unk16 = 1;
    arg0->unk18 = 1;
    arg0->unk1A = 1;
    arg0->unk1C = 0;
    arg0->unk20 = 0;
    arg0->unk24 = 0;
    arg0->unk28 = 0;
    arg0->unk2C = 0;
    arg0->unk30 = 3;
    arg0->unk32 = 2;
    arg0->unk34 = 3;
    arg0->unk36 = 2;
    arg0->unk38 = 3;
    arg0->unk3A = 1;
    arg0->unk3C = 0x80;
    arg0->unk3E = 1;
    arg0->unk40 = 1;
    arg0->unk42 = 1;
    arg0->unk44 = 1;
    arg0->unk46 = 1;
    arg0->unk48 = 0;
    arg0->unk4A = 0;
    arg0->unk4C = 0;
    arg0->unk4E = 0;
    arg0->unk50 = 0;
    arg0->unk52 = 0;
    arg0->unk54 = 0;
    arg0->unk58 = 0;
    arg0->unk5A = 0;
    fn_8003A81C(0, 2, 0x64, 3);
    fn_8003DE6C(0);
    arg0->unk6 = (s16)OSGetSoundMode();
    switch (arg0->unk6) {
    case 0:
        arg0->unk6 = 0;
        break;
    case 1:
        arg0->unk6 = 1;
        break;
    }
    fn_8008E818(arg0->unk6);
}

void fn_8008E818(s32 arg0);
void fn_8005AC58(u8 *arg0) {
    s32 OSGetSoundMode(void);
    fn_8002306C(arg0);
    fn_8000A1C4(0, *(s16 *)(arg0 + 0x48));
    fn_8000A1C4(1, *(s16 *)(arg0 + 0x4A));
    fn_8008E740(*(s16 *)(arg0 + 0xC));
    fn_8008E7AC(*(s16 *)(arg0 + 0xA));
    *(s16 *)(arg0 + 6) = OSGetSoundMode();
    switch (*(s16 *)(arg0 + 6)) {
    case 0:
        *(s16 *)(arg0 + 6) = 0;
        break;
    case 1:
        *(s16 *)(arg0 + 6) = 1;
        break;
    }
    fn_8008E818(*(s16 *)(arg0 + 6));
}

void fn_8005ACF0(void *arg0) {
    M2C_FIELD(arg0, s16 *, 0) = 2;
    M2C_FIELD(arg0, s8 *, 2) = 9;
    M2C_FIELD(arg0, s8 *, 3) = 0;
    M2C_FIELD(arg0, s32 *, 4) = 0x1FC;
    M2C_FIELD(arg0, s16 *, 8) = 0;
    M2C_FIELD(arg0, s16 *, 0xA) = 0xA;
    M2C_FIELD(arg0, s16 *, 0x24) = 0;
    M2C_FIELD(arg0, s16 *, 0x26) = 0;
    M2C_FIELD(arg0, s16 *, 0x28) = 0;
    M2C_FIELD(arg0, s16 *, 0x2A) = 0;
    M2C_FIELD(arg0, s16 *, 0x1C) = 0;
    M2C_FIELD(arg0, s16 *, 0x1E) = 0;
    M2C_FIELD(arg0, s16 *, 0x20) = 0;
    M2C_FIELD(arg0, s16 *, 0x22) = 0;
    M2C_FIELD(arg0, s16 *, 0x14) = 1;
    M2C_FIELD(arg0, s16 *, 0x16) = 1;
    M2C_FIELD(arg0, s16 *, 0x18) = 1;
    M2C_FIELD(arg0, s16 *, 0x1A) = 1;
    M2C_FIELD(arg0, s16 *, 0x2E) = 1;
}
