// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"
typedef struct Slot {
    u8 pad0[8];
    u8 state;
    u8 pad9[3];
    void (*cb)(int, int, int, int, int);
    u8 pad10[0x38];
    int arg48;
    int arg4C;
    u8 pad50[0x10];
} Slot;
extern Slot lbl_801E2730[];
