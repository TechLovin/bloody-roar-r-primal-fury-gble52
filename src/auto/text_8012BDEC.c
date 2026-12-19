// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"
#pragma pack(push, 4)
typedef struct QObj4 {
    u8 pad0[0x34];
    s32 unk34;
    s32 unk38;
    struct QObj4 *next2;
    u8 pad40[4];
    struct QObj4 *next;
    u8 pad48[0x54 - 0x48];
    u32 active;
    u8 pad58[8];
    s32 unk60;
    u8 pad64[4];
    u8 unk68;
    u8 pad69[0x98 - 0x69];
    u64 key;
    u64 unkA0;
    u8 padA8[0xF4 - 0xA8];
    u32 unkF4;
    u8 padF8[0x114 - 0xF8];
    u64 flags;
} QObj4;
#pragma pack(pop)

extern QObj4 *lbl_801FFD54;
extern QObj4 *lbl_801FFD58;
extern u64 lbl_801FFD60;
void fn_8012C364(QObj4 *);
void fn_8012A938(QObj4 *);
u32 fn_80136468(u8);

void fn_8012BDEC(u32 arg0) {
    QObj4 *cur;
    QObj4 *n;
    for (cur = lbl_801FFD58; cur != NULL && cur->key <= lbl_801FFD60; cur = n) {
        u64 k = cur->key;
        n = cur->next;
        fn_8012C364(cur);
        cur->unkA0 = k;
    }
    for (cur = lbl_801FFD54; cur != NULL; cur = cur->next2) {
        u32 ok = cur->unk68 ? cur->active != 0 : 0;
        if (ok && (cur->flags & 0x20) == 0
            && fn_80136468(cur->unkF4) == 0 && cur->unk68 != 0 && cur->active != 0) {
            cur->unk38 = cur->unk60;
            cur->unk34 = cur->active;
            cur->active = 0;
            fn_8012C364(cur);
        }
        fn_8012A938(cur);
    }
    lbl_801FFD60 += arg0;
}
