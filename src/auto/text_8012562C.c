// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"
typedef struct StreamEntry {
    u32 unk0;
    u32 flags;
    u8 state;
    u8 type;
    u8 pad_A[2];
    u32 (*readCb)(void *, u32, u32, u32, u32);
    u8 *buf;
    u32 size;
    u32 size2;
    u32 pos;
    u8 pad_20[2];
    u8 unk22;
    u8 unk23;
    u8 pad_24[0x24];
    s32 handle;
    u32 user;
    u32 unk50;
    u8 pad_54;
    u8 unk55;
    u8 unk56;
    u8 unk57;
    u8 unk58;
    u8 unk59;
    u8 unk5A;
    u8 unk5B;
} StreamEntry;

typedef struct StreamHdr {
    u32 unk0;
    u8 pad_4[0x20C];
    u8 count;
} StreamHdr;

typedef struct StreamParams {
    u32 unk0;
    u32 unk4;
    u32 unk8;
    u32 unkC;
    u32 unk10;
    u8 unk14;
} StreamParams;
