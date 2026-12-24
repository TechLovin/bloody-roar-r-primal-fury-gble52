// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"
typedef struct SndList { u8 count; u8 pad[3]; u8 *items; } SndList;
typedef struct SndObj { u8 pad0[0xC]; SndList *list; u32 flags; u8 pad1[0x28]; s32 handle; u8 pad2[0xc]; f32 vol; } SndObj;

extern f32 lbl_80201A00;
extern f32 lbl_80201A04;
extern f32 lbl_80201A14;
extern f32 lbl_80201A18;
u32 __cvt_fp2unsigned(f32);
void fn_801240B4(s32, u8, s32);
void fn_8012419C(s32, u8, u16);
void fn_80133748(SndObj *obj, f32 a, f32 b, f32 c, f32 d, f32 e) {
    s32 h = obj->handle;
    u8 i;
    u8 *p;
    f32 t;
    s32 v;
    u16 w;
    if (obj->flags & 0x100000) {
        t = lbl_80201A00 * (obj->vol * a);
        v = (s32)t;
        if ((u8)(s32)t > 0x7F) v = 0x7F;
        fn_801240B4(h, 7, v);
    } else {
        t = lbl_80201A00 * a;
        fn_801240B4(h, 7, ((u8)(s32)t > 0x7F) ? 0x7F : (s32)t);
    }
    t = lbl_80201A14 * (lbl_80201A04 + b);
    fn_801240B4(h, 0xA, ((u8)(s32)t > 0x7F) ? 0x7F : (s32)t);
    t = lbl_80201A14 * (lbl_80201A04 - d);
    fn_801240B4(h, 0x83, ((u8)(s32)t > 0x7F) ? 0x7F : (s32)t);
    t = lbl_80201A18 * e;
    if (__cvt_fp2unsigned(t) > 0x3FFF) {
        w = 0x3FFF;
    } else {
        w = __cvt_fp2unsigned(t);
    }
    fn_8012419C(h, 0x84, w);
    if (obj->list != 0) {
        p = obj->list->items;
        for (i = 0; i < obj->list->count; i++) {
            if (p[0] < 0x40 || p[0] == 0x80 || p[0] == 0x84) {
                fn_8012419C(h, p[0], *(u16 *)(p + 2));
            } else {
                fn_801240B4(h, p[0], p[2]);
            }
            p += 4;
        }
    }
}
