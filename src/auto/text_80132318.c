// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"
typedef void (*Cb80132318)(s32, s32 *, void *, s32);

typedef struct Ent80132318 {
    u8 pad0[0x30];
    s32 buf0[3];
    s32 buf1[3];
    u8 pad1[0x50 - 0x48];
    u8 mode;
    u8 pad2[3];
    s32 flag;
    u8 pad3[0xAC - 0x58];
    Cb80132318 cb0;
    Cb80132318 cb1;
    void *arg0;
    void *arg1;
} Ent80132318;

extern Ent80132318 lbl_801EFB48[];
extern u8 lbl_801FFDFC;
extern u8 lbl_801FFDFE;
void DCFlushRangeNoSync(void *, u32);

void fn_80132318(void) {
    u8 i;
    Ent80132318 *e = lbl_801EFB48;
    s32 sp[3];
    s32 *buf;

    for (i = 0; i < lbl_801FFDFC; i++, e++) {
        if (e->mode == 1) {
            if (e->cb0 != NULL) {
                buf = (s32 *)e->buf0[(lbl_801FFDFE + 2) % 3];
                sp[0] = (s32)buf;
                sp[1] = (s32)buf + 0x280;
                sp[2] = (s32)buf + 0x500;
                e->cb0(0, sp, e->arg0, lbl_801FFDFE + 2);
                DCFlushRangeNoSync(buf, 0x780);
            }
            if (e->flag == 0 && e->cb1 != NULL) {
                buf = (s32 *)e->buf1[(lbl_801FFDFE + 2) % 3];
                sp[0] = (s32)buf;
                sp[1] = (s32)buf + 0x280;
                sp[2] = (s32)buf + 0x500;
                e->cb1(0, sp, e->arg1, lbl_801FFDFE + 2);
                DCFlushRangeNoSync(buf, 0x780);
            }
        }
    }
}
