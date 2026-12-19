// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

typedef struct { u32 w0; u32 w4; u32 w8; u32 cur; u32 max; } V801293C8;
typedef struct {
    u8 pad0[0xF4]; s32 f_F4;
    u8 pad1[0x10C - 0xF8]; u8 f_10C;
    u8 pad2[3]; u32 f_110; u32 f_114; u32 f_118;
    u8 pad3[0x124 - 0x11C]; u32 f_124; u32 f_128; s32 f_12C;
    u8 pad4[0x158 - 0x130]; u32 f_158;
    u8 pad5[0x197 - 0x15C]; u8 f_197;
} O801293C8;
extern V801293C8 lbl_801EE568;
extern s32 fn_801289AC(u16, V801293C8 *);
extern void fn_8012972C(void *);
extern void fn_801364A4(s32, s16, V801293C8 *, u32, s32, s32, u32, s32);
extern void fn_80123A70(void *);
