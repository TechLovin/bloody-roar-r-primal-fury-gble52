// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"
#define W(p, o) (*(u32 *)((u8 *)(p) + (o)))

typedef struct Ch801215EC {
    u32 act;
    u32 *cur;
    u32 val;
    u32 w[9];
    u8 b30;
    u8 pad31;
    u16 h32;
    u32 pad34;
} Ch801215EC;

#define CH(i) ((Ch801215EC *)(lbl_801FFCA0 + 0x14E8) + (i))

extern u8 *lbl_801FFCA0;
extern u32 lbl_801FFCA8;
extern u8 lbl_801FFCAC;
extern u8 *lbl_801FFCB4;
extern u8 *lbl_801FFCBC;
extern int fn_80121414(u8 arg0, u32 arg1);
extern u32 fn_8011EB90();
extern void fn_8011ED8C(u8 *);
extern void fn_8011E9C0(u8 *);
extern s32 fn_80125064();
extern void fn_80121D68(u32, u8, u8);
extern u8 fn_801247A4(u8);
void fn_801215EC(u32 arg0) {
    u8 *n;
    u8 *nx;
    u32 t;
    u32 r22;
    u32 r23;
    Ch801215EC *c;
    u8 *e;
    u8 *en;
    u32 v;
    u8 i;
    s32 off;

    if (arg0 == 0) return;
    n = lbl_801FFCBC;
    t = (arg0 << 8) / 1000;
    while (n != 0) {
        nx = *(u8 **)n;
        lbl_801FFCA0 = n;
        lbl_801FFCA8 = n[9];
        lbl_801FFCAC = fn_801247A4(n[0xEB0]);
        if (W(lbl_801FFCA0, 0x14E4) == 0) {
            c = (Ch801215EC *)(lbl_801FFCA0 + 0x14E8);
            if (c->act != 0) {
                while (*c->cur + 0x10000 != 0xffff) {
                    if (*c->cur > *(u32 *)((u8 *)c + c->b30 * 8 + 0x24)) break;
                    fn_80121D68(c->val = c->cur[1], lbl_801FFCA8, 0);
                    c->cur += 2;
                }
            }
            c = (Ch801215EC *)(lbl_801FFCA0 + 0x14E8);
            v = ((t * ((W(lbl_801FFCA0, 0x14F0) * 0xC00) / 60)) >> 3) * c->h32;
            *(u32 *)((u8 *)c + c->b30 * 8 + 0xC) = (v >> 8) & 0xFFFF;
            *(u32 *)((u8 *)c + c->b30 * 8 + 0x10) = v >> 24;
            r22 = fn_80121414(0, arg0);
            r23 = fn_8011EB90();
            if (lbl_801FFCA0[0xEE2] == 0) {
                for (e = *(u8 **)(lbl_801FFCA0 + 0xE6C); e != 0; e = en) {
                    en = *(u8 **)e;
                    if (W(e, 8) + 0x10000 != 0xffff) {
                        if (fn_80125064() + 0x10000 == 0xffff) fn_8011ED8C(e);
                    }
                }
            }
            lbl_801FFCA0[0xEE2] = (lbl_801FFCA0[0xEE2] + 1) % 5;
            v = W(lbl_801FFCA0, 0x1508) + W(lbl_801FFCA0, 0x14F4);
            W(lbl_801FFCA0, 0x1508) = v & 0xFFFF;
            W(lbl_801FFCA0, 0x150C) = (v >> 16) + (W(lbl_801FFCA0, 0x14F8) + W(lbl_801FFCA0, 0x150C));
            v = W(lbl_801FFCA0, 0x1510) + W(lbl_801FFCA0, 0x14FC);
            W(lbl_801FFCA0, 0x1510) = v & 0xFFFF;
            W(lbl_801FFCA0, 0x1514) = (v >> 16) + (W(lbl_801FFCA0, 0x1500) + W(lbl_801FFCA0, 0x1514));
        } else {
            r22 = 0;
            r23 = 0;
            off = 0;
            for (i = 0; i < 16; i++) {
                c = (Ch801215EC *)(lbl_801FFCA0 + i * 0x38 + 0x14E8);
                if (c->act != 0) {
                    while (*c->cur + 0x10000 != 0xffff) {
                        if (*c->cur > *(u32 *)((u8 *)c + c->b30 * 8 + 0x24)) break;
                        fn_80121D68(c->val = c->cur[1], lbl_801FFCA8, i);
                        c->cur += 2;
                    }
                }
                c = (Ch801215EC *)(lbl_801FFCA0 + off + 0x14E8);
                v = ((t * ((c->val * 0xC00) / 60)) >> 3) * c->h32;
                *(u32 *)((u8 *)c + c->b30 * 8 + 0xC) = (v >> 8) & 0xFFFF;
                *(u32 *)((u8 *)c + c->b30 * 8 + 0x10) = v >> 24;
                r22 |= fn_80121414(i, arg0);
                off += 0x38;
            }
            r23 = fn_8011EB90();
            if (lbl_801FFCA0[0xEE2] == 0) {
                for (e = *(u8 **)(lbl_801FFCA0 + 0xE6C); e != 0; e = en) {
                    en = *(u8 **)e;
                    if (W(e, 8) + 0x10000 != 0xffff) {
                        if (fn_80125064() + 0x10000 == 0xffff) fn_8011ED8C(e);
                    }
                }
            }
            lbl_801FFCA0[0xEE2] = (lbl_801FFCA0[0xEE2] + 1) % 5;
            for (off = 0; off < 16 * 0x38; off += 0x38) {
                v = W(lbl_801FFCA0 + off, 0x1508) + W(lbl_801FFCA0 + off, 0x14F4);
                W(lbl_801FFCA0 + off, 0x1508) = v & 0xFFFF;
                W(lbl_801FFCA0 + off, 0x150C) = (v >> 16) + (W(lbl_801FFCA0 + off, 0x14F8) + W(lbl_801FFCA0 + off, 0x150C));
                v = W(lbl_801FFCA0 + off, 0x1510) + W(lbl_801FFCA0 + off, 0x14FC);
                W(lbl_801FFCA0 + off, 0x1510) = v & 0xFFFF;
                W(lbl_801FFCA0 + off, 0x1514) = (v >> 16) + (W(lbl_801FFCA0 + off, 0x1500) + W(lbl_801FFCA0 + off, 0x1514));
            }
        }
        if (r22 == 0 && r23 == 0) {
            u8 *pv = *(u8 **)(n + 4);
            if (pv != 0) *(u8 **)pv = nx;
            else lbl_801FFCBC = nx;
            if (nx != 0) *(u8 **)(nx + 4) = *(u8 **)(n + 4);
            fn_8011E9C0(n);
            n[8] = 0;
            *(u8 **)(n + 4) = 0;
            *(u8 **)n = lbl_801FFCB4;
            if (lbl_801FFCB4 != 0) *(u8 **)(lbl_801FFCB4 + 4) = n;
            lbl_801FFCB4 = n;
        }
        n = nx;
    }
}
