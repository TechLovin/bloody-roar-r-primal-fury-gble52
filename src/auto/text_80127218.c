// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"
typedef struct Ent { s32 a; u16 id; u16 cnt; } Ent;
extern u8 lbl_801E3F30[];
extern u16 lbl_801FFD0C;
typedef struct Tbl { u8 pad[0x4600]; Ent ent[1]; } Tbl;
extern void fn_80137D80(void *);
extern void fn_80137D48(void);

s32 fn_80127218(u16 arg0) {
    Ent *tbl;
    s32 i, n;
    fn_80137D80(lbl_801E3F30);
    tbl = (Ent *)(lbl_801E3F30 + 0x4600);
    for (i = 0; i < lbl_801FFD0C; i++) {
        if (arg0 == tbl[i].id) break;
    }
    if (i != lbl_801FFD0C) {
        if (--tbl[i].cnt == 0) {
            for (n = i + 1; n < lbl_801FFD0C; n++) {
                tbl[n - 1] = tbl[n];
            }
            lbl_801FFD0C--;
            fn_80137D48();
            return 1;
        }
    }
    fn_80137D48();
    return 0;
}
