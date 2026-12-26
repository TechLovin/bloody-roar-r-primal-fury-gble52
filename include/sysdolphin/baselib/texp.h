#ifndef SYSDOLPHIN_BASELIB_TEXP_H
#define SYSDOLPHIN_BASELIB_TEXP_H

#include "common.h"
#include "sysdolphin/baselib/tev.h"

/*
 * Texture expressions: a material builds a graph of TEV stages and constants, which is then simplified
 * and turned into a list of HSD_TExpTevDesc.
 *
 * Types: 0 zero, 1 HSD_TE_TEV, 2 texture, 3 rasterized color, 4 HSD_TE_CNST, 5 immediate, 6 konst.
 * Selections: 1 HSD_TE_RGB, 2 to 4 one channel, 5 HSD_TE_A, 6 HSD_TE_X, 7 zero, 8 one, 9 to 15 eighths.
 * 0xFF is HSD_TE_UNDEF.
 */
struct HSD_TObj;
typedef union HSD_TExp HSD_TExp;

/* These two stand for the texture and the rasterized color of the stage. */
#define HSD_TEXP_TEX ((HSD_TExp *) -1)
#define HSD_TEXP_RAS ((HSD_TExp *) -2)

/* An input of a stage. */
typedef struct HSD_TEArg {
    /* 0x00 */ u8 type;
    /* 0x01 */ u8 sel;
    /* 0x02 */ u8 arg;
    /* 0x04 */ HSD_TExp *exp;
} HSD_TEArg;

typedef struct HSD_TETev {
    /* 0x00 */ s32 type;
    /* 0x04 */ HSD_TExp *next;
    /* 0x08 */ s32 c_ref;
    /* 0x0C */ u8 c_dst;
    /* 0x0D */ u8 c_op;
    /* 0x0E */ u8 c_clamp;
    /* 0x0F */ u8 c_bias;
    /* 0x10 */ u8 c_scale;
    /* 0x11 */ u8 c_range;
    /* 0x14 */ s32 a_ref;
    /* 0x18 */ u8 a_dst;
    /* 0x19 */ u8 a_op;
    /* 0x1A */ u8 a_clamp;
    /* 0x1B */ u8 a_bias;
    /* 0x1C */ u8 a_scale;
    /* 0x1D */ u8 a_range;
    /* 0x1E */ u8 tex_swap;
    /* 0x1F */ u8 ras_swap;
    /* 0x20 */ u8 kcsel;
    /* 0x21 */ u8 kasel;
    /* 0x24 */ HSD_TEArg c_in[4];
    /* 0x44 */ HSD_TEArg a_in[4];
    /* 0x64 */ struct HSD_TObj *tex;
    /* 0x68 */ u8 chan;
} HSD_TETev;

/* A constant: a pointer to a color (comp 1) or to one value (comp 6), of the type ctype:
 * 0 u8, 1 u16, 2 u32, 3 f32, 4 f64. */
typedef struct HSD_TECnst {
    /* 0x00 */ s32 type;
    /* 0x04 */ HSD_TExp *next;
    /* 0x08 */ void *val;
    /* 0x0C */ u8 comp;
    /* 0x0D */ u8 ctype;
    /* 0x0E */ u8 reg;
    /* 0x0F */ u8 idx;
    /* 0x10 */ u8 ref;
    /* 0x11 */ u8 range;
} HSD_TECnst;

union HSD_TExp {
    s32 type;
    HSD_TETev tev;
    HSD_TECnst cnst;
};

/* A stage made from an expression. */
typedef struct HSD_TExpTevDesc {
    /* 0x00 */ HSD_TevDesc desc;
    /* 0x74 */ struct HSD_TObj *tobj;
} HSD_TExpTevDesc;

/* Which registers are taken: the four konst colors, then the four TEV registers. */
typedef struct HSD_TExpRes {
    /* 0x00 */ s32 unk0[3];
    /* 0x0C */ struct {
        u8 color;
        u8 alpha;
    } reg[8];
    /* 0x1C */ s32 unk1C[4];
} HSD_TExpRes;

s32 HSD_TExpGetType(HSD_TExp *texp);
void HSD_TExpRef(HSD_TExp *texp, u8 sel);
void HSD_TExpUnref(HSD_TExp *texp, u8 sel);
HSD_TExp *HSD_TExpFreeList(HSD_TExp *texp_list, s32 type, s32 all);
HSD_TExp *HSD_TExpTev(HSD_TExp **texp_list);
HSD_TExp *HSD_TExpCnst(void *val, s32 comp, s32 type, HSD_TExp **texp_list);
void HSD_TExpColorOp(HSD_TExp *texp, u32 op, s8 bias, s8 scale, u8 clamp);
void HSD_TExpAlphaOp(HSD_TExp *texp, u32 op, s8 bias, s8 scale, u8 clamp);
void HSD_TExpColorIn(HSD_TExp *texp, s32 sel_a, HSD_TExp *exp_a, s32 sel_b, HSD_TExp *exp_b, s32 sel_c, HSD_TExp *exp_c, s32 sel_d, HSD_TExp *exp_d);
void HSD_TExpAlphaIn(HSD_TExp *texp, s32 sel_a, HSD_TExp *exp_a, s32 sel_b, HSD_TExp *exp_b, s32 sel_c, HSD_TExp *exp_c, s32 sel_d, HSD_TExp *exp_d);
void HSD_TExpOrder(HSD_TExp *texp, struct HSD_TObj *tex, s32 chan);
void TExp2TevDesc(HSD_TExp *texp, HSD_TExpTevDesc *tdesc, s32 *init_cprev, s32 *init_aprev);
void HSD_TExpSetupTev(HSD_TExpTevDesc *tevdesc, HSD_TExp *texp);
s32 HSD_TExpCompile(HSD_TExp *texp, HSD_TExpTevDesc **tevdesc, HSD_TExp **texp_list);
void HSD_TExpFreeTevDesc(HSD_TExpTevDesc *tevdesc);

#endif
