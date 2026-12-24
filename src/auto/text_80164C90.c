/* 0x80164C90-0x80165028. File name from function sizes that match Melee's sysdolphin. GUESS */
#include "common.h"

extern f32 lbl_801A7090[3];
extern f32 lbl_80200018, lbl_8020001C, lbl_80200020;
extern f32 lbl_80200024, lbl_80200028, lbl_8020002C;
extern s32 lbl_80200030, lbl_80200034, lbl_80200038;
extern f32 lbl_8020003C, lbl_80200040, lbl_80200044;
void fn_80164C90(void) {
    lbl_80200018 = lbl_801A7090[0];
    lbl_8020001C = lbl_801A7090[1];
    lbl_80200020 = lbl_801A7090[2];
    if (lbl_80200024 < lbl_801A7090[0] || lbl_80200030-- < 0) {
        lbl_80200024 = lbl_801A7090[0];
        lbl_80200030 = 0x3C;
    }
    if (lbl_80200028 < lbl_801A7090[1] || lbl_80200034-- < 0) {
        lbl_80200028 = lbl_801A7090[1];
        lbl_80200034 = 0x3C;
    }
    if (lbl_8020002C < lbl_801A7090[2] || lbl_80200038-- < 0) {
        lbl_8020002C = lbl_801A7090[2];
        lbl_80200038 = 0x3C;
    }
    if (lbl_8020003C < lbl_801A7090[0]) {
        lbl_8020003C = lbl_801A7090[0];
    }
    if (lbl_80200040 < lbl_801A7090[1]) {
        lbl_80200040 = lbl_801A7090[1];
    }
    if (lbl_80200044 < lbl_801A7090[2]) {
        lbl_80200044 = lbl_801A7090[2];
    }
}

void fn_80164D64(s32 arg0, s32 arg1, s32 arg2) {
    extern s32 lbl_801FF3F0;
    extern s32 lbl_801FF3F4;
    extern f32 lbl_8020003C;
    extern f32 lbl_80200040;
    extern f32 lbl_80200044;
    extern s32 lbl_80200048;
    extern f32 lbl_80201ED0;
    lbl_801FF3F0 = arg0;
    lbl_801FF3F4 = arg1;
    if (((s32) lbl_80200048 == 0) && (arg2 != 0)) {
        lbl_8020003C = lbl_80201ED0;
        lbl_80200040 = lbl_80201ED0;
        lbl_80200044 = lbl_80201ED0;
    }
    lbl_80200048 = arg2;
}

void *fn_80164D98(void) {
    extern char lbl_801FC348[];
    extern char lbl_801A8038[];
    extern char lbl_801A8090[];
    extern s32 lbl_801FF3F0, lbl_801FF3F4, lbl_801FF3F8, lbl_801FF3FC, lbl_801FF400, lbl_801FF404, lbl_801FF408, lbl_801FF40C;
    extern f32 lbl_80200018, lbl_8020001C, lbl_80200020, lbl_80200024, lbl_80200028, lbl_8020002C, lbl_8020003C, lbl_80200040, lbl_80200044;
    extern s32 lbl_80200048;
    extern f32 lbl_80201ED4, lbl_80201ED8;
    extern s32 sprintf(char *, char *, ...);
    char *b = lbl_801FC348;
    s32 sp8[1];
    s32 n = 0;
    s32 k;
    s32 v;
    if (lbl_801FF3F0 != 0) {
        char *pa = b + 8;
        char *pc = b + 0xC;
        s32 cnt = lbl_801FF3F0;
        *(s32 *)(b + 4) = 1;
        *(s32 *)(b + 8) = 1;
        k = 1;
        sp8[0] = lbl_801FF400;
        *(s32 *)(b + 0xC) = sp8[0];
        if (cnt > 1) {
            v = cnt - 1;
            if (v > 3) v = 3;
            *(s32 *)(pa + k * 8) = v;
            k = 2;
            *(s32 *)(pc + (k - 1) * 8) = lbl_801FF40C;
        }
        if (cnt > 4) {
            *(s32 *)(pa + k * 8) = cnt - 4;
            k++;
            *(s32 *)(pc + (k - 1) * 8) = lbl_801FF3FC;
        }
        *(s32 *)(pa + k * 8) = -1;
        *(char **)(b + 0) = b + 0x88;
        *(s32 *)(b + 0x8C) = 2;
        n = 4;
        *(f32 *)(b + 0x90) = lbl_80200020 / (f32)cnt;
        *(s32 *)(b + 0x94) = lbl_801FF404;
        *(f32 *)(b + 0x98) = (f32)(s32)(lbl_80201ED4 + lbl_80200020) / (f32)cnt;
        *(s32 *)(b + 0x9C) = lbl_801FF408;
        *(f32 *)(b + 0xA0) = lbl_80201ED8;
        *(char **)(b + 0x88) = b + 0x110;
        *(s32 *)(b + 0x114) = 2;
        *(f32 *)(b + 0x118) = lbl_8020001C / (f32)cnt;
        *(s32 *)(b + 0x11C) = lbl_801FF3F8;
        *(f32 *)(b + 0x120) = lbl_80201ED8;
        *(char **)(b + 0x110) = b + 0x198;
        *(s32 *)(b + 0x19C) = 2;
        *(f32 *)(b + 0x1A0) = lbl_80200018 / (f32)cnt;
        *(s32 *)(b + 0x1A4) = sp8[0];
        *(f32 *)(b + 0x1A8) = lbl_80201ED8;
        *(char **)(b + 0x198) = b + 0x220;
    }
    if (lbl_801FF3F4 != 0) {
        *(s32 *)(b + 4 + n * 0x88) = 0;
        sprintf(b + n * 0x88 + 8, lbl_801A8038, lbl_80200018, lbl_8020001C, lbl_80200020, lbl_80200024, lbl_80200028, lbl_8020002C);
        *(char **)(b + n * 0x88) = b + (n + 1) * 0x88;
        n++;
        if (lbl_80200048 != 0) {
            *(s32 *)(b + 4 + n * 0x88) = 0;
            sprintf(b + n * 0x88 + 8, lbl_801A8090, lbl_8020003C, lbl_80200040, lbl_80200044);
            *(char **)(b + n * 0x88) = b + (n + 1) * 0x88;
            n++;
        }
    }
    if (n == 0) return 0;
    *(s32 *)(b + n * 0x88 - 0x88) = 0;
    return b;
}
