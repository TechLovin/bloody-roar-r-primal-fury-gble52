// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"
typedef struct Ent80128030 { u16 id; u16 cnt; s32 pad4; s32 unk8; u8 data[0x14]; } Ent80128030;
typedef struct Grp80128030 { Ent80128030 *ents; s32 a; s32 b; } Grp80128030;
