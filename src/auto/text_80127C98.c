// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"
typedef struct Item { u16 a; u16 b; u8 pad[0x1C]; } Item;
typedef struct Slot { Item *items; s32 unk4; u16 cnt; u16 pad; } Slot;
extern Slot lbl_801E3F30[];
extern u16 lbl_801FFD08;
extern void fn_80137D80(void);
extern void fn_80137D48(void);

s32 fn_80127C98(Item *arg0) {
    Slot *tbl = lbl_801E3F30;
    s32 i;
    Slot *s;
    Item *p;
    s32 j;
    s32 k;
    Item *q;
    Item *it;
    s = tbl;
    for (i = 0; i < lbl_801FFD08 && s->items != arg0; s++, i++) {
    }
    if (i != lbl_801FFD08) {
        fn_80137D80();
        for (p = arg0; p->a != 0xFFFF; p++) {
            if (p->b != 0xFFFF && p->b != 0) {
                break;
            }
        }
        if (p->a == 0xFFFF) {
            for (p = arg0; p->a != 0xFFFF; p++) {
                if (p->b == 0xFFFF) {
                    continue;
                }
                s = tbl;
                for (j = 0; j < lbl_801FFD08; s++, j++) {
                    if (s->items == arg0) {
                        continue;
                    }
                    it = s->items;
                    q = it;
                    for (k = 0; k < s->cnt; q++, k++) {
                        if (p->a == q->a && q->b == 0xFFFF) {
                            it[k].b = 0;
                            break;
                        }
                    }
                    if (k != s->cnt) {
                        break;
                    }
                }
            }
            for (p = arg0; p->a != 0xFFFF; p++) {
                p->b = 0;
            }
            for (j = i + 1; j < lbl_801FFD08; j++) {
                lbl_801E3F30[j - 1] = lbl_801E3F30[j];
            }
            lbl_801FFD08--;
            fn_80137D48();
            return 1;
        }
    }
    fn_80137D48();
    return 0;
}
