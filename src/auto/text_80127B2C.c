// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"
typedef struct Ent80127B2C { u16 id; u16 flag; u8 pad[0x1C]; } Ent80127B2C;
typedef struct Grp80127B2C { Ent80127B2C *ents; s32 arg; u16 count; u16 pad; } Grp80127B2C;
extern Grp80127B2C lbl_801E3F30[];
extern u16 lbl_801FFD08;
void fn_80137D80(void);
void fn_80137D48(void);

s32 fn_80127B2C(Ent80127B2C *ents, s32 arg) {
    Grp80127B2C *base = lbl_801E3F30;
    Grp80127B2C *g;
    s32 i;
    u16 n;
    u16 j;
    Ent80127B2C *e;
    g = base;
    i = 0;
    while (i < lbl_801FFD08 && g->ents != ents) {
        g++;
        i++;
    }
    if (i == lbl_801FFD08) {
        if (lbl_801FFD08 < 0x80) {
            e = ents;
            n = 0;
            while (e->id != 0xFFFF) {
                n++;
                e++;
            }
            fn_80137D80();
            e = ents;
            for (j = 0; j < n; j++) {
                s32 k;
                g = base;
                for (k = 0; k < lbl_801FFD08; k++, g++) {
                    Ent80127B2C *p = g->ents;
                    u16 m;
                    for (m = 0; m < g->count; m++, p++) {
                        if (e->id == p->id) goto found;
                    }
                }
            found:
                if (k != lbl_801FFD08) {
                    e->flag = 0xFFFF;
                } else {
                    e->flag = 0;
                }
                e++;
            }
            g = base + lbl_801FFD08;
            ((Grp80127B2C *)((char *)base + lbl_801FFD08 * 12))->ents = ents;
            g->count = n;
            g->arg = arg;
            lbl_801FFD08++;
            fn_80137D48();
            return 1;
        }
        return 0;
    }
    return 1;
}
