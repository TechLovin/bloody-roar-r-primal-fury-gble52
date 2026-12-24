/* 0x800415EC-0x80041CD8. Original file name unknown; boundaries from constant pools. */
#include "common.h"

extern s32 fn_80008924(const char *, ...);
extern u8 lbl_801A8D78[];
s32 fn_80008924(const char *fmt, ...);
s32 fn_8003625C(void *arg0);
extern void fn_800415EC(void *, int);
void fn_800415EC(void *arg0, int arg1) {
    extern s32 fn_8003625C();
    u8 *p = arg0;
    s16 *s = (s16 *)(p + 0x37c);
    u32 *e = *(u32 **)(p + 0x4fc);
    int i;
    u16 inp;
    s16 *n;
#define HITA() do { \
        if (*(u32 *)(p + 0x7d8) & 0x8000) goto next; \
        if (*(s16 *)(p + 0x7e4) < i) goto next; \
        *(u32 *)(p + 0x7d8) = fl; \
        *(s16 *)(p + 0x7dc) = ((s16 *)e)[2]; \
        *(s16 *)(p + 0x7de) = ((s16 *)e)[3]; \
        *(f32 *)(p + 0x7e0) = 0.1 * *(f32 *)(e + 3); \
        *(s16 *)(p + 0x7e4) = i; \
    } while (0)
#define HITB() do { \
        if (*(s16 *)(p + 0x7ec) >= ((s16 *)e)[2]) goto next; \
        *(u32 *)(p + 0x7e8) = fl; \
        *(s16 *)(p + 0x7ec) = ((s16 *)e)[2]; \
        *(s16 *)(p + 0x7ee) = ((s16 *)e)[3]; \
        *(f32 *)(p + 0x7f0) = 0.1 * -*(f32 *)(e + 3); \
        if (*(u32 *)(p + 0x11c) & 0x20) { \
            *(f32 *)(p + 0x7f0) = *(f32 *)(p + 0x7f0) * 0.5f; \
        } else if (*(u32 *)(p + 0x11c) & 0x40) { \
            *(f32 *)(p + 0x7f0) = 7.0f * *(f32 *)(p + 0x7f0) * 0.125f; \
        } \
    } while (0)
    if (e == NULL || *(u32 *)(p + 0x38) == 0 || (*(u32 *)(p + 0x120) & 0x8000)) {
        return;
    }
    for (i = 0; i < 0x30; i++, s += 4, e += 5) {
        u32 fl = e[0];
        if (fl == 0) {
            return;
        }
        if ((fl & 0x100000) && *(s32 *)(lbl_801A8D78 + 0x1364) == 0) {
            continue;
        }
        while (1) {
            s32 idx = s[0] - 1;
            s32 off;
            u8 *base;
            if (idx < 0) {
                idx = 0;
            }
            base = *(u8 **)(p + 0x30) + 8;
            off = e[4] + idx * 10;
            if (off == 0) {
                n = NULL;
            } else {
                n = (s16 *)(*(u32 *)(*(u8 **)(base + 0x10) + 0x5c) + off);
            }
            switch (n[2]) {
            case 0: inp = *(u16 *)(p + 0x36e); break;
            case 1: inp = *(u16 *)(p + 0x370); break;
            case 2: inp = *(u16 *)(p + 0x376); break;
            case 3: inp = *(u16 *)(p + 0x37a); break;
            case 4: inp = *(u16 *)(p + 0x378); break;
            case 5: inp = (*(u16 *)(p + 0x370) & 0x270) | (*(u16 *)(p + 0x36e) & 0xf); break;
            case 6:
                inp = (*(u16 *)(p + 0x370) & 0x270) | (*(u16 *)(p + 0x36e) & 0xf);
                if (!(inp & 0x40)) goto fail;
                break;
            case 7: inp = (*(u16 *)(p + 0x376) & 0x270) | (*(u16 *)(p + 0x36e) & 0xf); break;
            case 8: inp = (*(u16 *)(p + 0x36e) & 0x4f) | (*(u16 *)(p + 0x370) & 0x230); break;
            case 9:
                s[0] = 0;
                if (fl & 0x80000) {
                    if (!(*(u32 *)(p + 0x20) & 0xf0)) goto next;
                } else if ((fl & 0x40) && !(*(u32 *)(p + 0x20) & 0xf0) && (fl & 0x80)) {
                    goto next;
                }
                if (fn_8003625C(p, 0) == 0) goto next;
                fl = e[0];
                if (fl & 0x80) {
                    if ((fl & 0x3000) != 0x3000) {
                        if (fl & 0x1000) {
                            u8 *q = *(u8 **)(p + 0x38);
                            if (*(u32 *)(q + 0x124) & 0x400000) goto next;
                            if (fl & 0x200000) {
                                if ((fl & 0x200) && !(*(u32 *)(q + 0x120) & 1)) goto next;
                                if ((fl & 0x400) && !(*(u32 *)(q + 0x120) & 0x30)) goto next;
                            }
                        }
                        if (fl & 0x2000) {
                            u8 *q = *(u8 **)(p + 0x38);
                            if (!(*(u32 *)(q + 0x124) & 0x400000)) goto next;
                            if (fl & 0x200000) {
                                if ((fl & 0x200) && !(*(u32 *)(q + 0x120) & 1)) goto next;
                                if ((fl & 0x400) && !(*(u32 *)(q + 0x120) & 0x30)) goto next;
                            }
                        }
                    }
                    if (*(u32 *)(p + 0x120) & 0x800) goto next;
                    HITA();
                } else if (fl & 0x100) {
                    if (!(*(u32 *)(p + 0x120) & 0x800)) goto next;
                    HITA();
                } else if (fl & 0x10000) {
                    u32 r4 = *(u32 *)(p + 0x120);
                    if (!(r4 & 0x1000)) goto next;
                    if (fl & 0x20000) {
                        if (r4 & 0x2800) goto next;
                        HITB();
                    } else if (fl & 0x40000) {
                        if (!(r4 & 0x4000)) goto next;
                        if (r4 & 0x80000010) goto next;
                        HITB();
                    } else {
                        if (!(r4 & 0x800)) goto next;
                        HITB();
                    }
                } else {
                    if (*(s16 *)(p + 0x504) >= ((s16 *)e)[2]) goto next;
                    *(u32 *)(p + 0x500) = fl;
                    *(s16 *)(p + 0x504) = ((s16 *)e)[2];
                    *(s16 *)(p + 0x506) = ((s16 *)e)[3];
                }
                goto next;
            default: break;
            }
            if (!(*(u32 *)(p + 0x20) & 0xf0) && fn_8003625C(p, 0) == 0) {
                inp &= ~0x40;
            }
            if (n[4] != (inp & n[3])) goto fail;
            if (s[0] == 0) {
                s[0] = 1;
                s[3] = 0;
                s[2] = 0;
                s[1] = 0;
            }
            s[1]++;
            if (s[1] < n[0]) {
                s[3]++;
                if (s[3] >= (s16)e[2]) s[0] = 0;
                break;
            }
            s[0]++;
            s[1] = 0;
            s[2] = 0;
            continue;
        fail:
            if (s[0] != 0) {
                s[2]++;
                if (s[2] >= n[1]) s[0] = 0;
                s[3]++;
                if (s[3] >= (s16)e[2]) s[0] = 0;
            }
            break;
        }
    next:;
    }
}

extern char lbl_8017F380[], lbl_8017F398[], lbl_8017F3B0[];
void fn_80041C20(char *arg0) {
    fn_80008924(lbl_8017F380, *(s32 *)(arg0 + 0x500), *(s16 *)(arg0 + 0x504), *(s16 *)(arg0 + 0x506));
}

void fn_80041C5C(char *arg0) {
    fn_80008924(lbl_8017F398, *(s32 *)(arg0 + 0x7E8), *(s16 *)(arg0 + 0x7EC), *(s16 *)(arg0 + 0x7EE));
}

void fn_80041C98(char *arg0) {
    fn_80008924(lbl_8017F3B0, *(s32 *)(arg0 + 0x7D8), *(s16 *)(arg0 + 0x7DC), *(s16 *)(arg0 + 0x7DE), *(s32 *)(arg0 + 0x2B0));
}
