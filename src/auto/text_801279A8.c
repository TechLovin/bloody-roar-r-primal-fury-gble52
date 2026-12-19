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
    s32 i;
    s32 n;
    fn_80137D80(g);
    n = lbl_801FFD0A;
    i = 0;
    while (i < n && arg0 != g->ents[i].id) i++;
    if (i != n) {
        if (--g->ents[i].cnt == 0) {
            s32 j;
            for (j = i + 1; j < n; j++) {
                g->ents[j - 1] = g->ents[j];
            }
            lbl_801FFD0A--;
            fn_80137D48();
            return 1;
        }
    }
    fn_80137D48();
    return 0;
}
