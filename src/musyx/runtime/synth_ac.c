/* musyx/runtime/synth_ac.c: 0x8012E1F8-0x8012E324. MusyX, the sound library; file and function names from the public MusyX source (AxioDL/musyx), whose compiled code matches (docs/library_functions.tsv). */
#include "common.h"

extern u8 lbl_801EED88[][16];
extern u8 lbl_801EEE08[];
s32 sndPitchUpOne(u16 arg0) {
    return (s32) (1.0594631f * (f32) arg0);
}

extern f32 lbl_801A2378[];
extern f32 lbl_801A2578[];
typedef struct { u32 cnt; char pad[0x400]; } H8012E234;
extern H8012E234 lbl_801E19D8;
void __cvt_fp2unsigned(u32, f32, f32);
void sndGetPitch(u8 arg0, u32 arg1) {
    u8 hi;
    f32 f;
    f32 t;
    if (arg1 == 0xFFFFFFFF) {
        arg1 = 0x40005622;
    }
    hi = arg1 >> 24;
    if (arg0 != hi) {
        f32 s;
        if (hi < arg0) {
            s = lbl_801A2378[arg0 - hi];
        } else {
            s = lbl_801A2578[hi - arg0];
        }
        f = (f32)(arg1 & 0xFFFFFF) * s;
    } else {
        f = (f32)(arg1 & 0xFFFFFF);
    }
    t = 4096.0f * f;
    __cvt_fp2unsigned(lbl_801E19D8.cnt, t / (f32)lbl_801E19D8.cnt, t);
}
