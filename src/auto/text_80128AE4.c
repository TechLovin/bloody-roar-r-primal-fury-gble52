// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"
typedef struct { s32 a; s16 b; } Unk30;

extern Unk30 lbl_801FFD30;
extern char lbl_801E4530[];
extern u16 lbl_801FFD0A;
extern s32 *lbl_801FFD38;
extern void fn_80128AD4(void);
extern s32 *fn_8013613C(Unk30 *, char *, u16, s32, void (*)(void));
s32 fn_80128AE4(s16 arg0) {
    lbl_801FFD30.b = arg0;
    if ((lbl_801FFD38 = fn_8013613C(&lbl_801FFD30, lbl_801E4530, lbl_801FFD0A, 8, fn_80128AD4)) != NULL) {
        return *lbl_801FFD38;
    }
    return 0;
}
