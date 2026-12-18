// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

typedef unsigned short u16;
typedef unsigned char u8;
extern u16 fn_801352FC(void *, void *, u8, u8);
u16 fn_801358EC(char *arg0) {
    int flags = *(int *)(arg0 + 0x218);
    if (!(flags & 0x20)) {
        return *(u16 *)(arg0 + 0x2F0);
    }
    *(int *)(arg0 + 0x218) = flags & ~0x20;
    return fn_801352FC(arg0, arg0 + 0x2D0, *(u8 *)(arg0 + 0x121), *(u8 *)(arg0 + 0x122));
}
