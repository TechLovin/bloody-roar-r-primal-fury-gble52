// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

typedef struct Ent {
    f32 cur;
    f32 to;
    f32 from;
    f32 t;
    f32 dt;
    f32 cur2;
    f32 to2;
    f32 from2;
    f32 t2;
    f32 dt2;
    s32 arg;
    u8 kind;
} Ent;

extern char lbl_801E1618[];
extern u8 lbl_801FFCC1;
extern u8 lbl_801FFCCC[];
extern u8 lbl_801FFCD0[];
extern u8 lbl_801FFCD4[];
extern u8 lbl_801FFCD8[];
extern u32 lbl_801FFCDC;
extern u32 lbl_801FFCE0;
extern s32 lbl_801FFCF8;
extern s32 lbl_801FFCFC;
extern f32 lbl_80201938;
extern void fn_80122884();
extern void fn_80123050();
extern void fn_801236E8();
extern void fn_8012BDEC(s32);
extern void fn_8011FAE0(s32);
extern void fn_8011FC94(s32);
extern void fn_801200DC(s32, s32, s32);
extern void fn_80123A98(void *, void (*)());
extern s16 fn_80135B2C(u8, u8, u8, u8);
extern s16 fn_80135BE8(u8, u8, u8, u8);
extern u8 fn_80136460();
extern void fn_80137160();
typedef void (*CbFn)(int, s16 *, u32);
void fn_80123B98(s32 arg0) {
    char *base = lbl_801E1618;
    char *t;
    u32 m;
    char *p;
    u32 j;
    int i;
    if (*(u32 *)(base + 0x3C4) != 0) {
        fn_8012BDEC(arg0);
        t = base + lbl_801FFCC1 * 0xC;
        t += 0x240;
        fn_80123A98(t, fn_80122884);
        fn_80123A98(t + 4, fn_801236E8);
        fn_80123A98(t + 8, fn_80123050);
        lbl_801FFCC1 = (lbl_801FFCC1 + 1) & 0x1F;
        if (fn_80136460() == 0) {
            if (lbl_801FFCE0 | lbl_801FFCDC) {
                f32 zero = lbl_80201938;
                p = base + 0x5D4;
                j = 0;
                m = 1;
                for (; j < 0x20; j++, m <<= 1, p += 0x30) {
                    if (lbl_801FFCE0 & m) {
                        f32 a = *(f32 *)(p + 4);
                        f32 b;
                        f32 d = a - *(f32 *)(p + 8);
                        d = *(f32 *)(p + 0xC) * d;
                        *(f32 *)(p + 0) = a - d;
                        b = *(f32 *)(p + 0xC) - *(f32 *)(p + 0x10);
                        *(f32 *)(p + 0xC) = b;
                        if (b <= zero) {
                            *(f32 *)(p + 0) = *(f32 *)(p + 4);
                            switch (*(u8 *)(p + 0x2C)) {
                            case 1: fn_8011FC94(*(s32 *)(p + 0x28)); break;
                            case 2: fn_8011FAE0(*(s32 *)(p + 0x28)); break;
                            case 3: fn_801200DC(*(s32 *)(p + 0x28), 0, 0); break;
                            }
                            lbl_801FFCE0 &= ~m;
                            if (lbl_801FFCE0 == 0 && lbl_801FFCDC == 0) break;
                        }
                    }
                    if (lbl_801FFCDC & m) {
                        f32 a = *(f32 *)(p + 0x18);
                        f32 b;
                        f32 d = a - *(f32 *)(p + 0x1C);
                        d = *(f32 *)(p + 0x20) * d;
                        *(f32 *)(p + 0x14) = a - d;
                        b = *(f32 *)(p + 0x20) - *(f32 *)(p + 0x24);
                        *(f32 *)(p + 0x20) = b;
                        if (b <= zero) {
                            *(f32 *)(p + 0x14) = *(f32 *)(p + 0x18);
                            lbl_801FFCDC &= ~m;
                            if (lbl_801FFCDC == 0 && lbl_801FFCE0 == 0) break;
                        }
                    }
                }
            }
            {
                u32 *h1 = (u32 *)(base + 0xC14);
                CbFn *f1 = (CbFn *)(base + 0xC24);
                u32 *h2 = (u32 *)(base + 0xC34);
                CbFn *f2 = (CbFn *)(base + 0xC44);
                for (i = 0; i < 4; i++) {
                    s16 buf1[4];
                    s16 buf2[4];
                    int k;
                    if (lbl_801FFCD8[i] != 0xFF) {
                        for (k = 0; k < 4; k++) {
                            buf1[k] = fn_80135B2C(i, k, lbl_801FFCD8[i], lbl_801FFCD4[i]);
                        }
                        f1[i](1, buf1, h1[i]);
                    }
                    if (lbl_801FFCD0[i] != 0xFF) {
                        for (k = 0; k < 4; k++) {
                            buf2[k] = fn_80135BE8(i, k, lbl_801FFCD0[i], lbl_801FFCCC[i]);
                        }
                        f2[i](1, buf2, h2[i]);
                    }
                }
            }
        }
        fn_80137160();
        *(u64 *)&lbl_801FFCF8 += arg0;
    }
}

