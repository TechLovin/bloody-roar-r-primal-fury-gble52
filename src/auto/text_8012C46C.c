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
    u32 flagsHi;
    u32 flagsLo;
    u64 flags;
} QObj2;

extern QObj2 *lbl_801FFD54;
extern QObj2 *lbl_801FFD58;
extern u64 lbl_801FFD60;

void fn_8012C46C(QObj2 *arg0, s32 arg1) {
    if (arg0->state != arg1) {
        if (arg0->state == 0) {
            if (arg0->prev == NULL) {
                lbl_801FFD54 = arg0->next;
            } else {
                arg0->prev->next = arg0->next;
            }
            if (arg0->next != NULL) {
                arg0->next->prev = arg0->prev;
            }
        }
        if (arg1 == 2 && arg0->key != 0) {
            if (arg0->key != -1) {
                if (arg0->prev2 == NULL) {
                    lbl_801FFD58 = arg0->next2;
                } else {
                    arg0->prev2->next2 = arg0->next2;
                }
                if (arg0->next2 != NULL) {
                    arg0->next2->prev2 = arg0->prev2;
                }
            }
            arg0->key = 0;
            arg0->unkA0 = lbl_801FFD60;
            *(u64 *)((u8 *)arg0 + 0x114) &= ~0x40004ULL;
        }
        arg0->state = arg1;
    }
}
