/* 0x801507F8-0x80151BBC. File name as in Melee's sysdolphin, whose compiled functions are identical (docs/library_functions.tsv). */
#include "common.h"

typedef struct PadEnt150 {
    u16 bits;
    u8 pad2[8];
    s8 axis;
    u8 pad[1];
} PadEnt150;
typedef struct PadSet150 {
    PadEnt150 e[4];
    s32 extra;
} PadSet150;
typedef struct PadHist150 {
    u8 count;
    u8 head;
    u8 tail;
    u8 filled;
    u8 mode;
    u8 pad5[3];
    PadSet150 *buf;
    u8 pad0c[0x1e];
    u8 flag;
    u8 flag2;
} PadHist150;
extern f32 atan2(f32, f32);
typedef struct PadSlot {
    u32 cur;
    u32 prev;
    u32 pressed;
    u32 repeat;
    u32 released;
    s32 timer;
    u8 b18[8];
    f32 f20[8];
    u8 pad40[2];
    u8 b42;
} PadSlot;
extern u8 lbl_801FB098[];
u8 HSD_PadGetRawQueueCount(void) {
    s32 en;
    u8 v;
    s32 pad[2];
    en = OSDisableInterrupts();
    v = lbl_801FB098[3];
    OSRestoreInterrupts(en);
    return v;
}

extern void HSD_PadRumbleInterpret(void);
extern s32 PADRead(PadSet150 *);
extern void PADReset(u32);
extern s32 OSGetResetSwitchState(void);
extern u32 lbl_8017B380[4];
void HSD_PadRenewRawStatus(void) {
    PadSet150 cur;
    u8 spare[0x20];
    PadHist150 *h = (PadHist150 *)lbl_801FB098;
    PadSet150 *prev;
    u32 flags;
    int i;
    HSD_PadRumbleInterpret();
    cur.extra = PADRead(&cur);
    prev = (PadSet150 *)((u8 *)h->buf + h->tail * 0x34);
    if (h->filled == h->count) {
        switch (h->mode) {
        case 0: {
            PadSet150 *n;
            h->head = (h->head + 1) % h->count;
            n = (PadSet150 *)((u8 *)h->buf + h->head * 0x34);
            if (h->count != 1) {
                n->e[0].bits = prev->e[0].bits | n->e[0].bits;
                n->e[1].bits = prev->e[1].bits | n->e[1].bits;
                n->e[2].bits = prev->e[2].bits | n->e[2].bits;
                n->e[3].bits = prev->e[3].bits | n->e[3].bits;
            } else {
                cur.e[0].bits = cur.e[0].bits | n->e[0].bits;
                cur.e[1].bits = cur.e[1].bits | n->e[1].bits;
                cur.e[2].bits = cur.e[2].bits | n->e[2].bits;
                cur.e[3].bits = cur.e[3].bits | n->e[3].bits;
            }
            break;
        }
        case 1:
            h->head = (h->head + 1) % h->count;
            break;
        case 2:
            goto skip;
        }
    } else {
        h->filled = h->filled + 1;
    }
    *prev = cur;
    h->tail = (h->tail + 1) % h->count;
skip:
    flags = 0;
    for (i = 0; i < 4; i++) {
        if (cur.e[i].axis == -1) {
            flags |= lbl_8017B380[i];
        }
    }
    if (flags != 0) {
        PADReset(flags);
    }
    if (OSGetResetSwitchState() != 0) {
        h->flag = 1;
    } else if (h->flag != 0) {
        h->flag2 = 1;
        h->flag = 0;
    }
}

void HSD_PadFlushQueue(s32 arg0) {
    s32 en;
    s32 pad[4];
    u8 *p = lbl_801FB098;
    u8 *b;
    u8 *a;
    u8 v;
    en = OSDisableInterrupts();
    switch (arg0) {
    case 0:
        while (p[3] > 1) {
            u8 old = p[1];
            a = *(u8 **)(p + 8) + old * 0x34;
            p[1] = (old + 1) % p[0];
            b = *(u8 **)(p + 8) + p[1] * 0x34;
            *(u16 *)(b + 0x0) = *(u16 *)(a + 0x0) | *(u16 *)(b + 0x0);
            *(u16 *)(b + 0xC) = *(u16 *)(a + 0xC) | *(u16 *)(b + 0xC);
            *(u16 *)(b + 0x18) = *(u16 *)(a + 0x18) | *(u16 *)(b + 0x18);
            *(u16 *)(b + 0x24) = *(u16 *)(a + 0x24) | *(u16 *)(b + 0x24);
            p[3] = p[3] - 1;
        }
        break;
    case 1:
        p[1] = p[2];
        p[3] = 0;
        break;
    case 2:
        if (p[3] > 1) {
            if (p[2] != 0) {
                v = p[2] - 1;
            } else {
                v = p[0] - 1;
            }
            p[1] = v;
            p[3] = 1;
        }
        break;
    }
    OSRestoreInterrupts(en);
}

void HSD_PadClampCheck1(u8 *arg0, u8 arg1, u8 arg2, u8 arg3) {
    u8 temp_r7;

    temp_r7 = *arg0;
    if (temp_r7 < arg2) {
        *arg0 = 0;
        return;
    }
    if (temp_r7 > arg3) {
        *arg0 = arg3;
    }
    if (arg1 == 1) {
        *arg0 -= arg2;
    }
}

extern f32 lbl_80201C58;
extern f64 lbl_80201C60;
extern f64 lbl_80201C68;
extern f32 lbl_80201C70;
static inline f32 rsqrt80150C68(f32 d) {
    volatile f32 y;
    if (d > lbl_80201C58) {
        f64 r = __frsqrte(d);
        r = lbl_80201C60 * r * (lbl_80201C68 - ((f64) d * (r * r)));
        r = lbl_80201C60 * r * (lbl_80201C68 - ((f64) d * (r * r)));
        r = lbl_80201C60 * r * (lbl_80201C68 - ((f64) d * (r * r)));
        y = (f32) ((f64) d * r);
        return y;
    }
    return d;
}

void HSD_PadClampCheck3(u8 *arg0, u8 *arg1, u8 arg2, s8 arg3, s8 arg4) {
    f32 len = rsqrt80150C68((f32)(s8)*arg0 * (f32)(s8)*arg0 + (f32)(s8)*arg1 * (f32)(s8)*arg1);
    if (len < (f32)arg3) {
        *arg1 = 0;
        *arg0 = 0;
        return;
    }
    if (len > (f32)arg4) {
        *arg0 = (u8)(s32)((f32)(s8)*arg0 * (f32)arg4 / len);
        *arg1 = (u8)(s32)((f32)(s8)*arg1 * (f32)arg4 / len);
        len = rsqrt80150C68((f32)(s8)*arg0 * (f32)(s8)*arg0 + (f32)(s8)*arg1 * (f32)(s8)*arg1);
        if (arg2 == 1 && len > lbl_80201C70) {
            *arg0 = (u8)(s32)((f32)(s8)*arg0 - (f32)(s8)*arg0 * (f32)arg3 / len);
            *arg1 = (u8)(s32)((f32)(s8)*arg1 - (f32)(s8)*arg1 * (f32)arg3 / len);
        }
    }
}

static inline f32 sqrt_150(f32 d) {
    volatile f32 y[2];
    if (d > lbl_80201C58) {
        f64 r = __frsqrte(d);
        r = lbl_80201C60 * r * (lbl_80201C68 - ((f64) d * (r * r)));
        r = lbl_80201C60 * r * (lbl_80201C68 - ((f64) d * (r * r)));
        r = lbl_80201C60 * r * (lbl_80201C68 - ((f64) d * (r * r)));
        y[0] = (f32) ((f64) d * r);
        return y[0];
    }
    return d;
}

void HSD_PadADConvertCheck1(s32 *arg0, s8 arg1, s8 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6) {
    extern u8 lbl_801FB098[];
    extern f32 lbl_80201C80;
    extern f32 lbl_80201C84;
    extern f32 lbl_80201C88;
    extern f64 lbl_80201C90;
    extern f64 lbl_80201C98;
    extern f64 lbl_80201CA0;
    extern f64 lbl_80201CA8;
    extern f32 atan2(f32, f32);
    u8 *g = lbl_801FB098;
    f32 len;
    f32 ang;
    f32 t;
    len = sqrt_150((f32) arg1 * (f32) arg1 + (f32) arg2 * (f32) arg2);
    if (lbl_80201C58 == (f32) arg1) {
        if ((f32) arg2 >= lbl_80201C58) {
            ang = lbl_80201C80;
        } else {
            ang = lbl_80201C84;
        }
    } else {
        ang = atan2((f32) arg2, (f32) arg1);
    }
    t = lbl_80201C88 * *(f32 *)(g + 0x18);
    if (!(len < (f32) (s8) g[0x15])) {
        if (ang < lbl_80201C90 + t) {
            *arg0 |= arg5;
        }
        if (ang >= lbl_80201C90 - t && ang <= lbl_80201C98 + t) {
            *arg0 |= arg4;
        }
        if (ang > lbl_80201C98 - t && ang < lbl_80201CA0 + t) {
            *arg0 |= arg6;
        }
        if (ang >= lbl_80201CA0 - t && ang <= lbl_80201CA8 + t) {
            *arg0 |= arg3;
        }
        if (ang > lbl_80201CA8 - t) {
            *arg0 |= arg5;
        }
    }
}

void HSD_PadCrossDir(u8 *arg0) {
    u32 *flags = (u32 *)arg0;
    switch (lbl_801FB098[0x29]) {
    case 0:
        break;
    case 1:
        if (*flags & 0xC) {
            *flags &= ~3;
        }
        break;
    case 2:
        if (*flags & 3) {
            *flags &= ~0xC;
        }
        break;
    case 3:
        if (*flags & 0xC) {
            if (*flags & 3) {
                if (arg0[0x40] == 1) {
                    *flags &= ~3;
                } else {
                    *flags &= ~0xC;
                }
            } else {
                arg0[0x40] = 1;
            }
        } else if (*flags & 3) {
            arg0[0x40] = 2;
        }
        break;
    }
}

static inline void HSD_PadClamp(PadSlot *mp) {
    PadHist150 *p = (PadHist150 *)lbl_801FB098;
    switch (lbl_801FB098[0x1C]) {
    case 0:
        HSD_PadClampCheck3(&mp->b18[0], &mp->b18[1], lbl_801FB098[0x1D], lbl_801FB098[0x1F], lbl_801FB098[0x1E]);
        HSD_PadClampCheck3(&mp->b18[2], &mp->b18[3], lbl_801FB098[0x1D], lbl_801FB098[0x1F], lbl_801FB098[0x1E]);
        break;
    default:
        break;
    }
    HSD_PadClampCheck1(&mp->b18[4], lbl_801FB098[0x20], lbl_801FB098[0x22], lbl_801FB098[0x21]);
    HSD_PadClampCheck1(&mp->b18[5], lbl_801FB098[0x20], lbl_801FB098[0x22], lbl_801FB098[0x21]);
    HSD_PadClampCheck1(&mp->b18[6], lbl_801FB098[0x23], lbl_801FB098[0x25], lbl_801FB098[0x24]);
    HSD_PadClampCheck1(&mp->b18[7], lbl_801FB098[0x23], lbl_801FB098[0x25], lbl_801FB098[0x24]);
}

static inline void HSD_PadADConvert(PadSlot *mp) {
    switch (lbl_801FB098[0x14]) {
    case 0:
        HSD_PadADConvertCheck1((s32 *)mp, mp->b18[0], mp->b18[1], 0x10000, 0x20000, 0x40000, 0x80000);
        HSD_PadADConvertCheck1((s32 *)mp, mp->b18[2], mp->b18[3], 0x100000, 0x200000, 0x400000, 0x800000);
        break;
    default:
        break;
    }
}

static inline void HSD_PadScale(PadSlot *mp) {
    mp->f20[0] = (f32)(s8)mp->b18[0] / (s8)lbl_801FB098[0x26];
    mp->f20[1] = (f32)(s8)mp->b18[1] / (s8)lbl_801FB098[0x26];
    mp->f20[2] = (f32)(s8)mp->b18[2] / (s8)lbl_801FB098[0x26];
    mp->f20[3] = (f32)(s8)mp->b18[3] / (s8)lbl_801FB098[0x26];
    mp->f20[4] = (f32)mp->b18[4] / lbl_801FB098[0x27];
    mp->f20[5] = (f32)mp->b18[5] / lbl_801FB098[0x27];
    mp->f20[6] = (f32)mp->b18[6] / lbl_801FB098[0x28];
    mp->f20[7] = (f32)mp->b18[7] / lbl_801FB098[0x28];
}

#pragma push
#pragma inline_depth(1)
void HSD_PadRenewMasterStatus(void) {
    u8 *g = lbl_801FB098;
    PadHist150 *h = (PadHist150 *)g;
    PadSlot *slot = (PadSlot *)(g + 0x34);
    PadEnt150 *src;
    s32 flags;
    int i;
    s32 en;
    s32 pad[2];
    en = OSDisableInterrupts();
    if (h->filled != 0) {
        PadSet150 *q = &h->buf[h->head];
        flags = q->extra;
        h->head = (h->head + 1) % h->count;
        h->filled--;
        for (i = 0, src = q->e; i < 4; i++, slot = (PadSlot *)((u8 *)slot + 0x44), src++) {
            slot->prev = slot->cur;
            slot->b42 = src->axis;
            slot->pad40[1] = (flags & lbl_8017B380[i]) ? 1 : 0;
            if ((s8)slot->b42 == 0) {
                slot->cur = src->bits;
                slot->b18[0] = src->pad2[0];
                slot->b18[1] = src->pad2[1];
                slot->b18[2] = src->pad2[2];
                slot->b18[3] = src->pad2[3];
                slot->b18[4] = src->pad2[4];
                slot->b18[5] = src->pad2[5];
                slot->b18[6] = src->pad2[6];
                slot->b18[7] = src->pad2[7];
                switch ((s32)g[0x1C]) {
                case 0:
                    HSD_PadClampCheck3(&slot->b18[0], &slot->b18[1], g[0x1D], g[0x1F], g[0x1E]);
                    HSD_PadClampCheck3(&slot->b18[2], &slot->b18[3], g[0x1D], g[0x1F], g[0x1E]);
                    break;
                default:
                    break;
                }
                HSD_PadClampCheck1(&slot->b18[4], g[0x20], g[0x22], g[0x21]);
                HSD_PadClampCheck1(&slot->b18[5], g[0x20], g[0x22], g[0x21]);
                HSD_PadClampCheck1(&slot->b18[6], g[0x23], g[0x25], g[0x24]);
                HSD_PadClampCheck1(&slot->b18[7], g[0x23], g[0x25], g[0x24]);
                switch ((s32)g[0x14]) {
                case 0:
                    HSD_PadADConvertCheck1((s32 *)slot, slot->b18[0], slot->b18[1], 0x10000, 0x20000, 0x40000, 0x80000);
                    HSD_PadADConvertCheck1((s32 *)slot, slot->b18[2], slot->b18[3], 0x100000, 0x200000, 0x400000, 0x800000);
                    break;
                default:
                    break;
                }
                slot->f20[0] = (f32)(s8)slot->b18[0] / (s8)lbl_801FB098[0x26];
                slot->f20[1] = (f32)(s8)slot->b18[1] / (s8)lbl_801FB098[0x26];
                slot->f20[2] = (f32)(s8)slot->b18[2] / (s8)lbl_801FB098[0x26];
                slot->f20[3] = (f32)(s8)slot->b18[3] / (s8)lbl_801FB098[0x26];
                slot->f20[4] = (f32)slot->b18[4] / lbl_801FB098[0x27];
                slot->f20[5] = (f32)slot->b18[5] / lbl_801FB098[0x27];
                slot->f20[6] = (f32)slot->b18[6] / lbl_801FB098[0x28];
                slot->f20[7] = (f32)slot->b18[7] / lbl_801FB098[0x28];
                HSD_PadCrossDir((u8 *)slot);
            } else if ((s8)slot->b42 == -3) {
                slot->b42 = 0;
            } else {
                slot->cur = 0;
                slot->b18[3] = 0; slot->b18[2] = 0; slot->b18[1] = 0; slot->b18[0] = 0;
                slot->b18[7] = 0; slot->b18[6] = 0; slot->b18[5] = 0; slot->b18[4] = 0;
                slot->f20[3] = 0.0f; slot->f20[2] = 0.0f;
                slot->f20[1] = 0.0f; slot->f20[0] = 0.0f;
                slot->f20[7] = 0.0f; slot->f20[6] = 0.0f;
                slot->f20[5] = 0.0f; slot->f20[4] = 0.0f;
            }
            slot->pressed = slot->cur & (slot->prev ^ slot->cur);
            slot->released = slot->prev & (slot->prev ^ slot->cur);
            if ((slot->prev ^ slot->cur) != 0) {
                slot->repeat = slot->pressed;
                slot->timer = *(s32 *)(g + 0xC);
            } else if (--slot->timer != 0) {
                slot->repeat = 0;
            } else {
                slot->repeat = slot->cur;
                slot->timer = *(s32 *)(g + 0x10);
            }
        }
    }
    OSRestoreInterrupts(en);
}

#pragma pop
void HSD_PadRenewCopyStatus(void) {
    u8 *base = lbl_801FB098;
    PadSlot *src = (PadSlot *)(base + 0x34);
    PadSlot *dst = (PadSlot *)(base + 0x144);
    int i;
    for (i = 0; i < 4; i++, src = (PadSlot *)((u8 *)src + 0x44), dst = (PadSlot *)((u8 *)dst + 0x44)) {
        dst->prev = dst->cur;
        dst->b42 = src->b42;
        dst->pad40[1] = src->pad40[1];
        if ((s8)dst->b42 == 0) {
            dst->cur = src->cur;
            dst->b18[0] = src->b18[0];
            dst->b18[1] = src->b18[1];
            dst->b18[2] = src->b18[2];
            dst->b18[3] = src->b18[3];
            dst->b18[4] = src->b18[4];
            dst->b18[5] = src->b18[5];
            dst->b18[6] = src->b18[6];
            dst->b18[7] = src->b18[7];
            dst->f20[0] = src->f20[0];
            dst->f20[1] = src->f20[1];
            dst->f20[2] = src->f20[2];
            dst->f20[3] = src->f20[3];
            dst->f20[4] = src->f20[4];
            dst->f20[5] = src->f20[5];
            dst->f20[6] = src->f20[6];
            dst->f20[7] = src->f20[7];
        } else {
            dst->cur = 0;
            dst->b18[3] = 0; dst->b18[2] = 0; dst->b18[1] = 0; dst->b18[0] = 0;
            dst->b18[7] = 0; dst->b18[6] = 0; dst->b18[5] = 0; dst->b18[4] = 0;
            dst->f20[3] = 0.0f; dst->f20[2] = 0.0f;
            dst->f20[1] = 0.0f; dst->f20[0] = 0.0f;
            dst->f20[7] = 0.0f; dst->f20[6] = 0.0f;
            dst->f20[5] = 0.0f; dst->f20[4] = 0.0f;
        }
        dst->pressed = dst->cur & (dst->prev ^ dst->cur);
        dst->released = dst->prev & (dst->prev ^ dst->cur);
        if ((dst->prev ^ dst->cur) != 0) {
            dst->repeat = dst->pressed;
            dst->timer = *(s32 *)(base + 0xC);
        } else if (--dst->timer != 0) {
            dst->repeat = 0;
        } else {
            dst->repeat = dst->cur;
            dst->timer = *(s32 *)(base + 0x10);
        }
    }
}

typedef struct { u8 b[0x34]; } S34_80151974;
typedef struct { u8 b[0x44]; } S44_80151974;
typedef struct SeqState {
    u8 pad0[8];
    u8 state;
    u8 pad9;
    u8 val;
    u8 padB;
    u16 loopCnt;
    u16 runCnt;
    s32 remain;
    u8 *loopPtr;
    u8 *cur;
    u8 *start;
} SeqState;
extern u8 lbl_801FB2F0[];
extern void HSD_PadRumbleFree();
typedef struct QNode {
    struct QNode *next;
    s32 unk4;
    u8 unk8;
    u8 unk9;
    u8 unkA;
    u16 unkC;
    u16 unkE;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1C;
} QNode;
typedef struct QPool {
    u16 max;
    u16 pad;
    QNode *free;
} QPool;
typedef struct QList {
    u32 pad0;
    u16 count;
    u16 pad6;
    QNode *head;
} QList;
typedef struct QInit { s32 a, b, c; } QInit;
extern QInit lbl_801A6CE0;
typedef struct N151 {
    struct N151 *next;
} N151;
typedef struct E151 {
    u8 cur;
    u8 prev;
    u8 raw;
    u8 pad3;
    u16 count;
    u8 pad6[2];
    N151 *list;
} E151;
extern S34_80151974 lbl_801A6CAC;
extern S44_80151974 lbl_801A6C68;
void PADInit(void);
void HSD_PadRumbleInit(u16, s32);
void HSD_PadInit(u8 arg0, s32 arg1, u16 arg2, s32 arg3) {
    u8 *g = lbl_801FB098;
    S44_80151974 tmp;
    s32 i;
    *(S34_80151974 *)g = lbl_801A6CAC;
    g[0] = arg0;
    *(s32 *)(g + 8) = arg1;
    HSD_PadRumbleInit(arg2, arg3);
    tmp = lbl_801A6C68;
    for (i = 0; i < 4; i++) {
        S44_80151974 *a = &((S44_80151974 *)(g + 0x34))[i];
        S44_80151974 *b = &((S44_80151974 *)(g + 0x144))[i];
        *a = tmp;
        *b = tmp;
    }
    PADInit();
}

#pragma push
#pragma dont_inline on
#pragma pop
#pragma push
#pragma dont_inline off
#pragma pop
