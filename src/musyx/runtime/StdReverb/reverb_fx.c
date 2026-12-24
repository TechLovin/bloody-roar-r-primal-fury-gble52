/* musyx/runtime/StdReverb/reverb_fx.c: 0x80137E4C-0x80137F40. MusyX, the sound library; file and function names from the public MusyX source (AxioDL/musyx), whose compiled code matches (docs/library_functions.tsv). */
#include "common.h"

void sndAuxCallbackReverbHI(u8 arg0, void *arg1, void *arg2) {
    M2C_UNK ReverbHICallback(s32, s32, s32, void *);
    switch ((s32) arg0) {                           /* irregular */
    case 0:
        if ((u8) M2C_FIELD(arg2, u8 *, 0x1C4) == 0) {
            ReverbHICallback(M2C_FIELD(arg1, s32 *, 0), M2C_FIELD(arg1, s32 *, 4), M2C_FIELD(arg1, s32 *, 8), arg2);
        }
        /* fallthrough */
    case 1:
        return;
    }
}

typedef struct { u8 pad[0x1C4]; u8 flag; u8 pad2[3]; f32 a, b, c, d, e, f; } Obj80137EA8;
extern void ReverbHIModify(f32, f32, f32, f32, f32, f32);
s32 sndAuxCallbackUpdateSettingsReverbHI(u8 *p) {
    f32 *q;
    p[0x1C4] = 1;
    q = (f32 *)(p + 0x1C8);
    ReverbHIModify(q[0], q[2], q[1], q[3], q[4], q[5]);
    p[0x1C4] = 0;
    return 1;
}

void sndAuxCallbackPrepareReverbHI(void *arg0) {
    M2C_UNK ReverbHICreate(f32, f32, f32, f32, f32, f32);
    M2C_FIELD(arg0, s8 *, 0x1C4) = 0;
    ReverbHICreate(M2C_FIELD(arg0, f32 *, 0x1C8), M2C_FIELD(arg0, f32 *, 0x1D0), M2C_FIELD(arg0, f32 *, 0x1CC), M2C_FIELD(arg0, f32 *, 0x1D4), M2C_FIELD(arg0, f32 *, 0x1D8), M2C_FIELD(arg0, f32 *, 0x1DC));
}
