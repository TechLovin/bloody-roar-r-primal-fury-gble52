/* Functions from 0x8012F6AC to 0x8012F984, found by decomp-toolkit. */
#include "common.h"
typedef struct { char pad[0x50]; u8 f50; char pad2[0xBC-0x51]; } Ent_8012F6AC;
extern Ent_8012F6AC lbl_801EFB48[];
typedef struct { char pad0[0xC]; u16 flags; s16 f0E; char pad1[0x52-0x10]; s16 f52, f54, f56, f58, f5A, f5C, f5E, f60, f62; } Fn8012F6CCSrc;
#define ACC(i, off) do { a[i] += d->off; if (a[i] > 0x7FFFFF) a[i] = 0x7FFFFF; else if (a[i] < -0x7FFFFF) a[i] = -0x7FFFFF; } while (0)

void fn_8012F6AC(u8 arg0) {
    lbl_801EFB48[arg0].f50 = 0;
}
