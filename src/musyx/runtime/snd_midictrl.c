/* musyx/runtime/snd_midictrl.c: 0x80134504-0x801360B0. MusyX, the sound library; file and function names from the public MusyX source (AxioDL/musyx), whose compiled code matches (docs/library_functions.tsv). */
#include "common.h"

#pragma push
#pragma fp_contract off
static inline f32 my_sqrtf(f32 x) {
    extern f32 lbl_80201A28;
    extern f64 lbl_80201A30;
    extern f64 lbl_80201A38;
    if (x > lbl_80201A28) {
        volatile f32 y;
        f64 r = __frsqrte(x);
        r = lbl_80201A30 * r * (lbl_80201A38 - ((f64) x * (r * r)));
        r = lbl_80201A30 * r * (lbl_80201A38 - ((f64) x * (r * r)));
        r = lbl_80201A30 * r * (lbl_80201A38 - ((f64) x * (r * r)));
        y = (f32) ((f64) x * r);
        return y;
    }
    return x;
}

void inpSetGlobalMIDIDirtyFlag(u8 a, u8 b, u32 c) {
    extern u32 lbl_801F6F48[][16];
    lbl_801F6F48[b][a] |= c;
}

#pragma pop

typedef struct { char pad[0x210]; u8 cnt; } Hdr8013452C;
extern Hdr8013452C lbl_801E19D8;
extern u8 *lbl_801FFCE8;
extern void synthKeyStateUpdate(void *);
#define SETVAL(v) do { \
    u32 i; int off = 0; \
    for (i = 0; i < lbl_801E19D8.cnt; i++) { \
        u8 *e = lbl_801FFCE8 + off; \
        if (a2 == e[0x122] && a1 == e[0x121]) { \
            e[0x1DB] = v; \
            lbl_801FFCE8[off + 0x1DA] = v; \
        } \
        off += 0x408; \
    } } while (0)
#define CHK (u16)(lbl_801F0948[a2 * 0x860 + a1 * 0x86 + 0x124] | (lbl_801F0948[a2 * 0x860 + a1 * 0x86 + 0x125] << 8))
static inline void sw8013452C(u8 a0, u8 a1, u8 a2, u8 a3) {
    extern u8 lbl_801F0948[];
    switch (a0) {
    case 0x26:
        break;
    case 6:
        if (CHK != 0) return;
        if (a3 > 0x18) a3 = 0x18;
        lbl_801F0948[a2 * 0x10 + a1 + 0x6800] = a3;
        SETVAL(a3);
        break;
    case 0x60:
        if (CHK != 0) return;
        a3 = lbl_801F0948[a2 * 0x10 + a1 + 0x6800];
        if (a3 != 0) a3--;
        lbl_801F0948[a2 * 0x10 + a1 + 0x6800] = a3;
        SETVAL(a3);
        break;
    case 0x61:
        if (CHK != 0) return;
        a3 = lbl_801F0948[a2 * 0x10 + a1 + 0x6800];
        if (a3 < 0x18) a3++;
        lbl_801F0948[a2 * 0x10 + a1 + 0x6800] = a3;
        SETVAL(a3);
        break;
    }
}

static inline void upd8013452C(u8 a1, u8 a2, u8 v) {
    u32 i;
    int off = 0;
    for (i = 0; i < lbl_801E19D8.cnt; i++) {
        u8 *e = lbl_801FFCE8 + off;
        if (a2 == e[0x122] && a1 == e[0x121]) {
            e[0x1DB] = v;
            lbl_801FFCE8[off + 0x1DA] = v;
        }
        off += 0x408;
    }
}

#define CHKB (u16)(B[a2 * 0x860 + a1 * 0x86 + 0x124] | (B[a2 * 0x860 + a1 * 0x86 + 0x125] << 8))
static inline void swb8013452C(u8 *B, u8 a0, u8 a1, u8 a2, u8 a3) {
    switch (a0) {
    case 0x26:
        break;
    case 6:
        if (CHKB == 0) {
            u8 v = a3;
            if (v > 0x18) v = 0x18;
            B[a2 * 0x10 + a1 + 0x6800] = v;
            SETVAL(v);
        }
        break;
    case 0x60:
        if (CHKB == 0) {
            u8 v = B[a2 * 0x10 + a1 + 0x6800];
            if (v != 0) v--;
            B[a2 * 0x10 + a1 + 0x6800] = v;
            SETVAL(v);
        }
        break;
    case 0x61:
        if (CHKB == 0) {
            u8 v = B[a2 * 0x10 + a1 + 0x6800];
            if (v < 0x18) v++;
            B[a2 * 0x10 + a1 + 0x6800] = v;
            SETVAL(v);
        }
        break;
    }
}

#define SWITCH_BODY \
    switch (a0) { \
    case 0x26: break; \
    case 6: \
        if (CHK != 0) { \
        } else { \
            u8 v = a3; \
            if (v > 0x18) v = 0x18; \
            lbl_801F0948[a2 * 0x10 + a1 + 0x6800] = v; \
            SETVAL(v); \
        } \
        break; \
    case 0x60: \
        if (CHK == 0) { \
            u8 v = lbl_801F0948[a2 * 0x10 + a1 + 0x6800]; \
            if (v != 0) v--; \
            lbl_801F0948[a2 * 0x10 + a1 + 0x6800] = v; \
            SETVAL(v); \
        } \
        break; \
    case 0x61: \
        if (CHK == 0) { \
            u8 v = lbl_801F0948[a2 * 0x10 + a1 + 0x6800]; \
            if (v < 0x18) v++; \
            lbl_801F0948[a2 * 0x10 + a1 + 0x6800] = v; \
            SETVAL(v); \
        } \
        break; \
    }
void inpSetMidiCtrl(u8 a0, u8 a1, u8 a2, u8 a3) {
    extern u8 lbl_801F0948[];
    u8 *B = lbl_801F0948;
    u32 i;
    int off;
    if (a1 != 0xFF) {
        if (a2 != 0xFF) {
            swb8013452C(B, a0, a1, a2, a3);
            B[a2 * 0x860 + a1 * 0x86 + a0 + 0xC0] = a3 & 0x7F;
            off = 0;
            for (i = 0; i < lbl_801E19D8.cnt; i++) {
                u8 *e = lbl_801FFCE8 + off;
                if (a2 == e[0x122] && a1 == e[0x121]) {
                    *(s32 *)(e + 0x218) = 0x1FFF;
                    synthKeyStateUpdate(lbl_801FFCE8 + off);
                }
                off += 0x408;
            }
            *(s32 *)(B + a2 * 0x40 + a1 * 4 + 0x6600) = 0xFF;
            return;
        }
        swb8013452C(B, a0, a1, a2, a3);
        B[a1 * 0x86 + a0 + 0x43C0] = a3 & 0x7F;
        off = 0;
        for (i = 0; i < lbl_801E19D8.cnt; i++) {
            u8 *e = lbl_801FFCE8 + off;
            if (a2 == e[0x122] && a1 == e[0x121]) {
                *(s32 *)(e + 0x218) = 0x1FFF;
                synthKeyStateUpdate(lbl_801FFCE8 + off);
            }
            off += 0x408;
        }
    }
}

void inpSetMidiCtrl14(u32 arg0, u8 arg1, u8 arg2, u16 arg3) {
    extern void inpSetMidiCtrl(u32, u8, u8, u8);
    if (arg1 != 0xFF) {
        u8 a = arg0;
        if (a < 0x40) {
            u8 t = a & 0x1F;
            inpSetMidiCtrl(t, arg1, arg2, (u8)(arg3 >> 7));
            inpSetMidiCtrl(t + 0x20, arg1, arg2, arg3 & 0x7F);
            return;
        }
        if ((u8)(arg0 - 0x80) <= 1) {
            inpSetMidiCtrl(a & 0xFE, arg1, arg2, (u8)(arg3 >> 7));
            inpSetMidiCtrl((a & 0xFE) + 1, arg1, arg2, arg3 & 0x7F);
            return;
        }
        if ((u8)(arg0 - 0x84) <= 1) {
            inpSetMidiCtrl(a & 0xFE, arg1, arg2, (u8)(arg3 >> 7));
            inpSetMidiCtrl((a & 0xFE) + 1, arg1, arg2, arg3 & 0x7F);
            return;
        }
        inpSetMidiCtrl(arg0, arg1, arg2, (u8)(arg3 >> 7));
    }
}

extern u8 lbl_8017B0C0[];
extern u8 lbl_8017B148[];
extern u8 lbl_801F0A08[];
extern u8 lbl_801F4D08[];
void *memcpy(void *, const void *, unsigned long);
void inpSetMidiLastNote(u8, u8, u8);
void inpSetMidiPortState(u8, u8, u8);
void inpResetMidiCtrl(u8 a, u8 b, u32 c) {
    u8 *src = c ? lbl_8017B0C0 : lbl_8017B148;
    u8 *dst;
    int i;
    if (b != 0xFF) {
        dst = lbl_801F0A08 + b * 0x860 + a * 0x86;
    } else {
        dst = lbl_801F4D08 + a * 0x86;
    }
    if (c != 0) {
        memcpy(dst, src, 0x86);
    } else {
        for (i = 0; i < 0x86; i++) {
            if (src[i] != 0xFF) {
                dst[i] = src[i];
            }
        }
    }
    inpSetMidiLastNote(a, b, 0xFF);
    inpSetMidiPortState(a, b, 0);
}

extern u8 lbl_801F7148[][16];
extern u8 lbl_801F71C8[];
u16 inpGetMidiCtrl(u32 arg0, u8 arg1, u8 arg2) {
    extern u8 lbl_801F0948[][16][0x86];
    u8 (*b)[16][0x86] = lbl_801F0948;
    if (arg1 != 0xFF) {
        if (arg2 != 0xFF) {
            if ((u8)arg0 < 0x40) {
                return ((b[arg2][arg1][((u8)arg0 & 0x1F) + 0xC0] << 7) | b[arg2][arg1][((u8)arg0 & 0x1F) + 0xE0]) & 0xFFFF;
            }
            if ((u8)arg0 < 0x46) {
                return b[arg2][arg1][(u8)arg0 + 0xC0] < 0x40 ? 0 : 0x3FFF;
            }
            if ((u8)arg0 >= 0x60 && (u8)arg0 < 0x66) {
                return 0;
            }
            if ((u8)(arg0 - 0x80) <= 1) {
                return ((b[arg2][arg1][(arg0 & 0xFE) + 0xC0] << 7) | b[arg2][arg1][(arg0 & 0xFE) + 0xC1]) & 0xFFFF;
            }
            if ((u8)(arg0 - 0x84) <= 1) {
                return ((b[arg2][arg1][(arg0 & 0xFE) + 0xC0] << 7) | b[arg2][arg1][(arg0 & 0xFE) + 0xC1]) & 0xFFFF;
            }
            return (b[arg2][arg1][(u8)arg0 + 0xC0] << 7) & 0xFF80;
        }
        if ((u8)arg0 < 0x40) {
            return ((lbl_801F0948[8][arg1][(arg0 & 0x1F) + 0xC0] << 7) | lbl_801F0948[8][arg1][(arg0 & 0x1F) + 0xE0]) & 0xFFFF;
        }
        if ((u8)arg0 < 0x46) {
            return b[8][arg1][(u8)arg0 + 0xC0] < 0x40 ? 0 : 0x3FFF;
        }
        if ((u8)arg0 >= 0x60 && (u8)arg0 < 0x66) {
            return 0;
        }
        if ((u8)(arg0 - 0x80) <= 1) {
            return ((b[8][arg1][(arg0 & 0xFE) + 0xC0] << 7) | b[8][arg1][(arg0 & 0xFE) + 0xC1]) & 0xFFFF;
        }
        if ((u8)(arg0 - 0x84) <= 1) {
            return ((b[8][arg1][(arg0 & 0xFE) + 0xC0] << 7) | b[8][arg1][(arg0 & 0xFE) + 0xC1]) & 0xFFFF;
        }
        return (b[8][arg1][(u8)arg0 + 0xC0] << 7) & 0xFF80;
    }
    return 0;
}

u8 *inpGetChannelDefaults(u8 arg0, u8 arg1) {
    if (arg1 == 0xFF) {
        return &lbl_801F71C8[arg0];
    }
    return &lbl_801F7148[arg1][arg0];
}

void inpResetChannelDefaults(u8 arg0, u8 arg1) {
    u8 *p;
    if (arg1 != 0xFF) {
        p = &lbl_801F7148[arg1][arg0];
    } else {
        p = &lbl_801F71C8[arg0];
    }
    *p = 2;
}

void inpAddCtrl(u8 *arg0, s8 arg1, s32 arg2, u8 arg3, u32 arg4) {
    extern s8 inpTranslateExCtrl(s8);
    u32 idx;
    if (arg3 == 0) {
        arg0[0x22] = 0;
    }
    idx = arg0[0x22];
    if (idx < 4) {
        arg0[0x22] = idx + 1;
        if (arg4 == 0) {
            arg1 = inpTranslateExCtrl(arg1);
        } else {
            arg3 |= 0x10;
        }
        arg0[(u8)idx * 8] = arg1;
        arg0[(u8)idx * 8 + 1] = arg3;
        *(s32 *)&arg0[(u8)idx * 8 + 4] = arg2;
    }
}

extern u8 lbl_801F09C8[];
void inpFXCopyCtrl(u8 arg0, u8 *arg1, u8 *arg2) {
    extern u8 lbl_801F0948[][16];
    u8 *base = (u8 *)lbl_801F0948;
    u8 dst = *(u32 *)(arg1 + 0xF4);
    u8 src = *(u32 *)(arg2 + 0xF4);
    if (arg0 < 0x40) {
        u8 i = arg0 & 0x1F;
        u8 (*t)[0x86] = (u8 (*)[0x86])(base + 0x43E0);
        (base + dst * 0x86 + i)[0x43C0] = (base + src * 0x86 + i)[0x43C0];
        t[dst][i] = t[src][i];
        return;
    }
    if ((u8)(arg0 - 0x80) <= 1) {
        u8 i = arg0 & 0xFE;
        u8 (*t)[0x86] = (u8 (*)[0x86])(base + 0x43C1);
        (base + dst * 0x86 + i)[0x43C0] = (base + src * 0x86 + i)[0x43C0];
        t[dst][i] = t[src][i];
        return;
    }
    if ((u8)(arg0 - 0x84) <= 1) {
        u8 i = arg0 & 0xFE;
        u8 (*t)[0x86] = (u8 (*)[0x86])(base + 0x43C1);
        (base + dst * 0x86 + i)[0x43C0] = (base + src * 0x86 + i)[0x43C0];
        t[dst][i] = t[src][i];
        return;
    }
    (base + dst * 0x86 + arg0)[0x43C0] = (base + src * 0x86 + arg0)[0x43C0];
}

void inpSetMidiLastNote(u8 arg0, u8 arg1, u8 arg2) {
    extern u8 lbl_801F0948[][16];
    if (arg1 != 0xFF) {
        lbl_801F0948[arg1][arg0] = arg2;
    } else {
        lbl_801F09C8[arg0] = arg2;
    }
}

u8 inpGetMidiLastNote(u8 arg0, u8 arg1) {
    extern u8 lbl_801F0948[][16];
    if (arg1 != 0xFF) {
        return lbl_801F0948[arg1][arg0];
    }
    return lbl_801F09C8[arg0];
}

extern u8 lbl_801F6E88[][16];
extern u8 lbl_801F6F08[];
void inpSetMidiPortState(u8 arg0, u8 arg1, u8 arg2) {
    if (arg1 != 0xFF) {
        lbl_801F6E88[arg1][arg0] = arg2;
    } else {
        lbl_801F6F08[arg0] = arg2;
    }
}

u8 inpGetMidiPortState(u8 arg0, u8 arg1) {
    if (arg1 != 0xFF) {
        return lbl_801F6E88[arg1][arg0];
    }
    return lbl_801F6F08[arg0];
}

typedef struct { u8 type; u8 flags; u8 pad2[2]; s32 amt; } Ev801352FC;
typedef struct { u8 pad[0x20]; s16 out; u8 count; } Hd801352FC;
extern s64 lbl_801FFCF8;
extern s64 __shr2u(s64, s32);
extern s16 varGet(void *, s32, u8);
u16 _GetInputValue(u8 *arg0, Hd801352FC *arg1, s32 arg2, s32 arg3) {
    extern u16 inpGetMidiCtrl();
    u32 acc = 0;
    Ev801352FC *e = (Ev801352FC *)arg1;
    u32 sgn;
    u32 i;
    for (i = 0; i < arg1->count; i++, e++) {
        s32 v;
        u8 t;
        if (e->flags & 0x10) {
            v = arg0 != 0 ? varGet(arg0, 0, e->type) : 0;
            goto scale;
        }
        t = e->type;
        if (t == 0x80 || t == 1 || t == 0xA || (u8)(t - 0xA0) <= 1 || t == 0x83) {
            s32 s = t;
            if (s < 0xA2 && s >= 0xA0) {
                if (arg0 != 0) {
                    arg0[0x138 + t] = 1;
                    v = *(s16 *)(arg0 + t * 12 - 0x5B8) * 2;
                } else {
                    v = 0;
                }
            } else {
                v = inpGetMidiCtrl(t, arg2, arg3) - 0x2000;
            }
scale:
            v = (v * (e->amt >> 1)) >> 15;
            if (v < -0x2000) v = -0x2000;
            else if (v > 0x1FFF) v = 0x1FFF;
            switch (e->flags & 0xF) {
            case 0:
                acc = v + 0x2000;
                sgn = 1;
                break;
            case 1:
                if (sgn != 0) {
                    v = acc + v - 0x2000;
                    if (v < -0x2000) v = -0x2000;
                    else if (v > 0x1FFF) v = 0x1FFF;
                    acc = v + 0x2000;
                } else {
                    acc += v;
                    if ((s32)acc > 0x3FFF) acc = 0x3FFF;
                    else if ((s32)acc < 0) acc = 0;
                }
                break;
            case 2:
                if (sgn != 0) {
                    v = ((acc - 0x2000) * v) >> 13;
                } else {
                    v = (u32)(v * acc) >> 13;
                    sgn = 1;
                }
                if (v < -0x2000) v = -0x2000;
                else if (v > 0x1FFF) v = 0x1FFF;
                acc = v + 0x2000;
                break;
            case 3:
                if (sgn != 0) {
                    v = acc - 0x2000 - v;
                    if (v < -0x2000) v = -0x2000;
                    else if (v > 0x1FFF) v = 0x1FFF;
                    acc = v + 0x2000;
                } else {
                    acc -= v;
                    if ((s32)acc > 0x3FFF) acc = 0x3FFF;
                    else if ((s32)acc < 0) acc = 0;
                }
                break;
            }
        } else {
            u32 w;
            switch (t) {
            case 0xA2:
                w = arg0 != 0 ? arg0[0x133] << 7 : 0;
                break;
            case 0xA3:
                w = arg0 != 0 ? *(u32 *)(arg0 + 0x15C) >> 9 : 0;
                break;
            case 0xA4:
                if (arg0 != 0) {
                    w = __shr2u(lbl_801FFCF8 - *(s64 *)(arg0 + 0x90), 8);
                    if ((s32)w > 0x3FFF) w = 0x3FFF;
                    arg0[0xA8] = 1;
                } else {
                    w = 0;
                }
                break;
            default:
                w = inpGetMidiCtrl(t, arg2, arg3);
                break;
            }
            v = (s32)(w * (e->amt >> 1)) >> 15;
            if (v > 0x3FFF) v = 0x3FFF;
            switch (e->flags & 0xF) {
            case 0:
                acc = v;
                sgn = 0;
                break;
            case 1:
                if (sgn != 0) {
                    v = acc + v - 0x2000;
                    if (v < -0x2000) v = -0x2000;
                    else if (v > 0x1FFF) v = 0x1FFF;
                    acc = v + 0x2000;
                } else {
                    acc += v;
                    if (acc > 0x3FFF) acc = 0x3FFF;
                }
                break;
            case 2:
                if (sgn != 0) {
                    v = (v * (acc - 0x2000)) >> 14;
                    if (v < -0x2000) v = -0x2000;
                    else if (v > 0x1FFF) v = 0x1FFF;
                    acc = v + 0x2000;
                } else {
                    u32 u = (acc * v) >> 14;
                    if (u > 0x3FFF) acc = 0x3FFF;
                    else acc = u;
                }
                break;
            case 3:
                if (sgn != 0) {
                    v = acc - 0x2000 - v;
                    if (v < -0x2000) v = -0x2000;
                    else if (v > 0x1FFF) v = 0x1FFF;
                    acc = v + 0x2000;
                } else {
                    acc -= v;
                    if ((s32)acc > 0x3FFF) acc = 0x3FFF;
                    else if ((s32)acc < 0) acc = 0;
                }
                break;
            }
        }
    }
    arg1->out = acc;
    return acc;
}

u16 inpGetVolume(u8 *p) {
    extern u16 _GetInputValue(void *, void *, u8, u8);
    u32 f = *(u32 *)(p + 0x218);
    if (!(f & 1)) {
        return *(u16 *)(p + 0x23C);
    }
    *(u32 *)(p + 0x218) = f & ~1;
    return _GetInputValue(p, p + 0x21C, p[0x121], p[0x122]);
}

typedef unsigned short u16;
typedef unsigned char u8;
u16 inpGetPanning(char *arg0) {
    extern u16 _GetInputValue(void *, void *, u8, u8);
    int flags = *(int *)(arg0 + 0x218);
    if (!(flags & 2)) {
        return *(u16 *)(arg0 + 0x260);
    }
    *(int *)(arg0 + 0x218) = flags & ~2;
    return _GetInputValue(arg0, arg0 + 0x240, *(u8 *)(arg0 + 0x121), *(u8 *)(arg0 + 0x122));
}

u16 inpGetSurPanning(u8 *arg0) {
    extern u16 _GetInputValue(void *, void *, u8, u8);
    u32 flags = *(u32 *)(arg0 + 0x218);
    if (!(flags & 4)) {
        return *(u16 *)(arg0 + 0x284);
    }
    *(u32 *)(arg0 + 0x218) = flags & ~4;
    return _GetInputValue(arg0, arg0 + 0x264, arg0[0x121], arg0[0x122]);
}

u16 inpGetPitchBend(u8 *p) {
    extern u16 _GetInputValue(void *, void *, u8, u8);
    u32 flags = *(u32 *)(p + 0x218);
    if (!(flags & 8)) {
        return *(u16 *)(p + 0x2A8);
    }
    *(u32 *)(p + 0x218) = flags & ~8;
    return _GetInputValue(p, p + 0x288, p[0x121], p[0x122]);
}

u16 inpGetDoppler(u8 *p) {
    extern u16 _GetInputValue(void *, void *, u8, u8);
    u32 flags = *(u32 *)(p + 0x218);
    if (!(flags & 0x10)) {
        return *(u16 *)(p + 0x2CC);
    }
    *(u32 *)(p + 0x218) = flags & ~0x10;
    return _GetInputValue(p, p + 0x2AC, p[0x121], p[0x122]);
}

u16 inpGetModulation(char *arg0) {
    extern u16 _GetInputValue(void *, void *, u8, u8);
    int flags = *(int *)(arg0 + 0x218);
    if (!(flags & 0x20)) {
        return *(u16 *)(arg0 + 0x2F0);
    }
    *(int *)(arg0 + 0x218) = flags & ~0x20;
    return _GetInputValue(arg0, arg0 + 0x2D0, *(u8 *)(arg0 + 0x121), *(u8 *)(arg0 + 0x122));
}

u16 inpGetPedal(u8 *p) {
    extern u16 _GetInputValue(void *, void *, u8, u8);
    u32 flags = *(u32 *)(p + 0x218);
    if (!(flags & 0x40)) {
        return *(u16 *)(p + 0x314);
    }
    *(u32 *)(p + 0x218) = flags & ~0x40;
    return _GetInputValue(p, p + 0x2F4, p[0x121], p[0x122]);
}

u16 inpGetPortamento(u8 *p) {
    extern u16 _GetInputValue(void *, void *, u8, u8);
    u32 flags = *(u32 *)(p + 0x218);
    if (!(flags & 0x80)) {
        return *(u16 *)(p + 0x338);
    }
    *(u32 *)(p + 0x218) = flags & ~0x80;
    return _GetInputValue(p, p + 0x318, p[0x121], p[0x122]);
}

u16 inpGetPreAuxA(u8 *p) {
    extern u16 _GetInputValue(void *, void *, u8, u8);
    u32 flags = *(u32 *)(p + 0x218);
    if (!(flags & 0x100)) {
        return *(u16 *)(p + 0x35C);
    }
    *(u32 *)(p + 0x218) = flags & ~0x100;
    return _GetInputValue(p, p + 0x33C, p[0x121], p[0x122]);
}

u16 inpGetReverb(u8 *p) {
    extern u16 _GetInputValue(void *, void *, u8, u8);
    u32 flags = *(u32 *)(p + 0x218);
    if (!(flags & 0x200)) {
        return *(u16 *)(p + 0x380);
    }
    *(u32 *)(p + 0x218) = flags & ~0x200;
    return _GetInputValue(p, p + 0x360, p[0x121], p[0x122]);
}

typedef struct S135 {
    u8 pad0[0x121];
    u8 u121;
    u8 u122;
    u8 pad1[0x218 - 0x123];
    s32 u218;
    u8 pad2[0x384 - 0x21C];
    u8 u384[0x20];
    u16 u3A4;
} S135;
u16 inpGetPreAuxB(S135 *arg0) {
    extern u16 _GetInputValue(S135 *, void *, u8, u8);
    if (!(arg0->u218 & 0x400)) {
        return arg0->u3A4;
    }
    arg0->u218 &= ~0x400;
    return _GetInputValue(arg0, arg0->u384, arg0->u121, arg0->u122);
}

u16 inpGetPostAuxB(u8 *p) {
    extern u16 _GetInputValue(void *, void *, u8, u8);
    u32 flags = *(u32 *)(p + 0x218);
    if (!(flags & 0x800)) {
        return *(u16 *)(p + 0x3C8);
    }
    *(u32 *)(p + 0x218) = flags & ~0x800;
    return _GetInputValue(p, p + 0x3A8, p[0x121], p[0x122]);
}

u16 inpGetTremolo(u8 *p) {
    extern u16 _GetInputValue(void *, void *, u8, u8);
    u32 flags = *(u32 *)(p + 0x218);
    if (!(flags & 0x1000)) {
        return *(u16 *)(p + 0x3EC);
    }
    *(u32 *)(p + 0x218) = flags & ~0x1000;
    return _GetInputValue(p, p + 0x3CC, p[0x121], p[0x122]);
}

extern u32 lbl_801A3140[];
static inline u32 inpGetAuxA_test(u8 a, u8 b, u8 c) {
    extern u32 lbl_801F6F48[][16];
    u32 mask = lbl_801A3140[a];
    u32 *p = &lbl_801F6F48[c][b];
    u32 val = *p;
    u32 hit = (mask & val) != 0;
    if (hit) {
        *p = val & ~mask;
    }
    return hit;
}

static inline s32 inpGetAuxA_test3(u8 a, u8 b, u8 c) {
    extern u32 lbl_801F6F48[][16];
    u32 mask = lbl_801A3140[a];
    u32 *p = &lbl_801F6F48[c][b];
    s32 hit = (mask & *p) != 0;
    if (hit) {
        *p &= ~mask;
    }
    return hit;
}

static inline u32 inpGetAuxA_test2(u8 a, u8 b, u8 c) {
    extern u32 lbl_801F6F48[][16];
    u32 mask = lbl_801A3140[a];
    u32 *p = &lbl_801F6F48[c][b];
    u32 val = *p;
    u32 hit = mask & val;
    if (hit != 0) {
        *p = val & ~mask;
    }
    return hit != 0;
}

u16 inpGetAuxA(u8 arg0, u8 arg1, u8 arg2, u8 arg3) {
    extern u16 _GetInputValue(s32, void *);
    extern u32 lbl_801A3140[];
    extern u8 lbl_801E24EC[];
    extern u32 lbl_801F6F48[][16];
    u32 idx = arg1;
    u32 mask = lbl_801A3140[arg1];
    u32 *p = &lbl_801F6F48[arg3][arg2];
    u32 v = *p;
    u32 hit = (mask & v) != 0;

    if (hit) {
        *p = v & ~mask;
    }
    if (hit == 0) {
        return *(u16 *)(lbl_801E24EC + arg0 * 0x90 + idx * 0x24 + 0x20);
    }
    return _GetInputValue(0, lbl_801E24EC + arg0 * 0x90 + idx * 0x24);
}

extern u32 lbl_801A3150[];
extern u8 lbl_801E22AC[];
typedef struct E135 { u8 pad[0x20]; u16 v; u8 pad2[2]; } E135;
static inline u32 TestClear(u8 a, u8 b, u8 c) {
    extern u32 lbl_801F6F48[][16];
    u32 m = lbl_801A3150[a];
    u32 *p = &lbl_801F6F48[c][b];
    u32 v = *p;
    u32 hit = (m & v) != 0;
    if (hit) {
        *p = v & ~m;
    }
    return hit;
}

u16 inpGetAuxB(u8 arg0, u8 arg1, u8 arg2, u8 arg3) {
    extern u16 _GetInputValue(s32, void *);
    u32 idx = arg1;
    if (TestClear(arg1, arg2, arg3) == 0) {
        return *(u16 *)((u8 *)lbl_801E22AC + arg0 * 0x90 + idx * 0x24 + 0x20);
    }
    return _GetInputValue(0, (u8 *)lbl_801E22AC + arg0 * 0x90 + idx * 0x24);
}

extern u8 lbl_801E24EC[];
void inpInit(u8 *p) {
    extern u32 lbl_801F6F48[];
    int i, j;
    if (p != NULL) {
        p[0x21C] = 7; p[0x21D] = 0; *(u32 *)(p + 0x220) = 0x10000;
        p[0x224] = 0xB; p[0x225] = 2; *(u32 *)(p + 0x228) = 0x10000;
        p[0x23E] = 2; p[0x240] = 0xA; p[0x241] = 0; *(u32 *)(p + 0x244) = 0x10000;
        p[0x262] = 1; p[0x264] = 0x83; p[0x265] = 0; *(u32 *)(p + 0x268) = 0x10000;
        p[0x286] = 1; p[0x288] = 0x80; p[0x289] = 0; *(u32 *)(p + 0x28C) = 0x10000;
        p[0x2AA] = 1; p[0x2D0] = 1; p[0x2D1] = 0; *(u32 *)(p + 0x2D4) = 0x10000;
        p[0x2F2] = 1; p[0x2F4] = 0x40; p[0x2F5] = 0; *(u32 *)(p + 0x2F8) = 0x10000;
        p[0x316] = 1; p[0x318] = 0x41; p[0x319] = 0; *(u32 *)(p + 0x31C) = 0x10000;
        p[0x33A] = 1; p[0x35E] = 0; p[0x360] = 0x5B; p[0x361] = 0; *(u32 *)(p + 0x364) = 0x10000;
        p[0x382] = 1; p[0x3A6] = 0; p[0x3A8] = 0x5D; p[0x3A9] = 0; *(u32 *)(p + 0x3AC) = 0x10000;
        p[0x3CA] = 1; p[0x2AC] = 0x84; p[0x2AD] = 0; *(u32 *)(p + 0x2B0) = 0x10000;
        p[0x2CE] = 1; p[0x3EE] = 0;
        *(u32 *)(p + 0x218) = 0x1FFF;
        p[0x1D8] = 0; p[0x1D9] = 0; p[0xA8] = 0;
        return;
    }
    for (i = 0; i < 16; i++) {
        lbl_801E24EC[0x22 + i * 0x24] = 0;
        lbl_801E22AC[0x22 + i * 0x24] = 0;
    }
    for (i = 0; i < 8; i++) {
        for (j = 0; j < 16; j++) {
            ((u32 (*)[16])lbl_801F6F48)[i][j] = 0xFF;
        }
    }
}

u32 inpTranslateExCtrl(u32 arg0) {
    switch (arg0 & 0xFF) {
    case 0x80: return 0x80;
    case 0x81: return 0x82;
    case 0x82: return 0xA0;
    case 0x83: return 0xA1;
    case 0x84: return 0x83;
    case 0x85: return 0x84;
    case 0x86: return 0xA2;
    case 0x87: return 0xA3;
    case 0x88: return 0xA4;
    }
    return arg0;
}

u16 inpGetExCtrl(u8 *arg0, s32 arg1) {
    extern u8 inpTranslateExCtrl(s32);
    extern u16 inpGetMidiCtrl(s32, u8, u8);
    u32 var_r0;

    switch (inpTranslateExCtrl(arg1)) {
    case 0xA0:
        return *(s16 *)(arg0 + 0x1C8) * 2 + 0x2000;
    case 0xA1:
        return *(s16 *)(arg0 + 0x1D4) * 2 + 0x2000;
    default:
        if (arg0[0x121] != 0xFF) {
            var_r0 = inpGetMidiCtrl(arg1, arg0[0x121], arg0[0x122]);
        } else {
            var_r0 = 0;
        }
        return var_r0;
    }
}

void inpSetExCtrl(u8 *arg0, s32 arg1, s16 arg2) {
    extern u8 inpTranslateExCtrl(s32);
    extern void inpSetMidiCtrl14(s32, u8, u8, s16);
    s32 x;
    s16 v;
    s32 t;
    u8 a;
    if (arg2 < 0) {
        x = 0;
    } else {
        x = arg2;
        if (x > 0x3FFF) {
            x = 0x3FFF;
        }
    }
    v = x;
    t = inpTranslateExCtrl(arg1);
    if ((t >= 0xA2 || t < 0xA0) && (a = arg0[0x121]) != 0xFF) {
        inpSetMidiCtrl14(arg1, a, arg0[0x122], v);
    }
}
