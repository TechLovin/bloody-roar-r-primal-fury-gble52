/* 0x800BD7EC-0x800C5380. Original file name, from an assert; boundaries from constant pools. */
#include "common.h"

extern s32 mcRunSave(s32);
typedef struct Ctx2FE4 { s32 state; s32 unk4; s16 sel; s16 pad; } Ctx2FE4;
extern void DCStoreRange(void *, s32);
typedef struct SaveCtx { s32 state; s32 pad4; s16 timer; s16 padA; s32 padC[3]; s32 count; } SaveCtx;
extern void *memcpy(void *, const void *, unsigned long);
extern void *memcpy(void *, const void *, u32);

static inline void cp8003F018(u32 n, void *src, void *dst) {
    memcpy(dst, src, n);
}

typedef struct S800C16C0 { s32 f0; s32 f4; s16 f8; } S800C16C0;

#define PF(o, t) (*(t *)(p + (o)))

typedef struct RelocA { u8 pad0[8]; u32 ptr; u8 padC[0x17]; u8 flag; } RelocA;
typedef struct RelocB { u8 pad0[2]; u8 flag; u8 pad3[5]; u32 ptr; } RelocB;
typedef struct RelocPair { RelocA *a; RelocB *b; } RelocPair;
typedef struct RelocHdr2 { u32 magic; u32 count; RelocPair *table; } RelocHdr2;
typedef struct Unk911F8 { struct Unk911F8 *prev; struct Unk911F8 *next; s32 a; u32 flags; s32 (*cb)(void); } Unk911F8;
extern void mcLoadTexture(s32, s32);
extern u32 lbl_801A8C34[];
extern f32 *lbl_801FF46C;
extern char lbl_801A8760[];
extern int heapAlloc();
extern s32 lbl_80197DB8[];
extern s32 mcLoadTask(s32 *, u32);
s32 *taskCreate(s32, void *, s32);
extern u8 lbl_801A8D78[];
extern f32 *lbl_801FF46C;
extern f32 *lbl_801FF46C;
void frameLoopBegin(void);
void frameLoopEnd(void);
u8 frameWait(void);
void frameDraw(void);
void frameInit(void);
void frameExit(void);
void *memset(void *, int, unsigned long);
void heapFree();
int heapAlloc();
s32 *taskCreate(s32 arg0, void *arg1, s32 arg2);
void taskDelete();
void padUpdate(void);
s32 fileLoadAllocEnd(s32 arg0);
extern void heapFree(void *, s32);
s32 fileUpdate(void);
extern u8 lbl_801AA6A0[];
void saveDataClearDirty();
void *memcpy(void *, const void *, unsigned long);
void *saveDataCollect(void);
void saveDataApply(void *arg0);
extern u8 lbl_801AA6A0[];
void *memcpy(void *, const void *, unsigned long);
void vecFromLatLong(f32 *out, s32 x, s32 y);
extern void *memset(void *, int, u32);

#define memcpy(d, s, n) cp8003F018(n, s, d)

#undef memcpy

s32 mcFlagsAnd(s32);
s32 mcFlagsTest(s32);
void mcStartLoad(s32);
void mcStartSave(s32);
extern s32 DTKQueueTrack(s32 arg0, Unk911F8 *arg1, u32 arg2, s32 (*arg3)(void));
extern void taskDelete();
extern s32 *taskCreate(s32, void *, s32);
void mcDetachCallbackA(void) {
    extern s32 lbl_801FF7C8;
    extern s32 lbl_801FF7F8;
    if (lbl_801FF7C8 & 4) {
        lbl_801FF7F8 = 0x18;
    } else if (lbl_801FF7C8 & 2) {
        lbl_801FF7F8 = 0x17;
    } else {
        lbl_801FF7F8 = 0x16;
    }
    lbl_801FF7C8 = 0;
}

void mcDetachCallbackB(void) {
    extern s32 lbl_801FF7C8[2];
    extern s32 lbl_801FF7F8[2];
    if (lbl_801FF7C8[1] & 4) {
        lbl_801FF7F8[1] = 0x18;
    } else if (lbl_801FF7C8[1] & 2) {
        lbl_801FF7F8[1] = 0x17;
    } else {
        lbl_801FF7F8[1] = 0x16;
    }
    lbl_801FF7C8[1] = 0;
}

void mcInit(s32 arg0) {
    extern void CARDInit(void);
    extern s32 lbl_801FED90;
    extern char lbl_801B21E0[];
    extern s32 lbl_801FF7C8[2];
    extern s16 lbl_801FF7D0[2];
    extern s32 lbl_801FF7D4[2];
    extern char *lbl_801FF7DC[2];
    extern u16 lbl_801FF7E4[2];
    extern s32 lbl_801FF7E8[2];
    extern s32 lbl_801FF7F0[2];
    extern s32 lbl_801FF7F8[2];
    s32 i;
    char *p;
    if (arg0 != 0 && lbl_801FED90 != 0) {
        CARDInit();
        lbl_801FED90 = 0;
    }
    p = lbl_801B21E0;
    for (i = 0; i < 2; i++) {
        lbl_801FF7D4[i] = 0;
        lbl_801FF7D0[i] = 0;
        lbl_801FF7C8[i] = 0;
        lbl_801FF7DC[i] = p;
        lbl_801FF7E4[i] = 0xFFFF;
        lbl_801FF7E8[i] = -1;
        lbl_801FF7F0[i] = 0;
        lbl_801FF7F8[i] = 0;
        p += 0xA000;
    }
}

s32 CARDProbe(void);
s32 mcClose(s32);
s32 CARDUnmount(s32);
s32 mcProbe(s32 arg0) {
    extern s32 lbl_801FF7C8[2];
    extern s32 lbl_801FF7F8[2];
    s32 r = CARDProbe();
    if (r == 1) {
        lbl_801FF7C8[arg0] = 1;
        lbl_801FF7F8[arg0] = 0;
    } else {
        lbl_801FF7C8[arg0] = 0;
        lbl_801FF7F8[arg0] = 1;
    }
    return r;
}

s32 mcProbeUpdate(s32 arg0) {
    extern s32 mcUnmount(s32);
    extern s32 lbl_801FF7C8[2];
    extern s32 lbl_801FF7F8[2];
    s32 *temp_r31;
    s32 temp_r3;

    temp_r3 = CARDProbe();
    if (temp_r3 == 1) {
        lbl_801FF7C8[arg0] |= 1;
        lbl_801FF7F8[arg0] = 0;
    } else {
        temp_r31 = &lbl_801FF7C8[arg0];
        if (*temp_r31 & 2) {
            mcUnmount(arg0);
        }
        *temp_r31 = 0;
        lbl_801FF7F8[arg0] = 1;
    }
    return temp_r3;
}

s32 mcIsAbsent(s32 arg0) {
    extern u32 lbl_801FF7C8[2];
    if (lbl_801FF7C8[arg0] & 1) {
        return 0;
    }
    return 1;
}

s32 mcGetError(s32 arg0);
#pragma auto_inline off
s32 mcCheckRemoved(s32 arg0) {
    extern s32 mcUnmount(s32);
    if (mcIsAbsent(arg0) != 0) {
        switch (mcGetError(arg0)) {
        case 0x17:
        case 0x18:
            mcUnmount(arg0);
            break;
        }
        return 1;
    }
    return 0;
}

s32 mcIsUnmounted(s32 arg0) {
    extern u32 lbl_801FF7C8[2];
    if (lbl_801FF7C8[arg0] & 2) {
        return 0;
    }
    return 1;
}

extern char lbl_801C61E0[];

#pragma push
#pragma dont_inline on
s32 mcGetError(s32 arg0) {
    extern M2C_UNK lbl_801FF7F8;
    return *(s32 *)(&lbl_801FF7F8 + arg0);
}
#pragma pop

u16 mcGetMemSize(s32 arg0) {
    extern M2C_UNK lbl_801FF7D0;
    return *(u16 *)((char *)&lbl_801FF7D0 + (arg0 * 2));
}

s32 mcGetSectorSize(s32 arg0) {
    extern M2C_UNK lbl_801FF7D4;
    return *(s32 *)(&lbl_801FF7D4 + arg0);
}

u16 mcGetEncoding(s32 arg0) {
    extern M2C_UNK lbl_801FF7E4;
    return *(u16 *)((char *)&lbl_801FF7E4 + (arg0 * 2));
}

void *mcGetStat(s32 arg0) {
    return lbl_801C61E0 + arg0 * 0x6C;
}

s32 mcMount(s32 arg0) {
    extern void mcQuerySize(s32, s32);
    extern void mcQueryEncoding(s32);
    extern s32 CARDGetResultCode(s32);
    extern s32 CARDMountAsync(s32, u32, s32, s32);
    extern s32 lbl_801FED88[2];
    extern s32 lbl_801FF7C8[2];
    extern u32 lbl_801FF7DC[2];
    extern s32 lbl_801FF7F8[2];
    s32 var_r26;
    s32 var_r25;
    s32 var_r24;
    s32 temp_r0;

    var_r24 = 0x7FFFFFFF;
    var_r25 = 1;
    if (lbl_801FF7DC[arg0] != 0U) {
        do {
            if (var_r25 != 0) {
                var_r26 = CARDMountAsync(arg0, lbl_801FF7DC[arg0], lbl_801FED88[arg0], 0);
            } else {
                var_r26 = CARDGetResultCode(arg0);
            }
            var_r24 -= 1;
            switch (var_r26) {
            case 0:
                if (var_r25 != 0) {
                    var_r24 = 0x7FFFFFFF;
                    var_r25 = 0;
                    goto zero;
                }
                var_r24 = 0;
                lbl_801FF7C8[arg0] |= 2;
                mcQueryEncoding(arg0);
                mcQuerySize(arg0, 1);
                if (lbl_801FF7F8[arg0] != 0) {
                    lbl_801FF7F8[arg0] = 8;
                } else {
                    mcQuerySize(arg0, 0);
                    temp_r0 = lbl_801FF7F8[arg0];
                    if (temp_r0 != 0) {
                        if (temp_r0 == 4) {
                            lbl_801FF7F8[arg0] = 9;
                        } else {
                            lbl_801FF7F8[arg0] = 0xA;
                        }
                    } else {
zero:
                        lbl_801FF7F8[arg0] = 0;
                    }
                }
                break;
            case -6:
                lbl_801FF7C8[arg0] |= 0x10;
            case -13:
                var_r24 = 0;
                lbl_801FF7C8[arg0] |= 2;
                mcQuerySize(arg0, 0);
                temp_r0 = lbl_801FF7F8[arg0];
                if (temp_r0 != 0) {
                    if (temp_r0 == 4) {
                        lbl_801FF7F8[arg0] = 0xB;
                    } else {
                        lbl_801FF7F8[arg0] = 0xC;
                    }
                } else {
                    lbl_801FF7F8[arg0] = 1;
                }
                break;
            case -1:
                lbl_801FF7F8[arg0] = 2;
                break;
            case -5:
                lbl_801FF7C8[arg0] |= 0x10;
            case -4:
            case -128:
            default:
                var_r24 = 0;
                lbl_801FF7C8[arg0] &= ~2;
                lbl_801FF7F8[arg0] = 1;
                break;
            }
        } while (var_r24 != 0);
    } else {
        lbl_801FF7C8[arg0] &= ~2;
        var_r26 = 0;
        lbl_801FF7F8[arg0] = 7;
    }
    return var_r26;
}

u32 mcQuerySize(s32 arg0, s32 arg1) {
    extern u16 lbl_801FF7D0[2];
    extern u32 lbl_801FF7D4[2];
    extern s32 lbl_801FF7F8[2];
    extern s32 CARDGetMemSize(s32, u16 *);
    extern s32 CARDGetSectorSize(s32, u32 *);
    s32 n = 0x7FFFFFFF;
    if (arg1 != 0) {
        do {
            n--;
            switch (CARDGetMemSize(arg0, lbl_801FF7D0 + arg0)) {
            case 0:
                lbl_801FF7F8[arg0] = 0;
                n = 0;
                break;
            case -1:
                lbl_801FF7F8[arg0] = 2;
                break;
            case -3:
            case -128:
            default:
                lbl_801FF7F8[arg0] = 3;
                n = 0;
                break;
            }
        } while (n != 0);
        return lbl_801FF7D0[arg0];
    } else {
        do {
            n--;
            switch (CARDGetSectorSize(arg0, lbl_801FF7D4 + arg0)) {
            case 0:
                n = 0;
                if (lbl_801FF7D4[arg0] != 0x2000) {
                    lbl_801FF7F8[arg0] = 5;
                } else {
                    lbl_801FF7F8[arg0] = 0;
                }
                break;
            case -1:
                lbl_801FF7F8[arg0] = 2;
                break;
            case -3:
            case -128:
            default:
                lbl_801FF7F8[arg0] = 4;
                n = 0;
                break;
            }
        } while (n != 0);
        return lbl_801FF7D4[arg0];
    }
}

u16 mcQueryEncoding(s32 arg0) {
    extern u16 lbl_801FF7E4[2];
    extern s32 lbl_801FF7F8[2];
    extern s32 CARDGetEncoding(s32, u16 *);
    s32 n = 0x7FFFFFFF;

    do {
        n--;
        switch (CARDGetEncoding(arg0, lbl_801FF7E4 + arg0)) {
        case 0:
            lbl_801FF7F8[arg0] = 0;
            n = 0;
            break;
        case -1:
            lbl_801FF7F8[arg0] = 2;
            break;
        case -3:
        case -128:
        default:
            lbl_801FF7E4[arg0] = 0xFFFF;
            lbl_801FF7F8[arg0] = 6;
            n = 0;
            break;
        }
    } while (n != 0);
    return lbl_801FF7E4[arg0];
}

s32 mcUnmount(s32 arg0) {
    extern s32 lbl_801FF7C8[2];
    extern s32 lbl_801FF7F8[2];
    s32 var_r28;
    s32 var_r3;

    var_r28 = 0x7FFFFFFF;
    if (lbl_801FF7C8[arg0] & 4) {
        mcClose(arg0);
    }
    do {
        var_r28 -= 1;
        var_r3 = CARDUnmount(arg0);
        switch (var_r3) {
        case 0:
        case -3:
            var_r28 = 0;
            lbl_801FF7C8[arg0] &= ~2;
            lbl_801FF7F8[arg0] = 0;
            break;
        case -1:
            lbl_801FF7F8[arg0] = 2;
            break;
        default:
        case -2:
        case -128:
            lbl_801FF7F8[arg0] = 1;
            var_r28 = 0;
            break;
        }
    } while (var_r28 != 0);
    return var_r3;
}

s32 mcFormat(s32 arg0) {
    extern s32 CARDFormatAsync(s32, s32);
    extern s32 CARDGetResultCode(s32);
    extern void mcQuerySize(s32, s32);
    extern s32 lbl_801FF7C8[2];
    extern s32 lbl_801FF7F8[2];
    s32 t;
    s32 *temp_r30;
    s32 *temp_r29;
    s32 var_r28;
    s32 var_r27;
    s32 var_r26;

    var_r26 = 0x7FFFFFFF;
    temp_r30 = &lbl_801FF7F8[arg0];
    temp_r29 = &lbl_801FF7C8[arg0];
    var_r27 = 1;
    do {
        if (var_r27 != 0) {
            var_r28 = CARDFormatAsync(arg0, 0);
        } else {
            var_r28 = CARDGetResultCode(arg0);
        }
        var_r26 -= 1;
        switch (var_r28) {
        case 0:
            if (var_r27 != 0) {
                var_r26 = 0x7FFFFFFF;
                var_r27 = 0;
                goto clear;
            }
            var_r26 = 0;
            mcQuerySize(arg0, 1);
            if (*temp_r30 != 0) {
                *temp_r30 = 0xD;
            } else {
                mcQuerySize(arg0, 0);
                t = *temp_r30;
                if (t != 0) {
                    if (t == 4) {
                        *temp_r30 = 0xE;
                    } else {
                        *temp_r30 = 0xF;
                    }
                } else {
clear:
                    *temp_r29 &= ~0x10;
                    *temp_r30 = 0;
                }
            }
            break;
        case -1:
            *temp_r30 = 2;
            break;
        case -5:
            *temp_r29 |= 0x10;
        default:
        case -3:
        case -128:
            *temp_r30 = 1;
            var_r26 = 0;
            break;
        }
    } while (var_r26 != 0);
    return var_r28;
}

void mcCheck(s32 arg0) {
    extern s32 CARDGetResultCode(s32);
    extern s32 CARDCheckAsync(s32, s32);
    extern s32 lbl_801FF7C8[2];
    extern s32 lbl_801FF7F8[2];
    s32 *temp_r30;
    s32 *temp_r29;
    s32 var_r28;
    s32 var_r27;
    s32 var_r3;

    var_r27 = 0x7FFFFFFF;
    temp_r30 = &lbl_801FF7F8[arg0];
    temp_r29 = &lbl_801FF7C8[arg0];
    var_r28 = 1;
    do {
        if (var_r28 != 0) {
            var_r3 = CARDCheckAsync(arg0, 0);
        } else {
            var_r3 = CARDGetResultCode(arg0);
        }
        var_r27 -= 1;
        switch (var_r3) {
        case 0:
            if (var_r28 != 0) {
                var_r27 = 0x7FFFFFFF;
                var_r28 = 0;
            } else {
                var_r27 = 0;
            }
            *temp_r30 = 0;
            break;
        case -1:
            *temp_r30 = 2;
            break;
        case -6:
            *temp_r29 |= 0x10;
        default:
        case -3:
        case -13:
        case -128:
            *temp_r30 = 1;
            var_r27 = 0;
            break;
        }
    } while (var_r27 != 0);
}

s32 mcOpen(s32 arg0, s32 arg1) {
    extern s32 CARDOpen(s32, s32, void *);
    extern s32 lbl_801C62B8[][5];
    extern s32 lbl_801FF7C8[2];
    extern s32 lbl_801FF7E8[2];
    extern s32 lbl_801FF7F8[2];
    s32 retry = 0x7FFFFFFF;
    s32 result;
    s32 fileNo;

    do {
        retry -= 1;
        result = CARDOpen(arg0, arg1, lbl_801C62B8[arg0]);
        switch (result) {
        case -4:
            lbl_801FF7F8[arg0] = 0x10;
            retry = 0;
            break;
        case 0:
            fileNo = lbl_801C62B8[arg0][1];
            lbl_801FF7E8[arg0] = fileNo;
            lbl_801FF7C8[arg0] |= 4;
            lbl_801FF7F8[arg0] = 0;
            retry = 0;
            break;
        case -1:
            lbl_801FF7F8[arg0] = 2;
            break;
        case -6:
            lbl_801FF7C8[arg0] |= 0x10;
        default:
        case -2:
        case -10:
        case -13:
        case -128:
            lbl_801FF7F8[arg0] = 1;
            retry = 0;
            break;
        }
    } while (retry != 0);
    return result;
}

s32 mcCheckFree(s32 arg0, s32 arg1) {
    extern s32 lbl_801FF7C8[2];
    extern s32 lbl_801FF7F8[2];
    s32 CARDFreeBlocks(s32, u32 *, s32 *);
    u32 sp14;
    s32 sp10;
    s32 *temp_r31;
    s32 *temp_r30;
    u32 lim;
    s32 var_r28;
    s32 result;

    var_r28 = 0x7FFFFFFF;
    temp_r31 = &lbl_801FF7C8[arg0];
    temp_r30 = &lbl_801FF7F8[arg0];
    lim = arg1 << 13;
    do {
        var_r28 -= 1;
        result = CARDFreeBlocks(arg0, &sp14, &sp10);
        switch (result) {
        case 0:
            var_r28 = 0;
            if (sp10 <= 0) {
                *temp_r31 |= 8;
                *temp_r30 = 0x11;
            } else if (sp14 < lim) {
                *temp_r31 |= 8;
                *temp_r30 = 0x12;
            } else {
                *temp_r30 = 0;
            }
            break;
        case -1:
            *temp_r30 = 2;
            break;
        case -6:
            *temp_r31 |= 0x10;
        default:
        case -3:
        case -128:
            *temp_r30 = 1;
            var_r28 = 0;
            break;
        }
    } while (var_r28 != 0);
    return result;
}

s32 mcCreate(s32 arg0, s32 arg1, s32 arg2) {
    extern s32 CARDGetResultCode(s32);
    extern s32 CARDCreateAsync(s32, s32, s32, void *, s32);
    extern u8 lbl_801C62B8[];
    extern s32 lbl_801FF7C8[2];
    extern s32 lbl_801FF7D4[2];
    extern s32 lbl_801FF7E8[2];
    extern s32 lbl_801FF7F8[2];
    u8 *temp_r30;
    s32 *temp_r29;
    s32 *temp_r28;
    s32 *temp_r27;
    s32 *temp_r26;
    s32 var_r25;
    s32 var_r24;
    s32 var_r3;

    var_r24 = 0x7FFFFFFF;
    temp_r30 = lbl_801C62B8 + arg0 * 0x14;
    temp_r29 = &lbl_801FF7D4[arg0];
    temp_r28 = &lbl_801FF7E8[arg0];
    temp_r27 = &lbl_801FF7C8[arg0];
    temp_r26 = &lbl_801FF7F8[arg0];
    var_r25 = 1;
    do {
        if (var_r25 != 0) {
            var_r3 = CARDCreateAsync(arg0, arg1, arg2 * *temp_r29, temp_r30, 0);
        } else {
            var_r3 = CARDGetResultCode(arg0);
        }
        var_r24 -= 1;
        switch (var_r3) {
        case 0:
            if (var_r25 != 0) {
                var_r24 = 0x7FFFFFFF;
                var_r25 = 0;
            } else {
                var_r24 = 0;
                *temp_r28 = *(s32 *)(temp_r30 + 4);
                *temp_r27 |= 4;
            }
            *temp_r26 = 0;
            break;
        case -1:
            *temp_r26 = 2;
            break;
        case -5:
            *temp_r27 |= 0x10;
        default:
        case -3:
        case -7:
        case -8:
        case -9:
        case -12:
        case -128:
            *temp_r26 = 1;
            var_r24 = 0;
            break;
        }
    } while (var_r24 != 0);
    return var_r3;
}

s32 mcClose(s32 arg0) {
    extern s32 CARDClose(void *);
    extern s32 lbl_801C62B8[];
    extern s32 lbl_801FF7C8[2];
    extern s32 lbl_801FF7E8[2];
    extern s32 lbl_801FF7F8[2];
    s32 *temp_r31;
    void *temp_r30;
    s32 *temp_r29;
    s32 *temp_r28;
    s32 var_r27;
    s32 temp_r3;

    temp_r31 = &lbl_801FF7C8[arg0];
    var_r27 = 0x7FFFFFFF;
    if (!(*temp_r31 & 4)) {
        lbl_801FF7F8[arg0] = 0x13;
        return 0;
    }
    temp_r30 = (char *)lbl_801C62B8 + arg0 * 0x14;
    temp_r29 = &lbl_801FF7E8[arg0];
    temp_r28 = &lbl_801FF7F8[arg0];
    do {
        var_r27 -= 1;
        temp_r3 = CARDClose(temp_r30);
        switch (temp_r3) {
        case 0:
            *temp_r29 = -1;
            var_r27 = 0;
            *temp_r31 &= ~4;
            *temp_r28 = 0;
            break;
        case -1:
            *temp_r28 = 2;
            break;
        default:
        case -3:
        case -128:
            *temp_r28 = 1;
            var_r27 = 0;
            break;
        }
    } while (var_r27 != 0);
    return temp_r3;
}

void mcDelete(s32 arg0, s32 arg1) {
    extern s32 CARDGetResultCode(s32);
    extern s32 CARDDeleteAsync(s32, s32, s32);
    extern s32 lbl_801FF7F8[2];
    s32 *temp_r30;
    s32 var_r29;
    s32 var_r28;
    s32 var_r3;

    var_r28 = 0x7FFFFFFF;
    temp_r30 = &lbl_801FF7F8[arg0];
    var_r29 = 1;
    do {
        if (var_r29 != 0) {
            var_r3 = CARDDeleteAsync(arg0, arg1, 0);
        } else {
            var_r3 = CARDGetResultCode(arg0);
        }
        var_r28 -= 1;
        switch (var_r3) {
        case 0:
            if (var_r29 != 0) {
                var_r28 = 0x7FFFFFFF;
                var_r29 = 0;
            } else {
                var_r28 = 0;
            }
            *temp_r30 = 0;
            break;
        case -1:
            *temp_r30 = 2;
            break;
        case -4:
        case -3:
        default:
        case -10:
        case -128:
            *temp_r30 = 1;
            var_r28 = 0;
            break;
        }
    } while (var_r28 != 0);
}

extern char lbl_801C62B8[];
extern M2C_UNK lbl_801FF7C8;
extern M2C_UNK lbl_801FF7D4;
extern M2C_UNK lbl_801FF7F8;
s32 CARDGetResultCode(s32);
s32 CARDFreeBlocks(s32, s32, s32);
void mcFillHeader();

static inline void SetField2(u16 *f, s32 sh, s32 v) {
    *f = (*f & ~(3 << sh)) | (v << sh);
}

/* Sets every bit of a field. */
static inline void FillField2(u16 *f, s32 sh, s32 mask) {
    s32 bits = *f;
    mask <<= sh;
    bits &= ~mask;
    bits |= mask;
    *f = bits;
}

s32 CARDSetStatusAsync(s32, s32, void *, s32);
extern M2C_UNK lbl_801FF7E8;
s32 CARDReadAsync(void *, s32, s32, s32, s32);
s32 mcRead(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    s32 temp_r30;
    char *ptr;
    s32 temp_r28;
    s32 *temp_r27;
    s32 *temp_r26;
    s32 var_r25;
    s32 var_r24;
    s32 temp_r23;
    s32 temp_r22;
    s32 var_r3;

    var_r24 = 0x7FFFFFFF;
    var_r25 = 1;
    if (arg1 & 0x1F) {
        *(s32 *)(&lbl_801FF7F8 + arg0) = 0x14;
        return 0;
    }
    temp_r22 = arg2 * *(s32 *)(&lbl_801FF7D4 + arg0);
    temp_r23 = arg3 * *(s32 *)(&lbl_801FF7D4 + arg0);
    ptr = lbl_801C62B8 + arg0 * 0x14;
    temp_r30 = arg4 & 1;
    temp_r28 = arg4 & 2;
    temp_r27 = (s32 *)(&lbl_801FF7F8 + arg0);
    temp_r26 = (s32 *)(&lbl_801FF7C8 + arg0);
    do {
        if ((temp_r30 != 0) || (var_r25 == 0)) {
            var_r3 = CARDGetResultCode(arg0);
        } else {
            var_r3 = CARDReadAsync(ptr, arg1, temp_r22, temp_r23, 0);
        }
        var_r24 -= 1;
        switch (var_r3) {
        case 0:
            if ((var_r25 != 0) && (temp_r30 == 0) && (temp_r28 != 0)) {
                var_r24 = 0x7FFFFFFF;
                var_r25 = 0;
            } else {
                var_r24 = 0;
            }
            *temp_r27 = 0;
            break;
        case -1:
            *temp_r27 = 2;
            if (temp_r28 == 0) {
                var_r24 = 0;
            }
            break;
        case -5:
            *temp_r26 |= 0x10;
        case -4:
        case -3:
        default:
        case -10:
        case -11:
        case -14:
        case -128:
            *temp_r27 = 1;
            var_r24 = 0;
            break;
        }
    } while (var_r24 != 0);
    return var_r3;
}

s32 mcWrite(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    s32 temp_r30;
    char *ptr;
    s32 temp_r28;
    s32 *temp_r27;
    s32 *temp_r26;
    s32 var_r25;
    s32 var_r24;
    s32 temp_r23;
    s32 temp_r22;
    s32 var_r3;

    var_r24 = 0x7FFFFFFF;
    var_r25 = 1;
    if (arg1 & 0x1F) {
        *(s32 *)(&lbl_801FF7F8 + arg0) = 0x14;
        return 0;
    }
    temp_r22 = arg2 * *(s32 *)(&lbl_801FF7D4 + arg0);
    temp_r23 = arg3 * *(s32 *)(&lbl_801FF7D4 + arg0);
    ptr = lbl_801C62B8 + arg0 * 0x14;
    temp_r30 = arg4 & 1;
    temp_r28 = arg4 & 2;
    temp_r27 = (s32 *)(&lbl_801FF7F8 + arg0);
    temp_r26 = (s32 *)(&lbl_801FF7C8 + arg0);
    do {
        if ((temp_r30 != 0) || (var_r25 == 0)) {
            var_r3 = CARDGetResultCode(arg0);
        } else {
            var_r3 = CARDWriteAsync(ptr, arg1, temp_r22, temp_r23, 0);
        }
        var_r24 -= 1;
        switch (var_r3) {
        case 0:
            if ((var_r25 != 0) && (temp_r30 == 0) && (temp_r28 != 0)) {
                var_r24 = 0x7FFFFFFF;
                var_r25 = 0;
            } else {
                var_r24 = 0;
            }
            *temp_r27 = 0;
            break;
        case -1:
            *temp_r27 = 2;
            if (temp_r28 == 0) {
                var_r24 = 0;
            }
            break;
        case -5:
            *temp_r26 |= 0x10;
        case -4:
        case -3:
        default:
        case -10:
        case -11:
        case -14:
        case -128:
            *temp_r27 = 1;
            var_r24 = 0;
            break;
        }
    } while (var_r24 != 0);
    return var_r3;
}

s32 mcReadStat(s32 arg0) {
    extern s32 CARDGetStatus(s32, s32, void *);
    extern M2C_UNK lbl_801FF7C8;
    extern M2C_UNK lbl_801FF7E8;
    extern M2C_UNK lbl_801FF7F8;
    s32 temp_r3;
    s32 var_r27;

    var_r27 = 0x7FFFFFFF;
    if (!((&lbl_801FF7C8)[arg0] & 4) || (&lbl_801FF7E8)[arg0] == -1) {
        (&lbl_801FF7F8)[arg0] = 0x15;
        return 0;
    }
    do {
        var_r27 -= 1;
        temp_r3 = CARDGetStatus(arg0, (&lbl_801FF7E8)[arg0], lbl_801C61E0 + arg0 * 0x6C);
        switch (temp_r3) {
        case 0:
            (&lbl_801FF7F8)[arg0] = 0;
            var_r27 = 0;
            break;
        case -1:
            (&lbl_801FF7F8)[arg0] = 2;
            break;
        case -4:
        case -3:
        default:
        case -10:
        case -128:
            (&lbl_801FF7F8)[arg0] = 1;
            var_r27 = 0;
            break;
        }
    } while (var_r27 != 0);
    return temp_r3;
}

void mcWriteStat(s32 arg0) {
    s32 *temp_r29;
    s32 *temp_r28;
    s32 var_r27;
    s32 var_r26;
    s32 var_r3;

    var_r26 = 0x7FFFFFFF;
    var_r27 = 1;
    temp_r29 = (s32 *)(&lbl_801FF7E8 + arg0);
    temp_r28 = (s32 *)(&lbl_801FF7F8 + arg0);
    do {
        if (var_r27 != 0) {
            var_r3 = CARDSetStatusAsync(arg0, *temp_r29, lbl_801C61E0 + arg0 * 0x6C, 0);
        } else {
            var_r3 = CARDGetResultCode(arg0);
        }
        var_r26 -= 1;
        switch (var_r3) {
        case 0:
            if (var_r27 != 0) {
                var_r26 = 0x7FFFFFFF;
                var_r27 = 0;
            } else {
                var_r26 = 0;
            }
            *temp_r28 = 0;
            break;
        case -1:
            *temp_r28 = 2;
            break;
        case -4:
        case -3:
        default:
        case -10:
        case -128:
            *temp_r28 = 1;
            var_r26 = 0;
            break;
        }
    } while (var_r26 != 0);
}

void mcFillHeader(u8 *p, u8 *b, u32 flags, u8 *dst) {
    s32 sh, i;
    u8 *q;
    PF(0x38, u32) = 0;
    PF(0x30, u32) = 0x1C0;
    if (*(u32 *)(b + 0x144) != 0) {
        if (*(u32 *)(b + 0x148) != 0) {
            p[0x2E] = (p[0x2E] & ~3) | 1;
        } else {
            p[0x2E] = (p[0x2E] & ~3) | 2;
        }
    } else {
        p[0x2E] = p[0x2E] & ~3;
    }
    if (flags & 0x10000) {
        p[0x2E] = (p[0x2E] & ~4) | 4;
    } else {
        p[0x2E] = p[0x2E] & ~4;
    }
    i = 0;
    sh = 0;
    for (; i < *(s32 *)(b + 0x140); sh += 2, i++) {
        if (*(u32 *)(b + 0x16C) != 0) {
            SetField2((u16 *)(p + 0x34), sh, 1);
        } else {
            SetField2((u16 *)(p + 0x34), sh, 2);
        }
        switch ((flags >> sh) & 3) {
        default:
            SetField2((u16 *)(p + 0x36), sh, 1);
            break;
        case 2:
            SetField2((u16 *)(p + 0x36), sh, 2);
            break;
        case 3:
            FillField2((u16 *)(p + 0x36), sh, 3);
            break;
        }
    }
    if (i != 8) {
        *(u16 *)(p + 0x36) = *(u16 *)(p + 0x36) & ~(3 << (i * 2));
    }
    q = dst;
    memcpy(q, b, 0x140);
    q += 0x1C0;
    if (*(u32 *)(b + 0x144) != 0) {
        if (*(u32 *)(b + 0x148) != 0) {
            memcpy(q, *(void **)(b + 0x144), 0xC00);
            memcpy(q + 0xC00, *(void **)(b + 0x148), 0x200);
            q += 0xE00;
        } else {
            memcpy(q, *(void **)(b + 0x144), 0x1800);
            q += 0x1800;
        }
    }
    if (*(u32 *)(b + 0x16C) != 0) {
        for (i = 0; i < *(s32 *)(b + 0x140); i++) {
            memcpy(q, *(void **)(b + 0x14C + i * 4), 0x400);
            q += 0x400;
        }
        memcpy(q, *(void **)(b + 0x16C), 0x200);
    } else {
        for (i = 0; i < *(s32 *)(b + 0x140); i++) {
            memcpy(q, *(void **)(b + 0x14C + i * 4), 0x800);
            q += 0x800;
        }
    }
}

s32 mcBuildHeader(s32 arg0, void *arg1, u32 arg2, s32 arg3, s32 arg4) {
    s32 var_r8;

    if (arg2 == 0U) {
        return 1;
    }
    var_r8 = 0x1C0;
    if (*(u32 *)((char *)arg1 + 0x144) != 0U) {
        if (*(u32 *)((char *)arg1 + 0x148) != 0U) {
            var_r8 = 0xFC0;
        } else {
            var_r8 = 0x19C0;
        }
    }
    if (*(u32 *)((char *)arg1 + 0x16C) != 0U) {
        var_r8 = (*(s32 *)((char *)arg1 + 0x140) << 10) + var_r8;
        var_r8 += 0x200;
    } else {
        var_r8 += *(s32 *)((char *)arg1 + 0x140) << 11;
    }
    if (var_r8 > arg4) {
        return var_r8 - arg4;
    }
    mcFillHeader((u8 *)lbl_801C61E0 + arg0 * 0x6C, (u8 *)arg1, arg2, (u8 *)arg3);
    return 0;
}

void mcGetFree(s32 arg0, s32 arg1, s32 arg2) {
    s32 *temp_r31;
    s32 *temp_r30;
    s32 var_r29;

    var_r29 = 0x7FFFFFFF;
    temp_r31 = (s32 *)(&lbl_801FF7F8 + arg0);
    temp_r30 = (s32 *)(&lbl_801FF7C8 + arg0);
    do {
        var_r29 -= 1;
        switch (CARDFreeBlocks(arg0, arg1, arg2)) {
        case 0:
            *temp_r31 = 0;
            var_r29 = 0;
            break;
        case -1:
            *temp_r31 = 2;
            break;
        case -6:
            *temp_r30 |= 0x10;
        default:
        case -3:
        case -128:
            *temp_r31 = 1;
            var_r29 = 0;
            break;
        }
    } while (var_r29 != 0);
}

s32 mcFlagsAnd(s32 arg0) {
    extern s32 lbl_801FED98;
    lbl_801FED98 &= arg0;
    return lbl_801FED98;
}

s32 mcFlagsTest(s32 arg0) {
    extern s32 lbl_801FED98;
    return lbl_801FED98 & arg0;
}

typedef struct CardHeader {
    char title[0x20];
    char subtitle[0x20];
    char comment[0x100];
    s32 iconCount;
    s32 banner;
    s32 bannerTlut;
    s32 icons[8];
    s32 iconTlut;
} CardHeader;

static char cardFileName[0x20] = "BLOODY_ROAR_EXTREME";
static CardHeader cardHeaderExtreme = {
    "BLOODY ROAR extreme", "\x8f\x62\x90\x6c\x8a\x69\x93\xac\x83\x51\x81\x5b\x83\x80",
    "BLOODY ROAR for GameCube Ver. 0.0  (C)2002 Hudson/8ing"
};
static CardHeader cardHeaderPrimalFury = {
    "BLOODY ROAR: PF", "Hyper-beast fighting",
    "BLOODY ROAR for GameCube Ver. 0.0  (C)2002 Hudson/8ing"
};
static char cardGameName[0x20] = "BLOODY ROAR";
static s32 cardTextures[4] = { 0, 0, 0, 0 };

typedef struct { u8 p[0x320]; u32 h[4]; u8 q[0x6C]; } Tbl80197A98;
extern Tbl80197A98 lbl_80197A98;
void mcLoadTexture(s32 arg0, s32 arg1);
s32 TEXGet(void *arg0, s32 arg1);
u32 mcGetHeaderBlocks(s32 arg0) {
    s32 var_r4 = 0x1C0;
    switch (arg0 & 3) {
    case 1:
        var_r4 = 0x19C0;
        break;
    case 2:
        var_r4 = 0xFC0;
        break;
    case 3:
        var_r4 = 0x19C0;
        break;
    }
    switch (arg0 & 0xF0) {
    default:
        var_r4 += 0x800;
        break;
    case 16:
        var_r4 += 0x2200;
        break;
    case 32:
        var_r4 += 0x2000;
        break;
    }
    return (u32) (var_r4 + 0x1FFF) >> 13;
}

s32 mcLoadIconsType(u8 *arg0, s32 arg1) {
    u32 i;
    s32 **r;
    s32 k = 2;
    s32 t;
    switch (arg1 & 3) {
    default:
        *(s32 *)(arg0 + 0x144) = 0;
        *(s32 *)(arg0 + 0x148) = 0;
        break;
    case 1:
        mcLoadTexture((s32)"/cmn/gamecube.tpl", 2);
        if ((u32)cardTextures[2] == 0) return 0;
        r = (s32 **)TEXGet((void *)cardTextures[k], 0);
        if (r == 0) return 0;
        *(s32 *)(arg0 + 0x144) = (*r)[2];
        *(s32 *)(arg0 + 0x148) = 0;
        break;
    case 2:
        mcLoadTexture((s32)"/cmn/bannerc.tpl", 2);
        if ((u32)cardTextures[2] == 0) return 0;
        r = (s32 **)TEXGet((void *)cardTextures[k], 0);
        if (r == 0) return 0;
        *(s32 *)(arg0 + 0x144) = r[0][2];
        *(s32 *)(arg0 + 0x148) = r[1][2];
        break;
    case 3:
        mcLoadTexture((s32)"/cmn/banner.tpl", 2);
        if ((u32)cardTextures[2] == 0) return 0;
        r = (s32 **)TEXGet((void *)cardTextures[k], 0);
        if (r == 0) return 0;
        *(s32 *)(arg0 + 0x144) = (*r)[2];
        *(s32 *)(arg0 + 0x148) = 0;
        break;
    }
    t = arg1 & 0xF0;
    arg1 = 3;
    switch (t) {
    default:
        mcLoadTexture((s32)"/cmn/testicon.tpl", 3);
        if ((u32)cardTextures[3] == 0) return 0;
        *(s32 *)(arg0 + 0x140) = 1;
        r = (s32 **)TEXGet((void *)cardTextures[arg1], 0);
        if (r == 0) return 0;
        *(s32 *)(arg0 + 0x14C) = (*r)[2];
        *(s32 *)(arg0 + 0x16C) = 0;
        return 3;
    case 16:
        mcLoadTexture((s32)"/cmn/icon.tpl", 3);
        if ((u32)cardTextures[3] == 0) return 0;
        *(s32 *)(arg0 + 0x140) = 8;
        for (i = 0; i < *(u32 *)(arg0 + 0x140); i++) {
            r = (s32 **)TEXGet((void *)((u32 (*)[1])cardTextures)[arg1][0], i);
            if (r == 0) return 0;
            *(s32 *)(arg0 + 0x14C + i * 4) = (*r)[2];
        }
        *(s32 *)(arg0 + 0x16C) = r[1][2];
        return 0xAAAA;
    case 32:
        mcLoadTexture((s32)"/cmn/icon1.tpl", 3);
        if ((u32)cardTextures[3] == 0) return 0;
        *(s32 *)(arg0 + 0x140) = 4;
        for (i = 0; i < *(u32 *)(arg0 + 0x140); i++) {
            r = (s32 **)TEXGet((void *)((u32 (*)[1])cardTextures)[arg1][0], i);
            if (r == 0) return 0;
            *(s32 *)(arg0 + 0x14C + i * 4) = (*r)[2];
        }
        *(s32 *)(arg0 + 0x16C) = 0;
        return 0x100AA;
    }
}

s32 mcLoadIcons(u8 *arg0) {
    s32 i;
    s32 **r;
    s32 k = 0;
    s32 z = 0;
    *(s32 *)(arg0 + 0x144) = z;
    *(s32 *)(arg0 + 0x148) = z;
    mcLoadTexture((s32)"cmn/banner.tpl", k);
    if ((u32)cardTextures[0] == 0) return 0;
    r = (s32 **)TEXGet((void *)cardTextures[k], 0);
    if (r == 0) return 0;
    k = 1;
    *(s32 *)(arg0 + 0x144) = (*r)[2];
    *(s32 *)(arg0 + 0x148) = z;
    mcLoadTexture((s32)"cmn/icon.tpl", k);
    if ((u32)cardTextures[1] == 0) return 0;
    *(s32 *)(arg0 + 0x140) = 8;
    for (i = 0; i < *(s32 *)(arg0 + 0x140); i++) {
        r = (s32 **)TEXGet((void *)cardTextures[k], i);
        if (r == 0) return 0;
        *(s32 *)(arg0 + 0x14C + i * 4) = (*r)[2];
    }
    *(s32 *)(arg0 + 0x16C) = r[1][2];
    return 0x5555;
}

void TEXGetPalette(s32 *, s32);
void mcLoadTexture(s32 arg0, s32 arg1) {
    if (arg1 < 4 && (u32) lbl_80197DB8[arg1] == 0) {
        TEXGetPalette(&lbl_80197DB8[arg1], arg0);
    }
}

extern s32 lbl_80197DB8[];
void TEXReleasePalette(s32 *, s32);
static inline void releaseCardTexture(s32 id) {
    TEXReleasePalette(&cardTextures[id], id);
}

static inline void releaseCardTextures(void) {
    int i;
    for (i = 2; i < 4; i++) {
        releaseCardTexture(i);
    }
}

void mcFreeTextures(void) {
    s32 i;
    for (i = 2; i < 4; i++) {
        TEXReleasePalette(&cardTextures[i], i);
    }
}

int mcRunStartup(s32 arg0) {
    extern char lbl_801A8760[];
    extern u8 lbl_801A8D78[];
    extern struct { u32 a; s32 b; } lbl_801FED98;
    extern void *lbl_801FF800;
    extern s32 lbl_801FF804;
    extern void frameLoopBegin(void);
    extern void frameLoopEnd(void);
    extern void frameWait(void);
    extern void frameDraw(void);
    extern void frameInit(s32);
    extern void frameExit(void);
    extern void heapFree(void *, void *);
    extern void *heapAlloc(void *, s32);
    extern void padUpdate(void);
    extern void fileUpdate(s32);
    extern void mcInit(s32);
    extern s32 mcIsAbsent(s32);
    extern s32 mcCheckRemoved(s32);
    extern s32 mcIsUnmounted(s32);
    extern s32 mcGetError(s32);
    extern u8 *mcGetStat(s32);
    extern void mcUnmount(s32);
    extern void mcReadStat(s32);
    extern s32 mcStepFormat(void *, s32, s32 *);
    extern s32 mcStepLoad(void *, s32, s32 *, void *);
    extern s32 mcStepSave(void *, s32, s32 *, void *);
    extern s32 mcStepCreate(void *, s32, s32 *, void *);
    extern s32 mcStepStartupError(void *, s32, s32 *);
    extern s32 mcProbeFailed(s32);
    extern s32 mcMountMsg(s32);
    extern s32 mcCheckMsg(s32);
    extern s32 mcOpenMsg(s32, void *, s32);
    extern void mcDrawMessage(s32, s32, s32);
    extern void *memset(void *, int, u32);
    typedef struct { s32 state; s32 pad; s16 cnt; } St;
    St *st;
    s32 spC;
    s32 r;

    if (lbl_801FF804 != 0) {
        return 0;
    }
    lbl_801FF804 = 1;
    st = (St *)heapAlloc(lbl_801A8760, 0x38);
    st->state = 0;
    if (arg0 == 0) {
        frameInit(0);
        frameLoopBegin();
    }
    while (st != NULL) {
        ((u32 *)lbl_801A8D78)[0xF] = 0;
        frameWait();
        fileUpdate(0);
        padUpdate();
        switch (st->state) {
        case 0:
            mcInit(1);
            lbl_801FED98.a = 0;
            lbl_801FED98.b = 0;
            st->cnt = 0x1E;
            lbl_801FF800 = heapAlloc(lbl_801A8760, 0x2000);
            memset(lbl_801FF800, 0xFF, 0x2000);
            if (lbl_801FF800 == NULL) {
                spC = 0x1A;
                st->cnt = 0x3C;
                st->state = 0xD0;
            } else {
                st->state++;
            }
            break;
        case 1:
            if (--st->cnt > 0) {
                mcDrawMessage(0, 0xE, 8);
                if (mcProbeFailed(0) != 0) {
                    break;
                }
                st->cnt = -1;
            }
            if (mcIsAbsent(0) != 0) {
                st->cnt = 0;
                st->state = 0xC1;
                break;
            }
            st->state++;
        case 2:
            mcDrawMessage(0, 0xE, 8);
            if ((spC = mcMountMsg(0)) != 0) {
                st->cnt = 0;
                st->state = 0xC2;
            } else {
                st->cnt = 5;
                st->state++;
            }
            break;
        case 3:
            if (--st->cnt <= 0) {
                st->state++;
                goto c4;
            }
            mcDrawMessage(0, 0xE, 8);
            break;
        case 4:
        c4:
            mcDrawMessage(0, 0xE, 8);
            if (mcCheckRemoved(0) != 0) {
                st->cnt = 0;
                st->state = 0xC1;
            } else {
                if ((spC = mcCheckMsg(0)) != 0) {
                    st->cnt = 0;
                    st->state = 0xC2;
                } else {
                    st->state++;
                }
            }
            break;
        case 5:
            mcDrawMessage(0, 0xE, 8);
            if (mcCheckRemoved(0) != 0) {
                st->cnt = 0;
                st->state = 0xC1;
            } else {
                if ((spC = mcOpenMsg(0, &lbl_80197A98, 3)) != 0) {
                    if (spC == 0x23) {
                        st->state = 0x51;
                    } else {
                        st->cnt = 0;
                        st->state = 0xC2;
                    }
                } else {
                    st->state++;
                }
            }
            break;
        case 6:
            mcDrawMessage(0, 0xE, 8);
            if (mcCheckRemoved(0) != 0) {
                st->cnt = 0;
                st->state = 0xC1;
            } else {
                u8 *p;
                mcReadStat(0);
                if (mcGetError(0) != 0) {
                    spC = 0x1A;
                    st->cnt = 0x3C;
                    st->state = 0xD0;
                } else {
                    p = mcGetStat(0);
                    if (*(u32 *)(p + 0x38) + 0x10000 == 0xFFFF) {
                        spC = 0x3F;
                        st->cnt = 0x78;
                        st->state = 0xCE;
                    } else {
                        lbl_801FED98.b = *(s32 *)(p + 0x24);
                        st->state++;
                    }
                }
            }
            break;
        case 7:
            mcDrawMessage(0, 0xE, 8);
            if (mcCheckRemoved(0) != 0) {
                st->cnt = 0;
                st->state = 0xC1;
            } else {
                st->state = 0x61;
            }
            break;
        default:
            if (st->state >= 0x51 && st->state < 0x61) {
                r = mcStepCreate(st, st->state - 0x51, &spC, lbl_801FF800);
                if (r != 0) {
                    if (r < 0) {
                        if (r == -1) {
                            st->state = 1;
                        } else {
                            st->state = 0xF0;
                        }
                    } else {
                        st->state = 0xC1;
                        if (r == 2) {
                            st->state += 8;
                        }
                    }
                }
            } else if (st->state >= 0x61 && st->state < 0x71) {
                r = mcStepLoad(st, st->state - 0x61, &spC, lbl_801FF800);
                if (r != 0) {
                    st->state = r + 0xC0;
                }
            } else if (st->state >= 0x71 && st->state < 0x81) {
                r = mcStepSave(st, st->state - 0x71, &spC, lbl_801FF800);
                if (r != 0) {
                    st->state = r + 0xC0;
                }
            } else if (st->state >= 0x81 && st->state < 0x91) {
                r = mcStepFormat(st, st->state - 0x81, &spC);
                if (r != 0) {
                    if (r > 0) {
                        if (r == 1) {
                            st->state = 0xC1;
                        } else {
                            st->cnt = 0;
                            st->state = 0xC2;
                        }
                    } else {
                        st->state = 1;
                    }
                }
            } else if (st->state >= 0xC1 && st->state < 0xD1) {
                r = mcStepStartupError(st, st->state - 0xC1, &spC);
                if (r != 0) {
                    if (r == -1) {
                        st->state = 1;
                    } else {
                        st->state = 0x81;
                    }
                }
            }
            break;
        case 0xF0:
            if (mcIsUnmounted(0) == 0) {
                mcUnmount(0);
            }
            st->state = 0xF1;
        case 0xF1:
            if (lbl_801FF800 != NULL) {
                heapFree(lbl_801A8760, lbl_801FF800);
                lbl_801FF800 = NULL;
            }
            if (st != NULL) {
                heapFree(lbl_801A8760, st);
                st = NULL;
            }
            ((u32 *)lbl_801A8D78)[0x4DC] &= ~4;
            break;
        }
        frameDraw();
    }
    if (arg0 == 0) {
        frameLoopEnd();
        frameExit();
    }
    return 1;
}

s32 mcLoadTask(s32 *arg0, u32 arg1) {
    extern u32 lbl_801FED98;
    extern void *lbl_801FF800;
    extern char lbl_801A8760[];
    extern u32 lbl_801A8C34[];
    extern u8 lbl_801A8D78[];
    extern void *heapAlloc(void *, s32);
    extern void heapFree(void *, void *);
    extern void taskDelete(void *);
    extern void mcInit(s32);
    extern s32 mcIsAbsent(s32);
    extern s32 mcCheckRemoved(s32);
    extern s32 mcIsUnmounted(s32);
    extern s32 mcGetError(s32);
    extern u8 *mcGetStat(s32);
    extern void mcUnmount(s32);
    extern void mcReadStat(s32);
    extern s32 mcStepFormat(void *, s32, s32 *);
    extern s32 mcStepLoad(void *, s32, s32 *, void *);
    extern s32 mcStepLoadError(void *, s32, s32 *);
    extern s32 mcProbeFailed(s32);
    extern s32 mcMountMsg(s32);
    extern s32 mcCheckMsg(s32);
    extern s32 mcOpenMsg(s32, void *, s32);
    extern void mcDrawMessage(s32, s32, s32);
    extern void *memset(void *, int, u32);
    s32 *p = arg0 + 9;
    s32 r;
    u8 *q;

    if (arg1 != 0) {
        return 0;
    }
    switch (arg0[0]) {
    case 0:
        if (lbl_801FED98 & 2) {
            arg0[0] = 0xF1;
            break;
        }
        lbl_801FF800 = heapAlloc(lbl_801A8760, 0x2000);
        if (lbl_801FF800 == 0) {
            arg0[0] = 0xF1;
            break;
        }
        memset(lbl_801FF800, 0xFF, 0x2000);
        mcInit(1);
        lbl_801FED98 |= 3;
        lbl_801FED98 &= ~0x14;
        *(s16 *)(arg0 + 2) = 0;
        arg0[0]++;
        break;
    case 1:
        mcDrawMessage(0, 0x1B, 8);
        if (*(s16 *)(arg0 + 2) != 0) {
            mcDrawMessage(0, 2, 0);
        } else {
            mcDrawMessage(0, 3, 0);
        }
        if (lbl_801A8C34[10] & 0x40001) {
            *(s16 *)(arg0 + 2) = 1;
        } else if (lbl_801A8C34[10] & 0x80002) {
            *(s16 *)(arg0 + 2) = 0;
        } else if (lbl_801A8C34[10] & 0x100) {
            if (*(s16 *)(arg0 + 2) != 0) {
                *(s16 *)(arg0 + 2) = 0x1E;
                arg0[0]++;
            } else {
                arg0[0] = 0xF0;
            }
        } else if (lbl_801A8C34[10] & 0x200) {
            if (*(s16 *)(arg0 + 2) != 0) {
                *(s16 *)(arg0 + 2) = 0;
            } else {
                arg0[0] = 0xF0;
            }
        }
        break;
    case 2:
        if (--*(s16 *)(arg0 + 2) > 0) {
            mcDrawMessage(0, 0xE, 8);
            if (mcProbeFailed(0) != 0) {
                break;
            }
            *(s16 *)(arg0 + 2) = -1;
        }
        if (mcIsAbsent(0) != 0) {
            *(s16 *)(arg0 + 2) = 0;
            arg0[0] = 0xC1;
            break;
        }
        arg0[0]++;
    case 3:
        mcDrawMessage(0, 0xE, 8);
        r = mcMountMsg(0);
        *p = r;
        if (r != 0) {
            *(s16 *)(arg0 + 2) = 0x78;
            arg0[0] = 0xD0;
        } else {
            *(s16 *)(arg0 + 2) = 5;
            arg0[0]++;
        }
        break;
    case 4:
        if (--*(s16 *)(arg0 + 2) <= 0) {
            arg0[0]++;
            goto l5;
        }
        mcDrawMessage(0, 0xE, 8);
        break;
    case 5:
    l5:
        mcDrawMessage(0, 0xE, 8);
        if (mcCheckRemoved(0) != 0) {
            *(s16 *)(arg0 + 2) = 0;
            arg0[0] = 0xC1;
        } else {
            r = mcCheckMsg(0);
            *p = r;
            if (r != 0) {
                *(s16 *)(arg0 + 2) = 0x78;
                arg0[0] = 0xD0;
            } else {
                arg0[0]++;
            }
        }
        break;
    case 6:
        mcDrawMessage(0, 0xE, 8);
        if (mcCheckRemoved(0) != 0) {
            *(s16 *)(arg0 + 2) = 0;
            arg0[0] = 0xC1;
        } else {
            r = mcOpenMsg(0, &lbl_80197A98, 3);
            *p = r;
            if (r != 0) {
                if (*p == 0x23) {
                    *p = 0x3D;
                }
                *(s16 *)(arg0 + 2) = 0x78;
                arg0[0] = 0xD0;
            } else {
                arg0[0]++;
            }
        }
        break;
    case 7:
        mcDrawMessage(0, 0xE, 8);
        if (mcCheckRemoved(0) != 0) {
            *(s16 *)(arg0 + 2) = 0;
            arg0[0] = 0xC1;
        } else {
            mcReadStat(0);
            if (mcGetError(0) != 0) {
                *p = 0x1A;
                *(s16 *)(arg0 + 2) = 0x3C;
                arg0[0] = 0xD0;
            } else {
                q = mcGetStat(0);
                if (*(u32 *)(q + 0x38) + 0x10000 == 0xFFFF) {
                    *p = 0x3F;
                    *(s16 *)(arg0 + 2) = 0x78;
                    arg0[0] = 0xCE;
                } else {
                    *(s32 *)((u8 *)&lbl_801FED98 + 4) = *(s32 *)(q + 0x24);
                    arg0[0]++;
                }
            }
        }
        break;
    case 8:
        mcDrawMessage(0, 0xE, 8);
        if (mcCheckRemoved(0) != 0) {
            *(s16 *)(arg0 + 2) = 0;
            arg0[0] = 0xC1;
        } else {
            arg0[0] = 0x61;
        }
        break;
    default:
        if (arg0[0] >= 0x61 && arg0[0] < 0x71) {
            r = mcStepLoad(arg0, arg0[0] - 0x61, p, lbl_801FF800);
            if (r != 0) {
                arg0[0] = r + 0xC0;
            }
        } else if (arg0[0] >= 0x81 && arg0[0] < 0x91) {
            r = mcStepFormat(arg0, arg0[0] - 0x81, p);
            if (r != 0) {
                if (r > 0) {
                    if (r == 1) {
                        arg0[0] = 0xC1;
                    } else {
                        arg0[0] = 0xD0;
                    }
                } else {
                    arg0[0] = 1;
                }
            }
        } else if (arg0[0] >= 0xC1 && arg0[0] < 0xD1) {
            if (mcStepLoadError(arg0, arg0[0] - 0xC1, p) != 0) {
                arg0[0] = 1;
            }
        }
        break;
    case 0xF0:
        if (mcIsUnmounted(0) == 0) {
            mcUnmount(0);
        }
        *(u32 *)(lbl_801A8D78 + 0x1370) &= ~4;
        lbl_801FED98 &= ~3;
        lbl_801FED98 |= 4;
        if (lbl_801FF800 != 0) {
            heapFree(lbl_801A8760, lbl_801FF800);
            lbl_801FF800 = 0;
        }
        arg0[0] = 0xF1;
    case 0xF1:
        taskDelete(arg0);
        break;
    }
    return 0;
}

void mcStartLoad(s32 arg0) {
    s32 *p = taskCreate(0x13, mcLoadTask, 0x38);
    p[0] = 0;
    p[1] = arg0;
}

s32 mcRunSave(s32 arg0) {
    extern char lbl_801A8760[];
    extern u8 lbl_801A8D78[];
    extern struct { u32 a; s32 b; } lbl_801FED98;
    extern s32 *lbl_801FF800;
    extern void frameWait(void);
    extern void frameDraw(void);
    extern void heapFree(void *, void *);
    extern void *heapAlloc(void *, s32);
    extern void padUpdate(void);
    extern void fileUpdate(s32);
    extern void mcInit(s32);
    extern s32 mcIsAbsent(s32);
    extern s32 mcCheckRemoved(s32);
    extern s32 mcIsUnmounted(s32);
    extern s32 mcGetError(s32);
    extern u8 *mcGetStat(s32);
    extern void mcUnmount(s32);
    extern void mcReadStat(s32);
    extern s32 mcStepFormat(S800C16C0 *, u32, s32 *);
    extern s32 mcStepSave(SaveCtx *, s32, s32 *, u8 *);
    extern s32 mcStepSaveAll(SaveCtx *, s32, s32 *, u8 *);
    extern s32 mcStepCreate(s32 *, s32, s32 *, s32 *);
    extern s32 mcStepSaveError(S800C16C0 *, s32, s32 *);
    extern s32 mcProbeFailed(s32);
    extern s32 mcMountMsg(s32);
    extern s32 mcCheckMsg(s32);
    extern s32 mcOpenMsg(s32, void *, s32);
    extern void mcDrawMessage(s32, s32, s32);
    s32 spC;
    s32 *p;
    s32 *r24;
    s32 t32;
    s16 t16;

    if ((lbl_801FED98.a & 2) || (arg0 != 0 && *(s32 *)(lbl_801AA6A0 + 0x20) == 0)) {
        return 0;
    }
    lbl_801FF800 = heapAlloc(lbl_801A8760, 0x2000);
    if (lbl_801FF800 == NULL) {
        return 0;
    }
    p = heapAlloc(lbl_801A8760, 0x38);
    *p = 0;
    while (p != NULL) {
        ((u32 *)lbl_801A8D78)[0xF] = 0;
        frameWait();
        fileUpdate(0);
        padUpdate();
        switch (*p) {
        case 0:
            memset(lbl_801FF800, 0xFF, 0x2000);
            mcInit(1);
            if (arg0 != 0) {
                lbl_801FED98.a |= 0x10;
            } else {
                lbl_801FED98.a &= ~0x10;
            }
            r24 = p + 8;
            lbl_801FED98.a |= 2;
            lbl_801FED98.a &= ~4;
            p[1] = arg0;
            *(s16 *)&p[2] = 0x1E;
            *p += 1;
            break;
        case 1:
            t16 = *(s16 *)&p[2] - 1;
            *(s16 *)&p[2] = t16;
            if (t16 > 0) {
                mcDrawMessage(0, 0xE, 8);
                if (mcProbeFailed(0) != 0) break;
                *(s16 *)&p[2] = -1;
            }
            if (mcIsAbsent(0) != 0) {
                *(s16 *)&p[2] = 0;
                *p = 0xC1;
                break;
            }
            *p += 1;
        case 2:
            mcDrawMessage(0, 0xE, 8);
            t32 = mcMountMsg(0);
            spC = t32;
            if (t32 != 0) {
                *(s16 *)&p[2] = 0;
                *p = 0xC2;
            } else {
                if (p[1] != 0) *(s16 *)&p[2] = 1; else *(s16 *)&p[2] = 5;
                *p += 1;
            }
            break;
        case 3:
            t16 = *(s16 *)&p[2] - 1;
            *(s16 *)&p[2] = t16;
            if (t16 <= 0) {
                *p += 1;
                goto lab4;
            }
            mcDrawMessage(0, 0xE, 8);
            break;
        case 4:
        lab4:
            mcDrawMessage(0, 0xE, 8);
            if (mcCheckRemoved(0) != 0) {
                *(s16 *)&p[2] = 0;
                *p = 0xC1;
            } else {
                t32 = mcCheckMsg(0);
                spC = t32;
                if (t32 != 0) {
                    *(s16 *)&p[2] = 0;
                    *p = 0xC2;
                } else {
                    *p += 1;
                }
            }
            break;
        case 5:
            mcDrawMessage(0, 0xE, 8);
            if (mcCheckRemoved(0) != 0) {
                *(s16 *)&p[2] = 0;
                *p = 0xC1;
            } else {
                t32 = mcOpenMsg(0, &lbl_80197A98, 3);
                spC = t32;
                if (t32 != 0) {
                    if (spC == 0x23) {
                        *p = 0x51;
                    } else {
                        *(s16 *)&p[2] = 0;
                        *p = 0xC2;
                    }
                } else {
                    *p += 1;
                }
            }
            break;
        case 6:
            mcDrawMessage(0, 0xE, 8);
            if (mcCheckRemoved(0) != 0) {
                *(s16 *)&p[2] = 0;
                *p = 0xC1;
            } else {
                u8 *t;
                mcReadStat(0);
                if (mcGetError(0) != 0) {
                    spC = 0x1F;
                    *(s16 *)&p[2] = 0x3C;
                    *p = 0xD0;
                } else {
                    t = mcGetStat(0);
                    if ((u32)(*(s32 *)(t + 0x38) + 0x10000) == 0xFFFF) {
                        *r24 = 1;
                    } else {
                        *r24 = 0;
                    }
                    if ((u32)lbl_801FED98.b != *(u32 *)(t + 0x24)) {
                        *p = 9;
                    } else {
                        *p += 1;
                    }
                    *(s16 *)&p[2] = 0;
                }
            }
            break;
        case 7:
            if (p[1] == 0 || (p[1] != 0 && !(lbl_801FED98.a & 8))) {
                mcDrawMessage(0, 0x21, 8);
                if (mcCheckRemoved(0) != 0) {
                    *(s16 *)&p[2] = 0;
                    *p = 0xC1;
                } else {
                    if (*(s16 *)&p[2] != 0) mcDrawMessage(0, 2, 0); else mcDrawMessage(0, 3, 0);
                    if (lbl_801A8C34[10] & 0x40001) {
                        *(s16 *)&p[2] = 1;
                    } else if (lbl_801A8C34[10] & 0x80002) {
                        *(s16 *)&p[2] = 0;
                    } else if (lbl_801A8C34[10] & 0x100) {
                        if (*(s16 *)&p[2] != 0) *p = 0x11; else *p = 0xF0;
                    } else if (lbl_801A8C34[10] & 0x200) {
                        if (*(s16 *)&p[2] != 0) *(s16 *)&p[2] = 0; else *p = 0xF0;
                    }
                }
            } else {
                *p = 0x11;
            }
            break;
        case 9:
            mcDrawMessage(0, 0x22, 8);
            if (mcCheckRemoved(0) != 0) {
                *(s16 *)&p[2] = 0;
                *p = 0xC1;
            } else {
                mcDrawMessage(0, 0x21, 0);
                if (*(s16 *)&p[2] != 0) mcDrawMessage(0, 2, 0); else mcDrawMessage(0, 3, 0);
                if (lbl_801A8C34[10] & 0x40001) {
                    *(s16 *)&p[2] = 1;
                } else if (lbl_801A8C34[10] & 0x80002) {
                    *(s16 *)&p[2] = 0;
                } else if (lbl_801A8C34[10] & 0x100) {
                    if (*(s16 *)&p[2] != 0) {
                        *p = 0x11;
                    } else {
                        spC = 0x40;
                        *(s16 *)&p[2] = 0xF0;
                        *p = 0xD0;
                    }
                } else if (lbl_801A8C34[10] & 0x200) {
                    if (*(s16 *)&p[2] != 0) {
                        *(s16 *)&p[2] = 0;
                    } else {
                        spC = 0x40;
                        *(s16 *)&p[2] = 0xF0;
                        *p = 0xD0;
                    }
                }
            }
            break;
        case 0x11:
            mcDrawMessage(0, 0xE, 8);
            if (mcCheckRemoved(0) != 0) {
                *(s16 *)&p[2] = 0;
                *p = 0xC1;
            } else {
                *p = 0x71;
            }
            break;
        default:
            if (*p >= 0x51 && *p < 0x61) {
                t32 = mcStepCreate(p, *p - 0x51, &spC, lbl_801FF800);
                if (t32 != 0) {
                    if (t32 < 0) {
                        if (t32 == -1) *p = 1; else *p = 0xF0;
                    } else {
                        *p = 0xC1;
                        if (t32 == 2) {
                            *(s16 *)&p[2] = 0xF0;
                            *p += 0xF;
                        }
                    }
                }
            } else if (*p >= 0x71 && *p < 0x81) {
                if (*r24 != 0 || p[1] == 0) {
                    t32 = mcStepSaveAll((SaveCtx *)p, *p - 0x71, &spC, (u8 *)lbl_801FF800);
                    if (t32 != 0) *p = t32 + 0xC0;
                } else {
                    t32 = mcStepSave((SaveCtx *)p, *p - 0x71, &spC, (u8 *)lbl_801FF800);
                    if (t32 != 0) *p = t32 + 0xC0;
                }
            } else if (*p >= 0x81 && *p < 0x91) {
                t32 = mcStepFormat((S800C16C0 *)p, *p - 0x81, &spC);
                if (t32 != 0) {
                    if (t32 > 0) {
                        if (t32 == 1) *p = 0xC1; else *p = 0xD0;
                    } else {
                        *p = 1;
                    }
                }
            } else if (*p >= 0xC1 && *p < 0xD1) {
                t32 = mcStepSaveError((S800C16C0 *)p, *p - 0xC1, &spC);
                if (t32 != 0) {
                    if (t32 == -1) *p = 1; else *p = 0x81;
                }
            }
            break;
        case 0xF0:
            if (mcIsUnmounted(0) == 0) mcUnmount(0);
            ((u32 *)lbl_801A8D78)[0x4DC] &= ~4;
            lbl_801FED98.a &= ~2;
            lbl_801FED98.a |= 4;
            if (lbl_801FF800 != NULL) {
                heapFree(lbl_801A8760, lbl_801FF800);
                lbl_801FF800 = NULL;
            }
            *p = 0xF1;
        case 0xF1:
            if (p != NULL) {
                heapFree(lbl_801A8760, p);
                p = NULL;
            }
            break;
        }
        frameDraw();
    }
    return 1;
}

s32 mcSaveTask(void *p, u32 arg1) {
    struct S { s32 state; s32 unk4; s16 unk8; u8 pad[0xE]; s32 unk18; u8 pad2[4]; s32 unk20; s32 unk24; };
    struct Q { u8 pad[0x24]; u32 u24; u8 pad2[0x10]; u32 u38; };
    extern void heapFree(void *, void *);
    extern void *heapAlloc(void *, s32);
    extern void taskDelete(void *);
    extern void mcInit(s32);
    extern s32 mcIsAbsent(s32);
    extern s32 mcCheckRemoved(s32);
    extern s32 mcIsUnmounted(s32);
    extern s32 mcGetError(s32);
    extern struct Q *mcGetStat(s32);
    extern void mcUnmount(s32);
    extern void mcReadStat(s32);
    extern s32 mcStepFormat(void *, s32, s32);
    extern s32 mcStepSave(void *, s32, s32, void *);
    extern s32 mcStepSaveAll(void *, s32, s32, void *);
    extern s32 mcStepCreate(void *, s32, s32, void *);
    extern s32 mcStepSaveError(void *, s32, s32);
    extern s32 mcProbeFailed(s32);
    extern s32 mcMountMsg(s32);
    extern s32 mcCheckMsg(s32);
    extern s32 mcOpenMsg(s32, void *, s32);
    extern void mcDrawMessage(s32, s32, s32);
    extern char lbl_801A8760[];
    extern u32 lbl_801A8C34[];
    extern u8 lbl_801A8D78[];
    extern u8 lbl_801AA6A0[];
    extern struct { u32 a; s32 b; } lbl_801FED98;
    extern void *lbl_801FF800;
    s32 *r31;
    struct S *arg0;
    s32 *r29;
    s32 r;
    s32 st;
    s16 t;
    arg0 = p;
    r31 = &arg0->unk24;
    r29 = &arg0->unk20;
    if (arg1 != 0) return 0;
    st = arg0->state;
    switch (st) {
    case 0:
        if ((lbl_801FED98.a & 2) || (arg0->unk4 != 0 && *(s32 *)(lbl_801AA6A0 + 0x20) == 0)) {
            arg0->state = 0xF1;
        } else {
            lbl_801FF800 = heapAlloc(lbl_801A8760, 0x2000);
            if (lbl_801FF800 == NULL) {
                arg0->state = 0xF1;
            } else {
                memset(lbl_801FF800, 0xFF, 0x2000);
                mcInit(1);
                if (arg0->unk4 != 0) lbl_801FED98.a |= 0x10;
                else lbl_801FED98.a &= ~0x10;
                lbl_801FED98.a |= 3;
                lbl_801FED98.a &= ~4;
                arg0->unk18 = 0;
                arg0->unk8 = 0x1E;
                arg0->state++;
            }
        }
        break;
    case 1:
        t = arg0->unk8 - 1;
        arg0->unk8 = t;
        if (t > 0) {
            mcDrawMessage(0, 0xE, 8);
            if (mcProbeFailed(0) == 0) arg0->unk8 = -1;
            else break;
        }
        if (mcIsAbsent(0) != 0) {
            arg0->unk8 = 0;
            arg0->state = 0xC1;
            break;
        }
        arg0->state++;
    case 2:
        mcDrawMessage(0, 0xE, 8);
        r = mcMountMsg(0);
        *r31 = r;
        if (r != 0) {
            arg0->unk8 = 0;
            arg0->state = 0xC2;
        } else {
            if (arg0->unk4 != 0) arg0->unk8 = 1;
            else arg0->unk8 = 5;
            arg0->state++;
        }
        break;
    case 3:
        t = arg0->unk8 - 1;
        arg0->unk8 = t;
        if (t <= 0) {
            arg0->state++;
            goto c4;
        } else {
            mcDrawMessage(0, 0xE, 8);
        }
        break;
    case 4:
c4:
        mcDrawMessage(0, 0xE, 8);
        if (mcCheckRemoved(0) != 0) {
            arg0->unk8 = 0;
            arg0->state = 0xC1;
        } else {
            r = mcCheckMsg(0);
            *r31 = r;
            if (r != 0) {
                arg0->unk8 = 0;
                arg0->state = 0xC2;
            } else {
                arg0->state++;
            }
        }
        break;
    case 5:
        mcDrawMessage(0, 0xE, 8);
        if (mcCheckRemoved(0) != 0) {
            arg0->unk8 = 0;
            arg0->state = 0xC1;
        } else {
            r = mcOpenMsg(0, (void *)&lbl_80197A98, 3);
            *r31 = r;
            if (r != 0) {
                if (*r31 == 0x23) {
                    arg0->state = 0x51;
                } else {
                    arg0->unk8 = 0;
                    arg0->state = 0xC2;
                }
            } else {
                arg0->state++;
            }
        }
        break;
    case 6:
        mcDrawMessage(0, 0xE, 8);
        if (mcCheckRemoved(0) != 0) {
            arg0->unk8 = 0;
            arg0->state = 0xC1;
        } else {
            mcReadStat(0);
            if (mcGetError(0) != 0) {
                *r31 = 0x1F;
                arg0->unk8 = 0x3C;
                arg0->state = 0xD0;
            } else {
                struct Q *q = mcGetStat(0);
                if (q->u38 == 0xFFFFFFFF) *r29 = 1;
                else *r29 = 0;
                if (lbl_801FED98.b != q->u24) arg0->state = 9;
                else arg0->state++;
                arg0->unk8 = 0;
            }
        }
        break;
    case 7:
        if (arg0->unk4 == 0 || (arg0->unk4 != 0 && !(lbl_801FED98.a & 8))) {
            mcDrawMessage(0, 0x21, 8);
            if (mcCheckRemoved(0) != 0) {
                arg0->unk8 = 0;
                arg0->state = 0xC1;
            } else {
                if (arg0->unk8 != 0) mcDrawMessage(0, 2, 0);
                else mcDrawMessage(0, 3, 0);
                if (lbl_801A8C34[10] & 0x40001) {
                    arg0->unk8 = 1;
                } else if (lbl_801A8C34[10] & 0x80002) {
                    arg0->unk8 = 0;
                } else if (lbl_801A8C34[10] & 0x100) {
                    if (arg0->unk8 != 0) arg0->state = 0x11;
                    else arg0->state = 0xF0;
                } else if (lbl_801A8C34[10] & 0x200) {
                    if (arg0->unk8 != 0) arg0->unk8 = 0;
                    else arg0->state = 0xF0;
                }
            }
        } else {
            arg0->state = 0x11;
        }
        break;
    case 9:
        mcDrawMessage(0, 0x22, 8);
        if (mcCheckRemoved(0) != 0) {
            arg0->unk8 = 0;
            arg0->state = 0xC1;
        } else {
            mcDrawMessage(0, 0x21, 0);
            if (arg0->unk8 != 0) mcDrawMessage(0, 2, 0);
            else mcDrawMessage(0, 3, 0);
            if (lbl_801A8C34[10] & 0x40001) {
                arg0->unk8 = 1;
            } else if (lbl_801A8C34[10] & 0x80002) {
                arg0->unk8 = 0;
            } else if (lbl_801A8C34[10] & 0x100) {
                if (arg0->unk8 != 0) {
                    arg0->state = 0x11;
                } else {
                    *r31 = 0x40;
                    arg0->unk8 = 0xF0;
                    arg0->state = 0xD0;
                }
            } else if (lbl_801A8C34[10] & 0x200) {
                if (arg0->unk8 != 0) {
                    arg0->unk8 = 0;
                } else {
                    *r31 = 0x40;
                    arg0->unk8 = 0xF0;
                    arg0->state = 0xD0;
                }
            }
        }
        break;
    case 0x11:
        mcDrawMessage(0, 0xE, 8);
        if (mcCheckRemoved(0) != 0) {
            arg0->unk8 = 0;
            arg0->state = 0xC1;
        } else {
            arg0->state = 0x71;
        }
        break;
    default:
        if (arg0->state >= 0x51 && arg0->state < 0x61) {
            r = mcStepCreate(arg0, st - 0x51, (s32)r31, lbl_801FF800);
            if (r != 0) {
                if (r < 0) {
                    if (r == -1) arg0->state = 1;
                    else arg0->state = 0xF0;
                } else {
                    arg0->state = 0xC1;
                    if (r == 2) {
                        arg0->unk8 = 0xF0;
                        arg0->state += 0xF;
                    }
                }
            }
        } else if (arg0->state >= 0x71 && arg0->state < 0x81) {
            if (*r29 != 0 || arg0->unk4 == 0) {
                r = mcStepSaveAll(arg0, st - 0x71, (s32)r31, lbl_801FF800);
                if (r != 0) arg0->state = r + 0xC0;
            } else {
                r = mcStepSave(arg0, st - 0x71, (s32)r31, lbl_801FF800);
                if (r != 0) arg0->state = r + 0xC0;
            }
        } else if (arg0->state >= 0x81 && arg0->state < 0x91) {
            r = mcStepFormat(arg0, st - 0x81, (s32)r31);
            if (r != 0) {
                if (r > 0) {
                    if (r == 1) arg0->state = 0xC1;
                    else arg0->state = 0xD0;
                } else {
                    arg0->state = 1;
                }
            }
        } else if (arg0->state >= 0xC1 && arg0->state < 0xD1) {
            r = mcStepSaveError(arg0, st - 0xC1, (s32)r31);
            if (r != 0) {
                if (r == -1) arg0->state = 1;
                else arg0->state = 0x81;
            }
        }
        break;
    case 0xF0:
        if (mcIsUnmounted(0) == 0) mcUnmount(0);
        *(u32 *)(lbl_801A8D78 + 0x1370) &= ~4;
        lbl_801FED98.a &= ~3;
        lbl_801FED98.a |= 4;
        if (lbl_801FF800 != NULL) {
            heapFree(lbl_801A8760, lbl_801FF800);
            lbl_801FF800 = NULL;
        }
        arg0->state = 0xF1;
    case 0xF1:
        taskDelete(arg0);
        break;
    }
    return 0;
}

extern s32 mcSaveTask(void *, u32);
void mcStartSave(s32 arg0) {
    s32 *p = taskCreate(0x13, mcSaveTask, 0x38);
    p[0] = 0;
    p[1] = arg0;
}

extern s32 mcCheckRemoved(s32);
extern s32 mcFormatMsg(s32);
extern void mcDrawMessage(s32, s32, s32);

#pragma push
#pragma inline_depth(0)
s32 mcStepFormat(S800C16C0 *s, u32 cmd, s32 *p) {
    s16 t;
    s32 r;
    s32 v;
    switch (cmd) {
    case 0:
        if (mcCheckRemoved(0)) {
            s->f8 = 0;
            return 1;
        }
        s->f8 = 30;
        mcDrawMessage(0, 0x28, 8);
        mcDrawMessage(0, 0x15, 0);
        s->f0++;
        break;
    case 1:
        t = s->f8 - 1;
        s->f8 = t;
        if (t <= 0) {
            s->f0++;
        } else {
            mcDrawMessage(0, 0x28, 8);
            mcDrawMessage(0, 0x15, 0);
            break;
        }
        /* fallthrough */
    case 2:
        if (mcCheckRemoved(0)) {
            s->f8 = 0;
            return 1;
        }
        mcDrawMessage(0, 0x28, 8);
        mcDrawMessage(0, 0x15, 0);
        r = mcFormatMsg(0);
        *p = r;
        if (r) {
            s->f0 += 10;
        } else {
            mcUnmount(0);
            s->f0 += 6;
        }
        s->f8 = 0x78;
        break;
    case 8:
        if (mcCheckRemoved(0)) {
            s->f8 = 0;
            return 1;
        }
        mcDrawMessage(0, 0x2a, 8);
        v = s->f8;
        if (v != 0) {
            t = v - 1;
            s->f8 = t;
            if (t > 0) {
                break;
            }
        }
        s->f8 = 30;
        return -1;
    case 12:
        if (mcCheckRemoved(0)) {
            s->f8 = 0;
            return 1;
        }
        if (*p == 0x46) {
            return 2;
        }
        mcDrawMessage(0, *p, 8);
        v = s->f8;
        if (v != 0) {
            t = v - 1;
            s->f8 = t;
            if (t > 0) {
                break;
            }
        }
        s->f8 = 30;
        return -1;
    }
    return 0;
}
#pragma pop

extern s32 lbl_801FF808;
extern u32 lbl_801FED98;
extern s32 mcGetError(s32);
extern s32 mcGetSectorSize(s32);
extern s32 mcClose(s32);
extern s32 mcReadStart(s32, s32, s32, s32);
extern s32 mcReadPoll(s32, s32, s32, s32);
extern s32 mcChecksum(u8 *, u32);
extern void saveDataApply(void *);

#pragma push
#pragma inline_depth(0)
s32 mcStepLoad(SaveCtx *arg0, s32 arg1, s32 *arg2, u8 *arg3) {
    u32 a, b;
    s32 r;
    switch (arg1) {
    case 0:
        *(u32 *)(lbl_801A8D78 + 0x1370) |= 4;
        lbl_801FF808 = heapAlloc(lbl_801A8760, mcGetSectorSize(0));
        if ((u32)lbl_801FF808 != 0) {
            memset((void *)lbl_801FF808, 0, mcGetSectorSize(0));
            arg0->timer = 0x1E;
            arg0->state++;
        } else {
            mcClose(0);
            mcUnmount(0);
            *arg2 = 0x42;
            arg0->timer = 0x78;
            return 0x10;
        }
    case 1:
        if (--arg0->timer <= 0) {
            arg0->state++;
            goto c2;
        }
        mcDrawMessage(0, 0x17, 8);
        mcDrawMessage(0, 0x15, 0);
        break;
    case 2:
c2:
        if (mcCheckRemoved(0) != 0) {
            heapFree(lbl_801A8760, lbl_801FF808);
            arg0->timer = 0;
            return 1;
        }
        mcDrawMessage(0, 0x17, 8);
        mcDrawMessage(0, 0x15, 0);
        *arg2 = mcReadStart(0, lbl_801FF808, 1, 2);
        if (mcGetError(0) != 0) {
            heapFree(lbl_801A8760, lbl_801FF808);
            mcClose(0);
            mcUnmount(0);
            arg0->timer = 0x78;
            return 0x10;
        }
        arg0->count = 0x258;
        arg0->state++;
    case 3:
        if (mcCheckRemoved(0) != 0) {
            heapFree(lbl_801A8760, lbl_801FF808);
            arg0->timer = 0;
            return 1;
        }
        mcDrawMessage(0, 0x17, 8);
        mcDrawMessage(0, 0x15, 0);
        r = mcReadPoll(0, lbl_801FF808, 1, 2);
        *arg2 = r;
        if (r != 0) {
            if (*arg2 == 0x16) {
                if (--arg0->count > 0) break;
                heapFree(lbl_801A8760, lbl_801FF808);
                mcClose(0);
                mcUnmount(0);
                arg0->timer = 0x78;
                return 0x10;
            }
            heapFree(lbl_801A8760, lbl_801FF808);
            mcClose(0);
            mcUnmount(0);
            arg0->timer = 0x78;
            return 0x10;
        }
        memcpy(arg3, (void *)lbl_801FF808, mcGetSectorSize(0));
        DCStoreRange(arg3, mcGetSectorSize(0));
        b = mcChecksum(arg3, mcGetSectorSize(0) - 4);
        a = *(u32 *)(arg3 + 0x1FFC);
        heapFree(lbl_801A8760, lbl_801FF808);
        if (b != a) {
            *arg2 = 0x3F;
            arg0->timer = 0x78;
            return 0xE;
        }
        mcClose(0);
        mcUnmount(0);
        saveDataApply(arg3);
        lbl_801FED98 &= ~8;
        arg0->timer = 0x3C;
        arg0->state += 5;
        break;
    case 8:
        mcDrawMessage(0, 0x19, 8);
        if (arg0->timer == 0 || --arg0->timer <= 0) {
            arg0->state = 0xF0;
        }
        break;
    }
    return 0;
}
#pragma pop

extern s32 lbl_801FF80C;
extern s32 mcWriteStart(s32, s32, s32, s32);
extern s32 mcWritePoll(s32, s32, s32, s32);

#pragma push
#pragma inline_depth(0)
s32 mcStepSave(SaveCtx *arg0, s32 arg1, s32 *arg2, u8 *arg3) {
    s32 r;
    switch (arg1) {
    case 0:
        *(u32 *)(lbl_801A8D78 + 0x1370) |= 4;
        lbl_801FF80C = heapAlloc(lbl_801A8760, mcGetSectorSize(0));
        if ((u32)lbl_801FF80C != 0) {
            memset((void *)lbl_801FF80C, 0, mcGetSectorSize(0));
            saveDataCollect();
            memcpy(arg3, lbl_801AA6A0, 0x954);
            DCStoreRange(arg3, 0x954);
            memcpy((void *)lbl_801FF80C, arg3, mcGetSectorSize(0));
            *(s32 *)(lbl_801FF80C + 0x1FFC) = mcChecksum((u8 *)lbl_801FF80C, mcGetSectorSize(0) - 4);
            DCStoreRange((void *)lbl_801FF80C, mcGetSectorSize(0));
            if (lbl_801FED98 & 0x10) {
                arg0->timer = 0xA;
            } else {
                arg0->timer = 0x1E;
            }
            arg0->state++;
        } else {
            mcClose(0);
            mcUnmount(0);
            *arg2 = 0x42;
            arg0->timer = 0x78;
            return 0x10;
        }
    case 1:
        if (--arg0->timer <= 0) {
            arg0->state++;
            goto c2;
        }
        mcDrawMessage(0, 0x1C, 8);
        mcDrawMessage(0, 0x15, 0);
        break;
    case 2:
c2:
        if (mcCheckRemoved(0) != 0) {
            heapFree(lbl_801A8760, lbl_801FF80C);
            arg0->timer = 0;
            return 1;
        }
        mcDrawMessage(0, 0x1C, 8);
        mcDrawMessage(0, 0x15, 0);
        *arg2 = mcWriteStart(0, lbl_801FF80C, 1, 2);
        if (mcGetError(0) != 0) {
            heapFree(lbl_801A8760, lbl_801FF80C);
            mcClose(0);
            mcUnmount(0);
            arg0->timer = 0x78;
            return 0x10;
        }
        arg0->count = 0x258;
        arg0->state++;
    case 3:
        if (mcCheckRemoved(0) != 0) {
            heapFree(lbl_801A8760, lbl_801FF80C);
            arg0->timer = 0;
            return 1;
        }
        mcDrawMessage(0, 0x1C, 8);
        mcDrawMessage(0, 0x15, 0);
        r = mcWritePoll(0, lbl_801FF80C, 1, 2);
        *arg2 = r;
        if (r != 0) {
            if (*arg2 == 0x16) {
                if (--arg0->count > 0) break;
                heapFree(lbl_801A8760, lbl_801FF80C);
                mcClose(0);
                mcUnmount(0);
                arg0->timer = 0x78;
                return 0x10;
            }
            heapFree(lbl_801A8760, lbl_801FF80C);
            mcClose(0);
            mcUnmount(0);
            arg0->timer = 0x78;
            return 0x10;
        }
        heapFree(lbl_801A8760, lbl_801FF80C);
        mcReadStat(0);
        *(s32 *)((u8 *)&lbl_801FED98 + 4) = *(s32 *)((u8 *)mcGetStat(0) + 0x24);
        mcClose(0);
        mcUnmount(0);
        if (lbl_801FED98 & 0x10) {
            arg0->timer = 0xA;
        } else {
            arg0->timer = 0x3C;
        }
        saveDataClearDirty(0);
        arg0->state += 5;
        break;
    case 8:
        mcDrawMessage(0, 0x1E, 8);
        if (arg0->timer == 0 || --arg0->timer <= 0) {
            arg0->state = 0xF0;
        }
        break;
    }
    return 0;
}
#pragma pop

#pragma push
#pragma auto_inline off
s32 mcStepSaveAll(SaveCtx *arg0, s32 arg1, s32 *arg2, u8 *arg3) {
    extern s32 lbl_801FF810;
    s32 r;
    switch (arg1) {
    case 0:
        *(u32 *)(lbl_801A8D78 + 0x1370) |= 4;
        mcDrawMessage(0, 0x1C, 8);
        mcDrawMessage(0, 0x15, 0);
        if (mcCheckRemoved(0) != 0) {
            arg0->timer = 0;
            return 1;
        }
        lbl_801FF810 = heapAlloc(lbl_801A8760, mcGetSectorSize(0) * 3);
        if ((u32)lbl_801FF810 != 0) {
            memset((void *)lbl_801FF810, 0, mcGetSectorSize(0) * 3);
            if (*(s32 *)(lbl_801A8D78 + 0x1364) == 0) {
                r = mcLoadIcons((u8 *)&cardHeaderExtreme);
                *arg2 = mcBuildHeader(0, &cardHeaderExtreme, r, lbl_801FF810, mcGetSectorSize(0) * 2);
                releaseCardTextures();
            } else {
                r = mcLoadIcons((u8 *)&cardHeaderPrimalFury);
                *arg2 = mcBuildHeader(0, &cardHeaderPrimalFury, r, lbl_801FF810, mcGetSectorSize(0) * 2);
                releaseCardTextures();
            }
            if (*arg2 != 0) {
                heapFree(lbl_801A8760, lbl_801FF810);
                mcClose(0);
                mcUnmount(0);
                *arg2 = 0x42;
                arg0->timer = 0x78;
                return 0x10;
            }
            arg0->state++;
        } else {
            mcClose(0);
            mcUnmount(0);
            *arg2 = 0x42;
            arg0->timer = 0x78;
            return 0x10;
        }
        break;
    case 1:
        mcDrawMessage(0, 0x1C, 8);
        mcDrawMessage(0, 0x15, 0);
        if (mcCheckRemoved(0) != 0) {
            heapFree(lbl_801A8760, lbl_801FF810);
            arg0->timer = 0;
            return 1;
        }
        r = lbl_801FF810 + mcGetSectorSize(0) * 2;
        memset((void *)r, 0, mcGetSectorSize(0));
        saveDataCollect();
        memcpy(arg3, lbl_801AA6A0, 0x954);
        DCStoreRange(arg3, 0x954);
        memcpy((void *)r, arg3, mcGetSectorSize(0));
        *(s32 *)(r + 0x1FFC) = mcChecksum((u8 *)r, mcGetSectorSize(0) - 4);
        DCStoreRange((void *)r, mcGetSectorSize(0));
        *arg2 = mcWriteStart(0, lbl_801FF810, 3, 0);
        if (mcGetError(0) != 0) {
            heapFree(lbl_801A8760, lbl_801FF810);
            mcClose(0);
            mcUnmount(0);
            arg0->timer = 0x78;
            return 0x10;
        }
        arg0->count = 0x258;
        arg0->state++;
        break;
    case 2:
        if (mcCheckRemoved(0) != 0) {
            heapFree(lbl_801A8760, lbl_801FF810);
            arg0->timer = 0;
            return 1;
        }
        mcDrawMessage(0, 0x1C, 8);
        mcDrawMessage(0, 0x15, 0);
        r = mcWritePoll(0, lbl_801FF810, 3, 0);
        *arg2 = r;
        if (r != 0) {
            if (*arg2 == 0x16) {
                if (--arg0->count > 0) break;
                heapFree(lbl_801A8760, lbl_801FF810);
                mcClose(0);
                mcUnmount(0);
                arg0->timer = 0x78;
                return 0x10;
            }
            heapFree(lbl_801A8760, lbl_801FF810);
            mcClose(0);
            mcUnmount(0);
            arg0->timer = 0x78;
            return 0x10;
        }
        heapFree(lbl_801A8760, lbl_801FF810);
        arg0->state++;
        break;
    case 3:
        if (*(s32 *)((u8 *)arg0 + 0x20) != 0) {
            mcDrawMessage(0, 0x1C, 8);
            mcDrawMessage(0, 0x15, 0);
            if (mcCheckRemoved(0) != 0) {
                arg0->timer = 0;
                return 1;
            }
            mcWriteStat(0);
            if (mcGetError(0) != 0) {
                mcClose(0);
                mcUnmount(0);
                *arg2 = 0x42;
                arg0->timer = 0x78;
                return 0x10;
            }
            mcReadStat(0);
            *(s32 *)((u8 *)&lbl_801FED98 + 4) = *(s32 *)((u8 *)mcGetStat(0) + 0x24);
            mcClose(0);
            mcUnmount(0);
            saveDataClearDirty(0);
            arg0->timer = 0x3C;
            arg0->state += 5;
            break;
        }
        mcReadStat(0);
        *(s32 *)((u8 *)&lbl_801FED98 + 4) = *(s32 *)((u8 *)mcGetStat(0) + 0x24);
        mcClose(0);
        mcUnmount(0);
        saveDataClearDirty(0);
        arg0->timer = 0x3C;
        arg0->state += 5;
    case 8:
        mcDrawMessage(0, 0x1E, 8);
        if (arg0->timer == 0 || --arg0->timer <= 0) {
            arg0->state = 0xF0;
        }
        break;
    }
    return 0;
}
#pragma pop

#pragma push
#pragma auto_inline off
s32 mcStepCreate(SaveCtx *arg0, s32 arg1, s32 *arg2, u8 *arg3) {
    extern s32 lbl_801FF814;
    extern s32 mcCreateMsg();
    extern u32 mcGetEncoding(s32);
    extern void mcDelete(s32, void *);
    s32 r;
    u32 btn;
    switch (arg1) {
    case 0:
        *(u32 *)(lbl_801A8D78 + 0x1370) |= 4;
        mcDrawMessage(0, 0xE, 8);
        if (mcCheckRemoved(0) != 0) {
            arg0->timer = 0;
            return 1;
        }
        mcCheckFree(0, 3);
        switch (mcGetError(0)) {
        case 0:
            arg0->state++;
            break;
        case 1:
        default:
            mcUnmount(0);
            *arg2 = 0x42;
            arg0->state += 0xC;
            break;
        case 0x11:
            mcUnmount(0);
            *arg2 = 0x38;
            arg0->state += 0xC;
            break;
        case 0x12:
            mcUnmount(0);
            *arg2 = 0x3A;
            arg0->state += 0xC;
            break;
        }
        arg0->timer = 0;
        break;
    case 1:
        if (mcCheckRemoved(0) != 0) {
            arg0->timer = 0;
            return 1;
        }
        mcDrawMessage(0, 0x24, 8);
        if (arg0->timer != 0) {
            mcDrawMessage(0, 2, 0);
        } else {
            mcDrawMessage(0, 3, 0);
        }
        btn = lbl_801A8C34[10];
        if (btn & 0x40001) {
            arg0->timer = 1;
        } else if (btn & 0x80002) {
            arg0->timer = 0;
        } else if (btn & 0x100) {
            if (arg0->timer != 0) {
                arg0->state++;
            } else {
                mcUnmount(0);
                arg0->state = 0xF0;
            }
        } else if (btn & 0x200) {
            if (arg0->timer != 0) {
                arg0->timer = 0;
            } else {
                mcUnmount(0);
                arg0->state = 0xF0;
            }
        }
        break;
    case 2:
        if (mcCheckRemoved(0) != 0) {
            arg0->timer = 0;
            return 1;
        }
        arg0->timer = 0x1E;
        mcDrawMessage(0, 0x23, 8);
        mcDrawMessage(0, 0x15, 0);
        arg0->state++;
        break;
    case 3:
        if (--arg0->timer <= 0) {
            arg0->state++;
        } else {
            mcDrawMessage(0, 0x23, 8);
            mcDrawMessage(0, 0x15, 0);
            break;
        }
        /* fallthrough */
    case 4:
        mcDrawMessage(0, 0x23, 8);
        mcDrawMessage(0, 0x15, 0);
        if (mcCheckRemoved(0) != 0) {
            arg0->timer = 0;
            return 1;
        }
        r = mcCreateMsg(0, cardFileName, 3);
        *arg2 = r;
        if (r != 0) {
            mcUnmount(0);
            arg0->timer = 0;
            arg0->state += 8;
        } else {
            arg0->state++;
        }
        break;
    case 5:
        mcDrawMessage(0, 0x23, 8);
        mcDrawMessage(0, 0x15, 0);
        if (mcCheckRemoved(0) != 0) {
            arg0->timer = 0;
            return 1;
        }
        mcReadStat(0);
        if (mcGetError(0) != 0) {
            arg0->state += 8;
        } else {
            arg0->state++;
        }
        break;
    case 6:
        mcDrawMessage(0, 0x23, 8);
        mcDrawMessage(0, 0x15, 0);
        if (mcCheckRemoved(0) != 0) {
            arg0->timer = 0;
            return 1;
        }
        lbl_801FF814 = heapAlloc(lbl_801A8760, mcGetSectorSize(0) * 3);
        if ((u32)lbl_801FF814 != 0) {
            memset((void *)lbl_801FF814, 0, mcGetSectorSize(0) * 3);
            if (mcGetEncoding(0) == 1) {
                r = mcLoadIcons((u8 *)&cardHeaderExtreme);
                *arg2 = mcBuildHeader(0, &cardHeaderExtreme, r, lbl_801FF814, mcGetSectorSize(0) * 2);
                releaseCardTextures();
            } else {
                r = mcLoadIcons((u8 *)&cardHeaderPrimalFury);
                *arg2 = mcBuildHeader(0, &cardHeaderPrimalFury, r, lbl_801FF814, mcGetSectorSize(0) * 2);
                releaseCardTextures();
            }
            if (*arg2 != 0) {
                heapFree(lbl_801A8760, lbl_801FF814);
                arg0->state += 7;
            } else {
                arg0->state++;
            }
        } else {
            arg0->state += 7;
        }
        break;
    case 7:
        mcDrawMessage(0, 0x1C, 8);
        mcDrawMessage(0, 0x15, 0);
        if (mcCheckRemoved(0) != 0) {
            heapFree(lbl_801A8760, lbl_801FF814);
            arg0->timer = 0;
            return 1;
        }
        r = lbl_801FF814 + mcGetSectorSize(0) * 2;
        memset((void *)r, 0, mcGetSectorSize(0));
        saveDataCollect();
        memcpy(arg3, lbl_801AA6A0, 0x954);
        DCStoreRange(arg3, 0x954);
        memcpy((void *)r, arg3, mcGetSectorSize(0));
        *(s32 *)(r + 0x1FFC) = mcChecksum((u8 *)r, mcGetSectorSize(0) - 4);
        DCStoreRange((void *)r, mcGetSectorSize(0));
        *arg2 = mcWriteStart(0, lbl_801FF814, 3, 0);
        if (mcGetError(0) != 0) {
            heapFree(lbl_801A8760, lbl_801FF814);
            arg0->state += 6;
        } else {
            arg0->count = 0x258;
            arg0->state++;
        }
        break;
    case 8:
        if (mcCheckRemoved(0) != 0) {
            heapFree(lbl_801A8760, lbl_801FF814);
            arg0->timer = 0;
            return 1;
        }
        mcDrawMessage(0, 0x1C, 8);
        mcDrawMessage(0, 0x15, 0);
        r = mcWritePoll(0, lbl_801FF814, 3, 0);
        *arg2 = r;
        if (r != 0) {
            if (*arg2 == 0x16) {
                if (--arg0->count > 0) break;
                heapFree(lbl_801A8760, lbl_801FF814);
                arg0->state += 5;
            } else {
                heapFree(lbl_801A8760, lbl_801FF814);
                arg0->state += 5;
            }
        } else {
            heapFree(lbl_801A8760, lbl_801FF814);
            arg0->state++;
        }
        break;
    case 9:
        mcDrawMessage(0, 0x1C, 8);
        mcDrawMessage(0, 0x15, 0);
        if (mcCheckRemoved(0) != 0) {
            arg0->timer = 0;
            return 1;
        }
        mcWriteStat(0);
        if (mcGetError(0) != 0) {
            arg0->state += 4;
        } else {
            mcReadStat(0);
            *(s32 *)((u8 *)&lbl_801FED98 + 4) = *(s32 *)((u8 *)mcGetStat(0) + 0x24);
            mcClose(0);
            mcUnmount(0);
            saveDataClearDirty(0);
            arg0->timer = 0x3C;
            arg0->state++;
        }
        break;
    case 10:
        mcDrawMessage(0, 0x1E, 8);
        if (arg0->timer == 0 || --arg0->timer <= 0) {
            return -2;
        }
        break;
    case 12:
        return 2;
    case 13:
        mcClose(0);
        mcDelete(0, cardFileName);
        mcUnmount(0);
        *arg2 = 0x42;
        arg0->timer = 0;
        arg0->state--;
        break;
    case 11:
        break;
    }
    return 0;
}
#pragma pop
s32 mcStepStartupError(Ctx2FE4 *ctx, s32 arg1, s32 *cmd) {
    extern s32 mcProbeFailed(s32);
    extern s32 mcProbeUpdateFailed(s32);
    extern void mcDrawMessage(s32, s32, s32);
    extern void mcDelete(s32, void *);
    extern void mcUnmount(s32);
    extern void OSResetSystem(s32, s32, s32);
    u32 p;
    s32 s;
    *(u32 *)(lbl_801A8D78 + 0x1370) &= ~4;
    switch (arg1) {
    case 0:
        if (!mcProbeFailed(0)) {
            ctx->sel = 0x1E;
            return -1;
        }
        mcDrawMessage(0, 0x10, 8);
        mcDrawMessage(0, 0x37, 0);
        mcDrawMessage(0, 0xC, 0);
        if (lbl_801A8C34[10] & 0x100) {
            ctx->state = 0xF0;
        }
        break;
    case 1:
        if (mcProbeUpdateFailed(0)) {
            ctx->sel = 0;
            ctx->state -= 1;
            break;
        }
        mcDrawMessage(0, *cmd, 8);
        switch (*cmd) {
        default:
            mcDrawMessage(0, 0x2F, 0);
        case 0x2E:
        case 0x2F:
            mcDrawMessage(0, 0x33, 0);
            if (ctx->sel) {
                mcDrawMessage(0, 0xA, 0);
            } else {
                mcDrawMessage(0, 0xB, 0);
            }
            p = lbl_801A8C34[10];
            if (p & 0x40001) {
                ctx->sel = 1;
            } else if (p & 0x80002) {
                ctx->sel = 0;
            } else if (p & 0x100) {
                if (ctx->sel) return -2;
                *cmd = 0x40;
            } else if (p & 0x200) {
                if (ctx->sel) {
                    ctx->sel = 0;
                } else {
                    *cmd = 0x40;
                }
            }
            break;
        case 0x40:
        case 0x42:
            mcDrawMessage(0, 0x36, 0);
            if (ctx->sel) {
                mcDrawMessage(0, 5, 0);
            } else {
                mcDrawMessage(0, 4, 0);
            }
            p = lbl_801A8C34[10];
            if (p & 0x40001) {
                ctx->sel = 0;
            } else if (p & 0x80002) {
                ctx->sel = 1;
            } else if (p & 0x100) {
                if (ctx->sel == 0) {
                    ctx->state = 0xF0;
                } else {
                    OSResetSystem(1, 0, 1);
                }
            } else if (p & 0x200) {
                if (ctx->sel) ctx->sel = 0;
            }
            break;
        case 0x45:
        case 0x46:
        case 0x47:
            mcDrawMessage(0, 0x36, 0);
            mcDrawMessage(0, 0xC, 0);
            if (lbl_801A8C34[10] & 0x100) {
                ctx->state = 0xF0;
            }
            break;
        case 0x44:
            mcDrawMessage(0, 0x33, 0);
            if (ctx->sel) {
                mcDrawMessage(0, 8, 0);
            } else {
                mcDrawMessage(0, 9, 0);
            }
            p = lbl_801A8C34[10];
            if (p & 0x40001) {
                ctx->sel = 1;
            } else if (p & 0x80002) {
                ctx->sel = 0;
            } else if (p & 0x100) {
                if (ctx->sel) return -2;
                ctx->state = 0xF0;
            } else if (p & 0x200) {
                if (ctx->sel) {
                    ctx->sel = 0;
                } else {
                    ctx->state = 0xF0;
                }
            }
            break;
        }
        break;
    case 8:
        if (mcProbeFailed(0)) {
            ctx->sel = 0x1E;
            return -1;
        }
        mcDrawMessage(0, *cmd, 8);
        mcDrawMessage(0, 0x36, 0);
        if (ctx->sel) {
            mcDrawMessage(0, 5, 0);
        } else {
            mcDrawMessage(0, 4, 0);
        }
        p = lbl_801A8C34[10];
        if (p & 0x40001) {
            ctx->sel = 0;
        } else if (p & 0x80002) {
            ctx->sel = 1;
        } else if (p & 0x100) {
            if (ctx->sel == 0) {
                ctx->state = 0xF0;
            } else {
                OSResetSystem(1, 0, 1);
            }
        } else if (p & 0x200) {
            if (ctx->sel) ctx->sel = 0;
        }
        break;
    case 13:
        if (mcProbeUpdateFailed(0)) {
            ctx->sel = 0x1E;
            return -1;
        }
        mcDrawMessage(0, *cmd, 8);
        mcDrawMessage(0, 0x35, 0);
        mcDrawMessage(0, 0xD, 0);
        if (lbl_801A8C34[10] & 0x100) {
            mcDelete(0, &lbl_80197A98);
            mcUnmount(0);
            ctx->state = 1;
        }
        break;
    case 15:
        if (mcProbeUpdateFailed(0)) {
            ctx->sel = 0x1E;
            return -1;
        }
        mcDrawMessage(0, *cmd, 8);
        switch (*cmd) {
        case 0x38:
        case 0x3A:
        case 0x43:
        case 0x46:
        case 0x47:
            mcDrawMessage(0, 0x40, 0);
            break;
        default:
            break;
        }
        s = ctx->sel;
        if (s != 0) {
            s -= 1;
            ctx->sel = s;
            if ((s16)s > 0) break;
        }
        ctx->state = 0xF0;
        break;
    }
    return 0;
}

s32 mcStepLoadError(S800C16C0 *arg0, s32 arg1, s32 *arg2) {
    extern s32 mcProbeFailed(s32);
    extern s32 mcProbeUpdateFailed(s32);
    extern s32 mcCheckRemoved(s32);
    extern void mcDrawMessage(s32, s32, s32);
    extern void mcDelete(s32, void *);
    extern void mcUnmount(s32);
    *(u32 *)(lbl_801A8D78 + 0x1370) &= 0xFFFFFFFB;
    switch (arg1) {
    case 0:
        if (mcProbeFailed(0) == 0) {
            arg0->f8 = 0x1E;
            return -1;
        }
        *arg2 = 0x10;
        arg0->f8 = 0x78;
        arg0->f0 += 0xE;
        break;
    case 1:
        if (mcCheckRemoved(0) != 0) {
            arg0->f8 = 0;
            arg0->f0 -= 1;
        } else {
            arg0->f8 = 0x78;
            arg0->f0 += 0xE;
        }
        break;
    case 13:
        if (mcProbeUpdateFailed(0) != 0) {
            arg0->f8 = 0x1E;
            return -1;
        }
        mcDrawMessage(0, *arg2, 8);
        mcDrawMessage(0, 0x35, 0);
        mcDrawMessage(0, 0xD, 0);
        if (lbl_801A8C34[10] & 0x100) {
            mcDelete(0, &lbl_80197A98);
            mcUnmount(0);
            arg0->f0 = 0xF0;
        }
        break;
    case 14:
        if (mcProbeFailed(0) == 0) {
            arg0->f8 = 0x1E;
            return -1;
        }
        mcDrawMessage(0, *arg2, 8);
        if (arg0->f8 == 0 || --arg0->f8 <= 0) {
            arg0->f0 = 0xF0;
        }
        break;
    case 15:
        if (mcProbeUpdateFailed(0) != 0) {
            arg0->f8 = 0x1E;
            return -1;
        }
        mcDrawMessage(0, *arg2, 8);
        if (*arg2 < 0x46) {
            if (*arg2 == 0x43) {
                goto call;
            }
        } else if (*arg2 < 0x48) {
call:
            mcDrawMessage(0, 0x40, 0);
        }
        if (arg0->f8 == 0 || --arg0->f8 <= 0) {
            arg0->f0 = 0xF0;
        }
        break;
    }
    return 0;
}

s32 mcStepSaveError(S800C16C0 *arg0, s32 arg1, s32 *arg2) {
    extern s32 mcProbeFailed(s32);
    extern s32 mcProbeUpdateFailed(s32);
    extern void mcDrawMessage(s32, s32, s32);
    extern void mcDelete(s32, void *);
    extern void mcUnmount(s32);
    *(u32 *)(lbl_801A8D78 + 0x1370) &= 0xFFFFFFFB;
    switch (arg1) {
    case 0:
        if (mcProbeFailed(0) == 0) {
            arg0->f8 = 0x1E;
            return -1;
        }
        *arg2 = 0x10;
        arg0->f8 = 0x78;
        arg0->f0 += 0xE;
        break;
    case 1:
        if (mcProbeUpdateFailed(0) != 0) {
            arg0->f8 = 0;
            arg0->f0 -= 1;
            break;
        }
        switch (*arg2) {
        case 0x42:
            arg0->f8 = 0x78;
            arg0->f0 += 0xE;
            break;
        case 0x44:
            mcDrawMessage(0, *arg2, 8);
            mcDrawMessage(0, 0x33, 0);
            if (arg0->f8 != 0) {
                mcDrawMessage(0, 8, 0);
            } else {
                mcDrawMessage(0, 9, 0);
            }
            if (lbl_801A8C34[10] & 0x40001) {
                arg0->f8 = 1;
            } else if (lbl_801A8C34[10] & 0x80002) {
                arg0->f8 = 0;
            } else if (lbl_801A8C34[10] & 0x100) {
                if (arg0->f8 != 0) {
                    return -2;
                }
                arg0->f0 = 0xF0;
            } else if (lbl_801A8C34[10] & 0x200) {
                if (arg0->f8 != 0) {
                    arg0->f8 = 0;
                } else {
                    arg0->f0 = 0xF0;
                }
            }
            break;
        case 0x2E:
        case 0x2F:
        case 0x43:
            mcDrawMessage(0, *arg2, 8);
            switch (*arg2) {
            case 0x2E:
            case 0x2F:
            case 0x44:
                break;
            default:
                mcDrawMessage(0, 0x2F, 0);
                break;
            }
            mcDrawMessage(0, 0x33, 0);
            if (arg0->f8 != 0) {
                mcDrawMessage(0, 0xA, 0);
            } else {
                mcDrawMessage(0, 0xB, 0);
            }
            if (lbl_801A8C34[10] & 0x40001) {
                arg0->f8 = 1;
            } else if (lbl_801A8C34[10] & 0x80002) {
                arg0->f8 = 0;
            } else if (lbl_801A8C34[10] & 0x100) {
                if (arg0->f8 != 0) {
                    return -2;
                }
                *arg2 = 0x40;
            } else if (lbl_801A8C34[10] & 0x200) {
                if (arg0->f8 != 0) {
                    arg0->f8 = 0;
                } else {
                    *arg2 = 0x40;
                }
            }
            break;
        default:
            arg0->f8 = 0x78;
            arg0->f0 += 0xE;
            break;
        case 0x40:
            arg0->f8 = 0x78;
            arg0->f0 += 0xE;
            break;
        }
        break;
    case 13:
        if (mcProbeUpdateFailed(0) != 0) {
            arg0->f8 = 0x1E;
            return -1;
        }
        mcDrawMessage(0, *arg2, 8);
        mcDrawMessage(0, 0x35, 0);
        mcDrawMessage(0, 0xD, 0);
        if (lbl_801A8C34[10] & 0x100) {
            mcDelete(0, &lbl_80197A98);
            mcUnmount(0);
            arg0->f0 = 0xF0;
        }
        break;
    case 14:
        if (mcProbeFailed(0) == 0) {
            arg0->f8 = 0x1E;
            return -1;
        }
        mcDrawMessage(0, *arg2, 8);
        mcDrawMessage(0, 0xC, 0);
        if (lbl_801A8C34[10] & 0x100) {
            arg0->f0 = 0xF0;
        }
        break;
    case 15:
        if (mcProbeUpdateFailed(0) != 0) {
            arg0->f8 = 0x1E;
            return -1;
        }
        mcDrawMessage(0, *arg2, 8);
        switch (*arg2) {
        case 0x38:
        case 0x3A:
        case 0x46:
        case 0x47:
            mcDrawMessage(0, 0x40, 0);
            break;
        }
        mcDrawMessage(0, 0xC, 0);
        if (lbl_801A8C34[10] & 0x100) {
            arg0->f0 = 0xF0;
        }
        break;
    }
    return 0;
}

s32 mcChecksum(u8 *arg0, u32 arg1) {
    s32 sum = 0;
    s32 i;
    for (i = 0; i < arg1; i++) {
        sum += arg0[i];
    }
    return sum;
}

s32 mcProbeFailed(void) {
    s32 mcProbe();
    if (mcProbe() == 1) {
        return 0;
    }
    return 1;
}

s32 mcProbeUpdateFailed(void) {
    s32 mcProbeUpdate();
    if (mcProbeUpdate() == 1) {
        return 0;
    }
    return 1;
}

s32 mcMountMsg(s32 arg0) {
    s32 mcIsAbsent(void);
    s32 mcIsUnmounted(s32);
    s32 mcGetError(s32);
    s32 mcMount(s32);
    s32 mcQuerySize(s32, s32);
    s32 e;
    s32 i;
    if (mcIsAbsent() != 0) {
        return 0x42;
    }
    e = mcMount(arg0);
    switch (mcGetError(arg0)) {
    case 0:
        return 0;
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    default:
        if (mcIsUnmounted(arg0) != 0) {
            switch (e) {
            default:
                return 0x42;
            case -2:
                return 0x45;
            case -5:
                return 0x46;
            }
        }
        switch (e) {
        default:
            return 0x2e;
        case -0xd:
            return 0x44;
        }
    case 7:
        return 0x42;
    case 8:
        i = 0;
        do {
            if (mcQuerySize(arg0, 1) == 0) break;
            i++;
        } while (i < 10);
        if (i == 10) {
            return 0x42;
        }
    case 9:
    case 11:
        i = 0;
        do {
            if (mcQuerySize(arg0, 0) == 0) break;
            i++;
        } while (i < 10);
        if (i == 10) {
            return 0x42;
        }
        return 0;
    case 10:
    case 12:
        return 0x47;
    }
}

s32 mcFormatMsg(s32 arg0) {
    s32 mcIsUnmounted(s32);
    s32 mcGetError(s32);
    s32 mcQuerySize(s32, s32);
    s32 mcFormat(s32);
    s32 e;
    s32 i;
    if (mcIsUnmounted(arg0) != 0) {
        return 0x42;
    }
    e = mcFormat(arg0);
    switch (mcGetError(arg0)) {
    case 0:
        return 0;
    case 1:
    default:
        if (e != -5) {
            return 0x42;
        }
        return 0x46;
    case 13:
        i = 0;
        do {
            if (mcQuerySize(arg0, 1) == 0) break;
            i++;
        } while (i < 10);
        if (i == 10) {
            return 0x42;
        }
    case 14:
        i = 0;
        do {
            if (mcQuerySize(arg0, 0) == 0) break;
            i++;
        } while (i < 10);
        if (i == 10) {
            return 0x42;
        }
        return 0;
    case 15:
        return 0x47;
    }
}

s32 mcCheckMsg(s32 arg0) {
    s32 mcGetError(s32);
    s32 mcCheck(void);
    s32 e = mcCheck();
    switch (mcGetError(arg0)) {
    case 0:
        return 0;
    case 1:
    default:
        switch (e) {
        case -3:
            return 0x42;
        case -6:
        case -128:
        default:
            return 0x43;
        case -13:
            return 0x44;
        }
    }
}

s32 mcOpenMsg(s32 arg0) {
    s32 mcGetError(s32);
    s32 mcOpen(void);
    s32 pad[2];
    s32 e = mcOpen();
    switch (mcGetError(arg0)) {
    case 0:
        return 0;
    case 0x10:
        return 0x23;
    case 1:
    default:
        switch (e) {
        case -10:
        case -3:
        case -128:
        default:
            return 0x42;
        case -6:
            return 0x43;
        case -13:
            return 0x44;
        }
    }
}

s32 mcCreateMsg(s32 arg0) {
    int mcCreate();
    s32 var_r31;
    s32 pad[2];

    var_r31 = mcCreate();
    switch (mcGetError(arg0)) {
    case 0:
        var_r31 = 0;
        break;
    default:
    case 1:
        switch (var_r31) {
        case -3:
        case -7:
        case -12:
        case -128:
            var_r31 = 0x42;
            break;
        case -8:
            var_r31 = 0x38;
            break;
        case -9:
            var_r31 = 0x3A;
            break;
        case -5:
            var_r31 = 0x46;
            break;
        case -4:
        case -6:
            break;
        }
        break;
    }
    return var_r31;
}

s32 mcRead(s32, s32, s32, s32, s32);
s32 mcWrite(s32, s32, s32, s32, s32);
s32 mcReadStart(s32 a, s32 b, s32 c, s32 d) {
    return mcRead(a, b, c, d, 0);
}

s32 mcRead(s32, s32, s32, s32, s32);
s32 mcWrite(s32, s32, s32, s32, s32);
s32 mcReadPoll(s32 a, s32 b, s32 c, s32 d) {
    s32 r = mcRead(a, b, c, d, 1);
    s32 ret;
    switch (mcGetError(a)) {
    case 0:
        ret = 0;
        break;
    case 2:
        ret = 0x16;
        break;
    default:
    case 1:
        switch (r) {
        case -10:
        case -11:
        case -14:
        case -128:
        default:
            ret = 0x1A;
            break;
        case -5:
            ret = 0x46;
            break;
        }
        break;
    }
    return ret;
}

s32 mcWriteStart(s32, s32, s32, s32);
s32 mcWriteStart(s32 a, s32 b, s32 c, s32 d) {
    return mcWrite(a, b, c, d, 0);
}

s32 mcWrite(s32, s32, s32, s32, s32);
s32 mcWritePoll(s32 a, s32 b, s32 c, s32 d) {
    s32 r = mcWrite(a, b, c, d, 1);
    s32 ret;
    switch (mcGetError(a)) {
    case 0:
        ret = 0;
        break;
    case 2:
        ret = 0x16;
        break;
    default:
    case 1:
        switch (r) {
        case -1:
        case -2:
        case -3:
        case -4:
        case -6:
        case -7:
        case -8:
        case -9:
        case -10:
        case -11:
        case -14:
        case -128:
        default:
            ret = 0x1F;
            break;
        case -5:
            ret = 0x46;
            break;
        }
        break;
    }
    return ret;
}

void mcDrawMessage(s32 slot, s32 msg, s32 arg2) {
    extern u32 lbl_801FED98;
    extern int sprintf(char *, const char *, ...);
    extern char *strcat(char *, const char *);
    extern s32 CARDFreeBlocks(s32, s32 *, s32 *);
    extern void spriteBegin(s32, s32);
    extern void spriteCurSetPos(s16, s16);
    extern void spriteCurSetSize(s16, s16);
    extern void spriteCurSetColor(s32);
    extern void spriteCurClear(void);
    extern void textPutString(const char *);
    extern void textPutSize(u8, u8);
    extern void textPutDepth(u8);
    extern void textPutColor(u32);
    extern void textPutPos(s16, s16);
    extern void textPutX(s32);
    extern void textPutRenderMode(u8);
    extern void textPutFlagsAnd(u32);
    extern void textPutFlagsOr(u32);
    extern f32 textMeasureRomString(char *, u8, u8, u32, f32 *);
    char text[0x100];
    char text2[0x100];
    f32 extent[2];
    s32 freeBytes;
    s32 freeFiles;
    s32 size;
    s32 ofs = 0;
    s32 japanese;
    s32 x;
    s32 y;
    s32 flags;

    if (msg == 0) {
        return;
    }
    if (*(s32 *)(lbl_801A8D78 + 0x1368) == 0) {
        flags = arg2 | 1;
        x = 0x10;
        y = 0xB4;
        japanese = 1;
    } else {
        flags = arg2 | 1;
        x = 0x10;
        y = 0xB4;
        japanese = 0;
    }
    text[0] = 0;
    text2[0] = 0;
    switch (msg) {
    case 0x1:
        if (japanese) {
            sprintf(text, "\x97\x70\x88\xd3\x81\x48\n");
        } else {
            sprintf(text, "Ready?\n");
        }
        break;
    case 0x2:
    case 0x3:
        if (japanese) {
            sprintf(text, "\x82\xcd\x82\xa2\x81\x40");
            sprintf(text2, "\x82\xa2\x82\xa2\x82\xa6");
        } else {
            sprintf(text, "YES");
            sprintf(text2, "NO");
        }
        break;
    case 0x4:
    case 0x5:
        if (japanese) {
            sprintf(text, "\x82\xcd\x82\xb6\x82\xdf\x82\xe9\x81\x40");
            sprintf(text2, "\x8a\xc7\x97\x9d\x89\xe6\x96\xca\x82\xd6");
        } else {
            sprintf(text, "CONTINUE WITHOUT SAVING");
            sprintf(text2, "   MANAGE MEMORY CARD");
        }
        break;
    case 0x6:
    case 0x7:
    case 0xC:
        if (japanese) {
            sprintf(text, "\x91\xb1\x82\xaf\x82\xe9");
            sprintf(text2, "\x8d\xc4\x8e\x8e\x8d\x73");
        } else {
            sprintf(text, "CONTINUE WITHOUT SAVING");
            sprintf(text2, "         RETRY");
        }
        break;
    case 0x8:
    case 0x9:
        if (japanese) {
            sprintf(text, "\x82\xcd\x82\xa2\x81\x40");
            sprintf(text2, "\x82\xa2\x82\xa2\x82\xa6");
        } else {
            ofs = -0x5A;
            sprintf(text, "                 FORMAT");
            sprintf(text2, "CONTINUE WITHOUT SAVING");
        }
        break;
    case 0xA:
    case 0xB:
        if (japanese) {
            sprintf(text, "\x82\xcd\x82\xa2\x81\x40");
            sprintf(text2, "\x82\xa2\x82\xa2\x82\xa6");
        } else {
            sprintf(text, "FORMAT");
            sprintf(text2, "  NO");
        }
        break;
    case 0xD:
        sprintf(text, "OK");
        break;
    case 0xE:
        if (japanese) {
            sprintf(text, "\x83\x81\x83\x82\x83\x8a\x81\x5b\x83\x4a\x81\x5b\x83\x68\x82\xf0\x83\x60\x83\x46\x83\x62\x83\x4e\x82\xb5\x82\xc4\x82\xa2\x82\xdc\x82\xb7\n");
        } else {
            sprintf(text, "Checking Memory Card.\n");
        }
        break;
    case 0xF:
        CARDFreeBlocks(slot, &freeBytes, &freeFiles);
        if (japanese) {
            sprintf(text, "\x83\x81\x83\x82\x83\x8a\x81\x5b\x83\x4a\x81\x5b\x83\x68 (\x8b\xf3\x82\xab\x97\x65\x97\xca:%dKB)\n", freeBytes);
        } else {
            sprintf(text, "This Memory Card has %dKB of free space.\n", freeBytes);
        }
        break;
    case 0x10:
    case 0x11:
    case 0x12:
        if (japanese) {
            sprintf(text, "\x83\x81\x83\x82\x83\x8a\x81\x5b\x83\x4a\x81\x5b\x83\x68\x82\xaa\x8c\xa9\x82\xc2\x82\xa9\x82\xe8\x82\xdc\x82\xb9\x82\xf1\n");
        } else {
            sprintf(text, "No Memory Card in Memory Card Slot A.\n");
        }
    case 0x13:
        if (japanese) {
            strcat(text, "\x83\x81\x83\x82\x83\x8a\x81\x5b\x83\x4a\x81\x5b\x83\x68\x82\xf0 \x83\x58\x83\x8d\x83\x62\x83\x67");
            if (slot != 0) {
                strcat(text, "\x82\x61");
            } else {
                strcat(text, "\x82\x60");
            }
            strcat(text, "\x82\xc9\x8d\xb7\x82\xb5\x82\xc4\x82\xad\x82\xbe\x82\xb3\x82\xa2\n");
        } else {
            strcat(text, "Please insert a Memory Card into Memory Card Slot A.\n");
        }
        break;
    case 0x14:
        if (japanese) {
            sprintf(text, "\x82\xc8\x82\xa2\n");
        } else {
            sprintf(text, "NOTHING\n");
        }
        break;
    case 0x15:
        if (japanese) {
            sprintf(text, "\x93\x64\x8c\xb9\x82\xf0\x90\xd8\x82\xc1\x82\xbd\x82\xe8\x83\x81\x83\x82\x83\x8a\x81\x5b\x83\x4a\x81\x5b\x83\x68\x82\xf0\x94\xb2\x82\xa2\x82\xbd\x82\xe8\x82\xb5\x82\xc8\x82\xa2\x82\xc5\x82\xad\x82\xbe\x82\xb3\x82\xa2\n");
        } else {
            sprintf(text, "Do not remove the Memory Card or turn the power off.\n");
        }
        break;
    case 0x17:
    case 0x18:
        if (japanese) {
            sprintf(text, "\x83\x8d\x81\x5b\x83\x68\x92\x86\x82\xc5\x82\xb7\n");
        } else {
            sprintf(text, "Loading. Please wait.\n");
        }
        break;
    case 0x19:
        if (japanese) {
            sprintf(text, "\x83\x8d\x81\x5b\x83\x68\x82\xaa\x96\xb3\x8e\x96\x8f\x49\x97\xb9\x82\xb5\x82\xdc\x82\xb5\x82\xbd\n");
        } else {
            sprintf(text, "Loading completed.\n");
        }
        break;
    case 0x1A:
        if (japanese) {
            sprintf(text, "\x83\x8d\x81\x5b\x83\x68\x82\xc9\x8e\xb8\x94\x73\x82\xb5\x82\xdc\x82\xb5\x82\xbd\n");
        } else {
            sprintf(text, "Load failed.\n");
        }
        break;
    case 0x1B:
        if (japanese) {
            sprintf(text, "\x83\x8d\x81\x5b\x83\x68\x82\xb5\x82\xdc\x82\xb7\x82\xa9\x81\x48\n");
        } else {
            sprintf(text, "Load BLOODY ROAR: PRIMAL FURY data?\n");
        }
        break;
    case 0x1C:
    case 0x1D:
        if (japanese) {
            sprintf(text, "\x83\x5a\x81\x5b\x83\x75\x92\x86\x82\xc5\x82\xb7\n");
        } else {
            sprintf(text, "Saving. Please wait.\n");
        }
        break;
    case 0x1E:
        if (japanese) {
            sprintf(text, "\x83\x5a\x81\x5b\x83\x75\x82\xaa\x96\xb3\x8e\x96\x8f\x49\x97\xb9\x82\xb5\x82\xdc\x82\xb5\x82\xbd\n");
        } else {
            sprintf(text, "Saving completed.\n");
        }
        break;
    case 0x1F:
        if (japanese) {
            sprintf(text, "\x83\x5a\x81\x5b\x83\x75\x82\xc9\x8e\xb8\x94\x73\x82\xb5\x82\xdc\x82\xb5\x82\xbd\n");
        } else {
            sprintf(text, "Save failed.\n");
        }
        break;
    case 0x20:
        if (japanese) {
            sprintf(text, "\x83\x5a\x81\x5b\x83\x75\x82\xb5\x82\xdc\x82\xb7\x82\xa9\x81\x48\n");
        } else {
            sprintf(text, "Would you like to save?\n");
        }
        break;
    case 0x21:
        if (japanese) {
            sprintf(text, "\x83\x5a\x81\x5b\x83\x75\x83\x66\x81\x5b\x83\x5e\x82\xcd\x8a\xf9\x82\xc9\x91\xb6\x8d\xdd\x82\xb5\x82\xdc\x82\xb7\x81\x42\n\x8f\xe3\x8f\x91\x82\xab\x82\xb5\x82\xdc\x82\xb7\x82\xa9\x81\x48\n");
        } else {
            sprintf(text, "BLOODY ROAR: PRIMAL FURY save data already exists.\nOverwrite save data?\n");
        }
        break;
    case 0x22:
        if (japanese) {
            sprintf(text, "\x83\x81\x83\x82\x83\x8a\x81\x5b\x83\x4a\x81\x5b\x83\x68\x82\xaa\x8c\xf0\x8a\xb7\x82\xb3\x82\xea\x82\xc4\x82\xa2\x82\xdc\x82\xb7\x81\x42\n");
        } else {
            sprintf(text, "Memory Card in Memory Card Slot A has been changed.\n");
        }
        break;
    case 0x23:
        if (japanese) {
            sprintf(text, "\x83\x66\x81\x5b\x83\x5e\x82\xf0\x8d\xec\x90\xac\x92\x86\x82\xc5\x82\xb7\n");
        } else {
            sprintf(text, "Creating BLOODY ROAR: PRIMAL FURY save data.\nPlease wait.\n");
        }
        break;
    case 0x24:
        if (japanese) {
            sprintf(text, "\x83\x66\x81\x5b\x83\x5e\x82\xf0\x8d\xec\x90\xac\x82\xb5\x82\xdc\x82\xb7\x82\xa9\x81\x48\n");
        } else {
            sprintf(text, "Create BLOODY ROAR: PRIMAL FURY save data?\n");
        }
        break;
    case 0x25:
    case 0x26:
    case 0x27:
        if (japanese) {
            sprintf(text, "\x83\x81\x83\x82\x83\x8a\x81\x5b\x83\x4a\x81\x5b\x83\x68\x82\xaa\x83\x74\x83\x48\x81\x5b\x83\x7d\x83\x62\x83\x67\x82\xb3\x82\xea\x82\xc4\x82\xa2\x82\xdc\x82\xb9\x82\xf1\n");
        } else {
            sprintf(text, "Memory Card in Memory Card Slot A is not formatted.\n");
        }
        break;
    case 0x28:
    case 0x29:
        if (japanese) {
            sprintf(text, "\x83\x74\x83\x48\x81\x5b\x83\x7d\x83\x62\x83\x67\x92\x86\x82\xc5\x82\xb7\n");
        } else {
            sprintf(text, "Formatting Memory Card. Please wait.\n");
        }
        break;
    case 0x2A:
    case 0x2B:
        if (japanese) {
            sprintf(text, "\x83\x74\x83\x48\x81\x5b\x83\x7d\x83\x62\x83\x67\x82\xaa\x96\xb3\x8e\x96\x8f\x49\x97\xb9\x82\xb5\x82\xdc\x82\xb5\x82\xbd\n");
        } else {
            sprintf(text, "Formatting completed.\n");
        }
        break;
    case 0x2C:
    case 0x2D:
        if (japanese) {
            sprintf(text, "\x83\x81\x83\x82\x83\x8a\x81\x5b\x83\x4a\x81\x5b\x83\x68\x82\xcd\x83\x74\x83\x48\x81\x5b\x83\x7d\x83\x62\x83\x67\x82\xc5\x82\xab\x82\xdc\x82\xb9\x82\xf1\x82\xc5\x82\xb5\x82\xbd\n");
        } else {
            sprintf(text, "Memory Card in Memory Card Slot A could not be formatted.\n");
        }
        break;
    case 0x2F:
    case 0x30:
        if (japanese) {
            sprintf(text, "\x83\x81\x83\x82\x83\x8a\x81\x5b\x83\x4a\x81\x5b\x83\x68\x82\xcd\x83\x74\x83\x48\x81\x5b\x83\x7d\x83\x62\x83\x67\x82\xaa\x95\x4b\x97\x76\x82\xc5\x82\xb7\n");
        } else {
            sprintf(text, "Memory Card in Memory Card Slot A is not formatted.\n");
        }
        break;
    case 0x31:
    case 0x32:
        if (japanese) {
            sprintf(text, "\x83\x81\x83\x82\x83\x8a\x81\x5b\x83\x4a\x81\x5b\x83\x68\x82\xaa\x83\x74\x83\x48\x81\x5b\x83\x7d\x83\x62\x83\x67\x82\xb3\x82\xea\x82\xc4\x82\xa2\x82\xdc\x82\xb9\x82\xf1\n");
        } else {
            sprintf(text, "Memory Card in Memory Card Slot A is not formatted.\n");
        }
        break;
    case 0x33:
    case 0x34:
        if (japanese) {
            sprintf(text, "\x83\x74\x83\x48\x81\x5b\x83\x7d\x83\x62\x83\x67\x82\xb5\x82\xdc\x82\xb7\x82\xa9\x81\x48\n");
        } else {
            sprintf(text, "Please insert another Memory Card\ninto Memory Card Slot A or\nformat the Memory Card now.\n");
        }
        break;
    case 0x35:
        if (japanese) {
            sprintf(text, "\x83\x74\x83\x40\x83\x43\x83\x8b\x82\xf0\x8f\xc1\x8b\x8e\x82\xb5\x82\xdc\x82\xb7\n");
        } else {
            sprintf(text, "This file must be deleted.\n");
        }
        break;
    case 0x36:
        if (japanese) {
            sprintf(text, "\x82\xb1\x82\xcc\x82\xdc\x82\xdc\x83\x51\x81\x5b\x83\x80\x82\xf0\x82\xcd\x82\xb6\x82\xdf\x82\xc4\x82\xe0\x83\x66\x81\x5b\x83\x5e\x82\xcd\x83\x5a\x81\x5b\x83\x75\x82\xc5\x82\xab\x82\xdc\x82\xb9\x82\xf1\n\x83\x51\x81\x5b\x83\x80\x82\xf0\x82\xcd\x82\xb6\x82\xdf\x82\xdc\x82\xb7\x82\xa9\x81\x48\n");
        } else {
            sprintf(text, "Continue without inserting a different Memory Card?\n(Game cannot be saved)\n");
        }
        break;
    case 0x37:
        if (japanese) {
            sprintf(text, "\x82\xb1\x82\xcc\x82\xdc\x82\xdc\x83\x51\x81\x5b\x83\x80\x82\xf0\x82\xcd\x82\xb6\x82\xdf\x82\xc4\x82\xe0\x83\x66\x81\x5b\x83\x5e\x82\xcd\x83\x5a\x81\x5b\x83\x75\x82\xc5\x82\xab\x82\xdc\x82\xb9\x82\xf1\n\x83\x51\x81\x5b\x83\x80\x82\xf0\x82\xcd\x82\xb6\x82\xdf\x82\xdc\x82\xb7\x82\xa9\x81\x48\n");
        } else {
            sprintf(text, "Continue without inserting a Memory Card?\n(Game cannot be saved)\n");
        }
        break;
    case 0x38:
        if (japanese) {
            sprintf(text, "\x83\x81\x83\x82\x83\x8a\x81\x5b\x83\x4a\x81\x5b\x83\x68\x82\xcc\x8b\xf3\x82\xab\x83\x74\x83\x40\x83\x43\x83\x8b\x83\x47\x83\x93\x83\x67\x83\x8a\x90\x94\x82\xaa\x91\xab\x82\xe8\x82\xdc\x82\xb9\x82\xf1\x81\x42\n%s \x82\xcc\x83\x66\x81\x5b\x83\x5e\x82\xf0\x95\xdb\x91\xb6\x82\xb7\x82\xe9\x82\xc9\x82\xcd %d FILE\x82\xc6 %d BLOCK\x88\xc8\x8f\xe3\x95\x4b\x97\x76\x82\xc5\x82\xb7\n", cardGameName, 1, 3);
        } else {
            sprintf(text, "Insufficient free space on Memory Card\nin Memory Card Slot A.\n1 file and 3 blocks are required to save game data.\n");
        }
        break;
    case 0x39:
        if (japanese) {
            sprintf(text, "\x83\x81\x83\x82\x83\x8a\x81\x5b\x83\x4a\x81\x5b\x83\x68\x82\xcc\x8b\xf3\x82\xab\x97\x65\x97\xca\x82\xaa\x91\xab\x82\xe8\x82\xdc\x82\xb9\x82\xf1\n");
        } else {
            sprintf(text, "Insufficient free space on Memory Card\nin Memory Card Slot A.\n");
        }
        break;
    case 0x3A:
    case 0x3B:
    case 0x3C:
        if (japanese) {
            sprintf(text, "\x83\x81\x83\x82\x83\x8a\x81\x5b\x83\x4a\x81\x5b\x83\x68\x82\xcc\x8b\xf3\x82\xab\x97\x65\x97\xca\x82\xaa\x91\xab\x82\xe8\x82\xdc\x82\xb9\x82\xf1\n%s \x82\xcc\x83\x66\x81\x5b\x83\x5e\x82\xf0\x95\xdb\x91\xb6\x82\xb7\x82\xe9\x82\xc9\x82\xcd %d FILE\x82\xc6 %d BLOCK\x88\xc8\x8f\xe3\x95\x4b\x97\x76\x82\xc5\x82\xb7\n", cardGameName, 1, 3);
        } else {
            sprintf(text, "Insufficient free space on Memory Card\nin Memory Card Slot A.\n1 file and 3 blocks are required to save game data.\n");
        }
        break;
    case 0x3D:
    case 0x3E:
        if (japanese) {
            sprintf(text, "\x83\x66\x81\x5b\x83\x5e\x82\xaa\x82\xa0\x82\xe8\x82\xdc\x82\xb9\x82\xf1\n");
        } else {
            sprintf(text, "No BLOODY ROAR: PRIMAL FURY data\non Memory Card in Memory Card Slot A.\n");
        }
        break;
    case 0x3F:
        if (japanese) {
            sprintf(text, "\x83\x66\x81\x5b\x83\x5e\x82\xaa\x89\xf3\x82\xea\x82\xc4\x82\xa2\x82\xdc\x82\xb7\n");
        } else {
            sprintf(text, "Memory Card in Memory Card Slot A has a corrupt\nBLOODY ROAR: PRIMAL FURY file. \n");
        }
        break;
    case 0x40:
    case 0x41:
        if (japanese) {
            sprintf(text, "\x83\x81\x83\x82\x83\x8a\x81\x5b\x83\x4a\x81\x5b\x83\x68\x82\xf0\x8c\xf0\x8a\xb7\x82\xb5\x82\xc4\x82\xad\x82\xbe\x82\xb3\x82\xa2\n");
        } else {
            sprintf(text, "Please insert another Memory Card\ninto Memory Card Slot A.\n");
        }
        break;
    case 0x2E:
    case 0x42:
        if (japanese) {
            sprintf(text, "\x83\x81\x83\x82\x83\x8a\x81\x5b\x83\x4a\x81\x5b\x83\x68\x82\xc5\x83\x47\x83\x89\x81\x5b\x82\xaa\x94\xad\x90\xb6\x82\xb5\x82\xdc\x82\xb5\x82\xbd\n");
        } else {
            sprintf(text, "Memory Card in Memory Card Slot A is corrupt.\n");
        }
        break;
    case 0x43:
        if (japanese) {
            sprintf(text, "\x83\x81\x83\x82\x83\x8a\x81\x5b\x83\x4a\x81\x5b\x83\x68\x82\xcc\x83\x74\x83\x40\x83\x43\x83\x8b\x8d\x5c\x90\xac\x82\xaa\x89\xf3\x82\xea\x82\xc4\x82\xa2\x82\xdc\x82\xb7\n");
        } else {
            sprintf(text, "Memory Card in Memory Card Slot A is corrupt.\n");
        }
        break;
    case 0x44:
        if (japanese) {
            sprintf(text, "\x82\xb1\x82\xcc\x83\x81\x83\x82\x83\x8a\x81\x5b\x83\x4a\x81\x5b\x83\x68\x82\xcd\x8a\x43\x8a\x4f\x8e\x64\x97\x6c\x82\xc5\x82\xb7\n");
        } else {
            sprintf(text, "Memory Card in Memory Card Slot A\nis formatted for another market.\n");
        }
        break;
    case 0x45:
        if (japanese) {
            sprintf(text, "\x83\x58\x83\x8d\x83\x62\x83\x67");
            if (slot != 0) {
                strcat(text, "\x82\x61");
            } else {
                strcat(text, "\x82\x60");
            }
            strcat(text, "\x82\xc9\x82\xb3\x82\xb3\x82\xc1\x82\xc4\x82\xa2\x82\xe9\x82\xe0\x82\xcc\x82\xcd\x82\xc2\x82\xa9\x82\xa6\x82\xdc\x82\xb9\x82\xf1\n");
        } else {
            sprintf(text, "The object in Memory Card Slot A\n is not compatible.\n");
        }
        break;
    case 0x46:
        if (japanese) {
            sprintf(text, "\x83\x81\x83\x82\x83\x8a\x81\x5b\x83\x4a\x81\x5b\x83\x68\x82\xaa\x89\xf3\x82\xea\x82\xc4\x82\xa2\x82\xdc\x82\xb7\n");
        } else {
            sprintf(text, "Memory Card in Memory Card Slot A\n is damaged and cannot be used.\n");
        }
        break;
    case 0x47:
        if (japanese) {
            sprintf(text, "\x96\xa2\x91\xce\x89\x9e\x83\x81\x83\x82\x83\x8a\x81\x5b\x83\x4a\x81\x5b\x83\x68\x82\xc5\x82\xb7\n");
        } else {
            sprintf(text, "Memory Card in Memory Card Slot A\n is incompatible with this game.\n");
        }
        break;
    }
    textPutDepth(1);
    textPutRenderMode(0x14);
    if (flags & 8) {
        spriteBegin(0, 5);
        spriteCurSetPos(0, 0);
        spriteCurSetSize(0x280, 0x1E0);
        if (lbl_801FED98 & 1) {
            spriteCurSetColor(0x80);
        } else {
            spriteCurSetColor(0xFF);
        }
        spriteCurClear();
        textPutPos(x, y);
    }
    switch (flags & 3) {
    case 0:
        size = 0x10;
        break;
    case 1:
        size = 0x14;
        break;
    case 2:
        size = 0x18;
        break;
    case 3:
        size = 0x20;
        break;
    }
    textPutSize(size, size);
    textMeasureRomString(text, size, size, 1, extent);
    switch (msg) {
    case 0x2:
    case 0x4:
    case 0x6:
    case 0x8:
    case 0xA:
        textPutFlagsOr(0x11);
        textPutColor(0xFF8020FF);
        textPutString("\n");
        textPutX(320.0f - (12.0f + extent[0]) + ofs);
        textPutString(text);
        textPutColor(0x808080FF);
        textPutX(ofs + 0x14C);
        textPutString(text2);
        break;
    case 0x3:
    case 0x5:
    case 0x7:
    case 0x9:
    case 0xB:
        textPutFlagsOr(0x11);
        textPutColor(0x808080FF);
        textPutString("\n");
        textPutX(320.0f - (12.0f + extent[0]) + ofs);
        textPutString(text);
        textPutColor(0xFF8020FF);
        textPutX(ofs + 0x14C);
        textPutString(text2);
        break;
    case 0xC:
    case 0xD:
        textPutFlagsOr(0x13);
        textPutColor(0xFF8020FF);
        textPutString("\n");
        textPutString(text);
        break;
    default:
        textPutFlagsOr(0x13);
        textPutColor(0xFFFFFFFF);
        textPutString(text);
        break;
    }
    textPutFlagsAnd(-0x14);
    textPutRenderMode(0x16);
    textPutDepth(0);
}

extern char lbl_80198E6C[];
extern char lbl_80198E78[];
extern void OSPanic(char *, int, char *, ...);
void UnpackTexPalette(RelocHdr2 *hdr) {
    u16 i;
    if (hdr->magic != 0x20AF30) {
        OSPanic(lbl_80198E6C, 0x1008, lbl_80198E78);
    }
    hdr->table = (RelocPair *)((u32)hdr->table + (u32)hdr);
    for (i = 0; i < hdr->count; i++) {
        if (hdr->table[i].a != 0) {
            hdr->table[i].a = (RelocA *)((u32)hdr + (u32)hdr->table[i].a);
            if (hdr->table[i].a->flag == 0) {
                hdr->table[i].a->ptr = (u32)hdr + hdr->table[i].a->ptr;
                hdr->table[i].a->flag = 1;
            }
        }
        if (hdr->table[i].b != 0) {
            hdr->table[i].b = (RelocB *)((u32)hdr + (u32)hdr->table[i].b);
            if (hdr->table[i].b->flag == 0) {
                hdr->table[i].b->ptr = (u32)hdr + hdr->table[i].b->ptr;
                hdr->table[i].b->flag = 1;
            }
        }
    }
}

void TEXGetPalette(s32 *arg0, s32 arg1) {
    void UnpackTexPalette(s32);
    *arg0 = fileLoadAllocEnd(arg1);
    if ((u32)*arg0 != 0) {
        UnpackTexPalette(*arg0);
    }
}

s32 TEXGet(void *arg0, s32 arg1) {
    return M2C_FIELD(arg0, s32 *, 8) + (arg1 * 8);
}

void TEXReleasePalette(s32 *arg0, s32 arg1) {
    extern char lbl_801A8760[];
    void heapFree(void *, s32);
    if ((u32)*arg0 != 0) {
        heapFree(lbl_801A8760, *arg0);
        *arg0 = 0;
    }
}

void vecFromLatLong(f32 *out, s32 x, s32 y) {
    out[0] = lbl_801FF46C[(((x + 2) >> 2) + 0x1000) & 0x3FFF] * lbl_801FF46C[(((y + 2) >> 2) + 0x1000) & 0x3FFF];
    out[1] = lbl_801FF46C[((x + 2) >> 2) & 0x3FFF];
    out[2] = lbl_801FF46C[(((x + 2) >> 2) + 0x1000) & 0x3FFF] * lbl_801FF46C[((y + 2) >> 2) & 0x3FFF];
}
