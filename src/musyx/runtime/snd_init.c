/* musyx/runtime/snd_init.c: 0x8013429C-0x801343A4. MusyX, the sound library; file and function names from the public MusyX source (AxioDL/musyx), whose compiled code matches (docs/library_functions.tsv). */
#include "common.h"

extern u8 lbl_801E19D8[];
extern u8 lbl_801FFCC0;
extern u8 lbl_801FFCF0;
void seqInit(void);
void synthInit(s32, u8);
void streamInit(void);
void dataInit(s32, s32);
void dataInitStack(void);
void s3dInit(void);
s32 hwInit();
s32 sndInit(u8 arg0, s8 arg1, s8 arg2, u8 arg3, s32 arg4, s32 arg5) {
    s32 sp20;
    s32 r;
    u8 t;
    s32 pad[3];

    lbl_801FFCC0 = 0;
    if (arg0 <= 0x40) {
        lbl_801E19D8[0x210] = arg0;
    } else {
        lbl_801E19D8[0x210] = 0x40;
    }
    if (arg3 <= 8) {
        lbl_801E19D8[0x213] = arg3;
    } else {
        lbl_801E19D8[0x213] = 8;
    }
    lbl_801E19D8[0x211] = arg1;
    lbl_801E19D8[0x212] = arg2;
    sp20 = 0x7D00;
    r = hwInit(&sp20, lbl_801E19D8[0x210], lbl_801E19D8[0x213], arg4);
    if (r == 0) {
        t = lbl_801E19D8[0x210];
        dataInitStack();
        dataInit(0, arg5);
        seqInit();
        lbl_801FFCF0 = 0;
        synthInit(0x7D00, t);
        streamInit();
        s3dInit();
        lbl_801FFCC0 = 1;
        r = 0;
    }
    return r;
}
