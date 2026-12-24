/* 0x8013D2A0-0x8013DFC0. File name from an assert. */
#include "common.h"

extern s32 lbl_801A5AF0[];
extern s32 lbl_801FFEAC[2];
extern s32 lbl_801FFEB4[2];
void GXSetChanAmbColor(s32, u32 *);
void GXSetChanMatColor(s32, u32 *);
extern void __assert(void *, int, void *);
extern void __assert(void *, int, void *);
extern void __assert(void *, int, void *);
typedef struct { s32 a; s32 b; } Pair8;
typedef struct { s32 a; s32 b; s32 flag; } Ent12;

static inline s32 HSD_SetTevRegAll_map(s32 i) {
    switch (i) {
    case 0: return 1;
    case 1: return 2;
    case 2: return 3;
    case 3: return 0;
    }
    return 1;
}

void __assert(void *, int, void *);
extern void *memcpy(void *, const void *, u32);
void HSD_ObjAllocInit(void *, int, int);
typedef struct {
    s32 pad0; u32 f4; s32 f8, fC, f10, f14, f18, f1C, f20, f24, f28, f2C, f30;
    u8 f34; u8 pad35[3];
    s32 f38, f3C, f40, f44, f48, f4C, f50, f54;
    u8 f58; u8 pad59[3];
    s32 f5C, pad60, f64, f68, f6C, f70;
} S_8013D7D8;
s32 HSD_Index2TevStage(u32);
s32 HSD_TexCoordID2Num();
void HSD_StateSetNumTexGens(void);
s32 HSD_StateGetNumTevStages(void);
s32 HSD_StateAssignTev(void);
void HSD_StateSetNumTevStages(void);
void HSD_SetupTevStage(S_8013D7D8 *);
void HSD_SetTevRegAll(void);
typedef struct Node8013 {
    struct Node8013 *next;
    s32 unk4;
    s32 unk8;
} Node8013;
extern s32 lbl_801FFEA4;
extern s32 lbl_801FFEA0;
extern void HSD_SetupChannel(void *);
void HSD_RenderInitAllocData(void) {
    extern void HSD_ObjAllocInit(void *, s32, s32);
    extern char lbl_801F9918[];
    HSD_ObjAllocInit(lbl_801F9918, 0x1C, 4);
    HSD_ObjAllocInit(lbl_801F9918 + 0x2C, 0x14, 4);
    HSD_ObjAllocInit(lbl_801F9918 + 0x58, 0x30, 4);
}

void *HSD_RenderGetAllocData(void) {
    extern char lbl_801F9918[];
    return lbl_801F9918;
}

void *HSD_TevRegGetAllocData(void) {
    extern char lbl_801F9944[];
    return lbl_801F9944;
}

void *HSD_ChanGetAllocData(void) {
    extern char lbl_801F9970[];
    return lbl_801F9970;
}

void GXSetChanAmbColor(s32, u32 *);
void GXSetChanMatColor(s32, u32 *);
void GXSetChanCtrl(s32, s32, s32, s32, s32, s32);
void HSD_SetupChannel(void *arg) {
    extern s32 lbl_801A5AF0[];
    extern s32 lbl_801FFEAC[2];
    extern s32 lbl_801FFEB4[2];
    char *p = arg;
    char *base = (char *)lbl_801A5AF0;
    u32 sp[4];
    s32 pad[11];
    s32 idx;
    s32 idx2;
    s32 id;
    char *e;
    u32 o;
    if (p == NULL) return;
    id = *(s32 *)(p + 4);
    if (id == 0xFF) return;
    idx = id & 1;
    idx2 = id & 3;
    if (*(u8 *)(p + 0x14) != 0 && *(s32 *)(p + 0x18) == 0) {
        s32 *f = &lbl_801FFEAC[idx];
        if (*f != 0) {
            *f = 0;
            sp[3] = *(u32 *)(p + 0xC);
            GXSetChanAmbColor(idx + 4, &sp[3]);
            e = base + idx * 0x30;
            *(u32 *)(e + 0x3C) = *(u32 *)(p + 0xC);
        } else if ((u32)(id - 4) <= 1) {
            u32 v = *(u32 *)(p + 0xC);
            e = base + idx * 0x30;
            if (v != *(u32 *)(e + 0x3C)) {
                *(u32 *)(e + 0x3C) = v;
                goto l1;
            }
        } else if ((u32)id <= 1) {
            u32 v = *(u32 *)(p + 0xC);
            e = base + idx * 0x30;
            o = *(u32 *)(e + 0x3C);
            if ((v ^ o) & 0xFFFFFF00) {
                *(u32 *)(e + 0x3C) = (v & 0xFFFFFF00) | (o & 0xFF);
                goto l1;
            }
        } else {
            u8 v = *(u8 *)(p + 0xF);
            e = base + idx * 0x30;
            if (v != *(u8 *)(e + 0x3F)) {
                *(u8 *)(e + 0x3F) = v;
            l1:
                sp[2] = *(u32 *)(p + 0xC);
                GXSetChanAmbColor(id, &sp[2]);
            }
        }
    }
    if (*(s32 *)(p + 0x1C) == 0) {
        s32 *f = &lbl_801FFEB4[idx];
        if (*f != 0) {
            *f = 0;
            sp[1] = *(u32 *)(p + 0x10);
            GXSetChanMatColor(idx + 4, &sp[1]);
            e = base + idx * 0x30;
            *(u32 *)(e + 0x40) = *(u32 *)(p + 0x10);
        } else if ((u32)(id - 4) <= 1) {
            u32 v = *(u32 *)(p + 0x10);
            e = base + idx * 0x30;
            if (v != *(u32 *)(e + 0x40)) {
                *(u32 *)(e + 0x40) = v;
                goto l2;
            }
        } else if ((u32)id <= 1) {
            u32 v = *(u32 *)(p + 0x10);
            e = base + idx * 0x30;
            o = *(u32 *)(e + 0x40);
            if ((v ^ o) & 0xFFFFFF00) {
                *(u32 *)(e + 0x40) = (v & 0xFFFFFF00) | (o & 0xFF);
                goto l2;
            }
        } else {
            u8 v = *(u8 *)(p + 0x13);
            e = base + idx * 0x30;
            if (v != *(u8 *)(e + 0x43)) {
                *(u8 *)(e + 0x43) = v;
            l2:
                sp[0] = *(u32 *)(p + 0x10);
                GXSetChanMatColor(id, &sp[0]);
            }
        }
    }
    idx2 *= 0x30;
    e = base + idx2;
    if (*(u8 *)(p + 0x14) != *(u8 *)(e + 0x44) ||
        *(s32 *)(p + 0x18) != *(s32 *)(e + 0x48) ||
        *(s32 *)(p + 0x1C) != *(s32 *)(e + 0x4C) ||
        *(s32 *)(p + 0x20) != *(s32 *)(e + 0x50) ||
        *(s32 *)(p + 0x24) != *(s32 *)(e + 0x54) ||
        *(s32 *)(p + 0x28) != *(s32 *)(e + 0x58)) {
        GXSetChanCtrl(id, *(s32 *)(p + 0x18), *(s32 *)(p + 0x1C), *(s32 *)(p + 0x20), *(s32 *)(p + 0x24), *(s32 *)(p + 0x28));
        *(u8 *)(e + 0x44) = *(u8 *)(p + 0x14);
        *(s32 *)(e + 0x48) = *(s32 *)(p + 0x18);
        *(s32 *)(e + 0x4C) = *(s32 *)(p + 0x1C);
        *(s32 *)(e + 0x50) = *(s32 *)(p + 0x20);
        *(s32 *)(e + 0x54) = *(s32 *)(p + 0x24);
        *(s32 *)(e + 0x58) = *(s32 *)(p + 0x28);
        if ((u32)(id - 4) <= 1) {
            *(u8 *)(e + 0xA4) = *(u8 *)(p + 0x14);
            *(s32 *)(e + 0xA8) = *(s32 *)(p + 0x18);
            *(s32 *)(e + 0xAC) = *(s32 *)(p + 0x1C);
            *(s32 *)(e + 0xB0) = *(s32 *)(p + 0x20);
            *(s32 *)(e + 0xB4) = *(s32 *)(p + 0x24);
            *(s32 *)(e + 0xB8) = *(s32 *)(p + 0x28);
        }
    }
}

void HSD_StateSetNumChans(s32 arg0) {
    M2C_UNK GXSetNumChans(u8);
    extern s32 lbl_801FFEA8;
    if ((s32) lbl_801FFEA8 != arg0) {
        GXSetNumChans((u8) arg0);
        lbl_801FFEA8 = arg0;
    }
}

void HSD_SetupChannelAll(Node8013 *arg0) {
    extern s32 lbl_801FFEA8;
    extern s32 HSD_Channel2Num(s32);
    s32 max = 0;
    Node8013 *p = arg0;
    while (p != NULL) {
        s32 v = HSD_Channel2Num(p->unk4);
        if (v > max) {
            max = v;
        }
        HSD_SetupChannel(p);
        p = p->next;
    }
    max = (u8)max;
    if (lbl_801FFEA8 != max) {
        GXSetNumChans((u8)max);
        lbl_801FFEA8 = max;
    }
}

void HSD_StateRegisterTexGen(void) {
    s32 v = HSD_TexCoordID2Num();
    if (v > lbl_801FFEA4) {
        lbl_801FFEA4 = v;
    }
}

void HSD_StateSetNumTexGens(void) {
    GXSetNumTexGens((u8)lbl_801FFEA4);
    lbl_801FFEA4 = 0;
}

void HSD_StateInitTev(void) {
    extern s32 lbl_801FFEA0;
    lbl_801FFEA0 = 0;
}

s32 HSD_StateGetNumTevStages(void) {
    extern s32 lbl_801FFEA0;
    return lbl_801FFEA0;
}

s32 HSD_StateAssignTev(void) {
    s32 v = lbl_801FFEA0;
    lbl_801FFEA0 = v + 1;
    return HSD_Index2TevStage(v);
}

void HSD_StateSetNumTevStages(void) {
    GXSetNumTevStages((u8)lbl_801FFEA0);
    lbl_801FFEA0 = 0;
}

void GXSetTevOp(s32, s32);
void GXSetTevColorIn(s32, s32, s32, s32, s32);
void GXSetTevAlphaIn(s32, s32, s32, s32, s32);
void GXSetTevColorOp(s32, s32, s32, s32, u8, s32);
void GXSetTevAlphaOp(s32, s32, s32, s32, u8, s32);
void GXSetTevKColorSel(s32, s32);
void GXSetTevKAlphaSel(s32, s32);
void GXSetTevSwapMode(s32, s32, s32);
void GXSetTevOrder(s32, s32, s32, s32);
void HSD_SetupTevStage(S_8013D7D8 *a) {
    s32 pad[2];
    GXSetTevOrder(a->f8, a->fC, a->f10, a->f14);
    if (a->f4 == 0) {
        GXSetTevOp(a->f8, a->f18);
        GXSetTevSwapMode(a->f8, 0, 0);
        return;
    }
    GXSetTevColorOp(a->f8, a->f18, a->f30, a->f2C, a->f34, a->f38);
    GXSetTevColorIn(a->f8, a->f1C, a->f20, a->f24, a->f28);
    GXSetTevAlphaOp(a->f8, a->f3C, a->f54, a->f50, a->f58, a->f5C);
    GXSetTevAlphaIn(a->f8, a->f40, a->f44, a->f48, a->f4C);
    GXSetTevSwapMode(a->f8, a->f64, a->f68);
    GXSetTevKColorSel(a->f8, a->f6C);
    GXSetTevKAlphaSel(a->f8, a->f70);
}

extern s32 HSD_TevStage2Num(u32);

#pragma push
#pragma dont_inline on
void HSD_SetupTevStageAll(Node8013 *arg0) {
    s32 max = 0;
    Node8013 *p = arg0;
    while (p != NULL) {
        s32 v = HSD_TevStage2Num(p->unk8);
        if (v > max) {
            max = v;
        }
        HSD_SetupTevStage((S_8013D7D8 *)p);
        p = p->next;
    }
    lbl_801FFEA0 = max;
    GXSetNumTevStages((u8)lbl_801FFEA0);
    lbl_801FFEA0 = 0;
}
#pragma pop

s32 HSD_Channel2Num(s32 arg0) {
    extern u8 lbl_801FF088;
    extern u8 lbl_801FF090;
    switch (arg0) {
    case 0: return 1;
    case 1: return 2;
    case 2: return 1;
    case 3: return 2;
    case 4: return 1;
    case 5: return 2;
    case 0xFF: return 0;
    }
    __assert(&lbl_801FF088, 0x291, &lbl_801FF090);
    return 0;
}

s32 HSD_Index2TevStage(u32 arg0) {
    extern u8 lbl_801FF088;
    extern u8 lbl_801FF090;
    switch (arg0) {
    case 0: return 0;
    case 1: return 1;
    case 2: return 2;
    case 3: return 3;
    case 4: return 4;
    case 5: return 5;
    case 6: return 6;
    case 7: return 7;
    case 8: return 8;
    case 9: return 9;
    case 10: return 10;
    case 11: return 11;
    case 12: return 12;
    case 13: return 13;
    case 14: return 14;
    case 15: return 15;
    }
    __assert(&lbl_801FF088, 0x2C6, &lbl_801FF090);
    return 15;
}

s32 HSD_TevStage2Index(u32 arg0) {
    extern u8 lbl_801FF088;
    extern u8 lbl_801FF090;
    switch (arg0) {
    case 0: return 0;
    case 1: return 1;
    case 2: return 2;
    case 3: return 3;
    case 4: return 4;
    case 5: return 5;
    case 6: return 6;
    case 7: return 7;
    case 8: return 8;
    case 9: return 9;
    case 10: return 10;
    case 11: return 11;
    case 12: return 12;
    case 13: return 13;
    case 14: return 14;
    case 15: return 15;
    }
    __assert(&lbl_801FF088, 0x2FB, &lbl_801FF090);
    return 0;
}

s32 HSD_TevStage2Num(u32 arg0) {
    extern u8 lbl_801FF088;
    extern u8 lbl_801FF090;
    switch (arg0) {
    case 0: return 1;
    case 1: return 2;
    case 2: return 3;
    case 3: return 4;
    case 4: return 5;
    case 5: return 6;
    case 6: return 7;
    case 7: return 8;
    case 8: return 9;
    case 9: return 10;
    case 10: return 11;
    case 11: return 12;
    case 12: return 13;
    case 13: return 14;
    case 14: return 15;
    case 15: return 16;
    }
    __assert(&lbl_801FF088, 0x31A, &lbl_801FF090);
    return 0;
}

void HSD_SetTevRegAll(void) {
    extern s32 lbl_801A5AF0[];
    extern void GXSetTevColorS10(s32, Pair8 *);
    Pair8 tmp;
    Pair8 *q = &tmp;
    Ent12 *p = (Ent12 *)lbl_801A5AF0;
    u32 i = 0;
    do {
        if (p->flag != 0) {
            s32 r = HSD_SetTevRegAll_map(i);
            q->a = p->a;
            q->b = p->b;
            GXSetTevColorS10(r, q);
            p->flag = 0;
        }
        i++;
        p++;
    } while (i < 4);
}

s32 HSD_TexCoordID2Num(s32 arg0) {
    extern u8 lbl_801FF088;
    extern u8 lbl_801FF090;
    switch (arg0) {
    case 0: return 1;
    case 1: return 2;
    case 2: return 3;
    case 3: return 4;
    case 4: return 5;
    case 5: return 6;
    case 6: return 7;
    case 7: return 8;
    case 0xFF: return 0;
    }
    __assert(&lbl_801FF088, 0x3F3, &lbl_801FF090);
    return 0;
}

void ChanUpdateFunc(u8 *o, s32 idx, f32 *v) {
    if (o != NULL) {
        switch (idx) {
        case 5: o[0x10] = 255.0 * *v; break;
        case 6: o[0x11] = 255.0 * *v; break;
        case 7: o[0x12] = 255.0 * *v; break;
        case 8: o[0x13] = 255.0 * *v; break;
        case 9: o[0xc] = 255.0 * *v; break;
        case 10: o[0xd] = 255.0 * *v; break;
        case 11: o[0xe] = 255.0 * *v; break;
        case 12: o[0xf] = 255.0 * *v; break;
        }
    }
}

void _HSD_StateInvalidateColorChannel(void) {
    extern u8 lbl_801A5B20[];
    extern u8 lbl_801A5CC0[];
    extern s32 lbl_801FFEA8;
    extern s32 lbl_801FFEAC[2];
    extern s32 lbl_801FFEB4[2];
    memcpy(lbl_801A5B20, lbl_801A5CC0, 0xC0);
    lbl_801FFEAC[0] = 1;
    lbl_801FFEAC[1] = 1;
    lbl_801FFEB4[0] = 1;
    lbl_801FFEB4[1] = 1;
    lbl_801FFEA8 = -1;
}

void _HSD_StateInvalidateTevStage(void) {
    extern s32 lbl_801FFEA0;
    lbl_801FFEA0 = 0;
}

void _HSD_StateInvalidateTevRegister(void) {
    extern s32 lbl_801A5AF0[];
    lbl_801A5AF0[2] = 0;
    lbl_801A5AF0[5] = 0;
    lbl_801A5AF0[8] = 0;
    lbl_801A5AF0[11] = 0;
}

void _HSD_StateInvalidateTexCoordGen(void) {
    extern s32 lbl_801FFEA4;
    lbl_801FFEA4 = 0;
}
