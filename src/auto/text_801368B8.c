// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

extern u8* lbl_801FFDC4;
extern u8 lbl_801FFDF0;
void fn_801320EC(u8*);
void fn_801368B8(s32 arg0) {
    u8 v = lbl_801FFDF0;
    s32 off = arg0 * 0xF0;
    (lbl_801FFDC4 + off)[0xD4] = v;
    fn_801320EC(lbl_801FFDC4 + off);
}
typedef struct { u8 pad[0xD4]; u8 unk_D4; u8 pad2[0x1B]; } Ent801368B8;
