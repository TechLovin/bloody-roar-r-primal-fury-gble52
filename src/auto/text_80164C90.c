/* 0x80164C90-0x80165028. File name from function sizes that match Melee's sysdolphin. GUESS */
#include "common.h"

extern f32 lbl_801A7090[3];
extern f32 lbl_80200018, lbl_8020001C, lbl_80200020;
extern f32 lbl_80200024, lbl_80200028, lbl_8020002C;
extern s32 lbl_80200030, lbl_80200034, lbl_80200038;
extern f32 lbl_8020003C, lbl_80200040, lbl_80200044;
void perfUpdateMax(void) {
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

void perfSetGraph(s32 arg0, s32 arg1, s32 arg2) {
    extern s32 lbl_801FF3F0;
    extern s32 lbl_801FF3F4;
    extern s32 lbl_80200048;
    lbl_801FF3F0 = arg0;
    lbl_801FF3F4 = arg1;
    if (((s32) lbl_80200048 == 0) && (arg2 != 0)) {
        lbl_8020003C = 0.0f;
        lbl_80200040 = 0.0f;
        lbl_80200044 = 0.0f;
    }
    lbl_80200048 = arg2;
}

typedef struct StatColor { u8 r, g, b, a; } StatColor;
typedef struct StatBar { s32 cnt; StatColor col; } StatBar;
typedef struct StatKey { f32 t; StatColor col; } StatKey;
/* Display list node read by perfGraphDraw: type 0 = text, 1 = bars, 2 = keys */
typedef struct StatNode {
    struct StatNode *next;
    s32 type;
    union {
        char text[0x80];
        StatBar bar[16];
        StatKey key[16];
    } u;
} StatNode;

StatNode lbl_801FC348[6];

void *perfGetGraph(void) {
    extern char lbl_801A8038[];
    extern char lbl_801A8090[];
    extern s32 lbl_801FF3F0, lbl_801FF3F4;
    extern StatColor lbl_801FF3F8, lbl_801FF3FC, lbl_801FF400, lbl_801FF404, lbl_801FF408, lbl_801FF40C;
    extern s32 lbl_80200048;
    extern s32 sprintf(char *, char *, ...);
    s32 n = 0;

    if (lbl_801FF3F0 != 0) {
        s32 cnt = lbl_801FF3F0;
        s32 k = 0;

        lbl_801FC348[0].type = 1;
        lbl_801FC348[0].u.bar[k].cnt = 1;
        lbl_801FC348[0].u.bar[k].col = lbl_801FF400;
        k++;
        if (cnt > 1) {
            lbl_801FC348[0].u.bar[k].cnt = (cnt - 1 > 3) ? 3 : cnt - 1;
            lbl_801FC348[0].u.bar[k].col = lbl_801FF40C;
            k++;
        }
        if (cnt > 4) {
            lbl_801FC348[0].u.bar[k].cnt = cnt - 4;
            lbl_801FC348[0].u.bar[k].col = lbl_801FF3FC;
            k++;
        }
        lbl_801FC348[0].u.bar[k].cnt = -1;
        lbl_801FC348[0].next = &lbl_801FC348[1];

        lbl_801FC348[1].type = 2;
        lbl_801FC348[1].u.key[0].t = lbl_80200020 / (f32)cnt;
        lbl_801FC348[1].u.key[0].col = lbl_801FF404;
        lbl_801FC348[1].u.key[1].t = (f32)(s32)(0.9999f + lbl_80200020) / (f32)cnt;
        lbl_801FC348[1].u.key[1].col = lbl_801FF408;
        lbl_801FC348[1].u.key[2].t = -1.0f;
        lbl_801FC348[1].next = &lbl_801FC348[2];

        lbl_801FC348[2].type = 2;
        lbl_801FC348[2].u.key[0].t = lbl_8020001C / (f32)cnt;
        lbl_801FC348[2].u.key[0].col = lbl_801FF3F8;
        lbl_801FC348[2].u.key[1].t = -1.0f;
        lbl_801FC348[2].next = &lbl_801FC348[3];

        lbl_801FC348[3].type = 2;
        lbl_801FC348[3].u.key[0].t = lbl_80200018 / (f32)cnt;
        lbl_801FC348[3].u.key[0].col = lbl_801FF400;
        lbl_801FC348[3].u.key[1].t = -1.0f;
        lbl_801FC348[3].next = &lbl_801FC348[4];
        n = 4;
    }
    if (lbl_801FF3F4 != 0) {
        lbl_801FC348[n].type = 0;
        sprintf(lbl_801FC348[n].u.text, lbl_801A8038, lbl_80200018, lbl_8020001C, lbl_80200020, lbl_80200024, lbl_80200028, lbl_8020002C);
        lbl_801FC348[n].next = &lbl_801FC348[n + 1];
        n++;
        if (lbl_80200048 != 0) {
            lbl_801FC348[n].type = 0;
            sprintf(lbl_801FC348[n].u.text, lbl_801A8090, lbl_8020003C, lbl_80200040, lbl_80200044);
            lbl_801FC348[n].next = &lbl_801FC348[n + 1];
            n++;
        }
    }
    if (n == 0) {
        return NULL;
    }
    lbl_801FC348[n - 1].next = NULL;
    return lbl_801FC348;
}
