// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"
typedef struct Ent { s32 a; u16 id; u16 b; u16 cnt; } Ent;
typedef struct Tbl { u8 pad[0x4E00]; Ent ent[256]; } Tbl;

extern Tbl lbl_801E3F30;
extern u16 lbl_801FFD0E;
extern void fn_80137D80();
extern void fn_80137D48(void);
s32 fn_8012739C(u16 arg0, s32 arg1, s16 arg2) {
    register Tbl *t = &lbl_801E3F30;
    Ent *p;
    s32 i, j;
    fn_80137D80();
    p = t->ent;
    i = 0;
    while (i < lbl_801FFD0E && p->id < arg0) {
        p += 1;
        i++;
    }
    if (i < lbl_801FFD0E) {
        if (arg0 != t->ent[i].id) {
            if (0x100 > lbl_801FFD0E) {
                j = lbl_801FFD0E - 1;
                p = (Ent *)((char *)t + j * 12);
                for (p = p + 1664; j >= i; j--, p--) {
                    p[1] = p[0];
                }
                lbl_801FFD0E++;
            } else {
                fn_80137D48();
                return 0;
            }
        } else {
            t->ent[i].cnt += 1;
            fn_80137D48();
            return 0;
        }
    } else {
        if (lbl_801FFD0E < 0x100) {
            lbl_801FFD0E++;
        } else {
            fn_80137D48();
            return 0;
        }
    }
    t->ent[i].id = arg0;
    t->ent[i].a = arg1;
    t->ent[i].b = arg2;
    t->ent[i].cnt = 1;
    fn_80137D48();
    return 1;
}
