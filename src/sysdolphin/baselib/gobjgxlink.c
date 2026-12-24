/* 0x80162874-0x801631CC. File name from an assert. */
#include "common.h"

extern void fn_801615F4(void *, int, void *);
extern void fn_801615F4(void *, int, void *);
extern void fn_801615F4(void *, int, void *);
void fn_801615F4(void *, int, void *);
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
void fn_801615F4(void *a, int b, void *c);
void fn_80162874(void *arg0, s32 arg1) {
    extern u8 *lbl_801FFFE0;
    N162 *n = arg0;
    N162 *p = (N162 *)arg1;
    u8 i = n->idx;
    n->prev = p;
    if (p != 0) {
        n->next = p->next;
        p->next = n;
    } else {
        int off = i * 4;
        n->next = *(N162 **)(lbl_801FFFE4 + off);
        *(N162 **)(lbl_801FFFE4 + off) = n;
    }
    if (n->next != 0) {
        n->next->prev = n;
        return;
    }
    *(N162 **)(lbl_801FFFE0 + n->idx * 4) = n;
}

void fn_801628D4(N164 *n, s32 val, u8 idx, u8 prio) {
    extern struct { u8 a; u8 b; } lbl_801FFFC8;
    extern N164 **lbl_801FFFE0;
    extern char lbl_801A7CA0[];
    extern char lbl_801A7CB0[];
    extern void fn_801615F4(void *, int, void *);
    extern void fn_80162874(N164 *);
    N164 *p;
    s32 pad[2];
    if (idx > lbl_801FFFC8.b) {
        fn_801615F4(lbl_801A7CA0, 0xA7, lbl_801A7CB0);
    }
    n->val = val;
    n->idx = idx;
    n->prio = prio;
    p = lbl_801FFFE0[n->idx];
    while (p != NULL && p->prio > n->prio) {
        p = p->link;
    }
    fn_80162874(n);
}

void fn_80162990(N8016 *arg0, s32 arg1, u8 arg2, u8 arg3) {
    extern void fn_80162874(void *, s32);
    extern void fn_801615F4(void *, int, void *);
    extern u8 lbl_801FFFC8;
    extern u8 *lbl_801FFFE0;
    extern char lbl_801A7CA0[];
    extern char lbl_801A7CB0[];
    N8016 *n;
    if (arg2 > (&lbl_801FFFC8)[1]) {
        fn_801615F4(lbl_801A7CA0, 0xCD, lbl_801A7CB0);
    }
    arg0->x1C = arg1;
    arg0->b3 = arg2;
    arg0->b5 = arg3;
    for (n = *(N8016 **)(lbl_801FFFE4 + arg0->b3 * 4); n != NULL && n->b5 < arg0->b5; n = n->prev) {
    }
    if (n != NULL) {
        n = n->next;
    } else {
        n = *(N8016 **)(lbl_801FFFE0 + arg0->b3 * 4);
    }
    fn_80162874(arg0, (s32)n);
}

void fn_80162A64(N8016 *arg0, s32 arg1, N8016 *arg2) {
    extern void fn_80162874(void *, s32);
    u8 t3, t5;
    t5 = arg2->b5;
    t3 = arg2->b3;
    arg0->x1C = arg1;
    arg0->b3 = t3;
    arg0->b5 = t5;
    fn_80162874(arg0, (s32)arg2);
}

void fn_80162A9C(N8016 *arg0, s32 arg1, N8016 *arg2) {
    extern void fn_80162874(void *, s32);
    u8 t3, t5;
    t5 = arg2->b5;
    t3 = arg2->b3;
    arg0->x1C = arg1;
    arg0->b3 = t3;
    arg0->b5 = t5;
    fn_80162874(arg0, (s32)arg2->next);
}

void fn_80162AD4(N8016 *arg0, s32 arg1, u8 arg2) {
    extern void fn_80162874(void *, s32);
    extern u8 lbl_801FFFC8;
    extern u8 *lbl_801FFFE0;
    N8016 *n;
    u8 lvl = (&lbl_801FFFC8)[1];
    arg0->x1C = arg1;
    arg0->b3 = lvl + 1;
    arg0->b5 = arg2;
    for (n = *(N8016 **)(lbl_801FFFE0 + arg0->b3 * 4); n != NULL && n->b5 > arg0->b5; n = n->next) {
    }
    fn_80162874(arg0, (s32)n);
}

void fn_80162B3C(N8016 *arg0, s32 arg1, u8 arg2) {
    extern void fn_80162874(void *, s32);
    extern u8 lbl_801FFFC8;
    extern u8 *lbl_801FFFE0;
    N8016 *n;
    s32 off;
    u8 lvl = (&lbl_801FFFC8)[1];
    arg0->x1C = arg1;
    arg0->b3 = lvl + 1;
    arg0->b5 = arg2;
    off = arg0->b3 * 4;
    for (n = *(N8016 **)(lbl_801FFFE4 + off); n != NULL && n->b5 < arg0->b5; n = n->prev) {
    }
    if (n != NULL) {
        n = n->next;
    } else {
        n = *(N8016 **)(lbl_801FFFE0 + off);
    }
    fn_80162874(arg0, (s32)n);
}

void fn_80162BBC(N8016 *arg0, s32 arg1, N8016 *arg2) {
    extern void fn_80162874(void *, s32);
    extern u8 lbl_801FFFC8;
    u8 lvl = (&lbl_801FFFC8)[1];
    u8 t5 = arg2->b5;
    arg0->x1C = arg1;
    arg0->b3 = lvl + 1;
    arg0->b5 = t5;
    fn_80162874(arg0, (s32)arg2);
}

void fn_80162BFC(N8016 *arg0, s32 arg1, N8016 *arg2) {
    extern void fn_80162874(void *, s32);
    extern u8 lbl_801FFFC8;
    u8 lvl = (&lbl_801FFFC8)[1];
    u8 t5 = arg2->b5;
    arg0->x1C = arg1;
    arg0->b3 = lvl + 1;
    arg0->b5 = t5;
    fn_80162874(arg0, (s32)arg2->next);
}

void fn_80162C3C(void *p, u8 unused) {
    N162C *n = p;
    extern u8 *lbl_801FFFE0;
    extern char lbl_801A7CA0[];
    extern char lbl_801A7CDC[];
    if (n->b3 == 0xFF) {
        fn_801615F4(lbl_801A7CA0, 0x19F, lbl_801A7CDC);
    }
    if (n->prev != NULL) {
        n->prev->next = n->next;
    } else {
        *(N162C **)(lbl_801FFFE4 + n->b3 * 4) = n->next;
    }
    if (n->next != NULL) {
        n->next->prev = n->prev;
    } else {
        *(N162C **)(lbl_801FFFE0 + n->b3 * 4) = n->prev;
    }
    n->b3 = 0xFF;
    n->b5 = 0;
    n->prev = NULL;
    n->next = NULL;
}

void fn_80162CF8(N164 *n, u8 idx, u8 prio) {
    extern struct { u8 a; u8 b; } lbl_801FFFC8;
    extern N164 **lbl_801FFFE0;
    extern char lbl_801A7CA0[];
    extern char lbl_801A7CB0[];
    extern void fn_801615F4(void *, int, void *);
    extern void fn_80162874(N164 *);
    extern void fn_80162C3C();
    N164 *p;
    s32 pad[2];
    if (idx > lbl_801FFFC8.b) {
        fn_801615F4(lbl_801A7CA0, 0x1F7, lbl_801A7CB0);
    }
    fn_80162C3C(n);
    n->idx = idx;
    n->prio = prio;
    p = lbl_801FFFE0[n->idx];
    while (p != NULL && p->prio > n->prio) {
        p = p->link;
    }
    fn_80162874(n);
}

void fn_80162DAC(N8016 *arg0, u8 arg1, u8 arg2) {
    extern void fn_80162874(void *, s32);
    extern void fn_80162C3C(void *);
    extern void fn_801615F4(void *, int, void *);
    extern u8 lbl_801FFFC8;
    extern u8 *lbl_801FFFE0;
    extern char lbl_801A7CA0[];
    extern char lbl_801A7CB0[];
    N8016 *n;
    s32 pad[2];
    if (arg1 > (&lbl_801FFFC8)[1]) {
        fn_801615F4(lbl_801A7CA0, 0x217, lbl_801A7CB0);
    }
    fn_80162C3C(arg0);
    arg0->b3 = arg1;
    arg0->b5 = arg2;
    n = *(N8016 **)(lbl_801FFFE4 + arg0->b3 * 4);
    while (n != NULL && n->b5 < arg0->b5) {
        n = n->prev;
    }
    if (n != NULL) {
        n = n->next;
    } else {
        n = *(N8016 **)(lbl_801FFFE0 + arg0->b3 * 4);
    }
    fn_80162874(arg0, (s32)n);
}

void fn_80162E78(u8 *arg0, u8 *arg1) {
    extern int fn_80162C3C();
    extern int fn_80162874();
    u8 b;
    u8 a;
    u8 pad[16];
    a = arg1[5];
    b = arg1[3];
    fn_80162C3C(arg0, arg1);
    arg0[3] = b;
    arg0[5] = a;
    fn_80162874(arg0, arg1);
}

void fn_80162EDC(N8016 *arg0, N8016 *arg1) {
    extern void fn_80162874(void *, s32);
    extern void fn_80162C3C(void *);
    u8 b, a;
    s32 pad[4];
    a = arg1->b5;
    b = arg1->b3;
    fn_80162C3C(arg0);
    arg0->b3 = b;
    arg0->b5 = a;
    fn_80162874(arg0, (s32)arg1->next);
}

void fn_80162F40(N8016 *arg0, u8 arg1) {
    extern void fn_80162874(void *, s32);
    extern void fn_80162C3C(void *, u8);
    extern u8 lbl_801FFFC8;
    extern u8 *lbl_801FFFE0;
    N8016 *n;
    s32 pad[2];
    u8 b = (&lbl_801FFFC8)[1] + 1;
    fn_80162C3C(arg0, arg1);
    arg0->b3 = b;
    arg0->b5 = arg1;
    for (n = *(N8016 **)(lbl_801FFFE0 + arg0->b3 * 4); n != NULL && n->b5 > arg0->b5; n = n->next) {
    }
    fn_80162874(arg0, (s32)n);
}

void fn_80162FCC(N8016 *arg0, u8 arg1) {
    extern void fn_80162874(void *, s32);
    extern int fn_80162C3C();
    extern u8 lbl_801FFFC8;
    extern N8016 **lbl_801FFFE0;
    N8016 *n;
    u8 b;
    u8 pad[8];
    b = (&lbl_801FFFC8)[1] + 1;
    fn_80162C3C(arg0);
    arg0->b3 = b;
    arg0->b5 = arg1;
    n = ((N8016 **)lbl_801FFFE4)[arg0->b3];
    while (n != NULL && n->b5 < arg0->b5) {
        n = n->prev;
    }
    if (n != NULL) {
        n = n->next;
    } else {
        n = lbl_801FFFE0[arg0->b3];
    }
    fn_80162874(arg0, (s32)n);
}

void fn_80163070(u8 *arg0, u8 *arg1) {
    extern M2C_UNK lbl_801FFFC8;
    extern int fn_80162C3C();
    extern int fn_80162874();
    s8 b;
    u8 a;
    u8 pad[16];
    a = arg1[5];
    b = M2C_FIELD(&lbl_801FFFC8, u8 *, 1) + 1;
    fn_80162C3C(arg0, M2C_FIELD(&lbl_801FFFC8, u8 *, 1));
    arg0[3] = b;
    arg0[5] = a;
    fn_80162874(arg0, arg1);
}

void fn_801630DC(u8 *arg0, u8 *arg1) {
    extern M2C_UNK lbl_801FFFC8;
    extern int fn_80162C3C();
    extern int fn_80162874();
    s8 b;
    u8 a;
    u8 pad[16];
    a = arg1[5];
    b = M2C_FIELD(&lbl_801FFFC8, u8 *, 1) + 1;
    fn_80162C3C(arg0, M2C_FIELD(&lbl_801FFFC8, u8 *, 1));
    arg0[3] = b;
    arg0[5] = a;
    fn_80162874(arg0, *(s32 *)(arg1 + 0x14));
}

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

void fn_8016317C(u16 id) {
    extern N163 **lbl_801FFFEC;
    extern u8 lbl_801FFFC8;
    s32 i;
    N163 *n;
    for (i = 0; i <= (s32)lbl_801FFFC8; i++) {
        n = lbl_801FFFEC[(u8)i];
        while (n) {
            if (n->id == (unsigned)id) {
                return;
            }
            n = n->next;
        }
    }
}
