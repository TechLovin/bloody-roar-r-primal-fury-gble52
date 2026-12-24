/* 0x801616E4-0x80161C7C. File name from an assert. */
#include "common.h"

extern void fn_801615F4(void *, int, void *);
extern void fn_801615F4(void *, int, void *);
extern void OSReport(const char *, ...);
extern void fn_801615F4(void *, int, void *);
typedef struct Node161 { struct Node161 *next; s32 id; u16 key; } Node161;
extern Node161 **lbl_801FFFC4;
extern Node161 *lbl_801FFFC0;
s32 fn_80124ED0(s32);
s32 fn_80125064(s32);
void fn_801615F4(void *, int, void *);
extern s32 lbl_801FF1A0, lbl_801FF1B4, lbl_801FF1B8, lbl_801FF3B0, lbl_801FFF60, lbl_801FFF64;
void fn_801615F4(void *a, int b, void *c);
extern M2C_UNK lbl_801FF3B4;
extern M2C_UNK lbl_801FF3BC;
extern char lbl_801A7C18[];
extern void OSReport(const char *, ...);
s32 fn_801616E4(s32 arg0) {
    s32 p = OSAllocFromHeap(lbl_801FF3B0, arg0);
    if (p == 0) {
        OSReport(lbl_801A7C18);
        fn_801615F4(&lbl_801FF3B4, 0x37, &lbl_801FF3BC);
    }
    return p;
}

void fn_80161740(s32 arg0) {
    M2C_UNK OSFreeToHeap(s32, s32);
    extern s32 lbl_801FF3B0;
    OSFreeToHeap(lbl_801FF3B0, arg0);
}

void fn_80161768(void) {
    M2C_UNK fn_80161788();
    fn_80161788();
}

extern void fn_80137164(void *);
extern void ARAlloc(s32);
extern void fn_8013429C(s32, s32, s32, s32, s32, s32);
extern void fn_801250A8(s32, s32, s32);
extern void AISetDSPSampleRate(s32);
extern s32 lbl_80201E38;
extern s32 lbl_80201E3C;
extern s32 lbl_801FC0E0[0x200];
void fn_80161788(s32 a, s32 b, s32 n0, s32 c) {
    s32 loc[2];
    Node161 *p;
    s32 i;
    s32 off;
    u8 n;
    loc[0] = lbl_80201E38;
    loc[1] = lbl_80201E3C;
    fn_80137164(loc);
    ARAlloc(c);
    fn_8013429C(a, b, n0, 8, 0, c);
    fn_801250A8(0x7F, 0, 0xFF);
    n = n0;
    p = (Node161 *)OSAllocFromHeap(lbl_801FF3B0, (n + 2) * 0xC);
    if (p == NULL) {
        OSReport(lbl_801A7C18);
        fn_801615F4(&lbl_801FF3B4, 0x37, &lbl_801FF3BC);
    }
    lbl_801FFFC4 = (Node161 **)p;
    p->next = NULL;
    i = 1;
    lbl_801FFFC0 = (Node161 *)((char *)lbl_801FFFC4 + 0xC);
    for (off = 0xC; i <= n; i++) {
        Node161 *q = (Node161 *)((char *)lbl_801FFFC4 + off);
        q->next = q + 1;
        off += 0xC;
    }
    ((Node161 *)((char *)lbl_801FFFC4 + i * 0xC))->next = NULL;
    for (i = 0; i < 0x80; i++) {
        lbl_801FC0E0[i] = 0;
    }
    AISetDSPSampleRate(0);
}

void fn_80161AA0(u16 arg0) {
    Node161 *n = *lbl_801FFFC4;
    while (n != NULL) {
        Node161 *next = n->next;
        if (n->key == arg0) {
            if ((u32)(fn_80125064(n->id) + 0x10000) == 0xffff) {
                Node161 **pp = lbl_801FFFC4;
                while (*pp != NULL) {
                    if (*pp == n) {
                        *pp = n->next;
                        n->next = lbl_801FFFC0;
                        lbl_801FFFC0 = n;
                        break;
                    }
                    pp = (Node161 **)*pp;
                }
            } else {
                fn_80124ED0(n->id);
            }
        }
        n = next;
    }
}

void fn_80161B58(void) {
    Node161 *n = *lbl_801FFFC4;
    while (n != NULL) {
        Node161 *next = n->next;
        if ((u32)(fn_80125064(n->id) + 0x10000) == 0xffff) {
            Node161 **pp = lbl_801FFFC4;
            while (*pp != NULL) {
                if (*pp == n) {
                    *pp = n->next;
                    n->next = lbl_801FFFC0;
                    lbl_801FFFC0 = n;
                    break;
                }
                pp = (Node161 **)*pp;
            }
        } else {
            fn_80124ED0(n->id);
        }
        n = next;
    }
}

void fn_80161BF8(s8 arg0, s32 arg1) {
    M2C_UNK fn_80161C20(s32);
    extern s8 lbl_801FF3C4;
    lbl_801FF3C4 = arg0;
    fn_80161C20(arg1);
}

extern u8 lbl_801FF3C4;
extern f32 lbl_801FF3C0;
extern void fn_80125108(int, int, int, int);
void fn_80161C20(int arg) {
    fn_80125108((int)(lbl_801FF3C4 * lbl_801FF3C0), arg, 0, 1);
}
