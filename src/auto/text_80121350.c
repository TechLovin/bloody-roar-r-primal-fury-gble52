// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

typedef struct { u8 pad[0x14E4]; u8 *order; u8 nodes[1]; } Pool80121350;
extern Pool80121350 *lbl_801FFCA0;
extern void *fn_80120904(u8 idx);
extern void fn_80120B1C(void *list, void *n);

void fn_80121350(u8 arg0) {
    u32 i;
    void *n;
    if (lbl_801FFCA0->order == 0) {
        i = 0;
        do {
            n = fn_80120904(i);
            if (n != 0) {
                fn_80120B1C(lbl_801FFCA0->nodes, n);
            }
            i++;
        } while (i < 0x40);
    } else {
        i = 0;
        do {
            if (arg0 == lbl_801FFCA0->order[i]) {
                n = fn_80120904(i);
                if (n != 0) {
                    fn_80120B1C((u8 *)lbl_801FFCA0 + arg0 * 0x38 + 0x14E8, n);
                }
            }
            i++;
        } while (i < 0x40);
    }
}
