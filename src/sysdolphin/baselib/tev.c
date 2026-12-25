/* 0x8013D2A0-0x8013DFC0. File name from an assert. */
#include "common.h"

extern s32 lbl_801A5AF0[];
extern s32 tevAmbReload[2];
extern s32 tevMatReload[2];
extern void __assert(void *, int, void *);
extern void __assert(void *, int, void *);
typedef struct { s32 a; s32 b; } Pair8;
typedef struct { s32 a; s32 b; s32 flag; } Ent12;
typedef struct {
    u8 r, g, b, a;
} GXColor;
typedef struct _HSD_Chan {
    struct _HSD_Chan *next;
    s32 chan;
    u32 flags;
    GXColor amb_color;
    GXColor mat_color;
    u8 enable;
    s32 amb_src;
    s32 mat_src;
    s32 light_mask;
    s32 diff_fn;
    s32 attn_fn;
    void *aobj;
} HSD_Chan;

static Ent12 tevreg[4] = { { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 } };
static HSD_Chan prev_ch[4] = {
    { NULL, 0, 0, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, 0, 0, 0, 0, 2, 0, NULL },
    { NULL, 1, 0, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, 0, 0, 0, 0, 2, 2, NULL },
    { NULL, 2, 0, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, 0, 0, 0, 0, 2, 0, NULL },
    { NULL, 3, 0, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, 0, 0, 0, 0, 2, 2, NULL },
};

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
    s32 pad0; u32 flags; s32 stage, coord, map, color, clr_op, clr_a, clr_b, clr_c, clr_d, clr_scale, clr_bias;
    u8 clr_clamp; u8 pad35[3];
    s32 clr_out_reg, alpha_op, alpha_a, alpha_b, alpha_c, alpha_d, alpha_scale, alpha_bias;
    u8 alpha_clamp; u8 pad59[3];
    s32 alpha_out_reg, pad60, ras_swap, tex_swap, kcsel, kasel;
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
    s32 chan;
    s32 unk8;
} Node8013;
extern s32 stateNumTexGens;
extern s32 stateNumTevStages;
extern void HSD_SetupChannel(void *);
void HSD_RenderInitAllocData(void) {
    extern void HSD_ObjAllocInit(void *, s32, s32);
    extern char renderAllocData[];
    HSD_ObjAllocInit(renderAllocData, 0x1C, 4);
    HSD_ObjAllocInit(renderAllocData + 0x2C, 0x14, 4);
    HSD_ObjAllocInit(renderAllocData + 0x58, 0x30, 4);
}

void *HSD_RenderGetAllocData(void) {
    extern char renderAllocData[];
    return renderAllocData;
}

void *HSD_TevRegGetAllocData(void) {
    extern char tevRegAllocData[];
    return tevRegAllocData;
}

void *HSD_ChanGetAllocData(void) {
    extern char chanAllocData[];
    return chanAllocData;
}

void GXSetChanAmbColor(s32, GXColor);
void GXSetChanMatColor(s32, GXColor);
void GXSetChanCtrl(s32, u8, s32, s32, s32, s32, s32);

static inline s32 diffColorRGBA(GXColor *a, GXColor *b) {
    u32 *pa = (u32 *)a;
    u32 *pb = (u32 *)b;
    return *pa != *pb;
}

static inline s32 diffColorRGB(GXColor *a, GXColor *b) {
    u32 *pa = (u32 *)a;
    u32 *pb = (u32 *)b;
    return (*pa ^ *pb) & 0xFFFFFF00;
}

static inline void copyColorRGB(GXColor *dst, GXColor *src) {
    u32 *d = (u32 *)dst;
    u32 *s = (u32 *)src;
    *d = (*d & 0xFF) | (*s & 0xFFFFFF00);
}

void HSD_SetupChannel(void *arg) {
    extern s32 tevAmbReload[2];
    extern s32 tevMatReload[2];
    HSD_Chan *ch = arg;
    s32 chan;
    s32 no;
    s32 idx;
    u8 enable;

    if (ch == NULL || ch->chan == 0xFF) {
        return;
    }
    chan = ch->chan;
    no = chan & 3;
    idx = chan & 1;
    if (ch->enable != 0 && ch->amb_src == 0) {
        if (tevAmbReload[idx] != 0) {
            tevAmbReload[idx] = 0;
            GXSetChanAmbColor(idx + 4, ch->amb_color);
            prev_ch[idx].amb_color = ch->amb_color;
        } else {
            if (chan == 4 || chan == 5) {
                if (!diffColorRGBA(&ch->amb_color, &prev_ch[idx].amb_color)) goto amb_done;
                prev_ch[idx].amb_color = ch->amb_color;
            } else if (chan == 0 || chan == 1) {
                if (!diffColorRGB(&ch->amb_color, &prev_ch[idx].amb_color)) goto amb_done;
                copyColorRGB(&prev_ch[idx].amb_color, &ch->amb_color);
            } else {
                if (ch->amb_color.a == prev_ch[idx].amb_color.a) goto amb_done;
                prev_ch[idx].amb_color.a = ch->amb_color.a;
            }
            GXSetChanAmbColor(chan, ch->amb_color);
        }
    }
amb_done:
    if (ch->mat_src == 0) {
        if (tevMatReload[idx] != 0) {
            tevMatReload[idx] = 0;
            GXSetChanMatColor(idx + 4, ch->mat_color);
            prev_ch[idx].mat_color = ch->mat_color;
        } else {
            if (chan == 4 || chan == 5) {
                if (!diffColorRGBA(&ch->mat_color, &prev_ch[idx].mat_color)) goto mat_done;
                prev_ch[idx].mat_color = ch->mat_color;
            } else if (chan == 0 || chan == 1) {
                if (!diffColorRGB(&ch->mat_color, &prev_ch[idx].mat_color)) goto mat_done;
                copyColorRGB(&prev_ch[idx].mat_color, &ch->mat_color);
            } else {
                if (ch->mat_color.a == prev_ch[idx].mat_color.a) goto mat_done;
                prev_ch[idx].mat_color.a = ch->mat_color.a;
            }
            GXSetChanMatColor(chan, ch->mat_color);
        }
    }
mat_done:
    if ((enable = ch->enable) != prev_ch[no].enable || ch->amb_src != prev_ch[no].amb_src ||
        ch->mat_src != prev_ch[no].mat_src || ch->light_mask != prev_ch[no].light_mask ||
        ch->diff_fn != prev_ch[no].diff_fn || ch->attn_fn != prev_ch[no].attn_fn) {
        GXSetChanCtrl(chan, enable, ch->amb_src, ch->mat_src, ch->light_mask, ch->diff_fn, ch->attn_fn);
        prev_ch[no].enable = ch->enable;
        prev_ch[no].amb_src = ch->amb_src;
        prev_ch[no].mat_src = ch->mat_src;
        prev_ch[no].light_mask = ch->light_mask;
        prev_ch[no].diff_fn = ch->diff_fn;
        prev_ch[no].attn_fn = ch->attn_fn;
        if (chan == 4 || chan == 5) {
            prev_ch[no + 2].enable = ch->enable;
            prev_ch[no + 2].amb_src = ch->amb_src;
            prev_ch[no + 2].mat_src = ch->mat_src;
            prev_ch[no + 2].light_mask = ch->light_mask;
            prev_ch[no + 2].diff_fn = ch->diff_fn;
            prev_ch[no + 2].attn_fn = ch->attn_fn;
        }
    }
}

void HSD_StateSetNumChans(s32 arg0) {
    M2C_UNK GXSetNumChans(u8);
    extern s32 stateNumChans;
    if ((s32) stateNumChans != arg0) {
        GXSetNumChans((u8) arg0);
        stateNumChans = arg0;
    }
}

void HSD_SetupChannelAll(Node8013 *arg0) {
    extern s32 stateNumChans;
    extern s32 HSD_Channel2Num(s32);
    s32 max = 0;
    Node8013 *p = arg0;
    while (p != NULL) {
        s32 v = HSD_Channel2Num(p->chan);
        if (v > max) {
            max = v;
        }
        HSD_SetupChannel(p);
        p = p->next;
    }
    max = (u8)max;
    if (stateNumChans != max) {
        GXSetNumChans((u8)max);
        stateNumChans = max;
    }
}

void HSD_StateRegisterTexGen(void) {
    s32 v = HSD_TexCoordID2Num();
    if (v > stateNumTexGens) {
        stateNumTexGens = v;
    }
}

void HSD_StateSetNumTexGens(void) {
    GXSetNumTexGens((u8)stateNumTexGens);
    stateNumTexGens = 0;
}

void HSD_StateInitTev(void) {
    extern s32 stateNumTevStages;
    stateNumTevStages = 0;
}

s32 HSD_StateGetNumTevStages(void) {
    extern s32 stateNumTevStages;
    return stateNumTevStages;
}

s32 HSD_StateAssignTev(void) {
    s32 v = stateNumTevStages;
    stateNumTevStages = v + 1;
    return HSD_Index2TevStage(v);
}

void HSD_StateSetNumTevStages(void) {
    GXSetNumTevStages((u8)stateNumTevStages);
    stateNumTevStages = 0;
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
    GXSetTevOrder(a->stage, a->coord, a->map, a->color);
    if (a->flags == 0) {
        GXSetTevOp(a->stage, a->clr_op);
        GXSetTevSwapMode(a->stage, 0, 0);
        return;
    }
    GXSetTevColorOp(a->stage, a->clr_op, a->clr_bias, a->clr_scale, a->clr_clamp, a->clr_out_reg);
    GXSetTevColorIn(a->stage, a->clr_a, a->clr_b, a->clr_c, a->clr_d);
    GXSetTevAlphaOp(a->stage, a->alpha_op, a->alpha_bias, a->alpha_scale, a->alpha_clamp, a->alpha_out_reg);
    GXSetTevAlphaIn(a->stage, a->alpha_a, a->alpha_b, a->alpha_c, a->alpha_d);
    GXSetTevSwapMode(a->stage, a->ras_swap, a->tex_swap);
    GXSetTevKColorSel(a->stage, a->kcsel);
    GXSetTevKAlphaSel(a->stage, a->kasel);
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
    stateNumTevStages = max;
    GXSetNumTevStages((u8)stateNumTevStages);
    stateNumTevStages = 0;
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
    extern void GXSetTevColorS10(s32, Pair8);
    u32 i;
    for (i = 0; i < 4; i++) {
        if (tevreg[i].flag != 0) {
            GXSetTevColorS10(HSD_SetTevRegAll_map(i), *(Pair8 *)&tevreg[i]);
            tevreg[i].flag = 0;
        }
    }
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
    static HSD_Chan invalid_ch[4] = {
        { NULL, 0, 0, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, 0, 0, 0, 0, 2, 0, NULL },
        { NULL, 1, 0, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, 0, 0, 0, 0, 2, 2, NULL },
        { NULL, 2, 0, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, 0, 0, 0, 0, 2, 0, NULL },
        { NULL, 3, 0, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, 0, 0, 0, 0, 2, 2, NULL },
    };
    extern s32 stateNumChans;
    extern s32 tevAmbReload[2];
    extern s32 tevMatReload[2];
    memcpy(prev_ch, invalid_ch, sizeof(prev_ch));
    tevAmbReload[0] = 1;
    tevAmbReload[1] = 1;
    tevMatReload[0] = 1;
    tevMatReload[1] = 1;
    stateNumChans = -1;
}

void _HSD_StateInvalidateTevStage(void) {
    extern s32 stateNumTevStages;
    stateNumTevStages = 0;
}

void _HSD_StateInvalidateTevRegister(void) {
    tevreg[0].flag = 0;
    tevreg[1].flag = 0;
    tevreg[2].flag = 0;
    tevreg[3].flag = 0;
}

void _HSD_StateInvalidateTexCoordGen(void) {
    extern s32 stateNumTexGens;
    stateNumTexGens = 0;
}
