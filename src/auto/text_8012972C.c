/* Functions from 0x8012972C to 0x801298BC, found by decomp-toolkit. */
#include "common.h"
typedef struct Unk8012972C {
    u8 pad[0x128];
    u32 a;
    u32 b;
    u16 c;
    s8 d;
} Unk8012972C;
extern u16 lbl_801A1F30[];

void fn_8012972C(Unk8012972C *p) {
    u16 *t = lbl_801A1F30;
    u32 y = p->b & 0xFFFFFF;
    u32 a = p->a;
    u32 x = a & 0xFFFFFF;
    u32 r, q;
    s32 k, j, v;
    if (x == y) {
        p->c = a >> 24;
        p->d = 0;
        return;
    }
    if (x < y) {
        q = (y << 12) / x;
        for (k = 0; k < 11; k++) {
            if ((q >> 12) < (1 << (k + 1))) break;
        }
        r = q / (1 << k);
        j = 11;
        while (1) {
            if (r > t[j]) break;
            j--;
        }
        p->c = (a >> 24) + (k * 12 + j);
        p->d = (r - t[j]) * 100 / (t[j + 1] - t[j]);
        return;
    }
    q = (x << 12) / y;
    for (k = 0; k < 11; k++) {
        if ((q >> 12) < (1 << (k + 1))) break;
    }
    r = q / (1 << k);
    j = 11;
    while (1) {
        if (r > t[j]) break;
        j--;
    }
    v = j + k * 12;
    if (v > (s32)(a >> 24)) {
        p->d = 0;
        p->c = 0;
        return;
    }
    p->c = (a >> 24) - v;
    p->d = (t[j] - r) * 100 / (t[j + 1] - t[j]);
}
