// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"
typedef struct Slot126DE8 {
    u32 id;
    u8 pad4[4];
    u8 used;
    u8 pad9[0x3f];
    s32 f48;
    u8 pad4C[0x10];
    s32 next;
} Slot126DE8;
extern Slot126DE8 lbl_801E2730[64];
void fn_80137D80(void);
void fn_80137D48(void);
s32 fn_80125F20(u32);
void fn_8012DA74(s32);

static inline s32 find126DE8(u32 arg0) {
    s32 i;
    for (i = 0; i < 64; i++) {
        if (lbl_801E2730[i].used != 0 && lbl_801E2730[i].id == arg0) {
            return i;
        }
    }
    return -1;
}
