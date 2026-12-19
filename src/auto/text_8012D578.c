// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

typedef struct {
    u8 a;
    u8 b;
    u16 c;
} Ent;
extern Ent lbl_801EF448[];
extern u8 lbl_801FFD7E;
extern u8 lbl_801FFD7F;
extern u8 lbl_801FFD80;
extern u8 lbl_801FFD81;
void fn_8012C46C(void *, int);
void fn_8012CEC0(void *);

void fn_8012D578(u8 *arg0) {
    u32 idx;
    Ent *e;
    fn_8012C46C(arg0, 2);
    fn_8012CEC0(arg0);
    *(s32 *)(arg0 + 0x34) = 0;
    arg0[0x10C] = 0;
    idx = *(u32 *)(arg0 + 0xF4) & 0xFF;
    e = &lbl_801EF448[idx];
    if (e->c == 0) {
        e->c = 1;
        if (lbl_801FFD81 != 0xFF) {
            e->b = 0xFF;
            e->a = lbl_801FFD80;
            lbl_801EF448[lbl_801FFD80].b = idx;
        } else {
            e->b = 0xFF;
            e->a = 0xFF;
            lbl_801FFD81 = idx;
        }
        lbl_801FFD80 = idx;
        if (arg0[0x11D] != 0) {
            lbl_801FFD7F -= 1;
        } else {
            lbl_801FFD7E -= 1;
        }
    }
    *(s32 *)(arg0 + 0xF4) = -1;
}
