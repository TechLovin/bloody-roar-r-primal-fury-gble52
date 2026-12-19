// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"
typedef struct SndNode SndNode;
typedef struct SndInfo {
    u8 pad[0x1c];
    u8 id;
} SndInfo;
struct SndNode {
    SndNode *next;
    SndNode *prev;
    SndInfo *info;
    u8 pad0c[4];
    u32 flags;
    u8 pad14[0x28];
    s32 handle;
    u8 pad40[4];
    u16 unk44;
    u8 unk46;
    u8 pad47[5];
    f32 timer;
};
