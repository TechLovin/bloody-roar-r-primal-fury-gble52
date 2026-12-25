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
extern void textPutPos(s16, s16);
extern void textPutColor(u32);
extern void spriteCurSetColor(s32);
extern u32 *scrGetOperand(void *, void *, s32 **, u32 *);
s32 sndRequest(s32, s32, s32, s32);
void spriteBeginCentered(s16 arg0, s32 arg1);
void spriteCurSetTex(s8 a, s8 b, s8 c);
void spriteCurSetPos(s16 arg0, s16 arg1);
void spriteCurSetSize(s16 arg0, s16 arg1);
void spriteCurClear(void);
typedef struct Obj6C { s32 f0, f4, f8, fC; void *f10; char *f14; char *f18; s32 f1C; s32 f20; } Obj6C;
typedef struct Obj6D { s32 f0; s32 f4; Obj6C ctx; } Obj6D;
typedef struct GSt { s32 pad0[4]; s32 f10; u8 pad14[0x40]; s32 f54; } GSt;
extern GSt lbl_801AAFF8;
extern s32 txgLoad(s32, s32);
extern u32 lbl_801A8C34[];
extern s32 aramFileSetCacheFlags(s32);
extern s32 packOpen(void *, s32);
extern s32 packClose(s32);
extern s32 texIdSet(s32, s32);
void *fn_8006C780(s32 arg0, s32 arg1, s32 arg2);
extern void fn_8006C8D0(Obj6D *, s32, s32, s32);
extern s32 fn_8006D0BC();
extern void *assetLoad(s32, s32);
extern u32 assetFree(u32 *);
extern char lbl_801A8760[];
extern int heapAlloc();
s32 *taskCreate(s32, void *, s32);
extern s32 dbgPrintf(const char *, ...);
extern u8 lbl_801A8D78[];
extern s16 lbl_801AA12C[];
extern s16 lbl_801AA1F8[];
extern s16 lbl_801AA188[];
u8 frameWait(void);
void frameDraw(void);
void *memset(void *, int, unsigned long);
void heapFree();
int heapAlloc();
s32 *taskCreateFirst(s32 arg0, void *arg1, s32 arg2);
s32 *taskCreate(s32 arg0, void *arg1, s32 arg2);
void taskRunAll(void);
void taskDelete();
s32 dbgPrintf(const char *fmt, ...);
void padUpdate(void);
void sysCheckReset(void);
extern void heapFree(void *, s32);
s32 aramFileSetCacheFlags(s32 arg0);
s32 packOpen(void *arg0, s32 flags);
s32 packClose(s32 arg0);
u32 assetFree(u32 *arg0);
void *assetLoad(s32 arg0, s32 flags);
s32 txgLoad(s32 arg0, s32 arg1);
extern s16 lbl_801AA12C[];
extern s16 lbl_801AA188[];
extern u8 lbl_801A8C74[];
extern void *memset(void *, int, u32);
extern void textPutPos(s16, s16);
extern void textPutColor(u32);
extern void fn_800B1A68(s16, u16);
extern void fn_800B1B6C(u32, f32, f32, f32);
void textPutFlagsOr(u32);
void textPutColor(u32);
void textPutSize(u8, u8);
void textPutPos(s16, s16);
void textPutString(const char *);
void textPutFlagsAnd(u32);
extern s32 aramFileSetCacheFlags(s32);
extern s32 packOpen(void *, s32);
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
        s32 next;
        b = next = *cp;
        if (next >= 0) {
            (*cp)++;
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
        aramFileSetCacheFlags(0x2000);
        ioff = packOpen("fpack/game0003.fpk", 0);
        texIdSet(txgLoad((s32)"game/0160.txg", 0x800), 0x69);
        packClose(ioff);
    }
    aramFileSetCacheFlags(0);
    d = lbl_801A8D78;
    state = (s32 *)(d + 0x4c);
    *(s32 *)(d + 0x4c) = 0;
    *(s32 *)(d + 0x50) = 0;
    while (*state >= 0) {
        *(s32 *)(d + 0x3c) = 0;
        frameWait();
        sysCheckReset();
        padUpdate();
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
                    sndRequest(0x300, 1, 0x7f00, 0);
                    fn_800B1B6C(0, 255.0f, 0.0f, 12.0f);
                    fn_800B1B6C(1, 0.0f, 0.0f, 0.0f);
                    fn_800B1A68(0, 4);
                }
                if ((fn_800B1C88() & 1) && (lbl_801A8C34[10] & 0x100)) {
                    sndRequest(0x300, 6, 0x7f00, 0);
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
                    sndRequest(0x300, 1, 0x7f00, 0);
                    fn_800B1B6C(0, 255.0f, 0.0f, 12.0f);
                    fn_800B1B6C(1, 0.0f, 0.0f, 0.0f);
                    fn_800B1A68(0, 4);
                }
                if ((fn_800B1C88() & 1) && (lbl_801A8C34[10] & 0x100)) {
                    sndRequest(0x300, 6, 0x7f00, 0);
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
            textPutColor(-1);
            textPutFlagsOr(0x13);
            textPutSize(0x18, 0x18);
            textPutPos(0x10, 0x96);
            if (str != 0) {
                textPutString(str);
            }
            textPutSize(0x16, 0x16);
            textPutPos(0x10, 0x12c);
            textPutString("Press the A Button.\n");
            textPutFlagsAnd(-4);
            textPutFlagsAnd(-0x31);
            spriteBeginCentered(0x69, 4);
            spriteCurSetTex(0, 0, 0);
            spriteCurSetPos(0x140, 0xf0);
            spriteCurSetColor(0x841f00ff);
            spriteCurSetSize(0x280, 0x1e0);
            spriteCurClear();
        }
        taskRunAll();
        frameDraw();
    }
    return 1;
}

void *fn_8006C658(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    Obj6D *p = (Obj6D *)taskCreate(arg2, fn_8006D0BC, 0x2C);
    if (p == NULL) {
        return NULL;
    }
    p->f0 = 0;
    p->f4 = arg3;
    fn_8006C8D0(p, arg0, 0, arg1);
    return p;
}

s32 *taskCreateFirst(s32, void *, s32);
void *fn_8006C6EC(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    Obj6D *p = (Obj6D *)taskCreateFirst(arg2, fn_8006D0BC, 0x2C);
    if (p == NULL) {
        return NULL;
    }
    p->f0 = 0;
    p->f4 = arg3;
    fn_8006C8D0(p, arg0, 0, arg1);
    return p;
}

void *fn_8006C780(s32 arg0, s32 arg1, s32 arg2) {
    Obj6D *p = (Obj6D *)taskCreate(arg1, fn_8006D0BC, 0x2C);
    char *q;
    if (p == NULL) {
        return NULL;
    }
    p->f0 = 0;
    p->f4 = arg2;
    q = assetLoad(arg0, 0x10);
    if (q == NULL) {
        taskDelete(p);
        return NULL;
    }
    fn_8006C8D0(p, *(s32 *)(q + 0x3C), (s32)q, 0);
    return p;
}

void *fn_8006C828(s32 arg0, s32 arg1, s32 arg2) {
    Obj6D *p = (Obj6D *)taskCreateFirst(arg1, fn_8006D0BC, 0x2C);
    char *q;
    if (p == NULL) {
        return NULL;
    }
    p->f0 = 0;
    p->f4 = arg2;
    q = assetLoad(arg0, 0x10);
    if (q == NULL) {
        taskDelete(p);
        return NULL;
    }
    fn_8006C8D0(p, *(s32 *)(q + 0x3C), (s32)q, 0);
    return p;
}

typedef struct Slot6C {
    u8 pad0[0x2C];
    s32 f2C;
    s32 f30;
    void *f34;
    s32 f38;
    Obj6C ctx;
} Slot6C;
void fn_8006CA4C(Obj6C *o, s32 a, s32 b, s32 c);
void fn_8006C8D0(Obj6D *task, s32 arg1, s32 arg2, s32 arg3) {
    s32 *p = (s32 *)(arg1 + arg3);
    Obj6C *q = &task->ctx;
    Slot6C *r;
    int i;
    q->f20 = arg1;
    q->f1C = arg2;
    fn_8006CA4C(q, p[0], p[1], p[2]);
    for (i = 1; i < q->f4; i++) {
        ((Slot6C *)q->f10)[i].ctx.f20 = (s32)(q->f18 + q->fC * (q->f4 - i) * 4);
    }
    r = (Slot6C *)q->f10;
    for (i = 0; i < 0x17; i++) {
        ((s32 *)r)[i] = 0;
    }
    r->f34 = task;
    r->ctx.f0 = q->f0;
    r->ctx.f4 = q->f4;
    r->ctx.f8 = q->f8;
    r->ctx.fC = q->fC;
    r->ctx.f10 = q->f10;
    r->ctx.f14 = q->f14;
    r->ctx.f18 = q->f18;
    r->ctx.f1C = q->f1C;
    r->ctx.f20 = q->f20;
    r->f2C = 0x100;
    ((Slot6C *)q->f10)[1].ctx.f1C = (s32)(p + 4);
}

void fn_8006CA4C(Obj6C *o, s32 a, s32 b, s32 c) {
    o->f4 = a + 1;
    o->f8 = b;
    o->fC = c;
    o->f0 = o->f8 + ((u32)(o->f4 * 0x60) >> 2) + o->fC * (o->f4 - 1);
    o->f10 = (void *)heapAlloc(lbl_801A8760, o->f0 << 2);
    o->f14 = (char *)o->f10 + ((o->f4 * 0x60) & ~3);
    o->f18 = o->f14 + o->f8 * 4;
    memset(o->f10, 0, (o->f4 * 0x60) & ~3);
}

void fn_8006CB08(void *arg0, s32 arg1) {
    char *t = *(char **)((char *)arg0 + 0x10);
    if (*(s32 *)(t + 0x30) <= 0 && (*(s32 *)(t + 8) & 4)) {
        dbgPrintf((const char *)arg1);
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

u32 *scrGetOperand(void *arg0, void *arg1, s32 **arg2, u32 *arg3) {
    s32 idx = arg3[0] & 0xFF;
    if (idx & 0x40) {
        idx = idx & 0x3F;
        if (idx < 0x18) {
            *(s32 *)arg2 = ((s32 *)arg1)[idx];
        } else if (idx < 0x30) {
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
        if (idx < 0x18) {
            *(s32 *)arg2 = ((s32 *)arg1)[idx];
        } else if (idx < 0x30) {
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
    } else if (idx < 0x18) {
        *(s32 *)arg2 = (s32)((s32 *)arg1 + idx);
        arg3 += 1;
    } else if (idx < 0x30) {
        *(s32 *)arg2 = (s32)(*(s32 **)((u8 *)arg0 + 0x10) + (idx - 0x18));
        arg3 += 1;
    } else {
        arg3 = (u32 *)(fn_8006CB54(idx, (s32 *)arg2, (s32)arg3) + 4);
    }
    return arg3;
}

u32 *scrGetTwoOperands(void *arg0, void *arg1, s32 **arg2, s32 **arg3, u32 *arg4) {
    s32 idx = (arg4[0] >> 8) & 0xFF;
    u32 w;
    s32 r5;
    if (idx & 0x40) {
        idx = idx & 0x3F;
        if (idx < 0x18) {
            *(s32 *)arg2 = ((s32 *)arg1)[idx];
        } else if (idx < 0x30) {
            *(s32 *)arg2 = (*(s32 **)((u8 *)arg0 + 0x10) + idx)[-24];
        } else {
            fn_8006CB54(idx, (s32 *)arg2, (s32)(arg4 + 1));
        }
        *(s32 *)arg2 += arg4[1];
        arg4 += 2;
        idx = arg4[0] >> 24;
    } else if (idx & 0x80) {
        idx = idx & 0x3F;
        if (idx < 0x18) {
            *(s32 *)arg2 = ((s32 *)arg1)[idx];
        } else if (idx < 0x30) {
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
    } else if (idx < 0x18) {
        *(s32 *)arg2 = (s32)((s32 *)arg1 + idx);
        idx = arg4[0] & 0xFF;
    } else if (idx < 0x30) {
        *(s32 *)arg2 = (s32)(*(s32 **)((u8 *)arg0 + 0x10) + (idx - 0x18));
        idx = arg4[0] & 0xFF;
    } else {
        arg4 = (u32 *)fn_8006CB54(idx, (s32 *)arg2, (s32)arg4);
        idx = arg4[1] >> 24;
        arg4 += 1;
    }
    if (idx & 0x40) {
        idx = idx & 0x3F;
        if (idx < 0x18) {
            *(s32 *)arg3 = ((s32 *)arg1)[idx];
        } else if (idx < 0x30) {
            *(s32 *)arg3 = (*(s32 **)((u8 *)arg0 + 0x10) + idx)[-24];
        } else {
            fn_8006CB54(idx, (s32 *)arg3, (s32)(arg4 + 1));
        }
        *(s32 *)arg3 += arg4[1];
        arg4 += 2;
    } else if (idx & 0x80) {
        idx = idx & 0x3F;
        if (idx < 0x18) {
            *(s32 *)arg3 = ((s32 *)arg1)[idx];
        } else if (idx < 0x30) {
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
    } else if (idx < 0x18) {
        *(s32 *)arg3 = (s32)((s32 *)arg1 + idx);
        arg4 += 1;
    } else if (idx < 0x30) {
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
            assetFree(p->f24);
        }
        p->f24 = NULL;
        p->f28 = 0;
        if (p->f18 != NULL) {
            heapFree(lbl_801A8760, (s32)p->f18);
        }
        p->f18 = NULL;
        taskDelete(p);
    }
    return 0;
}

typedef u32 *(*Fn6D1D8Handler)(Fn6D1D8Obj *, Fn6D1D8Slot *, u32 *);
int fn_8006D1D8(Fn6D1D8Obj *obj) {
    extern Fn6D1D8Handler lbl_801856A8[];
    Fn6D1D8Ctx *ctx = obj->unk10;
    Fn6D1D8Handler *tbl = lbl_801856A8;
    Fn6D1D8Slot *slot;
    u32 *h;
    s32 i;
    s32 count = 0;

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
        slot = (Fn6D1D8Slot *)ctx + 1;
        if (ctx->unkC != 0 && (h = ctx->unk14) != 0) {
            do {
                h = tbl[*h >> 24](obj, slot, h);
            } while (h != 0);
            obj->unk10->unkC = 0;
        }
    }
    ctx = obj->unk10;
    slot = (Fn6D1D8Slot *)ctx + 1;
    h = slot->unk4;
    if (h != 0) {
        ctx->unk4 = -0x1FFFF;
        do {
            h = tbl[*h >> 24](obj, slot, h);
        } while (h != 0);
    }
    for (i = 1; i < obj->unk4; i++) {
        ctx = obj->unk10;
        slot = (Fn6D1D8Slot *)ctx + i;
        if ((ctx->unk8 & 1) && lbl_801AA1F8[0] != 0) {
            count++;
        } else {
            h = slot->unk58;
            if (h != 0) {
                count++;
                if (slot->unk0 <= 0 || (slot->unk0 -= ctx->unk2C, slot->unk0 / 256 <= 0)) {
                    obj->unk10->unk4 = i;
                    while (TRUE) {
                        h = tbl[*h >> 24](obj, slot, h);
                        if (h == 0) {
                            if (slot->unk58 == 0) count--;
                            break;
                        }
                        slot->unk58 = h;
                    }
                }
            }
        }
        if (i != 1) {
            h = slot->unk4;
            if (h != 0) {
                obj->unk10->unk4 = i - 0x20000;
                do {
                    h = tbl[*h >> 24](obj, slot, h);
                } while (h != 0);
            }
        }
    }
    obj->unk10->unk1C++;
    return count;
}

static inline u32 *runCommands(Fn6D1D8Obj *obj, Fn6D1D8Slot *slot, u32 *cmd) {
    extern u8 lbl_801856A8[];
    do {
        cmd = (*(Fn6D1D8Handler *)(lbl_801856A8 + ((*cmd >> 22) & 0x3FC)))(obj, slot, cmd);
    } while (cmd != NULL);
    return cmd;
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

u32 *fn_8006D558(Fn6D1D8Obj *obj) {
    Fn6D1D8Ctx *ctx = obj->unk10;
    Fn6D1D8Slot *slot;
    u32 *h;

    ctx->unkC = 0;
    if (ctx->unk10 & 0x200) {
        ctx->unkC = 0x200;
        obj->unk10->unk4 = 0xFFFC0001;
        ctx = obj->unk10;
        slot = (Fn6D1D8Slot *)ctx + 1;
        if ((h = ctx->unk14) != NULL) {
            h = runCommands(obj, slot, h);
        }
    }
    return h;
}
