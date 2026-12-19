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
