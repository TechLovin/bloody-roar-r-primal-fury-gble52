// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"
typedef struct Node801339 {
    struct Node801339 *next;
    u8 pad4[0xC];
    u32 flags;
    u8 pad14[0x30];
    u16 id;
} Node801339;
typedef struct Ent801339 {
    u16 id;
    u8 pad[8];
} Ent801339;
