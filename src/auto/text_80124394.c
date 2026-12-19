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

#define SND_SET(e, i, v, id_) \
    (e)->f2C = arg3; \
    (e)->id = (id_); \
    if (sp14 != 0) { \
        (e)->start = (e)->cur; \
        (e)->tgt = (v); \
        (e)->fC = lbl_80201910; \
        (e)->f10 = lbl_8020193C / (f32)sp14; \
    } else { \
        (e)->tgt = (v); \
        (e)->cur = (v); \
        if ((u32)((e)->id + 0x10000) != 0xFFFF) { \
            fn_80123B2C(e); \
        } \
    } \
    lbl_801FFCE0 |= 1 << (i);

