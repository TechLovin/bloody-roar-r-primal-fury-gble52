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
extern volatile u8 lbl_801FFE0C;
extern volatile u8 lbl_801FFE0D;
extern void fn_80137184(void *);
extern void fn_8010B654(void *, u32, u32, u32, u32, u32, u32, void *);
typedef struct B28 { u8 b[0x28]; } B28;
#define F(o) (*(u32 *)(((B28 *)((char *)lbl_801F7208 + (o)))[lbl_801FFE0C].b))
#define H(o) (*(u32 *)(((B28 *)((char *)base + (o)))[lbl_801FFE0C].b))
#define G(o) (*(u32 *)(((B28 *)(base + (o)))[lbl_801FFE0C].b))
extern int OSDisableInterrupts(void);
extern void OSRestoreInterrupts(int);

void fn_80137204(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5) {
    Ent80137204 *base = lbl_801F7208;
    int en;
    u32 v;
    while (lbl_801FFE0D >= 16) {
    }
    en = OSDisableInterrupts();
    H(4) = 0x2A;
    H(8) = 0;
    v = 0;
    if (a3 != 0) {
        v = 1;
    }
    H(0xC) = v;
    H(0x10) = a0;
    H(0x14) = a1;
    H(0x18) = a2;
    H(0x1C) = (u32)fn_80137184;
    base[lbl_801FFE0C].f20 = a4;
    base[lbl_801FFE0C].f24 = a5;
    fn_8010B654(&base[lbl_801FFE0C], H(4), H(8), H(0xC), H(0x10), H(0x14), H(0x18), (void *)H(0x1C));
    lbl_801FFE0D++;
    lbl_801FFE0C = (lbl_801FFE0C + 1) % 16;
    OSRestoreInterrupts(en);
}
