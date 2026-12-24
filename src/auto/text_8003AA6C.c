/* 0x8003AA6C-0x8003B800. Original file name unknown; boundaries from constant pools. */
#include "common.h"

void fn_800415A8(void *);
void fn_800415C4(void *);
void fn_80022688(s16 *);
void fn_80041500(u8 *);
typedef struct { u8 pad[0x88]; u16 buf[16]; s16 head; s16 tail; s16 idle; } InputHist;
extern u16 fn_8003A930(void *, s32);
typedef struct GSt { s32 pad0[4]; s32 f10; u8 pad14[0x40]; s32 f54; } GSt;
extern GSt lbl_801AAFF8;
extern s32 fn_80008924(const char *, ...);
extern s16 lbl_801AA12C[];
extern s16 lbl_801AA188[];
s32 fn_80008924(const char *fmt, ...);
void fn_800225B0(s16 *p);
extern u8 lbl_801AA6A0[];
void fn_800225B0(s16 *p);
extern u8 lbl_801AA6A0[];
extern s16 lbl_801AA12C[];
extern s16 lbl_801AA188[];
void fn_80022688(s16 *base);
extern void fn_8003B510();
extern void fn_8003B7E0(u8 *, s32);
u16 fn_8003A930(void *p, s32 arg1);
void fn_8003AA6C(u8 *arg0) {
    extern void fn_80022688(void *);
    extern void fn_800225B0(void *);
    extern void fn_80041468(void *);
    extern void fn_80041500(void *);
    extern void fn_800415A8(void *);
    extern void fn_800415C4(void *);
    s32 pad[4];
    *(s16 *)(arg0 + 0x36C) = 0;
    *(s16 *)(arg0 + 0x36E) = 0;
    *(s16 *)(arg0 + 0x370) = 0;
    *(s16 *)(arg0 + 0x372) = 0;
    *(s16 *)(arg0 + 0x374) = 0;
    *(s16 *)(arg0 + 0x376) = 0;
    *(s16 *)(arg0 + 0x378) = 0;
    *(s16 *)(arg0 + 0x37A) = 0;
    *(s32 *)(arg0 + 0x2BC) = 0; *(s32 *)(arg0 + 0x2FC) = 100;
    *(s32 *)(arg0 + 0x2C0) = 0; *(s32 *)(arg0 + 0x300) = 100;
    *(s32 *)(arg0 + 0x2C4) = 0; *(s32 *)(arg0 + 0x304) = 100;
    *(s32 *)(arg0 + 0x2C8) = 0; *(s32 *)(arg0 + 0x308) = 100;
    *(s32 *)(arg0 + 0x2CC) = 0; *(s32 *)(arg0 + 0x30C) = 100;
    *(s32 *)(arg0 + 0x2D0) = 0; *(s32 *)(arg0 + 0x310) = 100;
    *(s32 *)(arg0 + 0x2D4) = 0; *(s32 *)(arg0 + 0x314) = 100;
    *(s32 *)(arg0 + 0x2D8) = 0; *(s32 *)(arg0 + 0x318) = 100;
    *(s32 *)(arg0 + 0x2DC) = 0; *(s32 *)(arg0 + 0x31C) = 100;
    *(s32 *)(arg0 + 0x2E0) = 0; *(s32 *)(arg0 + 0x320) = 100;
    *(s32 *)(arg0 + 0x2E4) = 0; *(s32 *)(arg0 + 0x324) = 100;
    *(s32 *)(arg0 + 0x2E8) = 0; *(s32 *)(arg0 + 0x328) = 100;
    *(s32 *)(arg0 + 0x2EC) = 0; *(s32 *)(arg0 + 0x32C) = 100;
    *(s32 *)(arg0 + 0x2F0) = 0; *(s32 *)(arg0 + 0x330) = 100;
    *(s32 *)(arg0 + 0x2F4) = 0; *(s32 *)(arg0 + 0x334) = 100;
    *(s32 *)(arg0 + 0x2F8) = 0; *(s32 *)(arg0 + 0x338) = 100;
    *(s32 *)(arg0 + 0x33C) = 0;
    *(s32 *)(arg0 + 0x340) = 0;
    *(s16 *)(arg0 + 0x364) = 0;
    *(s16 *)(arg0 + 0x366) = 0;
    *(s16 *)(arg0 + 0x368) = 0;
    *(s16 *)(arg0 + 0x344) = 0;
    *(s16 *)(arg0 + 0x346) = 0;
    *(s16 *)(arg0 + 0x348) = 0;
    *(s16 *)(arg0 + 0x34A) = 0;
    *(s16 *)(arg0 + 0x34C) = 0;
    *(s16 *)(arg0 + 0x34E) = 0;
    *(s16 *)(arg0 + 0x350) = 0;
    *(s16 *)(arg0 + 0x352) = 0;
    *(s16 *)(arg0 + 0x354) = 0;
    *(s16 *)(arg0 + 0x356) = 0;
    *(s16 *)(arg0 + 0x358) = 0;
    *(s16 *)(arg0 + 0x35A) = 0;
    *(s16 *)(arg0 + 0x35C) = 0;
    *(s16 *)(arg0 + 0x35E) = 0;
    *(s16 *)(arg0 + 0x360) = 0;
    *(s16 *)(arg0 + 0x362) = 0;
    fn_80022688(arg0);
    fn_800225B0(arg0 + 0x508);
    fn_80041500(arg0);
    fn_80041468(arg0 + 0x37C);
    fn_800415A8(arg0);
    fn_800415C4(arg0);
}

s32 fn_8003ABBC(void *arg0, s32 arg1) {
    char *p = arg0;
    char *q = p + 0x2BC;
    s32 r = 0;
    u16 t;
    if (*(u32 *)(p + 0x120) & 0x800) {
        t = *(u16 *)(p + 0x36E);
        if (((t & 0xF) == 0 || (t & 0xC)) && (*(u16 *)(p + 0x376) & 0x200)) {
            r = 1;
            if (*(u32 *)(q + 0x84) >= (u32)lbl_801AA188[0x30]) {
                r = 2;
            }
        }
    }
    t = *(u16 *)(p + 0x36E);
    if (((t & 0xF) == 0 || (t & 8)) && (*(u16 *)(p + 0x376) & 0x200)) {
        r = 1;
        if (*(u32 *)(q + 0x84) >= (u32)lbl_801AA188[0x30]) {
            r = 2;
        }
    }
    return r;
}

extern char lbl_8017ED18[];
void fn_8003B510(void *, s32);
void fn_8003AC58(void *arg0) {
    char *p = arg0;
    char *q = p + 0x2BC;
    s32 flags = *(s32 *)(p + 0x120);
    if (!(flags & 0x400000)) {
        *(s32 *)(q + 0x84) = 0;
    }
}

void fn_8003AC74(void *arg0, int arg1) {
    u8 *base = (u8 *)arg0;
    u32 *temp_r31 = (u32 *)(base + 0x2BC);
    u16 r30 = 0;
    u16 r29 = 0;
    u16 r28 = 0;
    int i;
    if (*(u32 *)arg0 & 0x10) {
        *(u16 *)(base + 0x370) = 0;
        *(u16 *)(base + 0x374) = 0;
        *(u16 *)(base + 0x372) = 0;
        *(u16 *)(base + 0x36E) = 0;
        *(u16 *)(base + 0x36C) = 0;
        *(u16 *)(base + 0x378) = 0;
        *(u16 *)(base + 0x376) = 0;
        *(u16 *)(base + 0x37A) = 0;
        return;
    }
    for (i = 0; i < 16; i++) {
        u32 *p = &temp_r31[i];
        int m = 1 << i;
        if (*(u16 *)(base + 0x370) & m) {
            if (p[0x10] <= temp_r31[0x20] && p[0x10] < 12) {
                r30 |= m;
            }
            p[0x10] = 0;
            p[0] = 0;
        } else {
            if (*(u16 *)(base + 0x36E) & m) {
                p[0] = p[0] + 1;
                if (p[0] <= 0x10 && (*(u16 *)(base + 0x378) & m)) {
                    r30 |= m;
                }
            } else {
                p[0] = 0;
            }
            p[0x10] = p[0x10] + 1;
        }
        if (p[0x10] <= 4) {
            r29 |= m;
        }
        if (p[0] >= 3) {
            r28 |= m;
        }
    }
    if (temp_r31[0x21] < 0x3E8) {
        temp_r31[0x21] = temp_r31[0x21] + 1;
    }
    fn_8003ABBC(arg0, 0);
    if (*(u16 *)(base + 0x370) != 0) {
        temp_r31[0x20] = 0;
    } else {
        temp_r31[0x20] = temp_r31[0x20] + 1;
    }
    *(u16 *)(base + 0x37A) = r28;
    *(u16 *)(base + 0x376) = r29;
    *(u16 *)(base + 0x378) = r30;
}

void fn_8003AEAC(void *p, int unused) {
    u8 *obj = p;
    InputHist *h = (InputHist *)(obj + 0x2BC);
    u16 cur = *(u16 *)(obj + 0x36E) & 0x27F;
    u16 prev = *(u16 *)(obj + 0x370) & 0x27F;
    s32 n;
    int i;

    if (*(s16 *)(obj + 0x368) >= 0x3C && prev != 0) {
        h->head = 0;
        h->tail = 0;
        h->idle = 0;
        for (i = 0; i < 16; i++) {
            h->buf[i] = 0;
        }
    }
    if (prev != 0) {
        h->idle = 0;
    } else if (h->idle <= 0x3C) {
        h->idle++;
    }
    h->head %= 16;
    h->tail %= 16;
    if ((prev & 0x27F) || ((n = cur & 0xF) != 0 && (h->buf[h->tail] & 0xF) != n)) {
        h->tail++;
        h->tail %= 16;
        if (h->tail == h->head) {
            h->head++;
            h->head %= 16;
        }
        h->buf[h->tail] = cur;
    }
}

void fn_8003B01C(void *arg0, int arg1) {
    u16 fn_8003A930(void *, int);
    u16 fn_8003FB54(s32, u16, M2C_UNK);
    s32 fn_800468F4(M2C_UNK);
    s32 var_r0;
    s32 *temp_r4;
    s32 temp_r3;
    s32 temp_r3_2;
    s32 temp_r3_3;
    s32 var_r31;
    s32 var_r3;
    s32 var_r30;
    s32 var_r5;

    var_r31 = 0;
    var_r30 = 0;
    temp_r3 = fn_800468F4(0);
    if (!(M2C_FIELD(arg0, s32 *, 0) & 0x10)) {
        var_r30 = arg1;
        if ((M2C_FIELD(arg0, s32 *, 0x124) & 0x40) || (M2C_FIELD(arg0, s32 *, 0x128) & 0x10)) {
            var_r0 = temp_r3 + M2C_FIELD(arg0, s32 *, 0x18C);
        } else {
            var_r0 = temp_r3 + M2C_FIELD(arg0, s32 *, 0x190);
        }
        if (((var_r0 << 16) >> 16) < 0) {
            var_r3 = 0;
        } else {
            var_r3 = 1;
        }
        var_r31 = var_r3;
        if (M2C_FIELD(arg0, s32 *, 0x134) & 0x2000) {
            var_r31 = !var_r3;
        }
        if ((s32) M2C_FIELD(arg0, s32 *, 0x10) == 0) {
            var_r30 = fn_8003A930(lbl_801AA6A0 + (M2C_FIELD(arg0, s32 *, 4) * 0x10) + 0x914, arg1);
            if (var_r31 != 0) {
                arg1 = var_r30 & 0xFFFFFFFC;
                if (var_r30 & 2) {
                    arg1 |= 1;
                }
                if (var_r30 & 1) {
                    arg1 |= 2;
                }
                var_r30 = arg1;
            }
            if (!(M2C_FIELD(arg0, s32 *, 0x128) & 0x400000) && ((M2C_FIELD(arg0, s32 *, 0x11C) & 1) || (var_r30 & 0x80))) {
                var_r30 |= 0x400;
            }
        }
    }
    if ((M2C_FIELD(arg0, s32 *, 0x11C) & 1) && (var_r30 & 2)) {
        var_r30 |= 0x80;
    }
    temp_r3_2 = M2C_FIELD(arg0, s32 *, 0x128);
    if (temp_r3_2 & 0x80000000) {
        var_r30 &= ~0x3A0F;
    }
    if (temp_r3_2 & 0x20000) {
        var_r30 &= 0x3A0F;
    }
    if (var_r31 != 0) {
        var_r30 |= 0x100;
    }
    var_r5 = fn_8003FB54(M2C_FIELD(arg0, s32 *, 4), var_r30, 0);
    temp_r4 = M2C_FIELD(arg0, s32 **, 0x3C);
    if (temp_r4 != NULL) {
        temp_r3_3 = *temp_r4;
        if (temp_r3_3 & 0x40000) {
            *temp_r4 = temp_r3_3 & 0xFFFBFFFF;
            var_r5 &= ~0x3A7F;
        }
    }
    M2C_FIELD(arg0, u16 *, 0x36C) = (u16) M2C_FIELD(arg0, u16 *, 0x36E);
    M2C_FIELD(arg0, u16 *, 0x36E) = var_r5;
    M2C_FIELD(arg0, u16 *, 0x372) = (u16) (var_r5 & (var_r5 ^ M2C_FIELD(arg0, u16 *, 0x36C)));
    {
        u16 t = M2C_FIELD(arg0, u16 *, 0x36C);
        M2C_FIELD(arg0, u16 *, 0x374) = (u16) (t & (var_r5 ^ t));
    }
    M2C_FIELD(arg0, u16 *, 0x370) = (u16) M2C_FIELD(arg0, u16 *, 0x372);
}

void fn_8003B210(void *arg0, s32 unused) {
    char *p = arg0;
    fn_80008924(lbl_8017ED18, *(u16 *)(p + 0x36E), *(u16 *)(p + 0x370), *(u16 *)(p + 0x374), *(u16 *)(p + 0x376), *(u16 *)(p + 0x378), *(u16 *)(p + 0x37A));
}

void fn_8003B258(u8 *arg0, s32 unused) {
    u8 *base = arg0 + 0x2bc;
    u8 buf2[8];
    u8 buf[8];
    s32 idx;
    s32 i = 0;
    idx = *(s16 *)(arg0 + 0x364) + 1;
    idx = idx % 16;
    for (; i < 16; i++) {
        u16 *e = (u16 *)(base + idx * 2 + 0x88);
        switch (*e & 0xF) {
        case 0: buf[0] = '-'; break;
        case 1: buf[0] = '6'; break;
        case 2: buf[0] = '4'; break;
        case 4: buf[0] = '8'; break;
        case 8: buf[0] = '2'; break;
        case 5: buf[0] = '9'; break;
        case 9: buf[0] = '3'; break;
        case 6: buf[0] = '7'; break;
        case 10: buf[0] = '1'; break;
        default: buf[0] = 'X'; break;
        }
        if (*e & 0x10) buf[1] = 'P'; else buf[1] = '-';
        if (*e & 0x20) buf[2] = 'K'; else buf[2] = '-';
        if (*e & 0x40) buf[3] = 'B'; else buf[3] = '-';
        if (*e & 0x200) buf[4] = 'G'; else buf[4] = '-';
        buf[5] = ' ';
        buf[6] = 0;
        fn_80008924((char *)buf);
        if (i == 7) {
            fn_80008924("\n");
        }
        idx++;
        idx = idx % 16;
    }
    fn_80008924("\n");
}

void fn_8003B440(void *arg0, s32 arg1, s32 arg2) {
    char *p = arg0;
    *(u16 *)p = 0;
    if (arg1 == 0) {
        *(u16 *)p |= 1;
    }
    if (arg1 == 1) {
        *(u16 *)p |= 1;
    }
    *(s16 *)(p + 4) = arg1;
    *(s16 *)(p + 6) = 0;
    *(s16 *)(p + 8) = 0;
    fn_8003B510(arg0, arg2);
    *(s32 *)(p + 0x14) = 0;
    *(s32 *)(p + 0x18) = 0;
    *(s32 *)(p + 0x1C) = 0;
    *(s16 *)(p + 0x10) = 0;
    *(s32 *)(p + 0x20) = 0;
    *(s32 *)(p + 0x24) = 0;
    *(s32 *)(p + 0x28) = 0;
    *(s16 *)(p + 0x2C) = 0x4B;
    *(s16 *)(p + 0x34) = 0;
    *(s32 *)(p + 0x38) = 0;
    *(s32 *)(p + 0x3C) = 0;
    *(s32 *)(p + 0x40) = 0;
    *(s32 *)(p + 0x44) = 0;
    *(s32 *)(p + 0x48) = 0;
    *(s32 *)(p + 0x4C) = 0;
    *(s32 *)(p + 0x50) = 0;
    *(s32 *)(p + 0x54) = 0;
    *(s32 *)(p + 0x58) = 0;
    *(s32 *)(p + 0x5C) = 0;
}

void fn_8003B510(void *p, s32 unused) {
    s16 *h = (s16 *)p;
    s32 *w = (s32 *)p;
    s32 base;
    s32 zero;
    s32 i;
    switch (h[2]) {
    case 0:
        base = 0x11;
        zero = 0;
        break;
    default:
        base = 0xB;
        zero = 0;
        break;
    }
    h[5] = base;
    h[6] = zero;
    h[7] = 0;
    w[0x60 / 4] = 0;
    for (i = 0; i < 9; i++) {
        w[0x64 / 4 + i] = (base + i) % 18;
    }
    for (i = 0; i < 9; i++) {
        w[0x88 / 4 + i] = zero;
    }
    h[0x2E / 2] = 0;
    h[0x30 / 2] = 0;
    h[0x32 / 2] = 0x1E00;
    w[0x14 / 4] = 0;
    w[0x18 / 4] = 0;
    w[0x58 / 4] = 0;
    w[0x1C / 4] &= 0xF;
    if (*(s32 *)((u8 *)&lbl_801AAFF8 + 0x68C) != 0 && (*(u32 *)((u8 *)lbl_801AA12C + 0x54) & 1)) {
        w[0x1C / 4] |= 0x10;
    }
    if (*(s32 *)((u8 *)&lbl_801AAFF8 + 0x68C) != 0 && (*(u32 *)((u8 *)lbl_801AA12C + 0x54) & 2)) {
        w[0x1C / 4] |= 0x20;
    }
    if (*(s32 *)((u8 *)&lbl_801AAFF8 + 0x68C) != 0 && (*(u32 *)((u8 *)lbl_801AA12C + 0x54) & 4)) {
        w[0x1C / 4] |= 0x40;
    }
}

void fn_8003B7E0(u8 *arg0, s32 arg1) {

}

void fn_8003B7E4(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0x40) = 0;
    M2C_FIELD(arg0, s32 *, 0x4C) = (s32) (M2C_FIELD(arg0, s32 *, 0x4C) + 1);
    M2C_FIELD(arg0, s32 *, 0x5C) = 0;
}
