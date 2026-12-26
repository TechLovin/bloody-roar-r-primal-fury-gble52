/* 0x8013D2A0-0x8013DFC0. File name from an assert. */
#include "common.h"
#include "sysdolphin/baselib/debug.h"
#include "sysdolphin/baselib/objalloc.h"
#include "sysdolphin/baselib/tev.h"
#include "dolphin/gx.h"
#include "string.h"

/* a value of a TEV register that is still to be set */
typedef struct TevReg {
    /* 0x0 */ GXColorS10 color;
    /* 0x8 */ s32 dirty;
} TevReg;

static TevReg tevreg[4] = { { { 0, 0, 0, 0 }, 0 }, { { 0, 0, 0, 0 }, 0 }, { { 0, 0, 0, 0 }, 0 }, { { 0, 0, 0, 0 }, 0 } };
static HSD_Chan prev_ch[4] = {
    { NULL, 0, 0, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, 0, 0, 0, 0, 2, 0, NULL },
    { NULL, 1, 0, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, 0, 0, 0, 0, 2, 2, NULL },
    { NULL, 2, 0, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, 0, 0, 0, 0, 2, 0, NULL },
    { NULL, 3, 0, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, 0, 0, 0, 0, 2, 2, NULL },
};

static HSD_ObjAllocData renderAllocData;
static HSD_ObjAllocData tevRegAllocData;
static HSD_ObjAllocData chanAllocData;
static s32 stateNumTevStages;
static s32 stateNumTexGens;
static s32 stateNumChans;
static s32 tevAmbReload[2];
static s32 tevMatReload[2];

static inline s32 HSD_SetTevRegAll_map(s32 i) {
    switch (i) {
    case 0: return 1;
    case 1: return 2;
    case 2: return 3;
    case 3: return 0;
    }
    return 1;
}

void HSD_RenderInitAllocData(void) {
    HSD_ObjAllocInit(&renderAllocData, 0x1C, 4);
    HSD_ObjAllocInit(&tevRegAllocData, 0x14, 4);
    HSD_ObjAllocInit(&chanAllocData, 0x30, 4);
}

HSD_ObjAllocData *HSD_RenderGetAllocData(void) {
    return &renderAllocData;
}

HSD_ObjAllocData *HSD_TevRegGetAllocData(void) {
    return &tevRegAllocData;
}

HSD_ObjAllocData *HSD_ChanGetAllocData(void) {
    return &chanAllocData;
}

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

void HSD_SetupChannel(HSD_Chan *ch) {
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

void HSD_StateSetNumChans(s32 nChans) {
    if ((s32) stateNumChans != nChans) {
        GXSetNumChans((u8) nChans);
        stateNumChans = nChans;
    }
}

void HSD_SetupChannelAll(HSD_Chan *ch) {
    s32 max = 0;
    HSD_Chan *p = ch;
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

void HSD_StateRegisterTexGen(s32 unused0) {
    s32 v = HSD_TexCoordID2Num(v);
    if (v > stateNumTexGens) {
        stateNumTexGens = v;
    }
}

void HSD_StateSetNumTexGens(void) {
    GXSetNumTexGens((u8)stateNumTexGens);
    stateNumTexGens = 0;
}

void HSD_StateInitTev(void) {
    stateNumTevStages = 0;
}

s32 HSD_StateGetNumTevStages(void) {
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

void HSD_SetupTevStage(HSD_TevDesc *desc) {
    s32 pad[2]; /* needs 8 more bytes of frame here; cause unknown */
    GXSetTevOrder(desc->stage, desc->coord, desc->map, desc->color);
    if (desc->flags == 0) {
        GXSetTevOp(desc->stage, desc->clr_op);
        GXSetTevSwapMode(desc->stage, 0, 0);
        return;
    }
    GXSetTevColorOp(desc->stage, desc->clr_op, desc->clr_bias, desc->clr_scale, desc->clr_clamp, desc->clr_out_reg);
    GXSetTevColorIn(desc->stage, desc->clr_a, desc->clr_b, desc->clr_c, desc->clr_d);
    GXSetTevAlphaOp(desc->stage, desc->alpha_op, desc->alpha_bias, desc->alpha_scale, desc->alpha_clamp, desc->alpha_out_reg);
    GXSetTevAlphaIn(desc->stage, desc->alpha_a, desc->alpha_b, desc->alpha_c, desc->alpha_d);
    GXSetTevSwapMode(desc->stage, desc->ras_swap, desc->tex_swap);
    GXSetTevKColorSel(desc->stage, desc->kcsel);
    GXSetTevKAlphaSel(desc->stage, desc->kasel);
}

void HSD_SetupTevStageAll(HSD_TevDesc *desc) {
    s32 max = 0;
    HSD_TevDesc *p = desc;
    while (p != NULL) {
        s32 v = HSD_TevStage2Num(p->stage);
        if (v > max) {
            max = v;
        }
        HSD_SetupTevStage(p);
        p = p->next;
    }
    stateNumTevStages = max;
    GXSetNumTevStages((u8)stateNumTevStages);
    stateNumTevStages = 0;
}

s32 HSD_Channel2Num(s32 chan) {
    switch (chan) {
    case 0: return 1;
    case 1: return 2;
    case 2: return 1;
    case 3: return 2;
    case 4: return 1;
    case 5: return 2;
    case 0xFF: return 0;
    }
    __assert("tev.c", 0x291, "0");
    return 0;
}

s32 HSD_Index2TevStage(u32 idx) {
    switch (idx) {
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
    __assert("tev.c", 0x2C6, "0");
    return 15;
}

s32 HSD_TevStage2Index(u32 stage) {
    switch (stage) {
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
    __assert("tev.c", 0x2FB, "0");
    return 0;
}

s32 HSD_TevStage2Num(u32 stage) {
    switch (stage) {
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
    __assert("tev.c", 0x31A, "0");
    return 0;
}

void HSD_SetTevRegAll(void) {
    u32 i;
    for (i = 0; i < 4; i++) {
        if (tevreg[i].dirty != 0) {
            GXSetTevColorS10(HSD_SetTevRegAll_map(i), tevreg[i].color);
            tevreg[i].dirty = 0;
        }
    }
}

s32 HSD_TexCoordID2Num(s32 coord) {
    switch (coord) {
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
    __assert("tev.c", 0x3F3, "0");
    return 0;
}

void ChanUpdateFunc(void *obj, s32 type, HSD_ObjData *val) {
    HSD_Chan *ch = obj;
    if (ch != NULL) {
        switch (type) {
        case 5: ch->mat_color.r = 255.0 * val->fv; break;
        case 6: ch->mat_color.g = 255.0 * val->fv; break;
        case 7: ch->mat_color.b = 255.0 * val->fv; break;
        case 8: ch->mat_color.a = 255.0 * val->fv; break;
        case 9: ch->amb_color.r = 255.0 * val->fv; break;
        case 10: ch->amb_color.g = 255.0 * val->fv; break;
        case 11: ch->amb_color.b = 255.0 * val->fv; break;
        case 12: ch->amb_color.a = 255.0 * val->fv; break;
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
    memcpy(prev_ch, invalid_ch, sizeof(prev_ch));
    tevAmbReload[0] = 1;
    tevAmbReload[1] = 1;
    tevMatReload[0] = 1;
    tevMatReload[1] = 1;
    stateNumChans = -1;
}

void _HSD_StateInvalidateTevStage(void) {
    stateNumTevStages = 0;
}

void _HSD_StateInvalidateTevRegister(void) {
    tevreg[0].dirty = 0;
    tevreg[1].dirty = 0;
    tevreg[2].dirty = 0;
    tevreg[3].dirty = 0;
}

void _HSD_StateInvalidateTexCoordGen(void) {
    stateNumTexGens = 0;
}
