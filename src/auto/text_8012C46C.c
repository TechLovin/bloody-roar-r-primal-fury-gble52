/* Functions from 0x8012C46C to 0x8012C568, found by decomp-toolkit. */
#include "common.h"
typedef struct QObj2 {
    u8 pad0[0x3C];
    struct QObj2 *next;
    struct QObj2 *prev;
    struct QObj2 *next2;
    struct QObj2 *prev2;
    s32 state;
    u8 pad50[0x98 - 0x50];
    u64 key;
    u64 unkA0;
    u8 padA8[0x114 - 0xA8];
    u64 flags;
} QObj2;

extern QObj2 *lbl_801FFD54;
extern QObj2 *lbl_801FFD58;
extern u64 lbl_801FFD60;
