// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"
typedef struct Ent80127B2C { u16 id; u16 flag; u8 pad[0x1C]; } Ent80127B2C;
typedef struct Grp80127B2C { Ent80127B2C *ents; s32 arg; u16 count; u16 pad; } Grp80127B2C;
extern Grp80127B2C lbl_801E3F30[];
extern u16 lbl_801FFD08;
void fn_80137D80(void);
void fn_80137D48(void);
