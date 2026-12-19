// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"
typedef struct Item { u16 a; u16 b; u8 pad[0x1C]; } Item;
typedef struct Slot { Item *items; s32 unk4; u16 cnt; u16 pad; } Slot;
extern Slot lbl_801E3F30[];
extern u16 lbl_801FFD08;
extern void fn_80137D80(void);
extern void fn_80137D48(void);
