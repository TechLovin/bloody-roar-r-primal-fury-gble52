/* 0x8015B374-0x8015B534. File name from an assert. */
#include "common.h"

extern void fn_801615F4(void *, int, void *);
extern void fn_801615F4(void *, int, void *);
extern void fn_801615F4(void *, int, void *);
void fn_801615F4(void *, int, void *);
void *fn_8015B374(void *arg0, u32 arg1, s32 arg2, void ***arg3) {
    void **p;
    void **q;
    void **first;
    p = (void **)(*(char **)((char *)arg0 + 4) + arg1 * 4);
    first = (void **)*p;
    if (first == 0) {
        return 0;
    }
    if (arg3 != 0) {
        q = p;
        while (*q != 0) {
            if ((*(s32 (**)(void *, void *, s32))(*(char **)arg0 + 0x40))(arg0, ((void **)*q)[1], arg2) == 0) {
                *arg3 = q;
                return *q;
            }
            q = (void **)*q;
        }
    } else {
        q = first;
        while (q != 0) {
            if ((*(s32 (**)(void *, void *, s32))(*(char **)arg0 + 0x40))(arg0, q[1], arg2) == 0) {
                return q;
            }
            q = (void **)*q;
        }
    }
    return 0;
}

s32 fn_8015B474(void *arg0, s32 arg1, s32 *arg2) {
    extern char lbl_801A77B0[];
    extern char lbl_801FF368;
    u32 idx;
    s32 *r;
    idx = ((u32 (*)(void *))(*(void ***)arg0)[0x3C / 4])(arg0);
    if (idx >= *(u32 *)((char *)arg0 + 8)) {
        fn_801615F4(&lbl_801FF368, 0x71, lbl_801A77B0);
    }
    r = (s32 *)fn_8015B374(arg0, idx, arg1, 0);
    if (arg2 != 0) {
        *arg2 = r != 0;
    }
    if (r != 0) {
        return r[2];
    }
    return 0;
}
