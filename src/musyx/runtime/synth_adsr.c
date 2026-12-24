/* musyx/runtime/synth_adsr.c: 0x8012E324-0x8012E9D0. MusyX, the sound library; file and function names from the public MusyX source (AxioDL/musyx), whose compiled code matches (docs/library_functions.tsv). */
#include "common.h"

void adsrConvertTimeCents(s32 arg0) {
    M2C_UNK __cvt_fp2unsigned(f32);
    f32 powf(f32, f32, f32);
    __cvt_fp2unsigned(1000.0f * powf(2.0f, 1.2715658e-8f * (f32) arg0, 1.2715658e-8f));
}

typedef struct EnvState {
    u8 type;
    u8 state;
    u8 pad2[2];
    u32 cnt;
    s32 val;
    s32 val2;
    u32 step;
    u32 a;
    u32 b;
    u16 c;
    u8 pad1e[8];
    u8 flag;
} EnvState;
extern u16 lbl_801A2778[];
s32 salChangeADSRState(EnvState *p) {
    s32 ret = 0;
    s32 i;
    u32 t;
    switch (p->type) {
    case 0:
        switch (p->state) {
        case 0:
            t = p->a;
            p->cnt = t;
            if (t != 0) {
                p->state = 1;
                p->val = 0;
                p->step = 0x7FFF0000 / p->a;
                break;
            }
        case 1:
            t = p->b;
            p->cnt = t;
            if (t != 0) {
                p->state = 2;
                p->val = 0x7FFF0000;
                p->step = -((0x7FFF0000 - (p->c << 16)) / p->b);
                break;
            }
        case 2:
            if (p->c != 0) {
                p->state = 3;
                p->val = p->c << 16;
                p->step = 0;
                break;
            }
        case 4:
            p->val = 0;
            ret = 1;
            break;
        }
        break;
    case 1:
        switch (p->state) {
        case 0:
            t = p->a;
            p->cnt = t;
            if (t != 0) {
                p->state = 1;
                if (p->flag == 0) {
                    p->val = 0;
                    p->step = 0x7FFF0000 / p->cnt;
                } else {
                    p->val2 = 0;
                    p->val = 0;
                    p->step = 0xC10000 / p->cnt;
                }
                break;
            }
        case 1:
            p->cnt = (p->b * ((u32)((0xC1 - p->c) << 16) / 193)) >> 16;
            if (p->cnt != 0) {
                p->state = 2;
                p->val = 0x7FFF0000;
                p->val2 = 0xC10000;
                p->step = -((u32)((0xC1 - p->c) << 16) / p->cnt);
                break;
            }
        case 2:
            if (p->c != 0) {
                p->state = 3;
                p->val2 = p->c << 16;
                i = 0xC1 - ((p->val2 + 0x8000) >> 16);
                if (i < 0) i = 0;
                p->val = lbl_801A2778[i] << 16;
                p->step = 0;
                break;
            }
        case 4:
            p->val = 0;
            ret = 1;
            break;
        }
        break;
    }
    return ret;
}

void adsrSetup(void *arg0) {
    M2C_UNK salChangeADSRState();
    M2C_FIELD(arg0, s8 *, 1) = 0;
    salChangeADSRState();
}

extern u8 lbl_801A28FC[];
extern u32 __cvt_fp2unsigned(f32, f32, f32);
s32 adsrStartRelease(u8 *p, u32 arg1) {
    f32 f;
    switch (p[0]) {
    case 0:
        p[1] = 4;
        *(u32 *)(p + 4) = arg1;
        if (arg1 == 0) {
            *(u32 *)(p + 4) = 1;
            *(s32 *)(p + 0x10) = 0;
            return 1;
        }
        *(s32 *)(p + 0x10) = -(*(u32 *)(p + 8) / arg1);
        break;
    case 1:
        if (p[0x26] == 0 && p[1] == 1) {
            *(s32 *)(p + 0xC) = (0xC1 - lbl_801A28FC[*(s32 *)(p + 8) >> 0x15]) << 0x10;
        }
        f = 0.0003238342f * (f32)*(s32 *)(p + 0xC);
        *(u32 *)(p + 4) = __cvt_fp2unsigned(f * (f32)arg1, f, 0.0003238342f) >> 0xC;
        p[1] = 4;
        if (*(u32 *)(p + 4) == 0) {
            *(u32 *)(p + 4) = 1;
            *(u32 *)(p + 8) = 0;
            *(s32 *)(p + 0xC) = 0;
            *(s32 *)(p + 0x10) = 0;
            return 1;
        }
        *(s32 *)(p + 0x10) = -(*(u32 *)(p + 0xC) / *(u32 *)(p + 4));
        break;
    }
    return 0;
}

s32 adsrRelease(u8 *arg0) {
    extern s32 adsrStartRelease(u8 *, s32);
    switch (arg0[0]) {
    case 0:
    case 1:
        return adsrStartRelease(arg0, *(s32 *)(arg0 + 0x20));
    default:
        return 0;
    }
}

typedef struct EnvState_E7AC {
    u8 mode;
    u8 type;
    u8 pad2[2];
    s32 count;
    s32 pos;
    s32 pos2;
    s32 step;
    u8 pad14[0x12];
    u8 flag;
} EnvState_E7AC;
s32 adsrHandle(EnvState_E7AC *s, u16 *out1, u16 *out2) {
    extern s32 salChangeADSRState();
    s32 ret = 0;
    s32 old;
    s32 d;
    s32 i;
    switch (s->mode) {
    case 0:
        if (s->type != 3) {
            old = s->pos;
            s->pos = old + s->step;
            *out1 = old >> 16;
            d = s->step;
            if (d >= 0) {
                *out2 = d >> 21;
            } else {
                *out2 = -(-d >> 21);
            }
            if (--s->count == 0) {
                ret = salChangeADSRState();
            }
        } else {
            *out1 = s->pos >> 16;
            *out2 = 0;
        }
        break;
    case 1:
        if (s->type != 3) {
            old = s->pos;
            if (s->flag == 0 && s->type == 1) {
                s->pos = old + s->step;
            } else {
                s->pos2 = s->pos2 + s->step;
                i = 0xC1 - ((s->pos2 + 0x8000) >> 16);
                if (i < 0) {
                    i = 0;
                }
                s->pos = lbl_801A2778[i] << 16;
            }
            *out1 = old >> 16;
            d = s->pos - old;
            if (d >= 0) {
                *out2 = d >> 21;
            } else {
                *out2 = -(-d >> 21);
            }
            if (--s->count == 0) {
                ret = salChangeADSRState();
            }
        } else {
            *out1 = s->pos >> 16;
            *out2 = 0;
        }
        break;
    }
    return ret;
}

s32 adsrHandleLowPrecision(s32 arg0, s32 arg1, s32 arg2) {
    extern u32 adsrHandle(s32, s32, s32);
    u8 i;
    for (i = 0; i < 0xF; i++) {
        if (adsrHandle(arg0, arg1, arg2) != 0) {
            return 1;
        }
    }
    return 0;
}
