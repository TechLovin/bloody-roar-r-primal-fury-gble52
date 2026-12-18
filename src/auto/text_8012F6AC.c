/* Functions from 0x8012F6AC to 0x8012F984, found by decomp-toolkit. */
#include "common.h"
typedef struct { char pad[0x50]; u8 f50; char pad2[0xBC-0x51]; } Ent_8012F6AC;
extern Ent_8012F6AC lbl_801EFB48[];

void fn_8012F6AC(u8 arg0) {
    lbl_801EFB48[arg0].f50 = 0;
}
