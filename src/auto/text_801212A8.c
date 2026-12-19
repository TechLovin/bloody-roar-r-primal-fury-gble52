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
