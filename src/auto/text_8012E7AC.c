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
