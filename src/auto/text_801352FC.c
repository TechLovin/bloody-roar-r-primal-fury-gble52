// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"
typedef struct { u8 type; u8 flags; u8 pad2[2]; s32 amt; } Ev801352FC;
typedef struct { u8 pad[0x20]; s16 out; u8 count; } Hd801352FC;

extern s64 lbl_801FFCF8;
extern s64 fn_800EC534(s64, s32);
extern s16 fn_8012A434(void *, s32, u8);
extern u16 fn_80134D28();
u16 fn_801352FC(u8 *arg0, Hd801352FC *arg1, s32 arg2, s32 arg3) {
    u32 acc = 0;
    u32 sgn;
    u32 i;
    Ev801352FC *e = (Ev801352FC *)arg1;
    for (i = 0; i < arg1->count; i++, e++) {
        if (e->flags & 0x10) {
            s16 r = 0;
            if (arg0 != 0) {
                r = fn_8012A434(arg0, 0, e->type);
            }
            continue;
        }
        if (e->type == 0x80 || e->type == 1 || e->type == 0xA || (u8)(e->type - 0xA0) <= 1 || e->type == 0x83) {
            s32 v;
            if (e->type < 0xA2 && e->type >= 0xA0) {
                if (arg0 != 0) {
                    arg0[0x138 + e->type] = 1;
                    v = *(s16 *)(arg0 + e->type * 12 - 0x5B8) * 2;
                } else {
                    v = 0;
                }
            } else {
                v = (s16)(fn_80134D28(arg2, arg3) - 0x2000);
            }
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
            s32 v;
            switch (e->type) {
            case 0xA2:
                w = arg0 != 0 ? arg0[0x133] << 7 : 0;
                break;
            case 0xA3:
                w = arg0 != 0 ? *(u32 *)(arg0 + 0x15C) >> 9 : 0;
                break;
            case 0xA4:
                if (arg0 != 0) {
                    w = fn_800EC534(lbl_801FFCF8 - *(s64 *)(arg0 + 0x90), 8);
                    if ((s32)w > 0x3FFF) w = 0x3FFF;
                    arg0[0xA8] = 1;
                } else {
                    w = 0;
                }
                break;
            default:
                w = fn_80134D28(arg2, arg3);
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
                    u32 t = (acc * v) >> 14;
                    if (t > 0x3FFF) acc = 0x3FFF;
                    else acc = t;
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
