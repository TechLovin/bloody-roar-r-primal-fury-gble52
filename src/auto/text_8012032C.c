// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"
typedef struct LNode { struct LNode *next; struct LNode *prev; u32 pad; u32 id; } LNode;
typedef struct Req {
    u32 f0; u16 f4; u16 f6; u32 f8; u16 fC; u16 fE;
    u32 f10; u16 f14; u16 f16; u8 f18; u8 f19; u8 pad1A[2];
    u32 f1C; u32 f20; u16 f24; u8 f26;
} Req;
extern LNode *lbl_801FFCBC;
extern LNode *lbl_801FFCB8;
extern u8 lbl_801D3DD8[];
extern void fn_80120190(u8, u16, u32, int);
extern void fn_80124E48(u8, u16, u32, int);
extern void fn_8011FFD0(void);
extern void fn_80124DB8(void);
extern void fn_80124DF0(u32, u32, u32);
extern void fn_80124D70(u32, u16);
extern s32 fn_8012F07C(u16, u16, u32, void *, int, u8);
extern s32 fn_8012F1BC(u16, u16, u32, void *, u8);

static inline s32 lookup(u32 h) {
    LNode *p;
    for (p = lbl_801FFCBC; p != 0; p = p->next) {
        if (p->id == (h & 0x7FFFFFFF)) return *((u8 *)p + 9) | (h & 0x80000000);
    }
    for (p = lbl_801FFCB8; p != 0; p = p->next) {
        if (p->id == (h & 0x7FFFFFFF)) return *((u8 *)p + 9) | (h & 0x80000000);
    }
    return -1;
}
