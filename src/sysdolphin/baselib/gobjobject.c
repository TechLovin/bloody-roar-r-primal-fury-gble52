/* 0x80163148-0x80163294. File name from an assert. */
#include "common.h"

extern void __assert(void *, int, void *);
typedef struct N8016 {
    u8 pad0[3];
    u8 b3;
    u8 pad4;
    u8 b5;
    u8 pad6[0xA];
    struct N8016 *prev;
    struct N8016 *next;
    s32 x18;
    s32 x1C;
} N8016;
typedef struct N164 { u8 pad0[3]; u8 idx; u8 pad4; u8 prio; u8 pad6[0xE]; struct N164 *link; u32 pad18; s32 val; } N164;
typedef struct N163 { u16 id; u8 idx; u8 pad; struct N163 *next0; struct N163 *next; struct N163 *prev; } N163;
typedef struct N162 { u16 id; u8 pad; u8 idx; int a; int b; int c; struct N162 *next; struct N162 *prev; } N162;
extern u8 *lbl_801FFFE4;
typedef struct N162C {
    u8 pad0[3];
    u8 b3;
    u8 pad4;
    u8 b5;
    u8 pad6[10];
    struct N162C *next;
    struct N162C *prev;
} N162C;
extern N163 **lbl_801FFFEC;
N163 *fn_80163148(u16 id, u8 idx) {
    extern N163 **lbl_801FFFEC;
    N163 *n = lbl_801FFFEC[idx];
    while (n != 0) {
        if (n->id == id) {
            break;
        }
        n = n->next;
    }
    return n;
}

N163 *fn_8016317C(u16 id) {
    extern N163 **lbl_801FFFEC;
    extern u8 lbl_801FFFC8;
    s32 i;
    N163 *n;
    for (i = 0; i <= (s32)lbl_801FFFC8; i++) {
        n = lbl_801FFFEC[(u8)i];
        while (n) {
            if (n->id == id) {
                return n;
            }
            n = n->next;
        }
    }
    return n;
}

extern char lbl_801A7D08[];
extern char lbl_801A7D18[];
void fn_801631CC(u8 *arg0, u8 arg1, s32 arg2) {
    extern int __assert();
    extern char lbl_801A7D08[];
    extern char lbl_801A7D18[];
    if (arg0[6] != 0xFF) {
        __assert(lbl_801A7D08, 0x2A, lbl_801A7D18);
    }
    arg0[6] = arg1;
    *(s32 *)(arg0 + 0x28) = arg2;
}

void fn_80163238(u8 *arg0) {
    extern void **lbl_801FFFD0;
    u8 idx = arg0[6];
    if (idx != 0xFF) {
        ((void (*)(void *))lbl_801FFFD0[idx])(*(void **)(arg0 + 0x28));
        arg0[6] = 0xFF;
        *(void **)(arg0 + 0x28) = NULL;
    }
}
