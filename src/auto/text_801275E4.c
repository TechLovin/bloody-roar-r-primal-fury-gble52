// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"
typedef struct { u32 a; u16 id; u16 pad6; u16 cnt; u16 padA; } Ent801275E4;
typedef struct { u8 pad[0x4E00]; Ent801275E4 ents[1]; } Grp801275E4;
extern Grp801275E4 lbl_801E3F30;
extern u16 lbl_801FFD0E;
extern void fn_80137D80();
extern void fn_80137D48(void);

s32 fn_801275E4(u16 id) {
    s32 i;
    s32 j;
    s32 n;
    Ent801275E4 *p;
    Grp801275E4 *g = &lbl_801E3F30;
    fn_80137D80();
    n = lbl_801FFD0E;
    i = 0;
    p = g->ents;
    while (i < n && id != p->id) {
        p++;
        i++;
    }
    if (i != n) {
        if (--g->ents[i].cnt == 0) {
            j = i + 1;
            p = (Ent801275E4 *)((char *)g + j * 12);
            for (p = p + 0x680; j < n; j++, p++) {
                p[-1] = *p;
            }
            lbl_801FFD0E--;
            fn_80137D48();
            return 1;
        }
    }
    fn_80137D48();
    return 0;
}
