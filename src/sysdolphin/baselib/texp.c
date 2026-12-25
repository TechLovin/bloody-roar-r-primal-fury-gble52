/* 0x8015B534-0x8015E0D0. File name from an assert. */
#include "common.h"

#include <dolphin/gx/GXStruct.h>
#include "sysdolphin/baselib/class.h"
#include "sysdolphin/baselib/debug.h"
#include "sysdolphin/baselib/state.h"
#include "sysdolphin/baselib/tev.h"
#include "sysdolphin/baselib/texp.h"
#include "sysdolphin/baselib/texpdag.h"
#include "sysdolphin/baselib/tobj.h"
#include "string.h"
#include "dolphin/gx.h"

#define CLAMP_U8(v) ((v) > 0xFF ? 0xFF : (v) < 0 ? 0 : (v))

extern s32 lbl_801FF370;
extern s32 lbl_801FF378;
extern s32 lbl_801A77F0[];
extern s32 lbl_801A77C8[];
extern s32 lbl_801FF384;
s32 HSD_TExpGetType(HSD_TExp *texp) {
    if (texp == NULL) {
        return 0;
    }
    if (texp == HSD_TEXP_TEX) {
        return 2;
    }
    if (texp == HSD_TEXP_RAS) {
        return 3;
    }
    return texp->type;
}

void HSD_TExpRef(HSD_TExp *texp, u8 sel) {
    switch (HSD_TExpGetType(texp)) {
    case 1:
        if (sel == 1) {
            texp->tev.c_ref++;
        } else {
            texp->tev.a_ref++;
        }
        return;
    case 4:
        texp->cnst.ref++;
        return;
    }
}

void HSD_TExpUnref(HSD_TExp *texp, u8 sel) {
    HSD_TETev *tev = (HSD_TETev *) texp;
    HSD_TECnst *cnst = (HSD_TECnst *) texp;
    s32 i;

    switch (HSD_TExpGetType(texp)) {
    case 1:
        if (sel == 1) {
            if (tev->c_ref != 0) {
                tev->c_ref--;
            }
        } else {
            if (tev->a_ref != 0) {
                tev->a_ref--;
            }
        }
        if (tev->c_ref == 0 && tev->a_ref == 0) {
            for (i = 0; i < 4; i++) {
                HSD_TExpUnref(tev->c_in[i].exp, tev->c_in[i].sel);
                HSD_TExpUnref(tev->a_in[i].exp, tev->a_in[i].sel);
            }
        }
        break;
    case 4:
        if (cnst->ref != 0) {
            cnst->ref--;
        }
        break;
    }
}

extern s32 lbl_801FF380;
static inline void HSD_TExpFree(HSD_TExp *texp) {
    switch (HSD_TExpGetType(texp)) {
    case 1:
        hsdFreeMemPiece(texp, sizeof(HSD_TETev));
        break;
    case 4:
        hsdFreeMemPiece(texp, sizeof(HSD_TECnst));
        break;
    }
}

HSD_TExp *HSD_TExpFreeList(HSD_TExp *texp_list, s32 type, s32 all) {
    HSD_TExp **link = &texp_list;
    HSD_TExp *texp;
    HSD_TExp *next;
    if (all) {
        while (*link != NULL) {
            texp = *link;
            if (type == 7 || type == texp->type) {
                switch (texp->type) {
                case 1:
                    next = texp->tev.next;
                    HSD_TExpFree(texp);
                    *link = next;
                    break;
                case 4:
                    next = texp->cnst.next;
                    HSD_TExpFree(texp);
                    *link = next;
                    break;
                default:
                    __assert(&lbl_801FF370, 0xDC, &lbl_801FF380);
                    goto skip_all;
                }
            } else {
            skip_all:
                link = &(*link)->tev.next;
            }
        }
    } else {
        if (type == 7 || type == 1) {
            texp = *link;
            while (texp != NULL) {
                switch (texp->type) {
                case 1:
                    /* the original tests c_ref twice */
                    if (texp->tev.c_ref == 0 && texp->tev.c_ref == 0) {
                        HSD_TExpUnref(texp, 1);
                        HSD_TExpUnref(texp, 5);
                    }
                    break;
                }
                texp = texp->tev.next;
            }
        }
        while (*link != NULL) {
            texp = *link;
            if (type == 7 || type == texp->type) {
                switch (texp->type) {
                case 1:
                    if (texp->tev.c_ref == 0 && texp->tev.a_ref == 0) {
                        next = texp->tev.next;
                        HSD_TExpFree(texp);
                        *link = next;
                    } else {
                        goto skip;
                    }
                    break;
                case 4:
                    if (texp->cnst.ref == 0) {
                        next = texp->cnst.next;
                        HSD_TExpFree(texp);
                        *link = next;
                    } else {
                        goto skip;
                    }
                    break;
                default:
                    __assert(&lbl_801FF370, 0x10C, &lbl_801FF380);
                    goto skip;
                }
            } else {
            skip:
                link = &(*link)->tev.next;
            }
        }
    }
    return texp_list;
}

HSD_TExp *HSD_TExpTev(HSD_TExp **texp_list) {
    HSD_TExp *texp;
    s32 pad[4];
    if (texp_list == NULL) {
        __assert(&lbl_801FF370, 0x127, "texp_list");
    }
    texp = hsdAllocMemPiece(sizeof(HSD_TETev));
    if (texp == NULL) {
        __assert(&lbl_801FF370, 0x3F, &lbl_801FF378);
    }
    memset(texp, 0xFF, sizeof(HSD_TETev));
    texp->type = 1;
    texp->tev.next = *texp_list;
    *texp_list = texp;
    texp->tev.c_ref = 0;
    texp->tev.a_ref = 0;
    texp->tev.tex = NULL;
    texp->tev.c_in[0].exp = NULL;
    texp->tev.a_in[0].exp = NULL;
    texp->tev.c_in[1].exp = NULL;
    texp->tev.a_in[1].exp = NULL;
    texp->tev.c_in[2].exp = NULL;
    texp->tev.a_in[2].exp = NULL;
    texp->tev.c_in[3].exp = NULL;
    texp->tev.a_in[3].exp = NULL;
    return texp;
}

HSD_TExp *HSD_TExpCnst(void *val, s32 comp, s32 type, HSD_TExp **texp_list) {
    HSD_TExp *texp;
    s32 pad[2];
    if (texp_list == NULL) {
        __assert(&lbl_801FF370, 0x16A, "texp_list");
    }
    for (texp = *texp_list; texp != NULL; texp = texp->cnst.next) {
        if (texp->type == 4 && texp->cnst.val == val && texp->cnst.comp == comp) {
            if (texp->cnst.ctype != type) {
                __assert(&lbl_801FF370, 0x171, "texp->cnst.ctype == type");
            }
            return texp;
        }
    }
    if (comp == 7) {
        return NULL;
    }
    texp = hsdAllocMemPiece(sizeof(HSD_TECnst));
    if (texp == NULL) {
        __assert(&lbl_801FF370, 0x47, &lbl_801FF378);
    }
    texp->type = 4;
    texp->cnst.next = *texp_list;
    *texp_list = texp;
    texp->cnst.ref = 0;
    texp->cnst.val = val;
    texp->cnst.comp = comp;
    texp->cnst.ctype = type;
    texp->cnst.reg = 0xFF;
    texp->cnst.idx = 0xFF;
    texp->cnst.range = 0;
    return texp;
}

void HSD_TExpColorOp(HSD_TExp *texp, u32 op, s8 bias, s8 scale, u8 clamp) {
    s32 pad[2];
    if (texp == NULL) {
        __assert(&lbl_801FF370, 0x19A, &lbl_801FF378);
    }
    if (HSD_TExpGetType(texp) != 1) {
        __assert(&lbl_801FF370, 0x19B, "HSD_TExpGetType(texp) == HSD_TE_TEV");
    }
    texp->tev.c_op = op;
    texp->tev.c_clamp = clamp ? 1 : 0;
    if (op <= 1) {
        texp->tev.c_bias = bias;
        texp->tev.c_scale = scale;
    } else {
        texp->tev.c_bias = 0;
        texp->tev.c_scale = 0;
    }
}

void HSD_TExpAlphaOp(HSD_TExp *texp, u32 op, s8 bias, s8 scale, u8 clamp) {
    s32 pad[2];
    if (texp == NULL) {
        __assert(&lbl_801FF370, 0x1B4, &lbl_801FF378);
    }
    if (HSD_TExpGetType(texp) != 1) {
        __assert(&lbl_801FF370, 0x1B5, lbl_801A77F0);
    }
    texp->tev.a_op = op;
    texp->tev.a_clamp = clamp ? 1 : 0;
    if (op <= 1) {
        texp->tev.a_bias = bias;
        texp->tev.a_scale = scale;
    } else {
        texp->tev.a_bias = 0;
        texp->tev.a_scale = 0;
    }
}

void HSD_TExpColorInSub(HSD_TETev *tev, s32 sel, HSD_TExp *exp, s32 idx) {
    HSD_TEArg old = tev->c_in[idx];
    u8 swap;
    u8 ksel;

    tev->c_in[idx].type = HSD_TExpGetType(exp);
    tev->c_in[idx].sel = sel;
    tev->c_in[idx].exp = exp;
    tev->c_in[idx].arg = 0xFF;
    switch (sel) {
    case 7:
        tev->c_in[idx].arg = 0xF;
        tev->c_in[idx].type = 0;
        tev->c_in[idx].exp = NULL;
        break;
    case 8:
        tev->c_in[idx].arg = 0xC;
        tev->c_in[idx].type = 5;
        tev->c_in[idx].exp = NULL;
        break;
    case 12:
        tev->c_in[idx].arg = 0xD;
        tev->c_in[idx].type = 5;
        tev->c_in[idx].exp = NULL;
        break;
    case 9: case 10: case 11: case 13: case 14: case 15:
        tev->c_in[idx].arg = 0xE;
        switch (sel) {
        case 9: ksel = 7; break;
        case 10: ksel = 6; break;
        case 11: ksel = 5; break;
        case 13: ksel = 3; break;
        case 14: ksel = 2; break;
        case 15: ksel = 1; break;
        default:
            __assert(&lbl_801FF370, 0x1F4, &lbl_801FF380);
            break;
        }
        if (tev->kcsel == 0xFF) {
            tev->kcsel = ksel;
        } else if (tev->kcsel == ksel) {
            HSD_Panic(&lbl_801FF370, 0x1F9, "tev can't select multiple konst input.\n");
        }
        tev->c_in[idx].type = 6;
        break;
    default:
        switch (tev->c_in[idx].type) {
        case 0:
            tev->c_in[idx].type = 0;
            tev->c_in[idx].sel = 7;
            tev->c_in[idx].arg = 0xF;
            break;
        case 1:
            (sel == 1 || sel == 5) ? ((void)0) : __assert(&lbl_801FF370, 0x209, "sel == HSD_TE_RGB || sel == HSD_TE_A");
            (idx == 3 || sel != 1 || exp->tev.c_clamp) ? ((void)0) : __assert(&lbl_801FF370, 0x20B, "idx == 3 || sel != HSD_TE_RGB || exp->tev.c_clamp");
            (idx == 3 || sel != 5 || exp->tev.a_clamp) ? ((void)0) : __assert(&lbl_801FF370, 0x20C, "idx == 3 || sel != HSD_TE_A || exp->tev.a_clamp");
            HSD_TExpRef(tev->c_in[idx].exp, tev->c_in[idx].sel);
            break;
        case 4:
            tev->c_in[idx].sel = exp->cnst.comp;
            HSD_TExpRef(tev->c_in[idx].exp, tev->c_in[idx].sel);
            break;
        case 2:
            swap = 0xFF;
            switch (sel) {
            case 1: tev->c_in[idx].arg = 8; swap = 0; break;
            case 2: tev->c_in[idx].arg = 8; swap = 1; break;
            case 3: tev->c_in[idx].arg = 8; swap = 2; break;
            case 4: tev->c_in[idx].arg = 8; swap = 3; break;
            case 5: tev->c_in[idx].arg = 9; break;
            default:
                __assert(&lbl_801FF370, 0x22F, &lbl_801FF380);
                break;
            }
            if (tev->tex_swap == 0xFF) {
                tev->tex_swap = swap;
            } else {
                (swap == 0xFF || tev->tex_swap == swap) ? ((void)0) : __assert(&lbl_801FF370, 0x234, "swap == HSD_TE_UNDEF || tev->tex_swap == swap");
            }
            break;
        case 3:
            swap = 0xFF;
            switch (sel) {
            case 1: tev->c_in[idx].arg = 10; swap = 0; break;
            case 2: tev->c_in[idx].arg = 10; swap = 1; break;
            case 3: tev->c_in[idx].arg = 10; swap = 2; break;
            case 4: tev->c_in[idx].arg = 10; swap = 3; break;
            case 5: tev->c_in[idx].arg = 11; break;
            default:
                __assert(&lbl_801FF370, 0x25F, &lbl_801FF380);
                break;
            }
            if (tev->ras_swap == 0xFF) {
                tev->ras_swap = swap;
            } else {
                (swap == 0xFF || tev->ras_swap == swap) ? ((void)0) : __assert(&lbl_801FF370, 0x264, "swap == HSD_TE_UNDEF || tev->ras_swap == swap");
            }
            break;
        default:
            __assert(&lbl_801FF370, 0x276, &lbl_801FF380);
            break;
        }
        break;
    }
    HSD_TExpUnref(old.exp, old.sel);
}

void HSD_TExpColorIn(HSD_TExp *texp, s32 sel_a, HSD_TExp *exp_a, s32 sel_b, HSD_TExp *exp_b, s32 sel_c, HSD_TExp *exp_c, s32 sel_d, HSD_TExp *exp_d) {
    HSD_TETev *tev = (HSD_TETev *) texp;
    if (texp == NULL) {
        __assert(&lbl_801FF370, 0x2B5, &lbl_801FF378);
    }
    if (HSD_TExpGetType(texp) != 1) {
        __assert(&lbl_801FF370, 0x2B6, lbl_801A77F0);
    }
    HSD_TExpColorInSub(tev, sel_a, exp_a, 0);
    HSD_TExpColorInSub(tev, sel_b, exp_b, 1);
    HSD_TExpColorInSub(tev, sel_c, exp_c, 2);
    HSD_TExpColorInSub(tev, sel_d, exp_d, 3);
}

void HSD_TExpAlphaInSub(HSD_TETev *tev, s32 sel, HSD_TExp *exp, s32 idx) {
    HSD_TEArg old = tev->a_in[idx];
    u8 ksel;

    tev->a_in[idx].sel = sel;
    tev->a_in[idx].exp = exp;
    tev->a_in[idx].type = HSD_TExpGetType(exp);
    tev->a_in[idx].arg = 0xFF;
    switch (sel) {
    case 7:
        tev->a_in[idx].type = 0;
        tev->a_in[idx].arg = 7;
        tev->a_in[idx].exp = NULL;
        break;
    case 8: case 9: case 10: case 11: case 12: case 13: case 14: case 15:
        tev->a_in[idx].exp = NULL;
        tev->a_in[idx].arg = 6;
        switch (sel) {
        case 9: ksel = 7; break;
        case 10: ksel = 6; break;
        case 11: ksel = 5; break;
        case 12: ksel = 4; break;
        case 13: ksel = 3; break;
        case 14: ksel = 2; break;
        case 15: ksel = 1; break;
        default: ksel = 0; break;
        }
        if (tev->kasel == 0xFF) {
            tev->kasel = ksel;
        } else {
            (tev->kasel == ksel) ? ((void)0) : __assert(&lbl_801FF370, 0x2EE, "tev->kasel == ksel");
        }
        tev->a_in[idx].type = 6;
        break;
    default:
        switch (tev->a_in[idx].type) {
        case 0:
            tev->a_in[idx].exp = NULL;
            tev->a_in[idx].type = 0;
            tev->a_in[idx].sel = 7;
            tev->a_in[idx].arg = 7;
            break;
        case 1:
            (sel == 5) ? ((void)0) : __assert(&lbl_801FF370, 0x305, "sel == HSD_TE_A");
            (idx == 3 || exp->tev.a_clamp) ? ((void)0) : __assert(&lbl_801FF370, 0x306, "idx == 3 || exp->tev.a_clamp");
            HSD_TExpRef(tev->a_in[idx].exp, tev->a_in[idx].sel);
            break;
        case 4:
            (sel == 5 || sel == 6) ? ((void)0) : __assert(&lbl_801FF370, 0x30A, "sel == HSD_TE_A || sel == HSD_TE_X");
            (exp->cnst.comp == 6) ? ((void)0) : __assert(&lbl_801FF370, 0x30B, "exp->cnst.comp == HSD_TE_X");
            tev->a_in[idx].sel = 6;
            HSD_TExpRef(tev->a_in[idx].exp, tev->a_in[idx].sel);
            break;
        case 2:
            (sel == 5) ? ((void)0) : __assert(&lbl_801FF370, 0x310, "sel == HSD_TE_A");
            tev->a_in[idx].arg = 4;
            break;
        case 3:
            (sel == 5) ? ((void)0) : __assert(&lbl_801FF370, 0x314, "sel == HSD_TE_A");
            tev->a_in[idx].arg = 5;
            break;
        default:
            __assert(&lbl_801FF370, 0x318, &lbl_801FF380);
            break;
        }
        break;
    }
    HSD_TExpUnref(old.exp, old.sel);
}

void HSD_TExpAlphaIn(HSD_TExp *texp, s32 sel_a, HSD_TExp *exp_a, s32 sel_b, HSD_TExp *exp_b, s32 sel_c, HSD_TExp *exp_c, s32 sel_d, HSD_TExp *exp_d) {
    HSD_TETev *tev = (HSD_TETev *) texp;
    if (texp == NULL) {
        __assert(&lbl_801FF370, 0x337, &lbl_801FF378);
    }
    if (HSD_TExpGetType(texp) != 1) {
        __assert(&lbl_801FF370, 0x338, lbl_801A77F0);
    }
    HSD_TExpAlphaInSub(tev, sel_a, exp_a, 0);
    HSD_TExpAlphaInSub(tev, sel_b, exp_b, 1);
    HSD_TExpAlphaInSub(tev, sel_c, exp_c, 2);
    HSD_TExpAlphaInSub(tev, sel_d, exp_d, 3);
}

void HSD_TExpOrder(HSD_TExp *texp, HSD_TObj *tex, s32 chan) {
    if (texp == NULL) {
        __assert(&lbl_801FF370, 0x347, &lbl_801FF378);
    }
    if (HSD_TExpGetType(texp) != 1) {
        __assert(&lbl_801FF370, 0x348, lbl_801A77F0);
    }
    texp->tev.tex = tex;
    if (chan == 0xFF) {
        texp->tev.chan = 0xFF;
    } else {
        texp->tev.chan = chan;
    }
}

s32 AssignColorReg(HSD_TETev *tev, s32 idx, HSD_TExpRes *res) {
    static s32 alpha_in[4] = { 3, 5, 7, 1 };
    static s32 color_in[4] = { 2, 4, 6, 0 };
    HSD_TECnst *cnst = &tev->c_in[idx].exp->cnst;
    s32 i;
    if (cnst->reg != 0xFF) {
        if (cnst->reg < 4) {
            return -1;
        }
        tev->c_in[idx].type = 5;
        if (cnst->comp == 6) {
            tev->c_in[idx].arg = alpha_in[cnst->reg - 4];
        } else {
            tev->c_in[idx].arg = color_in[cnst->reg - 4];
        }
        return 0;
    }
    if (cnst->comp == 6) {
        for (i = 4; i < 8; i++) {
            if (res->reg[i].alpha == 0) {
                res->reg[i].alpha = 1;
                cnst->reg = i;
                cnst->idx = 3;
                tev->c_in[idx].type = 5;
                tev->c_in[idx].arg = alpha_in[i - 4];
                return 0;
            }
        }
    } else {
        for (i = 4; i < 8; i++) {
            if (res->reg[i].color == 0) {
                res->reg[i].color = 3;
                cnst->reg = i;
                cnst->idx = 0;
                tev->c_in[idx].type = 5;
                tev->c_in[idx].arg = color_in[i - 4];
                return 0;
            }
        }
    }
    return -1;
}

s32 AssignAlphaReg(HSD_TETev *tev, s32 idx, HSD_TExpRes *res) {
    static s32 alpha_in[4] = { 1, 2, 3, 0 };
    HSD_TECnst *cnst = &tev->a_in[idx].exp->cnst;
    s32 i;
    if (cnst->reg != 0xFF) {
        if (cnst->reg < 4) return -1;
        tev->a_in[idx].type = 5;
        tev->a_in[idx].arg = alpha_in[cnst->reg - 4];
        return 0;
    }
    for (i = 4; i < 8; i++) {
        if (res->reg[i].alpha == 0) {
            res->reg[i].alpha = 1;
            cnst->reg = i;
            cnst->idx = 3;
            tev->a_in[idx].type = 5;
            tev->a_in[idx].arg = alpha_in[i - 4];
            return 0;
        }
    }
    return -1;
}

s32 AssignColorKonst(HSD_TETev *tev, s32 idx, HSD_TExpRes *res) {
    static s32 scalar_sel[4][4] = {
        { 0x10, 0x14, 0x18, 0x1C },
        { 0x11, 0x15, 0x19, 0x1D },
        { 0x12, 0x16, 0x1A, 0x1E },
        { 0x13, 0x17, 0x1B, 0x1F },
    };
    static s32 color_sel[4] = { 0xC, 0xD, 0xE, 0xF };
    HSD_TECnst *cnst = &tev->c_in[idx].exp->cnst;
    s32 i;
    if (cnst->reg != 0xFF) {
        if (cnst->reg >= 4) return -1;
        if (cnst->comp == 6) {
            tev->kcsel = scalar_sel[cnst->reg][cnst->idx];
            tev->c_in[idx].type = 6;
            tev->c_in[idx].arg = 0xE;
        } else {
            tev->kcsel = color_sel[cnst->reg];
            tev->c_in[idx].type = 6;
            tev->c_in[idx].arg = 0xE;
        }
        return 0;
    }
    if (cnst->comp == 6) {
        for (i = 1; i < 4; i++) {
            if (res->reg[i].alpha == 0) {
                res->reg[i].alpha = 1;
                cnst->reg = i;
                cnst->idx = 3;
                tev->kcsel = scalar_sel[cnst->reg][cnst->idx];
                tev->c_in[idx].type = 6;
                tev->c_in[idx].arg = 0xE;
                return 0;
            }
        }
        for (i = 0; i < 4; i++) {
            if (res->reg[i].color < 3) {
                cnst->reg = i;
                cnst->idx = res->reg[i].color++;
                tev->kcsel = scalar_sel[cnst->reg][cnst->idx];
                tev->c_in[idx].type = 6;
                tev->c_in[idx].arg = 0xE;
                return 0;
            }
        }
    } else {
        for (i = 0; i < 4; i++) {
            if (res->reg[i].color == 0) {
                res->reg[i].color = 3;
                cnst->reg = i;
                cnst->idx = 0;
                tev->kcsel = color_sel[cnst->reg];
                tev->c_in[idx].type = 6;
                tev->c_in[idx].arg = 0xE;
                return 0;
            }
        }
    }
    return -1;
}

s32 AssignAlphaKonst(HSD_TETev *tev, s32 idx, HSD_TExpRes *res) {
    static s32 scalar_sel[4][4] = {
        { 0x10, 0x14, 0x18, 0x1C },
        { 0x11, 0x15, 0x19, 0x1D },
        { 0x12, 0x16, 0x1A, 0x1E },
        { 0x13, 0x17, 0x1B, 0x1F },
    };
    HSD_TECnst *cnst = &tev->a_in[idx].exp->cnst;
    s32 i;
    if (cnst->reg != 0xFF) {
        if (cnst->reg >= 4) return -1;
        tev->kasel = scalar_sel[cnst->reg][cnst->idx];
        tev->a_in[idx].type = 6;
        tev->a_in[idx].arg = 6;
        return 0;
    }
    for (i = 1; i < 4; i++) {
        if (res->reg[i].alpha == 0) {
            res->reg[i].alpha = 1;
            cnst->reg = i;
            cnst->idx = 3;
            tev->kasel = scalar_sel[cnst->reg][cnst->idx];
            tev->a_in[idx].type = 6;
            tev->a_in[idx].arg = 6;
            return 0;
        }
    }
    for (i = 0; i < 4; i++) {
        if (res->reg[i].color < 3) {
            cnst->reg = i;
            cnst->idx = res->reg[i].color++;
            tev->kasel = scalar_sel[cnst->reg][cnst->idx];
            tev->a_in[idx].type = 6;
            tev->a_in[idx].arg = 6;
            return 0;
        }
    }
    return -1;
}

static inline s32 IsThroughColor(HSD_TETev *tev) {
    return tev->c_op == 0 && tev->c_in[0].sel == 7 && tev->c_in[1].sel == 7 && tev->c_bias == 0 && tev->c_scale == 0;
}

static inline s32 IsThroughAlpha(HSD_TETev *tev) {
    return tev->a_op == 0 && tev->a_in[0].sel == 7 && tev->a_in[1].sel == 7 && tev->a_bias == 0 && tev->a_scale == 0;
}

s32 TExpAssignReg(HSD_TExp *texp, HSD_TExpRes *res) {
    HSD_TETev *tev = (HSD_TETev *) texp;
    s32 i;
    s32 val;
    if (tev->c_ref > 0) {
        if (tev->kcsel != 0xFF) {
            for (i = 0; i < 4; i++) {
                if (tev->c_in[i].type == 4) {
                    val = AssignColorReg(tev, i, res);
                    if (val < 0) {
                        (val >= 0) ? ((void)0) : __assert(&lbl_801FF370, 0x47D, "val >= 0");
                        return val;
                    }
                }
            }
        } else if (IsThroughColor(tev) && tev->c_in[3].type == 4) {
            if (AssignColorReg(tev, 3, res) < 0) {
                val = AssignColorKonst(tev, 3, res);
                if (val < 0) {
                    (val >= 0) ? ((void)0) : __assert(&lbl_801FF370, 0x489, "val >= 0");
                    return val;
                }
            }
        } else {
            for (i = 0; i < 4; i++) {
                if (tev->c_in[i].type == 4 && AssignColorKonst(tev, i, res) < 0) {
                    val = AssignColorReg(tev, i, res);
                    if (val < 0) {
                        (val >= 0) ? ((void)0) : __assert(&lbl_801FF370, 0x496, "val >= 0");
                        return val;
                    }
                }
            }
            for (; i < 4; i++) {
                if (tev->c_in[i].type == 4) {
                    val = AssignColorReg(tev, i, res);
                    if (val < 0) {
                        (val >= 0) ? ((void)0) : __assert(&lbl_801FF370, 0x49F, "val >= 0");
                        return val;
                    }
                }
            }
        }
    }
    if (tev->a_ref > 0) {
        if (tev->kasel != 0xFF) {
            for (i = 0; i < 4; i++) {
                if (tev->a_in[i].type == 4) {
                    val = AssignAlphaReg(tev, i, res);
                    if (val < 0) {
                        (val >= 0) ? ((void)0) : __assert(&lbl_801FF370, 0x4AF, "val >= 0");
                        return val;
                    }
                }
            }
        } else if (IsThroughAlpha(tev) && tev->a_in[3].type == 4) {
            if (AssignAlphaReg(tev, 3, res) < 0) {
                val = AssignAlphaKonst(tev, 3, res);
                if (val < 0) {
                    (val >= 0) ? ((void)0) : __assert(&lbl_801FF370, 0x4BB, "val >= 0");
                    return val;
                }
            }
        } else {
            for (i = 0; i < 4; i++) {
                if (tev->a_in[i].type == 4 && AssignAlphaKonst(tev, i, res) < 0) {
                    val = AssignAlphaReg(tev, i, res);
                    if (val < 0) {
                        (val >= 0) ? ((void)0) : __assert(&lbl_801FF370, 0x4C8, "val >= 0");
                        return val;
                    }
                }
            }
            for (; i < 4; i++) {
                if (tev->a_in[i].type == 4) {
                    val = AssignAlphaReg(tev, i, res);
                    if (val < 0) {
                        (val >= 0) ? ((void)0) : __assert(&lbl_801FF370, 0x4D1, "val >= 0");
                        return val;
                    }
                }
            }
        }
    }
    return 0;
}

void TExp2TevDesc(HSD_TExp *texp, HSD_TExpTevDesc *tdesc, s32 *init_cprev, s32 *init_aprev) {
    static s32 out_reg[4] = { 1, 2, 3, 0 };
    HSD_TETev *tev = (HSD_TETev *) texp;
    s32 pad;
    if (texp == NULL) __assert(&lbl_801FF370, 0x509, &lbl_801FF378);
    if (tdesc == NULL) __assert(&lbl_801FF370, 0x50A, &lbl_801FF384);
    if (HSD_TExpGetType(texp) != 1) __assert(&lbl_801FF370, 0x50B, "HSD_TExpGetType(texp) == HSD_TE_TEV");
    tdesc->desc.next = NULL;
    tdesc->desc.flags = 1;
    tdesc->tobj = tev->tex;
    if (tev->tex == NULL) { tdesc->desc.coord = 0xFF; tdesc->desc.map = 0xFF; }
    tdesc->desc.color = (tev->chan == 0xFF) ? 0xFF : tev->chan;
    tdesc->desc.ras_swap = (tev->ras_swap == 0xFF) ? 0 : tev->ras_swap;
    tdesc->desc.tex_swap = (tev->tex_swap == 0xFF) ? 0 : tev->tex_swap;
    tdesc->desc.kcsel = (tev->kcsel == 0xFF) ? 0 : tev->kcsel;
    tdesc->desc.kasel = (tev->kasel == 0xFF) ? 0 : tev->kasel;
    if (tev->c_op == 0xFF || (tev->c_ref == 0 && tev->a_op != 8 && tev->a_op != 9 && tev->a_op != 10 && tev->a_op != 11 && tev->a_op != 12 && tev->a_op != 13)) {
        tdesc->desc.clr_op = 0; tdesc->desc.clr_a = 0xF; tdesc->desc.clr_b = 0xF; tdesc->desc.clr_c = 0xF;
        if (*init_cprev != 0) { *init_cprev = 0; tdesc->desc.clr_d = 0xF; } else tdesc->desc.clr_d = 0;
        tdesc->desc.clr_scale = 0; tdesc->desc.clr_bias = 0; tdesc->desc.clr_clamp = 0; tdesc->desc.clr_out_reg = 0;
    } else {
        tdesc->desc.clr_op = tev->c_op;
        tdesc->desc.clr_a = (tev->c_in[0].arg == 0xFF) ? 0xF : tev->c_in[0].arg;
        tdesc->desc.clr_b = (tev->c_in[1].arg == 0xFF) ? 0xF : tev->c_in[1].arg;
        tdesc->desc.clr_c = (tev->c_in[2].arg == 0xFF) ? 0xF : tev->c_in[2].arg;
        tdesc->desc.clr_d = (tev->c_in[3].arg == 0xFF) ? 0xF : tev->c_in[3].arg;
        tdesc->desc.clr_scale = (tev->c_scale == 0xFF) ? 0 : tev->c_scale;
        tdesc->desc.clr_bias = (tev->c_bias == 0xFF) ? 0 : tev->c_bias;
        tdesc->desc.clr_clamp = (tev->c_clamp != 0) ? 1 : 0;
        if (tev->c_dst == 0xFF) __assert(&lbl_801FF370, 0x54A, "tev->c_dst != HSD_TE_UNDEF");
        tdesc->desc.clr_out_reg = out_reg[tev->c_dst];
        if (tdesc->desc.clr_out_reg == 0) *init_cprev = 0;
    }
    if (tev->a_op == 0xFF || tev->a_ref == 0) {
        tdesc->desc.alpha_op = 0; tdesc->desc.alpha_a = 7; tdesc->desc.alpha_b = 7; tdesc->desc.alpha_c = 7;
        if (*init_aprev != 0) { *init_aprev = 0; tdesc->desc.alpha_d = 7; } else tdesc->desc.alpha_d = 0;
        tdesc->desc.alpha_scale = 0; tdesc->desc.alpha_bias = 0; tdesc->desc.alpha_clamp = 0; tdesc->desc.alpha_out_reg = 0;
    } else {
        tdesc->desc.alpha_op = tev->a_op;
        tdesc->desc.alpha_a = (tev->a_in[0].arg == 0xFF) ? 7 : tev->a_in[0].arg;
        tdesc->desc.alpha_b = (tev->a_in[1].arg == 0xFF) ? 7 : tev->a_in[1].arg;
        tdesc->desc.alpha_c = (tev->a_in[2].arg == 0xFF) ? 7 : tev->a_in[2].arg;
        tdesc->desc.alpha_d = (tev->a_in[3].arg == 0xFF) ? 7 : tev->a_in[3].arg;
        tdesc->desc.alpha_scale = (tev->a_scale == 0xFF) ? 0 : tev->a_scale;
        tdesc->desc.alpha_bias = (tev->a_bias == 0xFF) ? 0 : tev->a_bias;
        tdesc->desc.alpha_clamp = (tev->a_clamp != 0) ? 1 : 0;
        if (tev->a_dst == 0xFF) __assert(&lbl_801FF370, 0x56E, "tev->a_dst != HSD_TE_UNDEF");
        tdesc->desc.alpha_out_reg = out_reg[tev->a_dst];
        if (tdesc->desc.alpha_out_reg == 0) *init_aprev = 0;
    }
    tdesc->desc.mode = 0;
}

void HSD_TExpSetReg(HSD_TExp *texp) {
    static s32 kcolor_id[4] = { 0, 1, 2, 3 };
    static s32 tevreg_id[3] = { 1, 2, 3 };
    GXColor out[8];
    u32 mask = 0;
    int i;
    for (; texp != NULL; texp = texp->cnst.next) {
        if (texp->type != 4) __assert(&lbl_801FF370, 0x586, "clist->type == HSD_TE_CNST");
        if (texp->cnst.reg < 8) {
            mask |= 1 << texp->cnst.reg;
            if (texp->cnst.comp == 1) {
                int r, g, b;
                switch (texp->cnst.ctype) {
                case 0: {
                    GXColor t = *(GXColor *)texp->cnst.val;
                    t.a = out[texp->cnst.reg].a;
                    out[texp->cnst.reg] = t;
                    break;
                }
                case 2: {
                    u32 *p = texp->cnst.val;
                    out[texp->cnst.reg].r = p[0] < 0x100 ? p[0] : 0xFF;
                    out[texp->cnst.reg].g = p[1] < 0x100 ? p[1] : 0xFF;
                    out[texp->cnst.reg].b = p[2] < 0x100 ? p[2] : 0xFF;
                    break;
                }
                default:
                    switch (texp->cnst.ctype) {
                    case 1: {
                        u16 *p = texp->cnst.val;
                        r = p[0];
                        g = p[1];
                        b = p[2];
                        break;
                    }
                    case 3: {
                        f32 *p = texp->cnst.val;
                        r = 255.0f * p[0];
                        g = 255.0f * p[1];
                        b = 255.0f * p[2];
                        break;
                    }
                    default: {
                        f64 *p = texp->cnst.val;
                        r = 255.0 * p[0];
                        g = 255.0 * p[1];
                        b = 255.0 * p[2];
                        break;
                    }
                    }
                    out[texp->cnst.reg].r = CLAMP_U8(r);
                    out[texp->cnst.reg].g = CLAMP_U8(g);
                    out[texp->cnst.reg].b = CLAMP_U8(b);
                    break;
                }
            } else {
                int v;
                u8 val;
                switch (texp->cnst.ctype) {
                case 0:
                    val = *(u8 *)texp->cnst.val;
                    break;
                case 1:
                    v = *(u16 *)texp->cnst.val;
                    val = CLAMP_U8(v);
                    break;
                case 2:
                    v = *(int *)texp->cnst.val;
                    val = CLAMP_U8(v);
                    break;
                case 3:
                    v = 255.0f * *(f32 *)texp->cnst.val;
                    val = CLAMP_U8(v);
                    break;
                default:
                    v = 255.0 * *(f64 *)texp->cnst.val;
                    val = CLAMP_U8(v);
                    break;
                }
                if (texp->cnst.reg < 4) {
                    switch (texp->cnst.idx) {
                    case 0: out[texp->cnst.reg].r = val; break;
                    case 1: out[texp->cnst.reg].g = val; break;
                    case 2: out[texp->cnst.reg].b = val; break;
                    default: out[texp->cnst.reg].a = val; break;
                    }
                } else if (texp->cnst.idx == 3) {
                    out[texp->cnst.reg].a = val;
                } else {
                    out[texp->cnst.reg].r = val;
                    out[texp->cnst.reg].g = val;
                    out[texp->cnst.reg].b = val;
                }
            }
        }
    }
    if (mask != 0) {
        GXPixModeSync();
        for (i = 0; i < 4; i++) {
            if (mask & (1 << i)) {
                GXSetTevKColor(kcolor_id[i], out[i]);
            }
        }
        for (i = 4; i < 7; i++) {
            if (mask & (1 << i)) {
                GXSetTevColor(tevreg_id[i - 4], out[i]);
            }
        }
        HSD_StateInvalidate(0x10);
        GXPixModeSync();
    }
}

void HSD_TExpSetupTev(HSD_TExpTevDesc *tevdesc, HSD_TExp *texp) {
    HSD_TExpSetReg(texp);
    for (; tevdesc != NULL; tevdesc = (HSD_TExpTevDesc *) tevdesc->desc.next) {
        if (tevdesc->tobj != NULL) {
            tevdesc->desc.map = tevdesc->tobj->id;
            tevdesc->desc.coord = tevdesc->tobj->coord;
        }
        HSD_StateAssignTev();
        HSD_SetupTevStage(&tevdesc->desc);
    }
}

extern s32 lbl_801FF38C;
extern u8 lbl_801A7AA4[];
s32 HSD_TExpCompile(HSD_TExp *texp, HSD_TExpTevDesc **tevdesc, HSD_TExp **texp_list) {
    HSD_TExpRes res;
    HSD_TExp *order[32];
    HSD_TExpDag list[32];
    s32 num;
    s32 i;
    HSD_TExpTevDesc *desc;
    s32 init_cprev = 1;
    s32 init_aprev = 1;
    if (tevdesc == NULL) __assert(&lbl_801FF370, 0x650, &lbl_801FF38C);
    if (texp_list == NULL) __assert(&lbl_801FF370, 0x651, lbl_801A77C8);
    memset(&res, 0, sizeof(res));
    HSD_TExpRef(texp, 1);
    HSD_TExpRef(texp, 5);
    HSD_TExpSimplify(texp);
    num = HSD_TExpMakeDag(texp, list);
    HSD_TExpSchedule(num, list, order, &res);
    for (i = 0; i < num; i++) {
        if (TExpAssignReg(order[i], &res) < 0) __assert(&lbl_801FF370, 0x671, lbl_801A7AA4);
    }
    for (i = num - 1; i >= 0; i--) HSD_TExpSimplify2(order[i]);
    num = HSD_TExpMakeDag(texp, list);
    HSD_TExpSchedule(num, list, order, &res);
    *tevdesc = NULL;
    for (i = 0; i < num; i++) {
        desc = hsdAllocMemPiece(sizeof(HSD_TExpTevDesc));
        desc->desc.stage = HSD_Index2TevStage(i);
        TExp2TevDesc(order[num - i - 1], desc, &init_cprev, &init_aprev);
        desc->desc.next = (HSD_TevDesc *) *tevdesc;
        *tevdesc = desc;
    }
    *texp_list = HSD_TExpFreeList(*texp_list, 1, 1);
    *texp_list = HSD_TExpFreeList(*texp_list, 4, 0);
    return num;
}

void HSD_TExpFreeTevDesc(HSD_TExpTevDesc *tevdesc) {
    while (tevdesc != NULL) {
        HSD_TExpTevDesc *next = (HSD_TExpTevDesc *) tevdesc->desc.next;
        hsdFreeMemPiece(tevdesc, sizeof(HSD_TExpTevDesc));
        tevdesc = next;
    }
}
