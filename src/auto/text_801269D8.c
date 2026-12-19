// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"
typedef struct Slot2730 {
    u32 id;
    u8 pad4[4];
    u8 used;
    u8 pad9[0x52];
    u8 f5B;
    s32 next;
} Slot2730;
extern Slot2730 lbl_801E2730[64];
void fn_80137D80(void);
void fn_80137D48(void);
s32 fn_80125F20(u32);
void fn_80126DE8(u32);
void fn_80136F60(u8);

static inline s32 find2730(u32 arg0) {
    s32 i;
    for (i = 0; i < 8; i++) {
        if (lbl_801E2730[i].used != 0 && lbl_801E2730[i].id == arg0) {
            return i;
        }
    }
    return -1;
}
