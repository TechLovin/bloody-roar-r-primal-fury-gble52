// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"
typedef struct Ent80127F58 { u16 id; u16 cnt; s32 pad4; s32 unk8; u8 data[0x14]; } Ent80127F58;
typedef struct Grp80127F58 { Ent80127F58 *ents; s32 a; s32 b; } Grp80127F58;
extern Grp80127F58 lbl_801E3F30[];
extern u16 lbl_801FFD08;
void fn_80137028(void **, s32 *);
