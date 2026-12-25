/* 0x80163148-0x80163294. File name from an assert. */
#include "common.h"
#include "sysdolphin/baselib/debug.h"
#include "sysdolphin/baselib/gobjobject.h"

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
extern u8 *gobjGXLinkHeads;
typedef struct N162C {
    u8 pad0[3];
    u8 b3;
    u8 pad4;
    u8 b5;
    u8 pad6[10];
    struct N162C *next;
    struct N162C *prev;
} N162C;
extern N163 **gobjPLinkHeads;
N163 *gobjFindInLink(u16 id, u8 idx) {
    extern N163 **gobjPLinkHeads;
    N163 *n = gobjPLinkHeads[idx];
    while (n != 0) {
        if (n->id == id) {
            break;
        }
        n = n->next;
    }
    return n;
}

N163 *gobjFind(u16 id) {
    extern N163 **gobjPLinkHeads;
    extern u8 HSD_GObjLibInitData;
    s32 i;
    N163 *n;
    for (i = 0; i <= (s32)HSD_GObjLibInitData; i++) {
        n = gobjPLinkHeads[(u8)i];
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
void gobjSetObj(u8 *arg0, u8 arg1, s32 arg2) {
    extern char lbl_801A7D08[];
    extern char lbl_801A7D18[];
    if (arg0[6] != 0xFF) {
        __assert(lbl_801A7D08, 0x2A, lbl_801A7D18);
    }
    arg0[6] = arg1;
    *(s32 *)(arg0 + 0x28) = arg2;
}

void gobjFreeObj(u8 *arg0) {
    extern void **gobjRemoveFuncs;
    u8 idx = arg0[6];
    if (idx != 0xFF) {
        ((void (*)(void *))gobjRemoveFuncs[idx])(*(void **)(arg0 + 0x28));
        arg0[6] = 0xFF;
        *(void **)(arg0 + 0x28) = NULL;
    }
}
