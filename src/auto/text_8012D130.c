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
    Tbl *tbl = (Tbl *)lbl_801EE588;
    s32 best, cnt;
    u32 flag, fl;
    u16 n;
    u8 e;
    Ent *p;
    if (lbl_801FFCF0 != 0) goto fail;
    if (arg3 != 0) {
        flag = 0;
        if (lbl_801FFD7F >= lbl_801E19D8[0x212] && lbl_801E19D8[0x210] > lbl_801E19D8[0x212]) flag = 1;
        fl = flag;
        if (lbl_801E19D8[0x212] <= arg1) goto l40;
    } else {
        flag = 0;
        if (lbl_801FFD7E >= lbl_801E19D8[0x211] && lbl_801E19D8[0x210] > lbl_801E19D8[0x211]) flag = 1;
        fl = flag;
        if (lbl_801E19D8[0x211] <= arg1) goto l40;
    }
    n = lbl_801FFD7C;
    cnt = 0;
    best = -1;
    while (n != 0xFFFF && arg0 >= n && best == -1) {
        e = tbl->head[n];
        while (e != 0xFF) {
            p = &((Ent *)lbl_801FFCE8)[e];
            if (p->used == 0 && p->id == arg2) {
                cnt++;
                if (fl == 0 || arg3 == p->kind) {
                    if (((p->f118 & 2) ^ 0 | ((p->f114 & 0) ^ 0)) == 0) {
                        if (best != -1) {
                            if (p->pri < ((Ent *)lbl_801FFCE8)[best].pri) best = e;
                        } else best = e;
                    }
                }
            }
            e = tbl->lnk[e].next;
        }
        n = tbl->grp[n].next;
    }
    if (cnt < arg1) {
        while (n != 0xFFFF && cnt < arg1) {
            e = tbl->head[n];
            while (e != 0xFF) {
                p = &((Ent *)lbl_801FFCE8)[e];
                if (p->used == 0 && p->id == arg2) cnt++;
                e = tbl->lnk[e].next;
            }
            n = tbl->grp[n].next;
        }
        if (cnt < arg1) goto l40;
    }
    goto l64;
l40:
    best = -1;
    if (lbl_801FFD81 != 0xFF && fl == 0) {
        best = lbl_801FFD81;
    } else {
        n = lbl_801FFD7C;
        if (arg0 < n) goto fail;
        while (n != 0xFFFF && arg0 >= n && best == -1) {
            e = tbl->head[n];
            while (e != 0xFF) {
                p = &((Ent *)lbl_801FFCE8)[e];
                if (p->used == 0 && (fl == 0 || arg3 == p->kind)) {
                    if (((p->f118 & 2) ^ 0 | ((p->f114 & 0) ^ 0)) == 0) {
                        if (best != -1) {
                            if (((Ent *)lbl_801FFCE8)[best].pri > p->pri) best = e;
                        } else best = e;
                    }
                }
                e = tbl->lnk[e].next;
            }
            n = tbl->grp[n].next;
        }
        if (best == -1) goto fail;
    }
    if (((Ent *)lbl_801FFCE8)[best].minLvl > arg0) goto fail;
l64:
    if (best == -1) goto fail;
    if (tbl->q[best].b == 1) {
        Lnk *q = &tbl->q[best];
        if (q->a != 0xFF) tbl->q[q->a].next = q->next;
        else lbl_801FFD81 = q->next;
        if (q->next != 0xFF) tbl->q[q->next].a = q->a;
        if (best == lbl_801FFD80) lbl_801FFD80 = q->a;
        q->b = 0;
    } else if (((Ent *)lbl_801FFCE8)[best].kind != 0) lbl_801FFD7F--;
    else lbl_801FFD7E--;
    if (arg3 != 0) lbl_801FFD7F++;
    else lbl_801FFD7E++;
    return best;
fail:
    return -1;
}
