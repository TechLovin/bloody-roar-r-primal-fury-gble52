// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"
typedef struct Ent { s32 a; u16 id; u16 cnt; } Ent;
extern u8 lbl_801E3F30[];
extern u16 lbl_801FFD0C;
typedef struct Tbl { u8 pad[0x4600]; Ent ent[1]; } Tbl;
extern void fn_80137D80();
extern void fn_80137D48(void);

s32 fn_80127218(u16 arg0) {
    Tbl *t = (Tbl *)lbl_801E3F30;
    s32 i, n, cnt;
    Ent *p;
    fn_80137D80();
    cnt = lbl_801FFD0C;
    p = t->ent;
    i = 0;
    while (i < cnt && arg0 != p->id) {
        p++;
        i++;
    }
    if (i != cnt) {
        if (--t->ent[i].cnt == 0) {
            n = i + 1;
            p = (Ent *)((char *)t + n * 8);
            for (p = p + 0x8C0; n < cnt; n++, p++) {
                p[-1] = p[0];
            }
            lbl_801FFD0C--;
            fn_80137D48();
            return 1;
        }
    }
    fn_80137D48();
    return 0;
}
