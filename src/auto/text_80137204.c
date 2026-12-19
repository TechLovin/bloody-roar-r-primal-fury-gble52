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
#define F(o) (*(u32 *)((char *)lbl_801F7208 + (o) + lbl_801FFE0C * 0x28))
extern int OSDisableInterrupts(void);
extern void OSRestoreInterrupts(int);

void fn_80137204(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5) {
    int en;
    while (lbl_801FFE0D >= 16) {
    }
    en = OSDisableInterrupts();
    lbl_801F7208[lbl_801FFE0C].f4 = 0x2A;
    lbl_801F7208[lbl_801FFE0C].f8 = 0;
    lbl_801F7208[lbl_801FFE0C].fC = (a3 != 0);
    lbl_801F7208[lbl_801FFE0C].f10 = a0;
    lbl_801F7208[lbl_801FFE0C].f14 = a1;
    lbl_801F7208[lbl_801FFE0C].f18 = a2;
    lbl_801F7208[lbl_801FFE0C].f1C = fn_80137184;
    lbl_801F7208[lbl_801FFE0C].f20 = a4;
    lbl_801F7208[lbl_801FFE0C].f24 = a5;
    fn_8010B654(&lbl_801F7208[lbl_801FFE0C], lbl_801F7208[lbl_801FFE0C].f4, lbl_801F7208[lbl_801FFE0C].f8, lbl_801F7208[lbl_801FFE0C].fC, lbl_801F7208[lbl_801FFE0C].f10, lbl_801F7208[lbl_801FFE0C].f14, lbl_801F7208[lbl_801FFE0C].f18, lbl_801F7208[lbl_801FFE0C].f1C);
    lbl_801FFE0D++;
    lbl_801FFE0C = (lbl_801FFE0C + 1) % 16;
    OSRestoreInterrupts(en);
}
