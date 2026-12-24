/* 0x80157890-0x80157B58. File name from an assert. */
#include "common.h"

extern void fn_801615F4(void *, int, void *);
extern void fn_801615F4(void *, int, void *);
extern void fn_801615F4(void *, int, void *);
void *fn_80154220(void *);
extern int fn_80157A50(int *arg0, int *arg1);
void fn_801615F4(void *, int, void *);
typedef struct ListNode80164 {
    struct ListNode80164 *next;
    u32 *data;
} ListNode80164;
extern ListNode80164 *fn_801579CC(ListNode80164 *, void *);
void fn_801543A0(void *, int, int);
void fn_80154378(void *, s32);
void *fn_80154220(void *a0);
void fn_80154378(void *a0, s32 a1);
void fn_801543A0(void *arg0, int arg1, int arg2);
void fn_80157890(void) {
    extern char lbl_801FB590[];
    extern char lbl_801FB5BC[];
    void fn_801543A0(void *, int, int);
    fn_801543A0(lbl_801FB590, 8, 4);
    fn_801543A0(lbl_801FB5BC, 0xC, 4);
}

void *fn_801578D4(void) {
    extern char lbl_801FB590[];
    return lbl_801FB590;
}

void *fn_801578E0(void) {
    extern char lbl_801FB5BC[];
    return lbl_801FB5BC;
}

void *fn_801578EC(void) {
    extern char lbl_801FB590[];
    extern char lbl_801FF2E8;
    extern char lbl_801FF2F0;
    void *p = (void *)fn_80154220(lbl_801FB590);
    if (p == 0) {
        fn_801615F4(&lbl_801FF2E8, 0x4C, &lbl_801FF2F0);
    }
    memset(p, 0, 8);
    return p;
}

int fn_80157948(void *arg0, int arg1) {
    extern char lbl_801FB590[];
    extern char lbl_801FF2E8;
    extern char lbl_801FF2F0;
    s32 pad[2];
    int *p = (int *)fn_80154220(lbl_801FB590);
    if (p == 0) {
        fn_801615F4(&lbl_801FF2E8, 0x4C, &lbl_801FF2F0);
    }
    memset(p, 0, 8);
    p[1] = arg1;
    return fn_80157A50(p ? arg0 : arg0, p);
}

s32 *fn_80157AC0(s32 arg0, s32 *arg1);

ListNode80164 *fn_801579CC(ListNode80164 *arg0, void *arg1) {
    extern char lbl_801FB590[];
    extern char lbl_801FF2E8;
    extern char lbl_801FF2F0;
    s32 pad[2];
    s32 *p = (s32 *)fn_80154220(lbl_801FB590);
    s32 *q;
    if (p == 0) {
        fn_801615F4(&lbl_801FF2E8, 0x4C, &lbl_801FF2F0);
    }
    memset(p, 0, 8);
    p[1] = (s32)arg1;
    q = p;
    return (ListNode80164 *)fn_80157AC0((s32)arg0, q);
}

int fn_80157A50(int *arg0, int *arg1) {
    extern char lbl_801FF2E8;
    extern char lbl_801FF2F8;
    if (arg1 == 0) {
        fn_801615F4(&lbl_801FF2E8, 0xB3, &lbl_801FF2F8);
    }
    if (arg0 != 0) {
        *arg1 = *arg0;
        *arg0 = (int)arg1;
        return (int)arg0;
    }
    *arg1 = 0;
    return (int)arg1;
}

s32 *fn_80157AC0(s32 arg0, s32 *arg1) {
    extern M2C_UNK lbl_801FF2E8;
    extern M2C_UNK lbl_801FF300;
    if (arg1 == NULL) {
        fn_801615F4(&lbl_801FF2E8, 0xCA, &lbl_801FF300);
    }
    *arg1 = arg0;
    return arg1;
}

s32 fn_80157B10(s32 *arg0) {
    extern char lbl_801FB590[];
    void fn_80154378(void *, s32);
    s32 v;
    if (arg0 != NULL) {
        v = *arg0;
        fn_80154378(lbl_801FB590, (s32)arg0);
        return v;
    }
    return 0;
}
