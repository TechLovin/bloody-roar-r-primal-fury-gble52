// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"
typedef struct QObj {
    u8 pad0[0x44];
    struct QObj *next;
    struct QObj *prev;
    u8 pad4C[0x98 - 0x4C];
    u64 key;
    u64 unkA0;
    u8 padA8[0x114 - 0xA8];
    u64 flags;
} QObj;

extern QObj *lbl_801FFD58;
extern u64 lbl_801FFD60;
void fn_80123A2C(QObj *);

void fn_8012C288(QObj *arg0, u32 arg1) {
    if (arg0->key != 0) {
        if (arg0->key != -1) {
            if (arg0->prev == NULL) {
                lbl_801FFD58 = arg0->next;
            } else {
                arg0->prev->next = arg0->next;
            }
            if (arg0->next != NULL) {
                arg0->next->prev = arg0->prev;
            }
        }
        if (arg1 == 0) {
            fn_80123A2C(arg0);
        }
        arg0->key = 0;
        arg0->unkA0 = lbl_801FFD60;
        *(u64 *)((u8 *)arg0 + 0x114) &= ~0x40004ULL;
    }
}
