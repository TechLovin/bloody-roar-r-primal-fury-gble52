// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"
typedef struct NodeA {
    struct NodeA *next;
    u32 unk4;
    struct NodeB *owner;
    f32 pad0C;
    f32 x, y, z;
} NodeA;
typedef struct NodeB {
    struct NodeB *next;
    u32 unk4;
    u32 flags;
    f32 x, y, z;
    f32 avg;
    u8 id;
    u8 pad1D[3];
    void (*cbA)(u8, s32);
    void (*cbB)(u8);
    s32 arg;
    u32 vol;
} NodeB;
typedef struct NodeC {
    struct NodeC *next;
    u32 unk4;
    struct NodeB *owner;
    u32 unkC;
    u32 flags;
    u8 pad14[0x28];
    s32 handle;
} NodeC;
extern NodeC *lbl_801FFDD4;
extern NodeA *lbl_801FFDD8;
extern NodeB *lbl_801FFDDC;
extern u32 lbl_801FFDE4;
extern u8 lbl_801FFDE8;
extern u8 lbl_801FFDE9;
extern f32 lbl_802019E0;
extern f32 lbl_802019F0;
extern f32 lbl_802019F4;
extern f64 lbl_802019F8;
extern void fn_80124308(s32);
extern void fn_80125384(u8, s32, s32);
extern void fn_80125430(u8);
extern void fn_80132C10(void);
