// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"
typedef struct Ent801279A8 { u32 w0; u16 id; u16 cnt; } Ent801279A8;
typedef struct Grp801279A8 { u8 pad[0x600]; Ent801279A8 ents[1]; } Grp801279A8;

extern Grp801279A8 lbl_801E3F30;
extern u16 lbl_801FFD0A;
void fn_80137D80();
void fn_80137D48(void);
s32 fn_801279A8(u16 arg0) {
    Grp801279A8 *g = &lbl_801E3F30;
    Ent801279A8 *p;
    s32 i;
    s32 n;
    s32 j;
    fn_80137D80();
    n = lbl_801FFD0A;
    p = g->ents;
    i = 0;
    while (i < n && arg0 != p->id) { p++; i++; }
    if (i != n) {
        if (--g->ents[i].cnt == 0) {
            j = i + 1;
            p = (Ent801279A8 *)((char *)g + j * 8);
            for (p = p + 0xC0; j < n; j++, p++) {
                p[-1] = *p;
            }
            lbl_801FFD0A--;
            fn_80137D48();
            return 1;
        }
    }
    fn_80137D48();
    return 0;
}
