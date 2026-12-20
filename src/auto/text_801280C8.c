// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

typedef struct Ent801280C8 {
    u16 id;
    u16 count;
    u8 *data;
} Ent801280C8;

typedef struct Grp801280C8 {
    u8 pad[0xA200];
    Ent801280C8 ents[128];
} Grp801280C8;

extern Grp801280C8 lbl_801E3F30;
extern u16 lbl_801FFD12;
void fn_80137D80(void);
void fn_80137D48(void);

s32 fn_801280C8(u16 arg0, u8 *arg1, u16 arg2) {
    Grp801280C8 *g = &lbl_801E3F30;
    Ent801280C8 *e = g->ents;
    s32 i = 0;

    while (i < lbl_801FFD12 && arg0 != e->id) {
        e++;
        i++;
    }
    if (i == lbl_801FFD12 && lbl_801FFD12 < 0x80) {
        fn_80137D80();
        e = (Ent801280C8 *)((u8 *)g + 0x10000) + lbl_801FFD12;
        e[-0xBC0].id = arg0;
        e[-0xBC0].count = arg2;
        e[-0xBC0].data = arg1;
        i = arg2;
        while (i > 0) {
            arg1[9] = 0x1F;
            arg1 += 10;
            i--;
        }
        lbl_801FFD12++;
        fn_80137D48();
        return 1;
    }
    return 0;
}
