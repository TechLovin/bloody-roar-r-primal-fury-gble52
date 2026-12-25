/* 0x801507F8-0x80151BBC. File name as in Melee's sysdolphin, whose compiled functions are identical (docs/library_functions.tsv). */
#include "common.h"
#include "sysdolphin/baselib/controller.h"
#include "sysdolphin/baselib/rumble.h"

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
    s32 repeatStart;
    s32 repeatInterval;
    u8 pad14[0x12];
    s8 scaleStick;
    u8 scaleTrigger;
    u8 scaleAnalog;
    u8 crossDir;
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
extern u8 HSD_PadLibData[];
u8 HSD_PadGetRawQueueCount(void) {
    s32 en;
    u8 v;
    s32 pad[2];
    en = OSDisableInterrupts();
    v = HSD_PadLibData[3];
    OSRestoreInterrupts(en);
    return v;
}

extern s32 PADRead(PadSet150 *);
extern void PADReset(u32);
extern s32 OSGetResetSwitchState(void);
extern u32 lbl_8017B380[4];
void HSD_PadRenewRawStatus(void) {
    PadSet150 cur;
    u8 spare[0x20];
    PadHist150 *h = (PadHist150 *)HSD_PadLibData;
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
    u8 *p = HSD_PadLibData;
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

static inline f32 rsqrt80150C68(f32 x) {
    volatile f32 y;
    if (x > 0.0f) {
        f64 guess = __frsqrte((f64) x);
        guess = 0.5 * guess * (3.0 - guess * guess * x);
        guess = 0.5 * guess * (3.0 - guess * guess * x);
        guess = 0.5 * guess * (3.0 - guess * guess * x);
        y = (f32) (x * guess);
        return y;
    }
    return x;
}

void HSD_PadClampCheck3(u8 *arg0, u8 *arg1, u8 shift, s8 min, s8 max) {
    s8 *x = (s8 *)arg0;
    s8 *y = (s8 *)arg1;
    f32 r = rsqrt80150C68((f32)*x * (f32)*x + (f32)*y * (f32)*y);
    if (r < min) {
        *x = *y = 0;
        return;
    }
    if (r > max) {
        *x = (f32)*x * max / r;
        *y = (f32)*y * max / r;
        r = rsqrt80150C68((f32)*x * (f32)*x + (f32)*y * (f32)*y);
    }
    if (shift == 1 && r > 1e-10f) {
        *x = *x - (f32)*x * min / r;
        *y = *y - (f32)*y * min / r;
    }
}

static inline f32 sqrt_150(f32 d) {
    volatile f32 y[2];
    if (d > 0.0f) {
        f64 r = __frsqrte(d);
        r = 0.5 * r * (3.0 - ((f64) d * (r * r)));
        r = 0.5 * r * (3.0 - ((f64) d * (r * r)));
        r = 0.5 * r * (3.0 - ((f64) d * (r * r)));
        y[0] = (f32) ((f64) d * r);
        return y[0];
    }
    return d;
}

void HSD_PadADConvertCheck1(s32 *arg0, s8 arg1, s8 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6) {
    extern u8 HSD_PadLibData[];
    extern f32 atan2(f32, f32);
    u8 *g = HSD_PadLibData;
    f32 len;
    f32 ang;
    f32 t;
    len = sqrt_150((f32) arg1 * (f32) arg1 + (f32) arg2 * (f32) arg2);
    if (0.0f == (f32) arg1) {
        if ((f32) arg2 >= 0.0f) {
            ang = 1.5707963705062866f;
        } else {
            ang = -1.5707963705062866f;
        }
    } else {
        ang = atan2((f32) arg2, (f32) arg1);
    }
    t = 0.5f * *(f32 *)(g + 0x18);
    if (!(len < (f32) (s8) g[0x15])) {
        if (ang < -2.356194490192345 + t) {
            *arg0 |= arg5;
        }
        if (ang >= -2.356194490192345 - t && ang <= -0.7853981633974483 + t) {
            *arg0 |= arg4;
        }
        if (ang > -0.7853981633974483 - t && ang < 0.7853981633974483 + t) {
            *arg0 |= arg6;
        }
        if (ang >= 0.7853981633974483 - t && ang <= 2.356194490192345 + t) {
            *arg0 |= arg3;
        }
        if (ang > 2.356194490192345 - t) {
            *arg0 |= arg5;
        }
    }
}

void HSD_PadCrossDir(u8 *arg0) {
    u32 *flags = (u32 *)arg0;
    switch (HSD_PadLibData[0x29]) {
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
    u8 *p = HSD_PadLibData;
    switch (p[0x1C]) {
    case 0:
        HSD_PadClampCheck3(&mp->b18[0], &mp->b18[1], p[0x1D], p[0x1F], p[0x1E]);
        HSD_PadClampCheck3(&mp->b18[2], &mp->b18[3], p[0x1D], p[0x1F], p[0x1E]);
        break;
    default:
        break;
    }
    HSD_PadClampCheck1(&mp->b18[4], p[0x20], p[0x22], p[0x21]);
    HSD_PadClampCheck1(&mp->b18[5], p[0x20], p[0x22], p[0x21]);
    HSD_PadClampCheck1(&mp->b18[6], p[0x23], p[0x25], p[0x24]);
    HSD_PadClampCheck1(&mp->b18[7], p[0x23], p[0x25], p[0x24]);
}

static inline void HSD_PadADConvert(PadSlot *mp) {
    u8 *p = HSD_PadLibData;
    switch (p[0x14]) {
    case 0:
        HSD_PadADConvertCheck1((s32 *)mp, mp->b18[0], mp->b18[1], 0x10000, 0x20000, 0x40000, 0x80000);
        HSD_PadADConvertCheck1((s32 *)mp, mp->b18[2], mp->b18[3], 0x100000, 0x200000, 0x400000, 0x800000);
        break;
    default:
        break;
    }
}

static inline void HSD_PadScale(PadSlot *mp) {
    u8 *p = HSD_PadLibData;
    mp->f20[0] = (f32)(s8)mp->b18[0] / *(s8 *)(p + 0x26);
    mp->f20[1] = (f32)(s8)mp->b18[1] / *(s8 *)(p + 0x26);
    mp->f20[2] = (f32)(s8)mp->b18[2] / *(s8 *)(p + 0x26);
    mp->f20[3] = (f32)(s8)mp->b18[3] / *(s8 *)(p + 0x26);
    mp->f20[4] = (f32)mp->b18[4] / *(u8 *)(p + 0x27);
    mp->f20[5] = (f32)mp->b18[5] / *(u8 *)(p + 0x27);
    mp->f20[6] = (f32)mp->b18[6] / *(u8 *)(p + 0x28);
    mp->f20[7] = (f32)mp->b18[7] / *(u8 *)(p + 0x28);
}

#pragma push
#pragma inline_depth(1)
void HSD_PadRenewMasterStatus(void) {
    PadHist150 *h = (PadHist150 *)HSD_PadLibData;
    PadSlot *slot = (PadSlot *)((u8 *)h + 0x34);
    PadEnt150 *src;
    s32 flags;
    int i;
    s32 en;
    s32 pad[2];
    en = OSDisableInterrupts();
    if (h->filled != 0) {
        src = h->buf[h->head].e;
        flags = h->buf[h->head].extra;
        h->head = (h->head + 1) % h->count;
        h->filled--;
        for (i = 0; i < 4; i++, slot = (PadSlot *)((u8 *)slot + 0x44), src++) {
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
                HSD_PadClamp(slot);
                HSD_PadADConvert(slot);
                HSD_PadScale(slot);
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
                slot->timer = h->repeatStart;
            } else if (--slot->timer != 0) {
                slot->repeat = 0;
            } else {
                slot->repeat = slot->cur;
                slot->timer = h->repeatInterval;
            }
        }
    }
    OSRestoreInterrupts(en);
}

#pragma pop
void HSD_PadRenewCopyStatus(void) {
    u8 *base = HSD_PadLibData;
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
extern u8 padRumbleLists[];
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
typedef struct PadLib {
    S34_80151974 info;
    S44_80151974 master[4]; /* 0x34 */
    S44_80151974 copy[4];   /* 0x144 */
} PadLib;
u8 HSD_PadLibData[0x34];
S44_80151974 HSD_PadMasterStatus[4]; /* master status */
S44_80151974 HSD_PadCopyStatus[4]; /* copy status */
void HSD_PadInit(u8 arg0, s32 arg1, u16 arg2, s32 arg3) {
    PadHist150 *h = (PadHist150 *)HSD_PadLibData;
    int i;
    *(S34_80151974 *)h = lbl_801A6CAC;
    h->count = arg0;
    h->buf = (PadSet150 *)arg1;
    HSD_PadRumbleInit(arg2, arg3);
    for (i = 0; i < 4; i++) {
        S44_80151974 *mp = &HSD_PadMasterStatus[i];
        S44_80151974 *cp = &HSD_PadCopyStatus[i];
        *mp = lbl_801A6C68;
        *cp = lbl_801A6C68;
    }
    PADInit();
}

#pragma push
#pragma dont_inline on
#pragma pop
#pragma push
#pragma dont_inline off
#pragma pop
