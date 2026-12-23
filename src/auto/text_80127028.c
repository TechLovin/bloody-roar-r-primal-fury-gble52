// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"
typedef struct Ent { s32 a; u16 id; u16 cnt; } Ent;
typedef struct Tbl { u8 pad[0x4600]; Ent ent[1]; } Tbl;

extern u8 lbl_801E3F30[];
extern u16 lbl_801FFD0C;
extern void fn_80137D80();
extern void fn_80137D48(void);
s32 fn_80127028(u16 arg0, s32 arg1) {
    Tbl *t = (Tbl *)lbl_801E3F30;
    s32 i, n, j;
    Ent *p;
    fn_80137D80();
    n = lbl_801FFD0C;
    p = t->ent;
    i = 0;
    while (i < n && p->id < arg0) {
        p++;
        i++;
    }
    if (i < n) {
        if (arg0 != t->ent[i].id) {
            if (lbl_801FFD0C < 0x100) {
                j = n - 1;
                p = (Ent *)((char *)t + j * 8);
                for (p = p + 0x8C0; j >= i; j--, p--) {
                    p[1] = p[0];
                }
                lbl_801FFD0C++;
            } else {
                fn_80137D48();
                return 0;
            }
        } else {
            t->ent[i].cnt++;
            fn_80137D48();
            return 0;
        }
    } else {
        if (lbl_801FFD0C < 0x100) {
            lbl_801FFD0C++;
        } else {
            fn_80137D48();
            return 0;
        }
    }
    t->ent[i].id = arg0;
    t->ent[i].a = arg1;
    t->ent[i].cnt = 1;
    fn_80137D48();
    return 1;
}
