/* Functions from 0x8012DEF4 to 0x8012E234, found by decomp-toolkit. */
#include "common.h"

extern u8 lbl_801EED88[][16];
extern u8 lbl_801EEE08[];
s32 fn_8012DEF4(void *arg0) {
    s32 v = *(s32 *)((u8 *)arg0 + 0xF4);
    u8 a, b, c;
    if ((u32)(v + 0x10000) != 0xFFFF && (a = *((u8 *)arg0 + 0x121)) != 0xFF) {
        b = *((u8 *)arg0 + 0x122);
        c = v;
        if (b == 0xFF) {
            if (lbl_801EEE08[c] == c) return 1;
        } else {
            if (c == lbl_801EED88[b][a]) return 1;
        }
    }
    return 0;
}

void fn_8012DF70(void *arg0) {
    s32 v = *(s32 *)((u8 *)arg0 + 0xF4);
    u8 a, b, c;
    if ((u32)(v + 0x10000) != 0xFFFF && (a = *((u8 *)arg0 + 0x121)) != 0xFF) {
        b = *((u8 *)arg0 + 0x122);
        c = v;
        if (b == 0xFF) {
            lbl_801EEE08[c] = c;
        } else {
            lbl_801EED88[b][a] = c;
        }
    }
}

void fn_8012DFCC(void *arg0) {
    s32 v = *(s32 *)((u8 *)arg0 + 0xF4);
    u8 a, b, c;
    if ((u32)(v + 0x10000) != 0xFFFF && (a = *((u8 *)arg0 + 0x121)) != 0xFF) {
        b = *((u8 *)arg0 + 0x122);
        c = v;
        if (b == 0xFF) {
            if (lbl_801EEE08[c] == c) lbl_801EEE08[c] = 0xFF;
        } else {
            if (c == lbl_801EED88[b][a]) lbl_801EED88[b][a] = 0xFF;
        }
    }
}

void fn_8012E048(void) {
    int i, j;
    for (i = 0; i < 8; i++) {
        for (j = 0; j < 16; j++) {
            lbl_801EED88[i][j] = 0xFF;
        }
    }
    for (i = 0; i < 64; i++) {
        lbl_801EEE08[i] = 0xFF;
    }
}

s32 fn_8012E1F8(u16 arg0) {
    extern f32 lbl_80201978;
    return (s32) (lbl_80201978 * (f32) arg0);
}
