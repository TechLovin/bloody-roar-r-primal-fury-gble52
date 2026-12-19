// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"
extern f32 lbl_802019BC;
extern f32 fn_800EC580();
extern void fn_800EC634(f32);

static inline f32 wrap132478(f32 x) {
    fn_800EC634(__fabsf(lbl_802019BC) > __fabsf(x) ? x : x / lbl_802019BC);
    return x - lbl_802019BC * fn_800EC580();
}
