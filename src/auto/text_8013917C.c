// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

extern void fn_80137E20(void *);
int fn_8013917C(void **p) {
    if (p[0x30 / 4] != 0) {
        fn_80137E20(p[0x30 / 4]);
        fn_80137E20(p[0x34 / 4]);
        fn_80137E20(p[0x38 / 4]);
    }
    return 1;
}
