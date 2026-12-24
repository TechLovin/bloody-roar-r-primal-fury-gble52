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
extern void fn_801364A4();
extern void fn_80123A70(void *);
static inline int flagsClear(u32 a, u32 am, u32 b, u32 bm) {
    return (((a & am) ^ 0) | ((b & bm) ^ 0)) == 0;
}

void fn_801293C8(O801293C8 *obj, u32 *msg) {
    V801293C8 *v = &lbl_801EE568;
    u16 id = msg[0] >> 8;
    if (fn_801289AC(id, v) != 0) return;
    switch (msg[0] >> 24) {
    case 0:
        v->cur = msg[1];
        break;
    case 1:
        v->cur = (u8)(0x7F - (obj->f_158 >> 16)) * msg[1] / 127;
        break;
    case 2:
        v->cur = (u8)(obj->f_158 >> 16) * msg[1] / 127;
        break;
    default:
        v->cur = 0;
        break;
    }
    if (v->cur >= v->max) {
        v->cur = v->max - 1;
    }
    fn_801364A4((u8)obj->f_F4, id, v, flagsClear(obj->f_118, 0x100, obj->f_118, 0),
                (obj->f_110 >> 15) | (obj->f_10C << 24),
                flagsClear(obj->f_114, 0x800, obj->f_118, 0), obj->f_197);
    obj->f_128 = v->w0;
    obj->f_124 = v->w4;
    if (obj->f_12C != -0x10000) {
        fn_8012972C(obj);
    }
    obj->f_118 |= 0x20;
    fn_80123A70(obj);
}
