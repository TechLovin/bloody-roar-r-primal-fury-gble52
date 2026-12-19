// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

typedef struct {
    u8 pad[0x210];
    u8 cnt;
} T801E19D8;
extern T801E19D8 lbl_801E19D8;
extern u32 lbl_801E223C[];
extern u32 lbl_801E225C[];
extern u8 lbl_801FFCD0[8];
extern u8 lbl_801FFCD8[8];
extern char *lbl_801FFCE8;
void fn_8012DB94(s32);
u32 fn_80136468(s32);
void fn_80136D18(s32);
void fn_80136D8C(u8);
void fn_80137D80(void);
void fn_80137D48(void);
