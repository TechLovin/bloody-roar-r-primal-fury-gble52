// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

extern void fn_80121DE4(void *);
extern void fn_80135274(u8, u8, u8);
extern void fn_801361D4(u32 *);
extern void fn_801361E4(u32 *, void *);
void fn_8012A2B4(u8 *arg0, u32 *arg1) {
    u32 sp10;
    *(u8*)(arg0 + 0x135) = (arg1[0] >> 16) & 0xFF;
    sp10 = arg1[1] >> 16;
    if ((arg1[1] >> 8) & 1) {
        fn_801361D4(&sp10);
    } else {
        fn_801361E4(&sp10, arg0);
    }
    *(u32*)(arg0 + 0x138) = sp10;
    switch ((arg1[0] >> 8) & 0xFF) {
    case 0:
        *(u64*)(arg0 + 0x114) &= ~0x400ULL;
        *(u64*)(arg0 + 0x114) |= 0x800ULL;
        if (*(u8*)(arg0 + 0x121) != 0xFF) {
            fn_80135274(*(u8*)(arg0 + 0x121), *(u8*)(arg0 + 0x122), 0);
        }
        break;
    case 1:
        if ((*(u64*)(arg0 + 0x114) & 0x400ULL) == 0) {
            fn_80121DE4(arg0);
        }
        *(u64*)(arg0 + 0x114) |= 0xC00ULL;
        break;
    }
}
