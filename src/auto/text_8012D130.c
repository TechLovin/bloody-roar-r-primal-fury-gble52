/* Functions from 0x8012D130 to 0x8012D578, found by decomp-toolkit. */
#include "common.h"

extern u8 lbl_801E19D8[];
extern u8 lbl_801EE588[];
typedef struct Ent {
    u8 pad0[0x100];
    u16 id;
    u8 pad1[0xA];
    u8 minLvl;
    u8 pad2[3];
    u32 pri;
    u32 f114;
    u32 f118;
    u8 used;
    u8 kind;
    u8 pad3[0x408 - 0x11E];
} Ent;
typedef struct Lnk { u8 a; u8 next; u16 b; } Lnk;
typedef struct Grp { u16 next; u16 b; } Grp;
typedef struct Tbl {
    u8 pad0[0x8c0];
    Lnk lnk[0x40];
    u8 head[0x100];
    Grp grp[0x40];
    u8 pad1[0xec0 - 0xbc0];
    Lnk q[0x40];
} Tbl;
extern u8 *lbl_801FFCE8;
extern u8 lbl_801FFCF0;
extern u16 lbl_801FFD7C;
extern u8 lbl_801FFD7E;
extern u8 lbl_801FFD7F;
extern u8 lbl_801FFD80;
extern u8 lbl_801FFD81;
s32 fn_8012D130(u8 arg0, u8 arg1, u16 arg2, u8 arg3) {
    u8 *tbl = lbl_801EE588;
    s32 best, cnt;
    u32 flag;
    u16 n;
    u8 e;
    u8 *p;
    if (lbl_801FFCF0 != 0) goto fail;
    if (arg3 != 0) {
        flag = 0;
        if (lbl_801FFD7F >= lbl_801E19D8[0x212] && lbl_801E19D8[0x210] > lbl_801E19D8[0x212]) flag = 1;
        if (lbl_801E19D8[0x212] <= arg1) goto l40;
    } else {
        flag = 0;
        if (lbl_801FFD7E >= lbl_801E19D8[0x211] && lbl_801E19D8[0x210] > lbl_801E19D8[0x211]) flag = 1;
        if (lbl_801E19D8[0x211] <= arg1) goto l40;
    }
    n = lbl_801FFD7C;
    cnt = 0;
    best = -1;
    while (n != 0xFFFF && arg0 >= n && best == -1) {
        e = tbl[n + 0x9C0];
        while (e != 0xFF) {
            p = lbl_801FFCE8 + e * 0x408;
            if (p[0x11C] == 0 && *(u16 *)(p + 0x100) == arg2) {
                cnt++;
                if (flag == 0 || arg3 == p[0x11D]) {
                    if ((((*(u32 *)(p + 0x118)) & 2) ^ 0 | ((*(u32 *)(p + 0x114) & 0) ^ 0)) == 0) {
                        if (best != -1) {
                            if (*(u32 *)(p + 0x110) < *(u32 *)(lbl_801FFCE8 + best * 0x408 + 0x110)) best = e;
                        } else best = e;
                    }
                }
            }
            e = tbl[e * 4 + 0x8C1];
        }
        n = *(u16 *)(tbl + n * 4 + 0xAC0);
    }
    if (cnt < arg1) {
        while (n != 0xFFFF && cnt < arg1) {
            e = tbl[n + 0x9C0];
            while (e != 0xFF) {
                p = lbl_801FFCE8 + e * 0x408;
                if (p[0x11C] == 0 && *(u16 *)(p + 0x100) == arg2) cnt++;
                e = tbl[e * 4 + 0x8C1];
            }
            n = *(u16 *)(tbl + n * 4 + 0xAC0);
        }
        if (cnt < arg1) goto l40;
    }
    goto l64;
l40:
    best = -1;
    if (lbl_801FFD81 != 0xFF && flag == 0) {
        best = lbl_801FFD81;
    } else {
        n = lbl_801FFD7C;
        if (arg0 < n) goto fail;
        while (n != 0xFFFF && arg0 >= n && best == -1) {
            e = tbl[n + 0x9C0];
            while (e != 0xFF) {
                p = lbl_801FFCE8 + e * 0x408;
                if (p[0x11C] == 0 && (flag == 0 || arg3 == p[0x11D])) {
                    if ((((*(u32 *)(p + 0x118)) & 2) ^ 0 | ((*(u32 *)(p + 0x114) & 0) ^ 0)) == 0) {
                        if (best != -1) {
                            if (*(u32 *)(lbl_801FFCE8 + best * 0x408 + 0x110) > *(u32 *)(p + 0x110)) best = e;
                        } else best = e;
                    }
                }
                e = tbl[e * 4 + 0x8C1];
            }
            n = *(u16 *)(tbl + n * 4 + 0xAC0);
        }
        if (best == -1) goto fail;
    }
    if ((lbl_801FFCE8 + best * 0x408)[0x10C] > arg0) goto fail;
l64:
    if (best == -1) goto fail;
    p = tbl + best * 4;
    if (*(u16 *)(p + 0xEC2) == 1) {
        if (p[0xEC0] != 0xFF) tbl[p[0xEC0] * 4 + 0xEC1] = p[0xEC1];
        else lbl_801FFD81 = p[0xEC1];
        if (p[0xEC1] != 0xFF) tbl[p[0xEC1] * 4 + 0xEC0] = p[0xEC0];
        if (best == lbl_801FFD80) lbl_801FFD80 = p[0xEC0];
        *(u16 *)(p + 0xEC2) = 0;
    } else if ((lbl_801FFCE8 + best * 0x408)[0x11D] != 0) lbl_801FFD7F--;
    else lbl_801FFD7E--;
    if (arg3 != 0) lbl_801FFD7F++;
    else lbl_801FFD7E++;
    return best;
fail:
    return -1;
}
