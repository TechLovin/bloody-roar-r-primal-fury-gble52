// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"
#pragma pack(push, 1)
typedef struct Fn80123050Obj {
    u8 pad0[0x2C]; s32 unk2C; s32 unk30; u32 unk34;
    u8 pad38[0xA8 - 0x38]; u8 unkA8;
    u8 padA9[0x10C - 0xA9]; u8 unk10C; u8 pad10D; u16 unk10E; u32 unk110; u64 flags;
    u8 pad11C[0x11D - 0x11C]; u8 unk11D; u8 unk11E; u8 pad11F; u8 unk120;
    u8 pad121[0x158 - 0x121]; s32 unk158; u8 pad15C[4]; f32 unk160; s32 unk164; s32 unk168; f32 unk16C;
    u16 unk170; u16 unk172; s32 unk174; s32 unk178;
    u8 pad17C[0x194 - 0x17C]; u8 unk194; u8 unk195; u8 unk196; u8 pad197[0x198 - 0x197];
    s32 unk198; s32 unk19C; s32 unk1A0;
    u8 pad1A4[0x218 - 0x1A4]; u32 unk218;
    u8 pad21C[0x404 - 0x21C]; s16 unk404; u8 pad406[2];
} Fn80123050Obj;
#pragma pack(pop)
extern u8 lbl_801E1618[];
extern u8 lbl_801FFCE4;
extern u8 lbl_801FFCE5;
extern Fn80123050Obj *lbl_801FFCE8;
extern s32 lbl_801FFCF8;
extern s32 lbl_801FFCFC;
extern f32 lbl_80201900, lbl_80201904, lbl_80201908, lbl_8020190C, lbl_80201910;
extern f32 lbl_80201914, lbl_80201918, lbl_8020191C, lbl_80201920;
extern u32 fn_80136468();
extern u16 fn_801358EC(void *);
extern s16 fn_80135AE4(void *);
extern u16 fn_801357CC(void *);
extern s32 fn_80135814(void *);
extern u16 fn_80135784(void *);
extern u16 fn_80135A0C(void *, f32);
extern u16 fn_801359C4(void *, f32, f32, f32);
extern u16 fn_80135A9C(void *, f32, f32, f32);
extern u16 fn_80135A54(void *, f32);
extern u8 fn_80136460(void);
extern void fn_80136490(s32, u32, u8);
extern void fn_80136A48(s32, u8, s32, s32, f32, f32, f32, f32);
extern void fn_80123878(void *, s32, s32);
