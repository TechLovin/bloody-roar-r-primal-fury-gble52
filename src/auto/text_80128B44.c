// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"
typedef struct { s32 a; s16 b; } Unk30;


extern Unk30 lbl_801FFD3C;
extern char lbl_801E8530[];
extern u16 lbl_801FFD0C;
extern s32 *lbl_801FFD44;
extern void fn_80128AD4(void);
extern s32 *fn_8013613C(Unk30 *, char *, u16, s32, void (*)(void));
s32 fn_80128B44(s16 arg0) {
    lbl_801FFD3C.b = arg0;
    if ((lbl_801FFD44 = fn_8013613C(&lbl_801FFD3C, lbl_801E8530, lbl_801FFD0C, 8, fn_80128AD4)) != NULL) {
        return *lbl_801FFD44;
    }
    return 0;
}
