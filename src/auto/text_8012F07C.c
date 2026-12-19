// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

typedef struct { u8 pad0[4]; u16 id; u16 unk6; u8 pad1[0x1C - 8]; s32 unk1C; s32 unk20; s32 unk24; } E12F;
typedef struct { E12F* e; s32 unk4; s32 unk8; } T12F;
typedef struct { u16 id; u8 pad[0x54 - 2]; } R12F;
extern T12F lbl_801EF548[];
extern s16 lbl_801FFD88;
extern s32 fn_8011EEF4(s32, s32, R12F*, s32, s32, s32, u16);
extern void fn_80137D48(void);
extern void fn_80137D80(void);

s32 fn_8012F07C(u16 arg0, u16 arg1, s32 arg2, s32 arg3, u8 arg4, s32 arg5) {
    T12F* tbl = lbl_801EF548;
    T12F* p = tbl;
    s32 i;
    for (i = 0; i < lbl_801FFD88; p++, i++) {
        if (arg0 == p->e->id) {
            E12F* e = tbl[i].e;
            if (e->unk6 == 0) {
                s32 base = tbl[i].unk8;
                s32 a = base + e->unk1C;
                s32 b = base + e->unk20;
                R12F* r = (R12F*)(base + e->unk24);
                s32 ret;
                while (r->id != 0xFFFF) {
                    if (r->id == arg1) {
                        if (arg4 != 0) {
                            ret = fn_8011EEF4(a, b, r, arg2, arg3, arg5, arg0);
                        } else {
                            fn_80137D80();
                            ret = fn_8011EEF4(a, b, r, arg2, arg3, arg5, arg0);
                            fn_80137D48();
                        }
                        return ret;
                    }
                    r++;
                }
                return -1;
            }
            return -1;
        }
    }
    return -1;
}
