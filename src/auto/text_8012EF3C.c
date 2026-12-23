// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"
typedef struct { u32 pad0; u16 unk4; u16 unk6; s32 unk8; s32 unkC; s32 unk10; s32 unk14; s32 unk18; s32 unk1C; } Fn8012EF3CInfo;
typedef struct { Fn8012EF3CInfo *info; s32 unk4; u8 *unk8; } Fn8012EF3CEntry;

extern Fn8012EF3CEntry lbl_801EF548[];
extern s16 lbl_801FFD88;
extern void fn_80137D80(void *, void *);
extern void fn_801339D8(void *, u16);
extern void fn_8011FE64(u16);
extern void fn_8012DCA4(void *);
extern void fn_80137D48(void);
extern void fn_8012ECDC(void *, int, int, int);
extern void fn_80127C98(s32);
extern void fn_8012EC40(void *, int, int, int);
extern void fn_801281F0(u16);
s32 fn_8012EF3C(void) {
    Fn8012EF3CInfo *info;
    s32 v;
    u8 *base;
    u16 *p;
    info = lbl_801EF548[--lbl_801FFD88].info;
    base = lbl_801EF548[lbl_801FFD88].unk8;
    v = lbl_801EF548[lbl_801FFD88].unk4;
    fn_80137D80(&lbl_801EF548[lbl_801FFD88], lbl_801EF548);
    if (info->unk6 == 1) {
        p = (u16 *)(base + info->unk1C);
        fn_801339D8(p + 2, *p);
    } else {
        fn_8011FE64(info->unk4);
    }
    fn_8012DCA4(base + info->unk8);
    fn_80137D48();
    fn_8012ECDC(base + info->unkC, 0, 1, 1);
    fn_80127C98(v);
    fn_8012EC40(base + info->unk8, 0, 0, 1);
    fn_8012EC40(base + info->unk10, 0, 4, 1);
    fn_8012EC40(base + info->unk14, 0, 2, 1);
    fn_8012EC40(base + info->unk18, 0, 3, 1);
    if (info->unk6 == 1) {
        fn_801281F0(info->unk4);
    }
    return 1;
}
