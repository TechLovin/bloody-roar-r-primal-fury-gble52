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
