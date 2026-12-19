// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

typedef struct { u16 unk0; u16 unk2; void *unk4; } E80128C44;

typedef struct {
    char pad0[0xA200];
    E80128C44 arr[0x80];
    char pad1[0xA62C - 0xA200 - 0x80 * 8];
    s16 unk_A62C;
} Unk3F30C;
extern Unk3F30C lbl_801E3F30;
extern u16 lbl_801FFD12;
extern void *fn_8013613C(void *, void *, u16, s32, s32 (*)(u16 *, u16 *));
extern s32 fn_80128C34(u16 *, u16 *);
void *fn_80128C44(s16 arg0) {
    s32 i;
    void *r;
    lbl_801E3F30.unk_A62C = arg0;
    for (i = 0; i < lbl_801FFD12; i++) {
        r = fn_8013613C(&lbl_801E3F30.unk_A62C, lbl_801E3F30.arr[i].unk4, lbl_801E3F30.arr[i].unk2, 10, fn_80128C34);
        if (r != NULL) {
            return r;
        }
    }
    return NULL;
}

