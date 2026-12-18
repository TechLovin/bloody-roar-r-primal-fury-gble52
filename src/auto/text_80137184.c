// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"
typedef struct Entry80137184 {
    u8 pad[0x20];
    void (*func)(void *);
    void *arg;
} Entry80137184;

extern Entry80137184 lbl_801F7208[16];
extern u8 lbl_801FFE0D;
