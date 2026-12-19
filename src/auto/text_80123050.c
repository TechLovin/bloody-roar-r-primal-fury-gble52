// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"
#pragma pack(push, 1)
typedef struct Fn80123050Obj {
    u8 pad0[0x2C]; u32 unk2C; u32 unk30; u32 unk34;
    u8 pad38[0xA8 - 0x38]; u8 unkA8;
    u8 padA9[0x10C - 0xA9]; u8 unk10C; u8 pad10D; u16 unk10E; u32 unk110; u64 flags;
    u8 pad11C[0x11D - 0x11C]; u8 unk11D; u8 unk11E; u8 pad11F; u8 unk120;
    u8 pad121[0x158 - 0x121]; u32 unk158; u8 pad15C[4]; f32 unk160; s32 unk164; s32 unk168; f32 unk16C;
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
extern u32 lbl_801FFCF8;
extern u32 lbl_801FFCFC;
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

void fn_80123050(s32 arg0) {
    u8 *base = lbl_801E1618;
    Fn80123050Obj *p = &lbl_801FFCE8[arg0];
    u32 dt;
    s32 changed;
    f32 scale, f31;
    s32 idx;
    if (fn_80136468(arg0) != 0 || p->unk34 != 0) {
        u32 t0 = lbl_801FFCF8;
        u32 t1 = lbl_801FFCFC;
        dt = t1 - p->unk30;
        p->unk30 = t1;
        p->unk2C = t0;
        if ((p->flags & 0x8000) != 0) {
            p->unk1A0 += p->unk198 * (dt >> 8);
            if (p->unk198 < 0) {
                if (p->unk19C >= p->unk1A0) {
                    p->unk1A0 = p->unk19C;
                    p->flags &= ~0x8000ULL;
                }
            } else {
                if (p->unk19C <= p->unk1A0) {
                    p->unk1A0 = p->unk19C;
                    p->flags &= ~0x8000ULL;
                }
            }
            changed = 1;
            p->unk158 = p->unk1A0;
        } else {
            changed = (p->flags & 0x100000000000ULL) != 0;
        }
        p->flags &= ~0x100000000000ULL;
        if (p->unk11D != 0) {
            idx = 0x16;
        } else {
            idx = 0x15;
        }
        scale = *(f32 *)(base + p->unk11E * 0x30 + 0x5E8) * *(f32 *)(base + p->unk11E * 0x30 + 0x5D4) * *(f32 *)(base + idx * 0x30 + 0x5D4);
        if (p->unk120 != 0xFF) {
            scale *= lbl_80201904 * (f32)base[p->unk120 + 0xBD4];
            f31 = lbl_80201900 * (f32)p->unk158 * scale;
        } else {
            f31 = lbl_80201900 * (f32)p->unk158 * scale;
        }
        if (scale != p->unk160) {
            p->unk160 = scale;
            changed = 1;
        }
        if ((p->unk170 | p->unk172) != 0) {
            u16 a = fn_801358EC(p);
            s16 b = fn_80135AE4(p);
            f32 cur = p->unk16C;
            f32 t2 = lbl_80201908 * (f32)(0x2000 - ((0x2000 - (b - 0x2000)) >> 1));
            f32 tgt = lbl_8020190C * ((f32)p->unk170 * (lbl_80201910 - (lbl_80201914 * ((f32)a * (f32)(0x1000 - p->unk172)))));
            if (cur < tgt) {
                f32 n = cur + lbl_80201918;
                p->unk16C = n;
                if (n > tgt) {
                    p->unk16C = tgt;
                }
            } else if (cur > tgt) {
                f32 n = cur - lbl_80201918;
                p->unk16C = n;
                if (n < tgt) {
                    p->unk16C = tgt;
                }
            }
            changed = 1;
            f31 *= lbl_80201910 - (t2 * (lbl_80201910 - p->unk16C));
        }
        if (lbl_801FFCE5 == 0) {
            if ((p->flags & 0x200000000000ULL) != 0 || (p->unk218 & 6)) {
                s32 v;
                p->flags &= ~0x200000000000ULL;
                v = p->unk174 + (((u32)fn_801357CC(p) - 0x2000) << 9);
                if (v < 0) {
                    v = 0;
                } else if (v > 0x7F0000) {
                    v = 0x7F0000;
                }
                p->unk164 = v;
                if (lbl_801FFCE4 != 0) {
                    u32 w = p->unk178 + (((u32)fn_80135814(p) << 9) & 0x01FFFE00);
                    p->unk168 = w;
                    if (w > 0x7F0000) {
                        p->unk168 = 0x7F0000;
                    }
                } else {
                    p->unk168 = 0;
                }
                changed = 1;
            } else if (lbl_801FFCE4 == 0) {
                p->unk168 = 0;
            }
        } else {
            p->unk164 = 0x400000;
            p->unk168 = 0;
        }
        if (changed != 0 || (p->unk218 & 0xF01)) {
            f32 f31b = f31 * (lbl_8020191C * (f32)fn_80135784(p));
            f32 f3 = f31b * (f32)fn_80135A0C(p, 0);
            f32 f2 = lbl_8020191C * f3;
            f32 f1 = (f32)p->unk194 * f2;
            f32 f30 = lbl_80201904 * f1;
            f32 r1 = (f32)fn_801359C4(p, f1, f2, f3);
            f32 f29 = (lbl_80201904 * (f32)p->unk195) + ((lbl_8020191C * r1) + f30);
            f32 g1 = f31b * (f32)fn_80135A9C(p, 0, 0, 0);
            f32 g30 = lbl_8020191C * g1;
            f32 g4 = (f32)fn_80135A54(p, 0);
            p->unk404 = (s16)(lbl_80201920 * f31b);
            fn_80136A48(arg0, p->unk196, p->unk164, p->unk168, f31b, f29, (lbl_8020191C * g4) + g30, g4);
        }
        if (p->unk110 != 0) {
            u32 n = p->unk110 - p->unk10E * dt;
            p->unk110 = n;
            if ((s32)n < 0) {
                p->unk110 = 0;
            }
            fn_80136490(arg0, ((p->unk110 >> 15) & 0xFFFFFF) | (p->unk10C << 24), p->unk10C);
        }
        fn_80123878(p, 1, (5 - fn_80136460()) << 8);
    }
    if (p->unkA8 != 0) {
        p->unkA8 = 0;
        p->unk218 = 0x1FFF;
    }
}
