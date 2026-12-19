// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

typedef struct EnvState {
    u8 mode;
    u8 type;
    u8 pad2[2];
    s32 count;
    s32 pos;
    s32 pos2;
    s32 step;
    u8 pad14[0x12];
    u8 flag;
} EnvState;

extern u16 lbl_801A2778[];
s32 fn_8012E378();
s32 fn_8012E7AC(EnvState *s, u16 *out1, u16 *out2) {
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
                ret = fn_8012E378();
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
                ret = fn_8012E378();
            }
        } else {
            *out1 = s->pos >> 16;
            *out2 = 0;
        }
        break;
    }
    return ret;
}
