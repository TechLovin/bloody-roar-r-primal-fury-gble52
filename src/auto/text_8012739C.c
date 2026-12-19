// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"
typedef struct Ent { s32 a; u16 id; u16 b; u16 cnt; } Ent;
typedef struct Tbl { u8 pad[0x4E00]; Ent ent[256]; } Tbl;
