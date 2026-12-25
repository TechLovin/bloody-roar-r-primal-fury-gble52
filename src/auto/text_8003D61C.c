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
extern s32 dbgPrintf(const char *, ...);
extern s16 lbl_801AA188[];
void heapFree();
s32 dbgPrintf(const char *fmt, ...);
extern void heapFree(void *, s32);
void modelFreeTree(u32 arg0);
extern void modelFreeTree(u32);
extern void motPrintFlags(u32 *p);
void motDebugPrint(void *arg0);
void motPrintFlags(u32 *p);
void colSetFree(u8 *arg0, u8 *arg1);
void chrPrintAction(char *arg0, s32 unused);
void chrPrintAttack(char *arg0, s32 unused);
void chrPrintTimers(char *arg0, s32 unused);
void chrPrintFlags(u8 *arg0, s32 arg1);
void chrPrintCombo(void *arg0);
extern s16 lbl_801AA188[];
void cmdDebugPrint(u8 *arg0, s32 unused);
void fn_80022EEC(void *arg0, s32 unused);
s32 gameGetChr(s32 arg0);
void fightPrint(s32 *arg0, s32 unused);
void fn_80034204(void *arg0);
void chrPrintHit(char *arg0, s32 unused);
void lifePrint(char *arg0, s32 unused);
void movePrintPos(void *arg0, s32 unused);
void movePrintSpeed(void *arg0, s32 unused);
void movePrintMtx(u8 *arg0, s32 unused);
void inputPrint(void *arg0, s32 unused);
void inputPrintHistory(u8 *arg0, s32 unused);
void chrDebugPrint(void *arg0) {
    extern s16 lbl_801AA188[];
    extern void chrPrintFlags();
    extern void fightCamPrint();
    extern void chrPrintCombo();
    extern void chrPrintSpAtk();
    extern void chrPrintThrow();
    extern void chrPrintJpAtk();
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
            fightPrint(*(void **)((u8 *)&lbl_801AAFF8 + 0x664), 0);
        }
        if (p[1] == 1) {
            fightCamPrint(*(void **)(*(u8 **)((u8 *)&lbl_801AAFF8 + 0x664) + 0x30), 0);
        }
        break;
    case 2:
        movePrintPos(arg0, 0);
        break;
    case 3:
        inputPrint(arg0, 0);
        inputPrintHistory(arg0, 0);
        break;
    case 4:
        movePrintSpeed(arg0, 0);
        break;
    case 5:
        chrPrintSpAtk(arg0, 0);
        chrPrintThrow(arg0, 0);
        chrPrintJpAtk(arg0, 0);
        break;
    case 6:
        cmdDebugPrint(arg0, 0);
        break;
    case 7:
        chrPrintFlags(arg0, 0);
        chrPrintFlags(arg0, 1);
        chrPrintFlags(arg0, 2);
        chrPrintFlags(arg0, 3);
        chrPrintFlags(arg0, 4);
        chrPrintFlags(arg0, 5);
        dbgPrintf("PLRF%x ", p[0]);
        motPrintFlags((u32 *)p[0x43]);
        break;
    case 8:
        chrPrintAction(arg0, 0);
        chrPrintTimers(arg0, 0);
        dbgPrintf("flag%x id%d step%d mode%d cpu%x\n", p[0], p[1], p[2], p[3], p[4]);
        dbgPrintf("plr_id%d type%d body%d beast%x lose%d\n", p[5], p[6], p[7], p[8], p[9]);
        dbgPrintf("hflag%x weight%x mrate%x prate%x drate%x\n", p[0x206], p[0x207], p[0x208], p[0x209], p[0x20A]);
        break;
    case 9:
        chrPrintAttack(arg0, 0);
        break;
    case 10:
        lifePrint(arg0, 0);
        break;
    case 11:
        chrPrintHit(arg0, 0);
        break;
    case 12:
        fn_80022EEC(arg0, 0);
        break;
    case 13:
        motDebugPrint((void *)p[0x43]);
        break;
    case 14:
        chrPrintCombo(arg0, 0);
        break;
    case 15:
        movePrintMtx(arg0, 0);
        break;
    case 16:
        break;
    }
}

void chrFree(D8A4_Work *obj) {
    extern char lbl_801AA480[];
    void heapFree(void *, void *);
    void fn_800BBA1C(u8 *);
    void modelFreeTree(u32);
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
            modelFreeTree(obj->parts[i].unk0);
        }
        if (obj->parts[i].unk8 != 0) {
            heapFree(lbl_801A8760, obj->parts[i].unk8);
        }
        if (obj->parts[i].unkC != 0) {
            colSetFree(obj->parts[i].unkC, (u8 *)&((D8A4_List *)lbl_801AA480)[2]);
        }
        if (obj->parts[i].unk10 != 0) {
            colSetFree(obj->parts[i].unk10, (u8 *)&((D8A4_List *)lbl_801AA480)[2]);
        }
        if (obj->parts[i].unk14 != 0) {
            colSetFree(obj->parts[i].unk14, (u8 *)&((D8A4_List *)lbl_801AA480)[0]);
        }
    }
    fn_80034204(obj);
    if (obj->unk148 != 0) {
        colSetFree(obj->unk148, (u8 *)&((D8A4_List *)lbl_801AA480)[2]);
    }
    if (obj->unk2C != 0) {
        obj->unk2C->unk28 = 0;
    }
    ((u32 *)((u8 *)&lbl_801AAFF8 + 0x668))[obj->unk4] = 0;
}

/* gameGetChr (another file) is expanded in place here, so it was probably an inline in a header. GUESS */
static inline s32 gameGetChrInline(s32 arg0) {
    return ((s32 *)((u8 *)&lbl_801AAFF8 + 0x668))[arg0];
}

s32 chrFindOther(s32 a0, s32 arg1) {
    u32 arg0 = a0;
    s32 res = 0;
    s32 cnt = 0;
    s32 i;
    for (i = 0; i < 4; i++) {
        u32 p = ((u32 *)&lbl_801AAFF8)[0x19A + i];
        if (p != 0 && arg0 != p && (*(u32 *)p & 1)) {
            if (arg1 == 0 || ++cnt >= arg1) {
                res = gameGetChrInline(i);
                break;
            }
        }
    }
    return res;
}

s32 chrFindAttacker(u32 arg0, s32 arg1) {
    s32 res = 0;
    s32 cnt = 0;
    s32 i;
    for (i = 0; i < 4; i++) {
        u32 p = ((u32 *)&lbl_801AAFF8)[0x19A + i];
        if (p != 0 && arg0 != p && (*(u32 *)p & 1) && arg0 == ((u32 *)p)[0x38 / 4]) {
            if (arg1 == 0 || ++cnt >= arg1) {
                res = gameGetChrInline(i);
                break;
            }
        }
    }
    return res;
}

void chrSetEnemy(void *arg0, void *arg1) {
    M2C_FIELD(arg0, void **, 0x38) = arg1;
    if (arg1 == NULL) {
        M2C_FIELD(arg0, s32 *, 0x34) = 0;
        return;
    }
    M2C_FIELD(arg0, s32 *, 0x34) = (s32) M2C_FIELD(arg1, s32 *, 0x30);
}

s32 chrCount(s32 unused) {
    s32 n = 0;
    s32 i;
    s32 **g = (s32 **)&lbl_801AAFF8;
    for (i = 0; i < 4; i++) {
        s32 *e = g[0x668 / 4 + i];
        if (e != NULL && (*e & 1)) n++;
    }
    return n;
}
