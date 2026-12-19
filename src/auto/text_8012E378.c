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
