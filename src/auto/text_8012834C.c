// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"
typedef struct { u16 count; u16 start; } IdxEnt;
typedef struct { s32 val; u16 key; u16 cnt; } CacheEnt;
typedef struct {
    u8 pad[0x5A00];
    IdxEnt idx[512];
    CacheEnt ent[0x800];
} Cache;
extern Cache lbl_801E3F30;
extern u16 lbl_801FFD10;
void fn_80137D80();
void fn_80137D48();
