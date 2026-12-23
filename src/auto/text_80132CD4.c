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

void fn_80132CD4(void) {
    NodeA *a;
    f32 max;
    NodeB *best;
    NodeB *b;
    NodeC *d;
    u32 count;
    u8 found;
    f32 sum;
    f64 thr;
    NodeB *c;
    f32 k;

    fn_80132C10();
    count = 0;
    for (a = lbl_801FFDD8; a != 0; a = a->next) count++;
    if (count == 0) return;
    for (b = lbl_801FFDDC, k = lbl_802019F4, thr = lbl_802019F8; b != 0; b = b->next) {
        if (b->id == 0xFF) {
            sum = lbl_802019E0;
            for (a = lbl_801FFDD8; a != 0; a = a->next) {
                f32 dx = b->x - a->x;
                f32 dy = b->y - a->y;
                f32 dz = b->z - a->z;
                f32 e = dx * dx;
                f32 g = dz * dz;
                register f32 h = dy * dy;
                sum += g + (e + h);
            }
            sum = sum / (f32)count;
            found = 0;
            for (a = lbl_801FFDD8; a != 0; a = a->next) {
                if ((u32)a->owner == (u32)b) {
                    found = 1;
                    break;
                }
            }
            {
                u32 mask = ~(-1 << lbl_801FFDE9);
                if (mask != (mask & lbl_801FFDE4)) {
                    u32 i;
                    for (i = 0; i < lbl_801FFDE9; i++) {
                        if (!(lbl_801FFDE4 & (1 << i))) break;
                    }
                    lbl_801FFDE4 |= 1 << i;
                    b->id = i + lbl_801FFDE8;
                    goto setup;
                }
            }
            max = lbl_802019F0;
            for (c = lbl_801FFDDC; c != 0; c = c->next) {
                if (c->id != 0xFF && max < c->avg) {
                    max = c->avg;
                    best = c;
                }
            }
            if (found || max > sum) {
                for (d = lbl_801FFDD4; d != 0; d = d->next) {
                    if ((u32)d->owner == (u32)best) {
                        fn_80124308(d->handle);
                        d->flags |= 0x80000;
                        d->handle = -1;
                    }
                }
                if (best->cbB != 0) best->cbB(best->id);
                fn_80125430(best->id);
                b->id = best->id;
                best->id = 0xFF;
                best->flags = 0;
setup:
                b->avg = sum;
                b->vol = found ? 0x7F0000 : 0;
                if (k * (f32)b->vol >= thr) fn_80125384(b->id, 1, 0);
                else fn_80125384(b->id, 0, 0);
                if (b->cbA != 0) b->cbA(b->id, b->arg);
            }
        } else {
            if (b->flags & 0x80000000) {
                b->vol += 0x40000;
                if (b->vol >= 0x7F0000) {
                    b->vol = 0x7F0000;
                    b->flags &= 0x7FFFFFFF;
                }
                if (k * (f32)b->vol >= thr) fn_80125384(b->id, 1, 0);
                else fn_80125384(b->id, 0, 0);
            }
            if (b->flags & 0x40000000) {
                b->vol -= 0x40000;
                if ((s32)b->vol >= 0) {
                    b->vol = 0;
                    b->flags &= 0xBFFFFFFF;
                }
                if (k * (f32)b->vol >= thr) fn_80125384(b->id, 1, 0);
                else fn_80125384(b->id, 0, 0);
            }
        }
    }
}
