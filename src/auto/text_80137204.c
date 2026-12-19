// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"
typedef struct Ent80137204 {
    u32 f0;
    u32 f4;
    u32 f8;
    u32 fC;
    u32 f10;
    u32 f14;
    u32 f18;
    void (*f1C)(void *);
    u32 f20;
    u32 f24;
} Ent80137204;
extern Ent80137204 lbl_801F7208[16];
extern u8 lbl_801FFE0C;
extern u8 lbl_801FFE0D;
extern void fn_80137184(void *);
extern void fn_8010B654(void *, u32, u32, u32, u32, u32, u32, void *);
extern int OSDisableInterrupts(void);
extern void OSRestoreInterrupts(int);
