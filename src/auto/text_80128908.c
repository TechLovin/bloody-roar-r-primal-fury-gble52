// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"
#include "common.h"
typedef struct { s32 a; s16 b; } Unk1C;

extern char lbl_801E3F30[];
extern s32 lbl_801FFD14;
extern s32 lbl_801FFD18;
extern Unk1C lbl_801FFD1C;
extern s32 *lbl_801FFD24;
extern s32 fn_801288F8(void *, void *);
extern s32 *fn_8013613C(Unk1C *, char *, u16, s32, s32 (*)(void *, void *));
s32 fn_80128908(u16 arg0) {
    u32 n;
    lbl_801FFD18 = (arg0 >> 6) & 0x3FF;
    n = *(u16 *)(lbl_801E3F30 + 0x5A00 + lbl_801FFD18 * 4);
    if (n != 0) {
        lbl_801FFD14 = *(u16 *)(lbl_801E3F30 + 0x5A02 + lbl_801FFD18 * 4);
        lbl_801FFD1C.b = arg0;
        if ((lbl_801FFD24 = fn_8013613C(&lbl_801FFD1C, lbl_801E3F30 + 0x6200 + lbl_801FFD14 * 8, n, 8, fn_801288F8)) != NULL) {
            return *lbl_801FFD24;
        }
    }
    return 0;
}
