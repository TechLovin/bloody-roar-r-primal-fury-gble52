/* 0x800885B4-0x8008B190. Original file name unknown; boundaries from constant pools. */
#include "common.h"

void primAddSprite(u16, f32 *, f32 *, s32, u32, s32, f32 *, u16, f32);
extern void *memcpy(void *, const void *, unsigned long);
extern void textPutPos(s16, s16);
extern void textPutSizeDepth(u8, u8, u8);
extern void textPutColor(u32);
extern void textPutStringPtr(u32);
extern void textPutNumber(s32, s32);
extern void spriteCurSetColor(s32);
extern void *memcpy(void *, const void *, u32);

static inline void cp8003F018(u32 n, void *src, void *dst) {
    memcpy(dst, src, n);
}

s32 sndBankUnload(void);
s32 sndRequest(s32, s32, s32, s32);
void spriteBegin(s32, s32);
void spriteBeginCentered(s16 arg0, s32 arg1);
void spriteCurSetTex(s8 a, s8 b, s8 c);
void spriteCurSetPos(s16 arg0, s16 arg1);
void spriteCurSetSize(s16 arg0, s16 arg1);
void spriteCurClear(void);
typedef struct Obj8008AF5C {
    s32 unk0;
    s32 unk4;
    u32 unk8; /* running interpolations, one bit each */
    struct { u8 pad0[0x10]; struct { u8 pad0[0x5C]; s32 unk5C; } *unk10; } *unkC;
    u8 pad10[4];
    s32 *unk14; /* script position */
    s32 unk18;
    s32 unk1C;
    s32 unk20;
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    s32 unk30;
    s32 unk34;
    s32 unk38;
    s32 unk3C;
    s32 unk40;
    s32 *unk44;
    s32 unk48;
    s32 unk4C;
    s32 unk50;
    s32 unk54;
    s32 unk58;
    s32 unk5C;
    s32 unk60;
    s32 unk64;
    s32 unk68;
    s32 unk6C;
    s32 unk70;
    s32 unk74;
    s32 unk78;
    f32 unk7C;
    f32 unk80;
    f32 unk84;
    f32 unk88;
    f32 unk8C;
    f32 unk90;
    f32 unk94[8];
    f32 unkB4[8];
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
    f32 unkF4;
    u16 unkF8;
    u8 padFA[2];
    f32 unkFC[3];
    f32 unk108[3];
    f32 unk114[2];
    f32 unk11C[2];
    s32 unk124;
    s32 unk128;
    f32 unk12C[4];
    f32 unk13C[4];
} Obj8008AF5C;
typedef struct Slot800897FC {
    u8 pad0[0x34];
    s32 unk34;
    s32 unk38;
    u8 pad3C[0xC];
    f32 unk48[4];
} Slot800897FC;
typedef struct Glob800897FC {
    u8 pad0[0x664];
    Slot800897FC *slot;
} Glob800897FC;
extern Glob800897FC lbl_801AAFF8;
s32 taskSendAll(s32 arg0);
extern s32 txgLoad(s32, s32);
extern u32 lbl_801A8C34[];
extern s32 aramFileSetCacheFlags(s32);
extern s32 packOpen(void *, s32);
extern s32 packClose(s32);
extern s32 texIdSet(s32, s32);
s32 *taskCreate(s32, void *, s32);
extern u8 lbl_801A8D78[];
extern s16 lbl_801AA1F8[];
extern s16 lbl_801AA188[];
void *memset(void *, int, unsigned long);
s32 *taskCreateFirst(s32 arg0, void *arg1, s32 arg2);
s32 *taskCreate(s32 arg0, void *arg1, s32 arg2);
void taskDelete();
s32 aramFileSetCacheFlags(s32 arg0);
s32 packLoad(void *arg0, s32 flags);
s32 packOpen(void *arg0, s32 flags);
s32 packClose(s32 arg0);
s32 txgLoad(s32 arg0, s32 arg1);
void *memcpy(void *, const void *, unsigned long);
extern s16 lbl_801AA188[];
void *memcpy(void *, const void *, unsigned long);
extern void *memset(void *, int, u32);
extern void textPutPos(s16, s16);
extern void textPutSizeDepth(u8, u8, u8);
extern void textPutColor(u32);
extern void textPutStringPtr(u32);
void textPutFlagsOr(u32);
void textPutColor(u32);
void textPutSize(u8, u8);
void textPutPos(s16, s16);
void textPutString(const char *);
void textPutFlagsAnd(u32);

#define memcpy(d, s, n) cp8003F018(n, s, d)

#undef memcpy

extern s32 aramFileSetCacheFlags(s32);
extern s32 packOpen(void *, s32);
s32 *taskCreateFirst(s32, void *, s32);
extern s32 txgLoad(s32, s32);
s32 *obj2dCreate(s32 *arg0, s32 arg1, s32 arg2, s32 arg3);
s32 sndTestCreate(void);
s32 messageTestCreate(s32);
s32 sndTestCreate();
s32 sndTestCreate(void) {
    extern char sndTestTask[];
    s32 *p = taskCreate(5, sndTestTask, 0x10);
    *p = 0;
    return 0;
}

s32 sndBankLoad(s32 arg0, s32 arg1, s32 arg2);
s32 sndBankUnload(void);
s32 sndTestTask(s32 *arg0, u32 arg1) {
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
        arg0[3] = packLoad(lbl_801876AC, 0);
        if (arg0[3] >= 0) {
            arg0[1] = sndBankLoad(0x11, 2, 0);
            arg0[2] = arg0[2] + 1;
            packClose(arg0[3]);
            arg0[0] = 2;
        }
        break;
    case 2:
        if (*(u32 *)((u8 *)&lbl_801A8C34 + 0x28) & 0x100) {
            sndRequest(0x300, 0x225, 0x7F00, 0);
        } else if (*(u32 *)((u8 *)&lbl_801A8C34 + 0x28) & 0x200) {
            arg0[0] = 0xF0;
        }
        break;
    case 0xF0:
        while (arg0[2] != 0) {
            sndBankUnload();
            arg0[2] = arg0[2] - 1;
        }
        arg0[0] = 0xF1;
        break;
    case 0xF1:
        arg0[0] = -1;
        taskDelete(arg0);
        break;
    }
    return 0;
}

s32 messageTestCreate(s32 arg0) {
    extern char messageTestUnlockTask[];
    extern char messageTestCardTask[];
    extern char lbl_801876C4[];
    extern char lbl_801876D8[];
    s32 t;
    s32 *p;

    switch (arg0) {
    case 0:
        p = taskCreate(5, messageTestUnlockTask, 0x10);
        aramFileSetCacheFlags(0x2000);
        t = packOpen(lbl_801876C4, 0);
        texIdSet(txgLoad((s32)lbl_801876D8, 0x800), 0x69);
        packClose(t);
        aramFileSetCacheFlags(0);
        break;
    case 1:
        p = taskCreate(5, messageTestCardTask, 0x10);
        break;
    }
    p[0] = 0;
    p[1] = arg0;
    return 0;
}

extern u8 lbl_80187508[];
s32 messageTestUnlockTask(s32 *arg0, u32 arg1) {
    extern void taskDelete(s32 *);
    extern void spriteBeginCentered(s32, s32);
    extern void spriteCurSetTex(s32, s32, s32);
    extern void spriteCurSetPos(s32, s32);
    extern void spriteCurSetSize(s32, s32);
    extern void spriteCurSetColor(u32);
    extern void spriteCurClear(void);
    extern void textPutString(u8 *);
    extern void textPutSize(s32, s32);
    extern void textPutColor(s32);
    extern void textPutPos(s32, s32);
    extern void textPutFlagsAnd(s32);
    extern void textPutFlagsOr(s32);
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
        textPutColor(-1);
        textPutFlagsOr(0x13);
        textPutSize(0x18, 0x18);
        textPutPos(0x10, 0x96);
        if (str != NULL) {
            textPutString(str);
        }
        if (arg0[3] == 0) {
            textPutSize(0x18, 0x18);
            textPutPos(0x10, 0x12C);
            textPutString(base + 0xc74);
            textPutFlagsAnd(-4);
            textPutFlagsAnd(-0x31);
        } else {
            textPutSize(0x18, 0x18);
            textPutPos(0x10, 0x12C);
            textPutString(base + 0xc90);
            textPutFlagsAnd(-4);
            textPutFlagsAnd(-0x31);
        }
        spriteBeginCentered(0x69, 4);
        spriteCurSetTex(0, 0, 0);
        spriteCurSetPos(0x140, 0xF0);
        spriteCurSetColor(0x841F00FF);
        spriteCurSetSize(0x280, 0x1E0);
        spriteCurClear();
        break;
    case 0xF0:
        arg0[0] = 0xF1;
        break;
    case 0xF1:
        arg0[0] = -1;
        taskDelete(arg0);
        break;
    }
    return 0;
}

s32 messageTestCardTask(s32 *arg0, u32 arg1) {
    extern void mcDrawMessage(s32, s32, s32);
    extern void taskDelete(void);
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
        case 0x0: case 0x1: mcDrawMessage(0, 0, 8); break;
        case 0x2: case 0x3: mcDrawMessage(0, 1, 8); break;
        case 0x4: case 0x5: mcDrawMessage(0, 2, 8); break;
        case 0x6: case 0x7: mcDrawMessage(0, 3, 8); break;
        case 0x8: case 0x9: mcDrawMessage(0, 4, 8); break;
        case 0xC: case 0xD: mcDrawMessage(0, 6, 8); break;
        case 0xE: case 0xF: mcDrawMessage(0, 7, 8); break;
        case 0x10: case 0x11: mcDrawMessage(0, 0xE, 8); break;
        case 0x12: case 0x13: mcDrawMessage(0, 0xF, 8); break;
        case 0x14: case 0x15: mcDrawMessage(0, 0x10, 8); break;
        case 0x16: case 0x17: mcDrawMessage(0, 0x11, 8); break;
        case 0x18: case 0x19: mcDrawMessage(0, 0x12, 8); break;
        case 0x1A: case 0x1B: mcDrawMessage(0, 0x13, 8); break;
        case 0x1C: case 0x1D: mcDrawMessage(0, 0x14, 8); break;
        case 0x1E: case 0x1F: mcDrawMessage(0, 0x15, 8); break;
        case 0x20: case 0x21: mcDrawMessage(0, 0x16, 8); break;
        case 0x22: case 0x23: mcDrawMessage(0, 0x17, 8); break;
        case 0x24: case 0x25: mcDrawMessage(0, 0x18, 8); break;
        case 0x26: case 0x27: mcDrawMessage(0, 0x19, 8); break;
        case 0x28: case 0x29: mcDrawMessage(0, 0x1A, 8); break;
        case 0x2A: case 0x2B: mcDrawMessage(0, 0x1B, 8); break;
        case 0x2C: case 0x2D: mcDrawMessage(0, 0x1C, 8); break;
        case 0x2E: case 0x2F: mcDrawMessage(0, 0x1D, 8); break;
        case 0x30: case 0x31: mcDrawMessage(0, 0x1E, 8); break;
        case 0x32: case 0x33: mcDrawMessage(0, 0x1F, 8); break;
        case 0x34: case 0x35: mcDrawMessage(0, 0x20, 8); break;
        case 0x36: case 0x37: mcDrawMessage(0, 0x21, 8); break;
        case 0x38: case 0x39: mcDrawMessage(0, 0x22, 8); break;
        case 0x3A: case 0x3B: mcDrawMessage(0, 0x23, 8); break;
        case 0x3C: case 0x3D: mcDrawMessage(0, 0x24, 8); break;
        case 0x3E: case 0x3F: mcDrawMessage(0, 0x25, 8); break;
        case 0x40: case 0x41: mcDrawMessage(0, 0x26, 8); break;
        case 0x42: case 0x43: mcDrawMessage(0, 0x27, 8); break;
        case 0x44: case 0x45: mcDrawMessage(0, 0x28, 8); break;
        case 0x46: case 0x47: mcDrawMessage(0, 0x29, 8); break;
        case 0x48: case 0x49: mcDrawMessage(0, 0x2A, 8); break;
        case 0x4A: case 0x4B: mcDrawMessage(0, 0x2B, 8); break;
        case 0x4C: case 0x4D: mcDrawMessage(0, 0x2C, 8); break;
        case 0x4E: case 0x4F: mcDrawMessage(0, 0x2D, 8); break;
        case 0x50: case 0x51: mcDrawMessage(0, 0x2F, 8); break;
        case 0x52: case 0x53: mcDrawMessage(0, 0x30, 8); break;
        case 0x54: case 0x55: mcDrawMessage(0, 0x31, 8); break;
        case 0x56: case 0x57: mcDrawMessage(0, 0x32, 8); break;
        case 0x58: case 0x59: mcDrawMessage(0, 0x33, 8); break;
        case 0x5A: case 0x5B: mcDrawMessage(0, 0x34, 8); break;
        case 0x5C: case 0x5D: mcDrawMessage(0, 0x36, 8); break;
        case 0x5E: case 0x5F: mcDrawMessage(0, 0x38, 8); break;
        case 0x60: case 0x61: mcDrawMessage(0, 0x39, 8); break;
        case 0x62: case 0x63: mcDrawMessage(0, 0x3A, 8); break;
        case 0x64: case 0x65: mcDrawMessage(0, 0x3B, 8); break;
        case 0x66: case 0x67: mcDrawMessage(0, 0x3C, 8); break;
        case 0x68: case 0x69: mcDrawMessage(0, 0x3D, 8); break;
        case 0x6A: case 0x6B: mcDrawMessage(0, 0x3E, 8); break;
        case 0x6C: case 0x6D: mcDrawMessage(0, 0x3F, 8); break;
        case 0x6E: case 0x6F: mcDrawMessage(0, 0x40, 8); break;
        case 0x70: case 0x71: mcDrawMessage(0, 0x41, 8); break;
        case 0x72: case 0x73: mcDrawMessage(0, 0x42, 8); break;
        case 0x74: case 0x75: mcDrawMessage(0, 0x43, 8); break;
        case 0x76: case 0x77: mcDrawMessage(0, 0x44, 8); break;
        case 0x78: case 0x79: mcDrawMessage(0, 0x45, 8); break;
        case 0x7A: case 0x7B: mcDrawMessage(0, 0x46, 8); break;
        case 0x7C: case 0x7D: mcDrawMessage(0, 0x48, 8); break;
        }
        *(s32 *)(lbl_801A8D78 + 0x1368) = saved;
        break;
    case 0xF0:
        *arg0 = 0xF1;
        break;
    case 0xF1:
        *arg0 = -1;
        taskDelete();
        break;
    }
    return 0;
}

s32 obj2dTask(s32 *arg0, u32 arg1);
s32 *obj2dCreate(s32 *arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 *d;
    f32 *sf = (f32 *)arg0;
    if (arg3 == 0) {
        d = taskCreate(0x14, obj2dTask, 0x14C);
    } else {
        d = taskCreateFirst(0x14, obj2dTask, 0x14C);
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

void obj2dUpdate();
extern void obj2dDraw(void *);

/* Debug report, compiled out in the release build: only the arguments are evaluated. */
#define STATE_REPORT (void)

s32 obj2dTask(s32 *arg0, u32 arg1) {
    Obj8008AF5C *obj = (Obj8008AF5C *)arg0;
    if (arg1 != 0) {
        if (arg1 & 1) {
            obj->unk0 = 0xF0;
            return 1;
        }
        if (arg1 & 0x40000000) {
            obj->unk0 = 0xF8;
            return 1;
        }
        if (arg1 & 0x80000000) {
            obj->unk0 = 1;
            return 1;
        }
        return 0;
    }
    switch (obj->unk0) {
    case 0xF2:
    case 0xF3:
    case 0xF4:
    case 0xF5:
    case 0xF6:
    case 0xF7:
        /* GUESS: needs a statement that compiles to nothing, probably a debug report:
           without it this case's own branch to the exit goes. The argument is unknown. */
        STATE_REPORT(obj->unk0);
        break;
    case 0:
        obj->unk0 = 1;
        break;
    case 1:
        if (obj->unk14 == NULL) {
            return 0;
        }
        if (lbl_801AA1F8[0] == 0 || (obj->unk4 & 0x100)) {
            obj2dUpdate(arg0);
        }
        if (obj->unk4 & 0x10) {
            if (!(*(u32 *)((u8 *)lbl_801AA188 + 4) & 4)) {
                return 0;
            }
        } else if (obj->unk4 & 0x20) {
            if (!(*(u32 *)((u8 *)lbl_801AA188 + 4) & 0x10)) {
                return 0;
            }
        }
        if (obj->unk4 & 0x10000) {
            return 0;
        }
        if (obj->unk64 == 0 || obj->unk6C == 0) {
            if (0.0f == obj->unk114[0] || 0.0f == obj->unk114[1]) {
                return 0;
            }
        }
        obj2dDraw(arg0);
        break;
    case 0xF0:
        obj->unk0 = 0xF1;
    case 0xF1:
        *obj->unk44 = 0;
        obj->unk0 = -1;
        taskDelete(arg0);
        break;
    }
    return 0;
}

static inline void setVec4_800897FC(f32 *v, f32 x, f32 y, f32 z, f32 w) {
    v[0] = x;
    v[1] = y;
    v[2] = z;
    v[3] = w;
}

static inline void send_800897FC(Obj8008AF5C *arg0) {
    lbl_801AAFF8.slot->unk34 = 0xE;
    lbl_801AAFF8.slot->unk38 = arg0->unkD4;
    setVec4_800897FC(lbl_801AAFF8.slot->unk48, arg0->unk12C[0], arg0->unk12C[1], arg0->unk12C[2], arg0->unk12C[3]);
    taskSendAll(0x100);
}

/* Where the current jump command leads: its operand is an offset into the script data. */
static inline s32 *jumpTarget_800897FC(Obj8008AF5C *arg0) {
    return (s32 *)(arg0->unkC->unk10->unk5C + arg0->unk14[1]);
}

/* Half the remaining frames. */
static inline s32 halfFrames_800897FC(s32 frames) {
    s32 n = frames / 2;
    if (n < 0) {
        return 1;
    }
    return n;
}

/* Same step as STEP_800897FC in half the frames, without passing *dst. */
static inline void stepHalf_800897FC(s32 *cur, s32 *dst, s32 frames) {
    s32 n = halfFrames_800897FC(frames);
    if (*cur > *dst) {
        *cur -= (*cur - *dst) / n;
        if (*cur < *dst) {
            *cur = *dst;
        }
    } else if (*cur < *dst) {
        *cur += (*dst - *cur) / n;
        if (*cur > *dst) {
            *cur = *dst;
        }
    }
}

typedef struct TexCoord800897FC {
    f32 u;
    f32 v;
} TexCoord800897FC;

/* Move *cur towards *dst so that it arrives in n frames. */
#define STEP_800897FC(cur, dst, n) \
    if (*(cur) > *(dst)) { \
        *(cur) -= (*(cur) - *(dst)) / (n); \
    } else if (*(cur) < *(dst)) { \
        *(cur) += (*(dst) - *(cur)) / (n); \
    }

#define STEP_TO(type, a, b, n) \
    { \
        type *c = (a); \
        type *d = (b); \
        if (*c > *d) { \
            *c -= (*c - *d) / (n); \
        } else if (*c < *d) { \
            *c += (*d - *c) / (n); \
        } \
    }

void obj2dUpdate(Obj8008AF5C *arg0) {
    s32 done = 0;

    if (!(arg0->unk4 & 0x8000)) {
        if (arg0->unk18 == 0) {
            while (done == 0) {
                switch (arg0->unk14[0]) {
                case 1:
                    arg0->unk18 = arg0->unk14[1];
                    arg0->unk14 += 2;
                    done = 1;
                    break;
                case 8:
                    arg0->unkEC = arg0->unk14[1];
                    arg0->unk14 += 2;
                    break;
                case 2:
                    arg0->unk24 = arg0->unk14[1];
                    arg0->unk50 = arg0->unk14[2];
                    arg0->unk58 = arg0->unk14[3];
                    if (arg0->unk24 == 0) {
                        arg0->unk4C = arg0->unk50;
                        arg0->unk54 = arg0->unk58;
                    } else {
                        arg0->unk8 |= 2;
                    }
                    arg0->unk14 += 4;
                    break;
                case 0x2000000:
                    arg0->unk24 = arg0->unk14[1];
                    arg0->unk50 = arg0->unk14[2];
                    arg0->unk58 = arg0->unk14[3];
                    if (arg0->unk24 == 0) {
                        arg0->unk4C = arg0->unk50;
                        arg0->unk54 = arg0->unk58;
                    } else {
                        arg0->unk8 |= 0x2000000;
                    }
                    arg0->unk14 += 4;
                    break;
                case 0x1000:
                    arg0->unk24 = arg0->unk14[1];
                    arg0->unk108[0] = ((f32 *)arg0->unk14)[2];
                    arg0->unk108[1] = ((f32 *)arg0->unk14)[3];
                    arg0->unk108[2] = ((f32 *)arg0->unk14)[4];
                    if (arg0->unk24 == 0) {
                        arg0->unkFC[0] = arg0->unk108[0];
                        arg0->unkFC[1] = arg0->unk108[1];
                        arg0->unkFC[2] = arg0->unk108[2];
                    } else {
                        arg0->unk8 |= 0x1000;
                    }
                    arg0->unk14 += 5;
                    break;
                case 0x4000:
                    arg0->unk24 = arg0->unk14[1];
                    arg0->unk13C[0] = ((f32 *)arg0->unk14)[2];
                    arg0->unk13C[1] = ((f32 *)arg0->unk14)[3];
                    arg0->unk13C[2] = ((f32 *)arg0->unk14)[4];
                    arg0->unk13C[3] = ((f32 *)arg0->unk14)[5];
                    if (arg0->unk24 == 0) {
                        setVec4_800897FC(arg0->unk12C, arg0->unk13C[0], arg0->unk13C[1], arg0->unk13C[2], arg0->unk13C[3]);
                        send_800897FC(arg0);
                    } else {
                        arg0->unk8 |= 0x4000;
                    }
                    arg0->unk14 += 6;
                    break;
                case 4:
                    arg0->unk28 = arg0->unk14[1];
                    arg0->unk60 = arg0->unk14[2];
                    if (arg0->unk28 == 0) {
                        arg0->unk5C = arg0->unk60;
                    } else {
                        arg0->unk8 |= 4;
                    }
                    arg0->unk14 += 3;
                    break;
                case 0x8000:
                    arg0->unk28 = arg0->unk14[1];
                    arg0->unk60 = (arg0->unk5C & ~0xFF) + (arg0->unk14[2] & 0xFF);
                    if (arg0->unk28 == 0) {
                        arg0->unk5C = arg0->unk60;
                    } else {
                        arg0->unk8 |= 4;
                    }
                    arg0->unk14 += 3;
                    break;
                case 0x400000:
                    arg0->unk2C = arg0->unk14[1];
                    arg0->unk80 = ((f32 *)arg0->unk14)[2];
                    if (arg0->unk2C == 0) {
                        arg0->unk7C = arg0->unk80;
                    } else {
                        arg0->unk8 |= 0x400000;
                    }
                    arg0->unk14 += 3;
                    break;
                case 0x800000:
                    arg0->unk30 = arg0->unk14[1];
                    arg0->unk88 = ((f32 *)arg0->unk14)[2];
                    if (arg0->unk30 == 0) {
                        arg0->unk84 = arg0->unk88;
                    } else {
                        arg0->unk8 |= 0x800000;
                    }
                    arg0->unk14 += 3;
                    break;
                case 0x1000000:
                    arg0->unk34 = arg0->unk14[1];
                    arg0->unk90 = ((f32 *)arg0->unk14)[2];
                    if (arg0->unk34 == 0) {
                        arg0->unk8C = arg0->unk90;
                    } else {
                        arg0->unk8 |= 0x1000000;
                    }
                    arg0->unk14 += 3;
                    break;
                case 0x10:
                    arg0->unk38 = arg0->unk14[1];
                    arg0->unkF4 = ((f32 *)arg0->unk14)[2];
                    if (arg0->unk38 == 0) {
                        arg0->unkF0 = arg0->unkF4;
                    } else {
                        arg0->unk8 |= 0x10;
                    }
                    arg0->unk14 += 3;
                    break;
                case 0x20:
                    arg0->unk3C = arg0->unk14[1];
                    arg0->unk68 = arg0->unk14[2];
                    arg0->unk70 = arg0->unk14[3];
                    arg0->unk78 = arg0->unk14[4];
                    if (arg0->unk3C == 0) {
                        arg0->unk64 = arg0->unk68;
                        arg0->unk6C = arg0->unk70;
                        arg0->unk74 = arg0->unk78;
                    } else {
                        arg0->unk8 |= 0x20;
                    }
                    arg0->unk14 += 5;
                    break;
                case 0x2000:
                    arg0->unk3C = arg0->unk14[1];
                    arg0->unk11C[0] = ((f32 *)arg0->unk14)[2];
                    arg0->unk11C[1] = ((f32 *)arg0->unk14)[3];
                    if (arg0->unk3C == 0) {
                        arg0->unk114[0] = arg0->unk11C[0];
                        arg0->unk114[1] = arg0->unk11C[1];
                    } else {
                        arg0->unk8 |= 0x2000;
                    }
                    arg0->unk14 += 4;
                    break;
                case 0x40:
                    arg0->unk40 = arg0->unk14[1];
                    arg0->unkB4[0] = ((f32 *)arg0->unk14)[2];
                    arg0->unkB4[1] = ((f32 *)arg0->unk14)[3];
                    arg0->unkB4[2] = ((f32 *)arg0->unk14)[4];
                    arg0->unkB4[3] = ((f32 *)arg0->unk14)[5];
                    arg0->unkB4[4] = ((f32 *)arg0->unk14)[6];
                    arg0->unkB4[5] = ((f32 *)arg0->unk14)[7];
                    arg0->unkB4[6] = ((f32 *)arg0->unk14)[8];
                    arg0->unkB4[7] = ((f32 *)arg0->unk14)[9];
                    if (arg0->unk40 == 0) {
                        arg0->unk94[0] = arg0->unkB4[0];
                        arg0->unk94[1] = arg0->unkB4[1];
                        arg0->unk94[2] = arg0->unkB4[2];
                        arg0->unk94[3] = arg0->unkB4[3];
                        arg0->unk94[4] = arg0->unkB4[4];
                        arg0->unk94[5] = arg0->unkB4[5];
                        arg0->unk94[6] = arg0->unkB4[6];
                        arg0->unk94[7] = arg0->unkB4[7];
                    } else {
                        arg0->unk8 |= 0x40;
                    }
                    arg0->unk48 |= 0x1000;
                    arg0->unk14 += 10;
                    break;
                case 0x80:
                    arg0->unk14++;
                    arg0->unkDC = (s32)arg0->unk14;
                    while (1) {
                        if (!(*arg0->unk14 & 0xFF) || !(*arg0->unk14 & 0xFF00) || !(*arg0->unk14 & 0xFF0000) || !(*arg0->unk14 & 0xFF000000)) {
                            break;
                        }
                        arg0->unk14++;
                    }
                    arg0->unk14++;
                    break;
                case 0x100:
                    if (--arg0->unk20 <= 0) {
                        arg0->unk14 += 2;
                    } else {
                        arg0->unk14 = jumpTarget_800897FC(arg0);
                    }
                    break;
                case 0x200:
                    arg0->unkE4 = arg0->unk14[1];
                    arg0->unk14 += 2;
                    break;
                case 0x400:
                    arg0->unkE8 = arg0->unk14[1];
                    arg0->unkE9 = arg0->unk14[2];
                    arg0->unkEA = arg0->unk14[3];
                    arg0->unk14 += 4;
                    break;
                case 0x800:
                    arg0->unkEB = arg0->unk14[1];
                    arg0->unk14 += 2;
                    break;
                case 0x10000:
                    arg0->unk4 |= arg0->unk14[1];
                    arg0->unk14 += 2;
                    break;
                case 0x20000:
                    arg0->unk4 &= ~arg0->unk14[1];
                    arg0->unk14 += 2;
                    break;
                case 0x40000:
                    arg0->unk48 |= arg0->unk14[1];
                    arg0->unk14 += 2;
                    break;
                case 0x80000:
                    arg0->unk48 &= ~arg0->unk14[1];
                    arg0->unk14 += 2;
                    break;
                case 0x100000:
                    arg0->unk20 = arg0->unk14[1];
                    arg0->unk14 += 2;
                    break;
                case 0x200000:
                    arg0->unk14 = jumpTarget_800897FC(arg0);
                    break;
                case 0x4000000:
                    sndRequest(0x300, arg0->unk14[1], 0x7F00, arg0->unk14[2]);
                    arg0->unk14 += 3;
                    break;
                case 0x40000000:
                    arg0->unk4 |= 0x8000;
                    arg0->unk14++;
                    done = 1;
                    break;
                case 0x80000000:
                    arg0->unk0 = 0xF0;
                    done = 1;
                    break;
                default:
                    done = 1;
                    break;
                }
            }
        } else {
            arg0->unk18--;
        }
    }

    if (arg0->unk8 == 0) {
        return;
    }
    if (arg0->unk1C != 0) {
        arg0->unk1C--;
        return;
    }
    if (arg0->unk8 & 2) {
        s32 i;
        s32 *v = &arg0->unk4C;
        for (i = 0; i < 2; i++) {
            s32 *cur = v;
            s32 *dst = v + 1;
            STEP_800897FC(cur, dst, arg0->unk24);
            v += 2;
        }
        arg0->unk24--;
        if (arg0->unk24 <= 0) {
            arg0->unk4C = arg0->unk50;
            arg0->unk54 = arg0->unk58;
            arg0->unk8 &= ~2;
        }
    }
    if (arg0->unk8 & 0x2000000) {
        s32 i;
        s32 *v = &arg0->unk4C;
        for (i = 0; i < 2; i++) {
            s32 *cur = v;
            s32 *dst = v + 1;
            stepHalf_800897FC(cur, dst, arg0->unk24);
            v += 2;
        }
        arg0->unk24--;
        if (arg0->unk24 <= 0) {
            arg0->unk4C = arg0->unk50;
            arg0->unk54 = arg0->unk58;
            arg0->unk8 &= ~0x2000000;
        }
    }
    if (arg0->unk8 & 0x1000) {
        s32 i;
        f32 *v = arg0->unkFC;
        for (i = 0; i < 3; i++) {
            f32 *cur = v;
            f32 *dst = v + 3;
            cur += i;
            dst += i;
            STEP_TO(f32, cur, dst, arg0->unk24);
        }
        arg0->unk24--;
        if (arg0->unk24 <= 0) {
            arg0->unkFC[0] = arg0->unk108[0];
            arg0->unkFC[1] = arg0->unk108[1];
            arg0->unkFC[2] = arg0->unk108[2];
            arg0->unk8 &= ~0x1000;
        }
    }
    if (arg0->unk8 & 0x4000) {
        f32 *v = arg0->unk12C;
        f32 *cur;
        f32 *dst;
        s32 i;
        for (i = 0; i < 4; i++) {
            cur = v;
            dst = v + 4;
            cur += i;
            dst += i;
            STEP_TO(f32, cur, dst, arg0->unk24);
        }
        arg0->unk24--;
        if (arg0->unk24 <= 0) {
            setVec4_800897FC(arg0->unk12C, arg0->unk13C[0], arg0->unk13C[1], arg0->unk13C[2], arg0->unk13C[3]);
            arg0->unk8 &= ~0x4000;
        }
        send_800897FC(arg0);
    }
    if (arg0->unk8 & 4) {
        s32 i;
        u8 *cur = (u8 *)&arg0->unk5C;
        u8 *dst = (u8 *)&arg0->unk60;
        for (i = 0; i < 4; i++) {
            STEP_800897FC(&cur[i], &dst[i], arg0->unk28);
        }
        arg0->unk28--;
        if (arg0->unk28 <= 0) {
            arg0->unk5C = arg0->unk60;
            arg0->unk8 &= ~4;
        }
    }
    if (arg0->unk8 & 0x400000) {
        f32 *cur = &arg0->unk7C;
        f32 *dst = &arg0->unk80;
        STEP_800897FC(cur, dst, arg0->unk2C);
        arg0->unk2C--;
        if (arg0->unk2C <= 0) {
            arg0->unk7C = arg0->unk80;
            arg0->unk8 &= ~0x400000;
        }
    }
    if (arg0->unk8 & 0x800000) {
        f32 *cur = &arg0->unk84;
        f32 *dst = &arg0->unk88;
        STEP_800897FC(cur, dst, arg0->unk30);
        arg0->unk30--;
        if (arg0->unk30 <= 0) {
            arg0->unk84 = arg0->unk88;
            arg0->unk8 &= ~0x800000;
        }
    }
    if (arg0->unk8 & 0x1000000) {
        f32 *cur = &arg0->unk8C;
        f32 *dst = &arg0->unk90;
        STEP_800897FC(cur, dst, arg0->unk34);
        arg0->unk34--;
        if (arg0->unk34 <= 0) {
            arg0->unk8C = arg0->unk90;
            arg0->unk8 &= ~0x1000000;
        }
    }
    if (arg0->unk8 & 0x10) {
        f32 *cur = &arg0->unkF0;
        f32 *dst = &arg0->unkF4;
        STEP_800897FC(cur, dst, arg0->unk38);
        arg0->unk38--;
        if (arg0->unk38 <= 0) {
            arg0->unkF0 = arg0->unkF4;
            arg0->unk8 &= ~0x10;
        }
    }
    if (arg0->unk8 & 0x20) {
        s32 i;
        s32 *v = &arg0->unk64;
        for (i = 0; i < 3; i++) {
            s32 *cur = v;
            s32 *dst = v + 1;
            STEP_800897FC(cur, dst, arg0->unk3C);
            v += 2;
        }
        arg0->unk3C--;
        if (arg0->unk3C <= 0) {
            arg0->unk64 = arg0->unk68;
            arg0->unk6C = arg0->unk70;
            arg0->unk74 = arg0->unk78;
            arg0->unk8 &= ~0x20;
        }
    }
    if (arg0->unk8 & 0x2000) {
        s32 i;
        f32 *v = arg0->unk114;
        for (i = 0; i < 2; i++) {
            f32 *cur = v;
            f32 *dst = v + 2;
            cur += i;
            dst += i;
            STEP_TO(f32, cur, dst, arg0->unk3C);
        }
        arg0->unk3C--;
        if (arg0->unk3C <= 0) {
            arg0->unk114[0] = arg0->unk11C[0];
            arg0->unk114[1] = arg0->unk11C[1];
            arg0->unk8 &= ~0x2000;
        }
    }
    if (arg0->unk8 & 0x40) {
        s32 i;
        TexCoord800897FC *cur = (TexCoord800897FC *)arg0->unk94;
        TexCoord800897FC *dst = (TexCoord800897FC *)arg0->unkB4;
        for (i = 0; i < 4; i++) {
            STEP_800897FC(&cur->u, &dst->u, arg0->unk40);
            STEP_800897FC(&cur->v, &dst->v, arg0->unk40);
            cur++;
            dst++;
        }
        arg0->unk40--;
        if (arg0->unk40 <= 0) {
            arg0->unk94[0] = arg0->unkB4[0];
            arg0->unk94[1] = arg0->unkB4[1];
            arg0->unk94[2] = arg0->unkB4[2];
            arg0->unk94[3] = arg0->unkB4[3];
            arg0->unk94[4] = arg0->unkB4[4];
            arg0->unk94[5] = arg0->unkB4[5];
            arg0->unk94[6] = arg0->unkB4[6];
            arg0->unk94[7] = arg0->unkB4[7];
            arg0->unk8 &= ~0x40;
        }
    }
}

void obj2dDraw(void *p) {
    Obj8008AF5C *arg0 = p;
    extern void spriteBegin(u16, s32);
    extern void spriteBeginCentered(u16, s32);
    extern void spriteCurSetTex(u8, u8, u8);
    extern void spriteCurFlagsOr(s32);
    extern void spriteCurSetTexFlags(u8);
    extern void spriteCurSetPos(s16, s16);
    extern void spriteCurSetZ(s16);
    extern void spriteCurSetSize(s16, s16);
    extern void spriteCurSetColor(s32);
    extern void spriteCurSetScale(f32);
    extern void spriteCurSetRot(f32, s32);
    extern void spriteCurSetUV(void *);
    extern void spriteCurClear(void);
    extern void textPutStringPtr(s32);
    extern void textPutNumber(s32, s32);
    extern void textPutSizeDepth(u8, u8, s8);
    extern void textPutColor(s32);
    extern void textPutPos(s16, s16);
    extern void textPutFlagsAnd(s32);
    extern void textPutFlagsOr(s32);
    extern void primAddSprite(u16, void *, void *, s32, s32, s32, void *, u16, f32);
    switch (arg0->unk4 & 0x7F) {
    case 1:
        textPutPos(arg0->unk4C >> 16, arg0->unk54 >> 16);
        textPutSizeDepth(arg0->unk64, arg0->unk6C, arg0->unk74);
        textPutColor(arg0->unk5C);
        textPutFlagsOr(arg0->unk48);
        textPutStringPtr(arg0->unkDC);
        textPutFlagsAnd(~arg0->unk48);
        break;
    case 2:
        textPutPos(arg0->unk4C >> 16, arg0->unk54 >> 16);
        textPutSizeDepth(arg0->unk64, arg0->unk6C, arg0->unk74);
        textPutColor(arg0->unk5C);
        textPutFlagsOr(arg0->unk48);
        textPutNumber(arg0->unkD4, arg0->unkD8);
        textPutFlagsAnd(~arg0->unk48);
        break;
    case 0x80:
        break;
    case 0x10:
    case 0x20:
        if (arg0->unk4 & 0x20000) {
            spriteBeginCentered(arg0->unkE0, arg0->unkE4);
        } else {
            spriteBegin(arg0->unkE0, arg0->unkE4);
        }
        spriteCurSetTex(arg0->unkE8, arg0->unkE9, arg0->unkEA);
        spriteCurSetTexFlags(arg0->unkEB);
        spriteCurSetPos(arg0->unk4C / 65536, arg0->unk54 / 65536);
        spriteCurSetSize(arg0->unk64, arg0->unk6C);
        spriteCurSetZ(arg0->unkEC);
        spriteCurSetColor(arg0->unk5C);
        spriteCurSetScale(arg0->unkF0);
        spriteCurSetRot(arg0->unk7C, 0x200);
        spriteCurSetRot(arg0->unk84, 0x400);
        spriteCurSetRot(arg0->unk8C, 0x800);
        spriteCurSetUV(arg0->unk94);
        spriteCurFlagsOr(arg0->unk48);
        spriteCurClear();
        break;
    case 0x40:
        primAddSprite(arg0->unkF8, arg0->unkFC, arg0->unk114, arg0->unk5C, arg0->unk124, arg0->unk128, arg0->unk94, arg0->unk48, arg0->unk8C);
        break;
    }
}
