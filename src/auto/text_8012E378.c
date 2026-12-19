/* Functions from 0x8012E378 to 0x8012E5EC, found by decomp-toolkit. */
#include "common.h"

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

s32 fn_8012E378(EnvState *p) {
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
