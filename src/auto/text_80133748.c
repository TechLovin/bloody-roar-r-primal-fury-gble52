// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"
typedef struct SndList { u8 count; u8 pad[3]; u8 *items; } SndList;
typedef struct SndObj { u8 pad0[0xC]; SndList *list; u32 flags; u8 pad1[0x28]; s32 handle; u8 pad2[0xc]; f32 vol; } SndObj;
