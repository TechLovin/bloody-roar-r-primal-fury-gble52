// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

typedef struct SndEnt {
    f32 cur;
    f32 tgt;
    f32 start;
    f32 fC;
    f32 f10;
    u8 pad14[0x14];
    s32 id;
    s8 f2C;
    u8 type;
    u8 pad2E[2];
} SndEnt;

extern u8 lbl_801E1618[];
extern u32 lbl_801FFCE0;
extern f32 lbl_80201904;
extern f32 lbl_80201910;
extern f32 lbl_8020193C;
extern void fn_801361D4(u32 *);
extern void fn_80123B2C(void *);

static inline void snd_set(SndEnt *e, f32 v, f32 zero, f32 one, u32 frames, s8 a3, s32 id) {
    e->f2C = a3;
    e->id = id;
    if (frames != 0) {
        e->start = e->cur;
        e->tgt = v;
        e->fC = zero;
        e->f10 = one / (f32)frames;
    } else {
        e->tgt = v;
        e->cur = v;
        if ((u32)(e->id + 0x10000) != 0xFFFF) {
            fn_80123B2C(e);
        }
    }
}

#define SND_SET(e, i, v, id_) \
    snd_set(e, v, zero, one, sp14, arg3, id_); \
    lbl_801FFCE0 |= 1 << (i);

#define LOOP_BODY(cond) \
    SndEnt *e = (SndEnt *)(base + 0x5D4); \
    f32 v = lbl_80201904 * (f32)arg0; \
    f32 zero = lbl_80201910; \
    f32 one = lbl_8020193C; \
    u32 i; \
    for (i = 0; i < 0x20; i++, e++) { \
        if (cond) { \
            SND_SET(e, i, v, -1); \
        } \
    }

static inline void snd_loop01(u8 *base, u8 arg0, u32 sp14, s8 arg3) {
    LOOP_BODY(e->type == 0 || e->type == 1)
}
static inline void snd_loop23(u8 *base, u8 arg0, u32 sp14, s8 arg3) {
    LOOP_BODY(e->type == 2 || e->type == 3)
}
static inline void snd_loopt(u8 *base, u8 arg0, u32 sp14, s8 arg3, u8 t) {
    LOOP_BODY(e->type == t)
}

void fn_80124394(u8 arg0, u16 arg1, u8 arg2, s8 arg3, s32 arg4) {
    u32 sp14 = arg1;
    u8 *base = lbl_801E1618;
    u32 i;
    SndEnt *e;
    u8 t;
    f32 v, one, zero;
    if (arg1 != 0) {
        fn_801361D4(&sp14);
    }
    switch (arg2) {
    case 0xFF:
        e = (SndEnt *)(base + 0x5D4);
        v = lbl_80201904 * (f32)arg0;
        zero = lbl_80201910;
        one = lbl_8020193C;
        for (i = 0; i < 0x20; i++, e++) {
            if (e->type == 0 || e->type == 1) {
                SND_SET(e, i, v, -1);
            }
        }
        return;
    case 0xFC:
        e = (SndEnt *)(base + 0x5D4);
        v = lbl_80201904 * (f32)arg0;
        zero = lbl_80201910;
        one = lbl_8020193C;
        for (i = 0; i < 0x20; i++, e++) {
            if (e->type == 2 || e->type == 3) {
                SND_SET(e, i, v, -1);
            }
        }
        return;
    case 0xFA:
        t = 2;
        goto loop;
    case 0xFB:
        t = 3;
        goto loop;
    case 0xFD:
        t = 0;
        goto loop;
    case 0xFE:
        t = 1;
    loop:
        e = (SndEnt *)(base + 0x5D4);
        v = lbl_80201904 * (f32)arg0;
        zero = lbl_80201910;
        one = lbl_8020193C;
        for (i = 0; i < 0x20; i++, e++) {
            if (e->type == t) {
                SND_SET(e, i, v, -1);
            }
        }
        return;
    default:
        e = (SndEnt *)(base + 0x5D4) + arg2;
        zero = lbl_80201910;
        one = lbl_8020193C;
        SND_SET(e, arg2, lbl_80201904 * (f32)arg0, arg4);
        return;
    }
}
