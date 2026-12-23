// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"
typedef struct Ent80128030 { u16 id; u16 cnt; s32 pad4; s32 unk8; u8 data[0x14]; } Ent80128030;
typedef struct Grp80128030 { Ent80128030 *ents; s32 a; s32 b; } Grp80128030;

extern Grp80128030 lbl_801E3F30[];
extern u16 lbl_801FFD08;
void fn_801370BC(void *, s32);
#pragma scheduling off
s32 fn_80128030(u16 id) {
    u32 i;
    u32 n = lbl_801FFD08;
    for (i = 0; i < n; i++) {
        Ent80128030 *e = lbl_801E3F30[i].ents;
        while (e->id != 0xFFFF) {
            if (e->id == id && e->cnt != 0xFFFF) {
                e->cnt--;
                if (e->cnt == 0) {
                    fn_801370BC(e->data, e->unk8);
                }
                return 1;
            }
            e++;
        }
    }
    return 0;
}
#pragma scheduling reset
