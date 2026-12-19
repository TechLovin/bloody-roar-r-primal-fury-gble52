// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"
typedef struct QObj3 {
    u8 pad0[0x3C];
    struct QObj3 *next2;
    struct QObj3 *prev2;
    struct QObj3 *next;
    struct QObj3 *prev;
    s32 active;
    u8 pad50[0x98 - 0x50];
    u64 key;
    u64 unkA0;
    u8 padA8[0x114 - 0xA8];
    u64 flags;
} QObj3;

extern QObj3 *lbl_801FFD54;
extern QObj3 *lbl_801FFD58;
extern u64 lbl_801FFD60;
void fn_80123A2C(QObj3 *);

void fn_8012C364(QObj3 *arg0) {
    QObj3 *head;
    if (arg0->active != 0) {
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
            fn_80123A2C(arg0);
            arg0->key = 0;
            arg0->unkA0 = lbl_801FFD60;
            *(u64 *)((u8 *)arg0 + 0x114) &= ~0x40004ULL;
        }
        head = lbl_801FFD54;
        arg0->next2 = head;
        if (head != NULL) {
            lbl_801FFD54->prev2 = arg0;
        }
        arg0->prev2 = NULL;
        lbl_801FFD54 = arg0;
        arg0->active = 0;
    }
}
