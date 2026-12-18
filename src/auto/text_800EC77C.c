/* Functions from 0x800EC77C to 0x800F067C, found by decomp-toolkit. */
#include "common.h"

typedef struct {
    u32 unk0;
    u32 a : 7;
    u32 mode : 3;
    u32 mode2 : 2;
    u32 c : 20;
} FileFlags;

extern s32 lbl_801FF910;
s32 fn_800FF9FC(s32);
s32 fn_800FFA74(s32, s32);
s32 fn_800FFA6C(u8 *, s32);
f32 fabsf(f32);

static inline s32 __init_check(void) {
    s32 r = 0;
    if (lbl_801FF910 == 0) {
        r = fn_800FF9FC(0xE100);
        if (r == 0) {
            lbl_801FF910 = 1;
        }
    }
    return r;
}

void __prep_buffer(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0x20) = (s32) M2C_FIELD(arg0, s32 *, 0x18);
    M2C_FIELD(arg0, s32 *, 0x24) = (s32) M2C_FIELD(arg0, s32 *, 0x1C);
    M2C_FIELD(arg0, s32 *, 0x24) = (s32) (M2C_FIELD(arg0, s32 *, 0x24) - (M2C_FIELD(arg0, s32 *, 0x14) & M2C_FIELD(arg0, s32 *, 0x28)));
    M2C_FIELD(arg0, s32 *, 0x30) = (s32) M2C_FIELD(arg0, s32 *, 0x14);
}

void __kill_critical_regions(void) {

}

void __stdio_atexit(void) {

}

void fn_800EEEB0(s32 arg0) {
    extern s32 lbl_801FEF08;
    lbl_801FEF08 = arg0;
}

s32 fn_800EEEB8(void) {
    extern u32 lbl_801FEF08;
    lbl_801FEF08 = (lbl_801FEF08 * 0x41C64E6D) + 0x3039;
    return ((u32) lbl_801FEF08 >> 0x10U) & 0x7FFF;
}

s32 fn_800EF1BC(void) {
    return 0;
}

s32 fn_800EF1C4(s32 unused, s32 arg1, s32 *arg2) {
    s32 r = 0;
    if (lbl_801FF910 == 0) {
        r = fn_800FF9FC(0xE100);
        if (r == 0) {
            lbl_801FF910 = 1;
        }
    }
    if (r != 0) {
        return 1;
    }
    if (fn_800FFA74(arg1, *arg2) != 0) {
        *arg2 = 0;
        return 1;
    }
    return 0;
}

u8 fn_800EF25C(s32 unused, u8 *arg1, u32 *arg2) {
    s32 r = 0;
    u32 n;
    if (lbl_801FF910 == 0) {
        r = fn_800FF9FC(0xE100);
        if (r == 0) {
            lbl_801FF910 = 1;
        }
    }
    if (r != 0) {
        return 1;
    }
    n = *arg2;
    *arg2 = 0;
    r = 0;
    while (r == 0 && *arg2 <= n) {
        r = fn_800FFA6C(arg1, 1);
        *arg2 += 1;
        if (*arg1 == 0xD) {
            break;
        }
        arg1++;
    }
    return r != 0;
}

s32 fwide(FileFlags *f, s32 mode) {
    if (f->mode == 0) {
        return 0;
    }
    switch (f->mode2) {
    case 0:
        if (mode > 0) {
            f->mode2 = 2;
        } else if (mode < 0) {
            f->mode2 = 1;
        }
        return mode;
    case 2:
        return 1;
    case 1:
        return -1;
    default:
        return (s32)f;
    }
}

s32 fn_800FF9FC(s32);
s32 fn_800FFA74(s32, s32);
s32 fn_800FFA6C(u8 *, s32);
extern s32 lbl_801FF910;
f32 fn_800EF3BC(f32 x) {
    return __fabsf(x);
}

void fn_800EFBDC(void) {
    M2C_UNK fn_800EFD44();
    fn_800EFD44();
}

void fn_800EFEBC(void) {
    M2C_UNK fn_800EF3C4();
    fn_800EF3C4();
}

f32 fn_800EFEDC(f32 x) {
    return __fabsf(x);
}

void fn_800F0114(void) {
    M2C_UNK fn_800EFEE4();
    fn_800EFEE4();
}

void fn_800F0304(void) {
    M2C_UNK fn_800F0344();
    fn_800F0344();
}

void fn_800F0324(void) {
    M2C_UNK fn_800F04D8();
    fn_800F04D8();
}

