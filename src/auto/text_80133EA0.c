// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"
typedef struct SndNode SndNode;
typedef struct SndInfo {
    u8 pad[0x1c];
    u8 id;
} SndInfo;
struct SndNode {
    SndNode *next;
    SndNode *prev;
    SndInfo *info;
    u8 pad0c[4];
    u32 flags;
    u8 pad14[0x28];
    s32 handle;
    u8 pad40[4];
    u16 unk44;
    u8 unk46;
    u8 pad47[5];
    f32 timer;
};

extern u8 lbl_801FFDD0;
extern SndNode *lbl_801FFDD4;
extern s8 lbl_801FFDEA;
extern s8 lbl_801FFDEB;
extern s8 lbl_801FFDEC;
extern f32 lbl_802019E0;
extern f32 lbl_80201A04;
extern f32 lbl_80201A24;
s32 fn_80123EB0(u16, s32, s32, u8, s32);
void fn_80124308(s32);
s32 fn_80125064(s32);
void fn_80132CD4(void);
void fn_801330B0(void);
void fn_8013328C(SndNode *, f32 *, f32 *, f32 *, f32 *, f32 *);
void fn_80133A88(SndNode *, f32);
void fn_80133CB4(void);
static inline void SndNode_Remove(SndNode *n) {
    if (n->next != NULL) {
        n->next->prev = n->prev;
    }
    if (n->prev != NULL) {
        n->prev->next = n->next;
    } else {
        lbl_801FFDD4 = n->next;
    }
    n->flags = (u16)n->flags;
    if ((u32)(n->handle + 0x10000) != 0xFFFF) {
        fn_80124308(n->handle);
    }
}
void fn_80133748(SndNode *, f32, f32, f32, f32, f32);
u32 fn_80133B88(SndNode *, f32, f32, f32, f32, f32);
void fn_80133EA0(void) {
    f32 sp18, sp14, sp10, spC, sp8;
    SndNode *n;
    SndNode *next;
    f32 limit, step, zero;
    s32 h;
    if (lbl_801FFDD0 != 0) {
        lbl_801FFDD0 -= 1;
        return;
    }
    n = lbl_801FFDD4;
    lbl_801FFDD0 = 3;
    lbl_801FFDEA = 0;
    lbl_801FFDEB = 0;
    lbl_801FFDEC = 0;
    zero = lbl_802019E0;
    step = lbl_80201A24;
    limit = lbl_80201A04;
    while (n != NULL) {
        next = n->next;
        if (n->flags & 0x40000) {
            SndNode_Remove(n);
        } else {
            if (n->flags & 0x20001) {
                fn_8013328C(n, &sp18, &sp8, &sp14, &sp10, &spC);
            }
            if (!(n->flags & 0x80000)) {
                if (n->flags & 0x20000) {
                    if (zero == sp18 && (n->flags & 4)) {
                        n->flags |= 0x80000;
                        n->flags &= ~0x20000;
                        goto after;
                    }
                    if (zero == sp18 && (n->flags & 0x40)) {
                        SndNode_Remove(n);
                    } else if (n->flags & 1) {
                        if (fn_80133B88(n, sp18, sp14, sp10, spC, sp8) != 0) {
                            goto cont;
                        }
                        goto after;
                    } else {
                        SndInfo *info = n->info;
                        if (info == NULL || info->id != 0xFF) {
                            u8 id;
                            if (info != NULL) {
                                id = info->id;
                            } else {
                                id = n->unk46;
                            }
                            h = fn_80123EB0(n->unk44, 0x7F, 0x40, id, (n->flags & 0x10) != 0);
                            n->handle = h;
                            if ((u32)(h + 0x10000) != 0xFFFF) {
                                goto after;
                            }
                        }
                        if (!(n->flags & 2)) {
                            n->flags |= 0x40000;
                            n->flags &= ~0x20000;
                            goto after;
                        }
                    }
                } else {
                    h = fn_80125064(n->handle);
                    n->handle = h;
                    if ((u32)(h + 0x10000) == 0xFFFF) {
                        if (n->flags & 2) {
                            n->flags |= 0x20000;
                        } else {
                            n->flags |= 0x40000;
                        }
                    }
                after:
                    if ((u32)(n->handle + 0x10000) != 0xFFFF) {
                        if (n->flags & 1) {
                            fn_80133A88(n, sp18);
                        }
                        if (zero == sp18 && (n->flags & 4)) {
                            fn_80124308(n->handle);
                            n->handle = -1;
                            if (n->flags & 2) {
                                n->flags |= 0x80000;
                            } else {
                                n->flags |= 0x40000;
                            }
                        } else {
                            fn_80133748(n, sp18, sp14, sp10, spC, sp8);
                        }
                    }
                    if (n->flags & 0x100000) {
                        n->timer += step;
                        if (n->timer >= limit) {
                            n->flags &= ~0x100000;
                        }
                    }
                }
            } else {
                SndInfo *info = n->info;
                if ((info == NULL || (info != NULL && info->id != 0xFF)) && zero != sp18) {
                    n->flags &= ~0x80000;
                    n->flags |= 0x20000;
                }
            }
        }
    cont:
        n = next;
    }
    fn_80133CB4();
    fn_80132CD4();
    fn_801330B0();
}
