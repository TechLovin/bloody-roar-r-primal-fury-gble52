// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

typedef struct {
    char pad0[0x4E00];
    char unk_4E00[0xA620 - 0x4E00];
    char unk_A620[4];
    s16 unk_A624;
} Unk3F30;
extern Unk3F30 lbl_801E3F30;
#define lbl_801E3F30 (&lbl_801E3F30)
extern u16 lbl_801FFD0E;
extern u16 *lbl_801FFD48;
extern s32 fn_80128BA4(void *, void *);
extern u16 *fn_8013613C(void *, void *, u16, s32, s32 (*)(void *, void *), void *);
s32 fn_80128BB4(s16 arg0, u16 *arg1) {
    *(s16 *)(lbl_801E3F30 + 0xA624) = arg0;
    if ((lbl_801FFD48 = fn_8013613C(lbl_801E3F30 + 0xA620, lbl_801E3F30 + 0x4E00, lbl_801FFD0E, 12, fn_80128BA4, lbl_801E3F30)) != NULL) {
        *arg1 = lbl_801FFD48[3];
        return *(s32 *)lbl_801FFD48;
    }
    return 0;
}
