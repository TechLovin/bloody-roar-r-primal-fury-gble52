/* 0x8003D61C-0x8003DD68. Original file name unknown; boundaries from constant pools. */
#include "common.h"

typedef struct D8A4_Sub { u8 pad0[0x28]; u32 unk28; } D8A4_Sub;
typedef struct D8A4_Part { u32 unk0; u8 pad4[4]; void *unk8; u8 *unkC; u8 *unk10; u8 *unk14; u8 pad18[0x18]; } D8A4_Part;
typedef struct D8A4_Work { u8 pad0[4]; s32 unk4; u8 pad8[0x24]; D8A4_Sub *unk2C; u8 pad30[0x18]; D8A4_Part parts[4]; u8 pad108[0x40]; u8 *unk148; } D8A4_Work;
typedef struct D8A4_List { u8 pad0[0x18]; } D8A4_List;
extern char lbl_801AA480[];
typedef struct GSt { s32 pad0[4]; s32 f10; u8 pad14[0x40]; s32 f54; } GSt;
extern GSt lbl_801AAFF8;
extern char lbl_801A8760[];
extern s32 fn_80008924(const char *, ...);
extern s16 lbl_801AA188[];
void fn_800077F8();
s32 fn_80008924(const char *fmt, ...);
extern void fn_800077F8(void *, s32);
void fn_80010494(u32 arg0);
extern void fn_80010494(u32);
extern void fn_80016B90(u32 *p);
void fn_8001695C(void *arg0);
void fn_80016B90(u32 *p);
void fn_80017030(u8 *arg0, u8 *arg1);
void fn_8001D284(char *arg0, s32 unused);
void fn_8001D2C8(char *arg0, s32 unused);
void fn_8001D364(char *arg0, s32 unused);
void fn_8001D3EC(u8 *arg0, s32 arg1);
void fn_8001D684(void *arg0);
extern s16 lbl_801AA188[];
void fn_80022CF8(u8 *arg0, s32 unused);
void fn_80022EEC(void *arg0, s32 unused);
s32 fn_80023E8C(s32 arg0);
void fn_8002FC40(s32 *arg0, s32 unused);
void fn_80034204(void *arg0);
void fn_80035CB0(char *arg0, s32 unused);
void fn_80036CB8(char *arg0, s32 unused);
void fn_8003A364(void *arg0, s32 unused);
void fn_8003A4A4(void *arg0, s32 unused);
void fn_8003A62C(u8 *arg0, s32 unused);
void fn_8003B210(void *arg0, s32 unused);
void fn_8003B258(u8 *arg0, s32 unused);
void fn_8003D61C(void *arg0) {
    extern s16 lbl_801AA188[];
    extern void fn_8001D3EC();
    extern void fn_80045BDC();
    extern void fn_8001D684();
    extern void fn_80041C20();
    extern void fn_80041C98();
    extern void fn_80041C5C();
    s32 *p = arg0;
    u32 v = 0;
    if (p[1] == 0) {
        v = lbl_801AA188[0x12];
    }
    if (p[1] == 1) {
        v = lbl_801AA188[0x13];
    }
    switch (v) {
    case 1:
        if (p[1] == 0) {
            fn_8002FC40(*(void **)((u8 *)&lbl_801AAFF8 + 0x664), 0);
        }
        if (p[1] == 1) {
            fn_80045BDC(*(void **)(*(u8 **)((u8 *)&lbl_801AAFF8 + 0x664) + 0x30), 0);
        }
        break;
    case 2:
        fn_8003A364(arg0, 0);
        break;
    case 3:
        fn_8003B210(arg0, 0);
        fn_8003B258(arg0, 0);
        break;
    case 4:
        fn_8003A4A4(arg0, 0);
        break;
    case 5:
        fn_80041C20(arg0, 0);
        fn_80041C98(arg0, 0);
        fn_80041C5C(arg0, 0);
        break;
    case 6:
        fn_80022CF8(arg0, 0);
        break;
    case 7:
        fn_8001D3EC(arg0, 0);
        fn_8001D3EC(arg0, 1);
        fn_8001D3EC(arg0, 2);
        fn_8001D3EC(arg0, 3);
        fn_8001D3EC(arg0, 4);
        fn_8001D3EC(arg0, 5);
        fn_80008924("PLRF%x ", p[0]);
        fn_80016B90((u32 *)p[0x43]);
        break;
    case 8:
        fn_8001D284(arg0, 0);
        fn_8001D364(arg0, 0);
        fn_80008924("flag%x id%d step%d mode%d cpu%x\n", p[0], p[1], p[2], p[3], p[4]);
        fn_80008924("plr_id%d type%d body%d beast%x lose%d\n", p[5], p[6], p[7], p[8], p[9]);
        fn_80008924("hflag%x weight%x mrate%x prate%x drate%x\n", p[0x206], p[0x207], p[0x208], p[0x209], p[0x20A]);
        break;
    case 9:
        fn_8001D2C8(arg0, 0);
        break;
    case 10:
        fn_80036CB8(arg0, 0);
        break;
    case 11:
        fn_80035CB0(arg0, 0);
        break;
    case 12:
        fn_80022EEC(arg0, 0);
        break;
    case 13:
        fn_8001695C((void *)p[0x43]);
        break;
    case 14:
        fn_8001D684(arg0, 0);
        break;
    case 15:
        fn_8003A62C(arg0, 0);
        break;
    case 16:
        break;
    }
}

void fn_8003D8A4(D8A4_Work *obj) {
    extern char lbl_801AA480[];
    void fn_800077F8(void *, void *);
    void fn_800BBA1C(u8 *);
    void fn_80010494(u32);
    int i;
    if (obj->parts[0].unk0 == obj->parts[3].unk0) {
        obj->parts[3].unk0 = 0;
        obj->parts[3].unk8 = 0;
        obj->parts[3].unkC = 0;
        obj->parts[3].unk10 = 0;
        obj->parts[3].unk14 = 0;
    }
    for (i = 0; i < 4; i++) {
        if (obj->parts[i].unk0 != 0) {
            fn_800BBA1C((u8 *)obj->parts[i].unk0);
            fn_80010494(obj->parts[i].unk0);
        }
        if (obj->parts[i].unk8 != 0) {
            fn_800077F8(lbl_801A8760, obj->parts[i].unk8);
        }
        if (obj->parts[i].unkC != 0) {
            fn_80017030(obj->parts[i].unkC, (u8 *)&((D8A4_List *)lbl_801AA480)[2]);
        }
        if (obj->parts[i].unk10 != 0) {
            fn_80017030(obj->parts[i].unk10, (u8 *)&((D8A4_List *)lbl_801AA480)[2]);
        }
        if (obj->parts[i].unk14 != 0) {
            fn_80017030(obj->parts[i].unk14, (u8 *)&((D8A4_List *)lbl_801AA480)[0]);
        }
    }
    fn_80034204(obj);
    if (obj->unk148 != 0) {
        fn_80017030(obj->unk148, (u8 *)&((D8A4_List *)lbl_801AA480)[2]);
    }
    if (obj->unk2C != 0) {
        obj->unk2C->unk28 = 0;
    }
    ((u32 *)((u8 *)&lbl_801AAFF8 + 0x668))[obj->unk4] = 0;
}

/* fn_80023E8C (another file) is expanded in place here, so it was probably an inline in a header. GUESS */
static inline s32 inl_80023E8C(s32 arg0) {
    return ((s32 *)((u8 *)&lbl_801AAFF8 + 0x668))[arg0];
}

s32 fn_8003D9D4(s32 a0, s32 arg1) {
    u32 arg0 = a0;
    s32 res = 0;
    s32 cnt = 0;
    s32 i;
    for (i = 0; i < 4; i++) {
        u32 p = ((u32 *)&lbl_801AAFF8)[0x19A + i];
        if (p != 0 && arg0 != p && (*(u32 *)p & 1)) {
            if (arg1 == 0 || ++cnt >= arg1) {
                res = inl_80023E8C(i);
                break;
            }
        }
    }
    return res;
}

s32 fn_8003DB30(u32 arg0, s32 arg1) {
    s32 res = 0;
    s32 cnt = 0;
    s32 i;
    for (i = 0; i < 4; i++) {
        u32 p = ((u32 *)&lbl_801AAFF8)[0x19A + i];
        if (p != 0 && arg0 != p && (*(u32 *)p & 1) && arg0 == ((u32 *)p)[0x38 / 4]) {
            if (arg1 == 0 || ++cnt >= arg1) {
                res = inl_80023E8C(i);
                break;
            }
        }
    }
    return res;
}

void fn_8003DCBC(void *arg0, void *arg1) {
    M2C_FIELD(arg0, void **, 0x38) = arg1;
    if (arg1 == NULL) {
        M2C_FIELD(arg0, s32 *, 0x34) = 0;
        return;
    }
    M2C_FIELD(arg0, s32 *, 0x34) = (s32) M2C_FIELD(arg1, s32 *, 0x30);
}

s32 fn_8003DCE0(s32 unused) {
    s32 n = 0;
    s32 i;
    s32 **g = (s32 **)&lbl_801AAFF8;
    for (i = 0; i < 4; i++) {
        s32 *e = g[0x668 / 4 + i];
        if (e != NULL && (*e & 1)) n++;
    }
    return n;
}
