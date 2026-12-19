// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

typedef struct Pool801212A8 {
    u8 pad0[0x14E4];
    u8 *order;
    u8 nodes[1][0x38];
} Pool801212A8;

extern Pool801212A8 *lbl_801FFCA0;
extern void *fn_80120904(u8 idx);
extern void fn_80120B1C(void *list, void *n);

void fn_801212A8(void) {
    u32 i;
    void *n;
    if (lbl_801FFCA0->order == 0) {
        i = 0;
        do {
            n = fn_80120904(i);
            if (n != 0) {
                fn_80120B1C(lbl_801FFCA0->nodes[0], n);
            }
            i++;
        } while (i < 0x40);
    } else {
        i = 0;
        do {
            n = fn_80120904(i);
            if (n != 0) {
                fn_80120B1C(lbl_801FFCA0->nodes[lbl_801FFCA0->order[i]], n);
            }
            i++;
        } while (i < 0x40);
    }
}
