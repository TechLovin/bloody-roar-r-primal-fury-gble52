/* musyx/runtime/seq.c: 0x8011E9C0-0x80121D68. MusyX, the sound library; file and function names from the public MusyX source (AxioDL/musyx), whose compiled code matches (docs/library_functions.tsv). */
#include "common.h"

typedef struct LN { struct LN *next; struct LN *prev; u32 pad8; s32 key; u8 type; u8 idx; } LN;
typedef struct LE { char pad[0x30]; u8 b30; char pad31[7]; } LE;
typedef struct LH { char pad[0xE64]; LN *head[3]; char pad2[0x14E8 - 0xE70]; LE tbl[1]; } LH;
#pragma push
#pragma auto_inline on
#pragma inline_depth(2)
#pragma dont_inline on
void ResetNotes(LH *h) {
    extern LN *lbl_801FFCA4;
    LN *z = 0;
    LH *h2 = (LH *)((u8 *)h + 4);
    LN *p;
    LN *q;
    if ((p = h->head[0]) != 0) {
        while ((q = p->next) != 0) p = q;
        if (lbl_801FFCA4 != 0) {
            p->next = lbl_801FFCA4;
            lbl_801FFCA4->prev = p;
        }
        lbl_801FFCA4 = h->head[0];
        h->head[0] = z;
    }
    if ((p = h->head[1]) != 0) {
        while ((q = p->next) != 0) p = q;
        if (lbl_801FFCA4 != 0) {
            p->next = lbl_801FFCA4;
            lbl_801FFCA4->prev = p;
        }
        lbl_801FFCA4 = h2->head[0];
        h2->head[0] = z;
    }
    if ((p = h->head[2]) != 0) {
        while ((q = p->next) != 0) p = q;
        if (lbl_801FFCA4 != 0) {
            p->next = lbl_801FFCA4;
            lbl_801FFCA4->prev = p;
        }
        lbl_801FFCA4 = h->head[2];
        h->head[2] = 0;
    }
}

#pragma pop
#pragma push
#pragma auto_inline on
#pragma inline_depth(2)
#pragma dont_inline on
LN *AllocateNote(s32 arg0, u8 arg1) {
    extern LH *lbl_801FFCA0;
    extern LN *lbl_801FFCA4;
    LN *cur;
    LN *prev;
    LN *n;
    if ((n = lbl_801FFCA4) != 0) {
        if ((lbl_801FFCA4 = n->next) != 0) lbl_801FFCA4->prev = 0;
        n->key = arg0;
        n->type = arg1;
        prev = 0;
        n->idx = lbl_801FFCA0->tbl[arg1].b30;
        cur = lbl_801FFCA0->head[n->idx];
        while (cur != 0) {
            if (cur->key > n->key) {
                n->next = cur;
                n->prev = prev;
                if (prev != 0) prev->next = n;
                else lbl_801FFCA0->head[n->idx] = n;
                cur->prev = n;
                return n;
            }
            prev = cur;
            cur = cur->next;
        }
        n->prev = prev;
        if (prev != 0) prev->next = n;
        else lbl_801FFCA0->head[n->idx] = n;
        n->next = 0;
    }
    return n;
}

#pragma pop
typedef struct N8011EB90 {
    struct N8011EB90 *next;
    struct N8011EB90 *prev;
    s32 arg;
    s32 limit;
    u8 idx;
} N8011EB90;
typedef struct {
    s32 v[2];
    char pad[0x38 - 8];
} T8011EB90_unused;
typedef struct {
    struct { s32 v; s32 w; } e[2];
    char pad[0x38 - 16];
} T8011EB90;
typedef struct {
    char pad0[0xE64];
    N8011EB90 *head[2];
    N8011EB90 *tail;
    char pad1[0x150C - 0xE70];
    T8011EB90 tbl[4];
} P8011EB90;
extern void synthSendKeyOff(s32);
s32 HandleNotes(void) {
    extern P8011EB90 *lbl_801FFCA0;
    N8011EB90 *n, *t;
    u32 i;
    s32 r;
    for (i = 0; i < 2; i++) {
        n = lbl_801FFCA0->head[i];
        while (n != 0 && n->limit <= lbl_801FFCA0->tbl[n->idx].e[i].v) {
            synthSendKeyOff(n->arg);
            t = n->next;
            lbl_801FFCA0->head[i] = t;
            if (t != 0) {
                lbl_801FFCA0->head[i]->prev = 0;
            }
            t = lbl_801FFCA0->tail;
            n->next = t;
            if (t != 0) {
                lbl_801FFCA0->tail->prev = n;
            }
            lbl_801FFCA0->tail = n;
            n = lbl_801FFCA0->head[i];
        }
    }
    r = 1;
    if (lbl_801FFCA0->head[0] == 0 && lbl_801FFCA0->head[1] == 0) {
        r = 0;
    }
    return r;
}

typedef struct N8011ECBC {
    struct N8011ECBC *next;
    struct N8011ECBC *prev;
    s32 arg;
} N8011ECBC;
typedef struct {
    char pad[0xE64];
    N8011ECBC *head[2];
    N8011ECBC *tail;
} P8011ECBC;
void KeyOffNotes(void) {
    extern P8011ECBC *lbl_801FFCA0;
    N8011ECBC *n, *next, *t;
    u32 i;
    for (i = 0; i < 2; i++) {
        for (n = lbl_801FFCA0->head[i]; n != 0; n = next) {
            next = n->next;
            synthSendKeyOff(n->arg);
            t = n->next;
            lbl_801FFCA0->head[i] = t;
            if (t != 0) {
                lbl_801FFCA0->head[i]->prev = 0;
            }
            t = lbl_801FFCA0->tail;
            n->next = t;
            if (t != 0) {
                lbl_801FFCA0->tail->prev = n;
            }
            lbl_801FFCA0->tail = n;
        }
    }
}

typedef struct N { struct N *next; struct N *prev; u32 u8_; u32 id; } N;
typedef struct H { char pad[0xE6C]; N *head; } H;
typedef struct EE { u32 pad[3]; u32 id; char rest[0x1868 - 16]; } EE;
void seqFreeKeyOffNote(N *n) {
    extern H *lbl_801FFCA0;
    extern N *lbl_801FFCA4;
    N *h;
    if (n->next != 0) {
        n->next->prev = n->prev;
    }
    if (n->prev != 0) {
        n->prev->next = n->next;
    } else {
        lbl_801FFCA0->head = n->next;
    }
    h = lbl_801FFCA4;
    n->next = h;
    if (h != 0) {
        lbl_801FFCA4->prev = n;
    }
    n->prev = 0;
    lbl_801FFCA4 = n;
}

u32 GetPublicId(s32 arg0) {
    extern u32 lbl_801FFCB0;
    extern N *lbl_801FFCB8;
    extern N *lbl_801FFCBC;
    extern EE lbl_801D51D8[];
    u32 id;
    N *a;
    N *p;
    do {
        a = lbl_801FFCBC;
        id = lbl_801FFCB0++;
        lbl_801FFCB0 &= 0x7FFFFFFF;
        for (p = a; p != 0; p = p->next) {
            if (p->id == id) { id = -1; break; }
        }
        for (p = lbl_801FFCB8; p != 0; p = p->next) {
            if (p->id == id) { id = -1; break; }
        }
    } while (id == -1);
    lbl_801D51D8[arg0].id = id;
    return id;
}

#pragma push
#pragma auto_inline off /* needs no auto-inlining: seqCrossFade calls it, and inlines it without this */
s32 seqGetPrivateId(u32 arg0) {
    extern N *lbl_801FFCB8;
    extern N *lbl_801FFCBC;
    N *p;
    for (p = lbl_801FFCBC; p != 0; p = p->next) {
        if (p->id == (arg0 & 0x7FFFFFFF)) return *((u8 *)p + 9) | (arg0 & 0x80000000);
    }
    for (p = lbl_801FFCB8; p != 0; p = p->next) {
        if (p->id == (arg0 & 0x7FFFFFFF)) return *((u8 *)p + 9) | (arg0 & 0x80000000);
    }
    return -1;
}
#pragma pop

s32 seqStartPlay(void *a0, void *a1, void *a2, void *a3, void *a4, s8 a5, s16 a6) {
    return -1;
}

typedef struct EvEnt { s32 a; s32 b; } EvEnt;
#pragma push
#pragma auto_inline off /* needs no auto-inlining: HandleTrackEvents calls it, and inlines it without this */
void HandleMasterTrack(u8 arg0) {
    extern u8 *lbl_801FFCA0;
    extern s32 lbl_801FFCA8;
    extern void synthSetBpm(s32, u8, u8);
    u8 *p = lbl_801FFCA0 + arg0 * 0x38 + 0x14E8;
    EvEnt *e;
    s32 b;
    if (*(u32 *)p != 0) {
        while ((u32)((e = *(EvEnt **)(p + 4))->a + 0x10000) != 0xFFFF) {
            if ((u32)e->a > *(u32 *)(p + *(u8 *)(p + 0x30) * 8 + 0x24)) break;
            b = e->b;
            *(s32 *)(p + 8) = b;
            synthSetBpm(b, (u8)lbl_801FFCA8, arg0);
            *(u8 **)(p + 4) += 8;
        }
    }
}
#pragma pop

typedef struct Node {
    struct Node *next;
    struct Node *prev;
    char state;
} Node;
void StartPause(Node *n) {
    extern Node *lbl_801FFCB8;
    extern Node *lbl_801FFCBC;
    Node *h;
    if (n->prev != 0) {
        n->prev->next = n->next;
    } else {
        lbl_801FFCBC = n->next;
    }
    if (n->next != 0) {
        n->next->prev = n->prev;
    }
    h = lbl_801FFCB8;
    n->next = h;
    if (h != 0) {
        lbl_801FFCB8->prev = n;
    }
    n->prev = 0;
    lbl_801FFCB8 = n;
    n->state = 2;
}

typedef struct HNode { struct HNode *next; u8 pad4[5]; u8 idx; u8 padA[2]; u32 key; } HNode;
typedef struct LNode { struct LNode *next; u32 pad4; s32 id; } LNode;
typedef struct HEnt { struct HEnt *next; struct HEnt *prev; u8 state; u8 pad9[0xE64 - 9]; LNode *lists[2]; LNode *list2; u8 padE70[0xEDA - 0xE70]; u8 flagsEDA; } HEnt;
extern void voiceKillSound(s32);
void seqPause(u32 arg0) {
    extern HNode *lbl_801FFCB8;
    extern HNode *lbl_801FFCBC;
    extern char lbl_801D51D8[];
    extern void ResetNotes(HEnt *);
    u32 k = arg0 & 0x7FFFFFFF;
    HNode *p;
    s32 h;
    u32 i;
    LNode *n;
    HEnt *q;
    HEnt *e;
    LNode *m;
    for (p = lbl_801FFCBC; p != 0; p = p->next) {
        if (p->key == k) { h = p->idx | (arg0 & 0x80000000); goto found; }
    }
    for (p = lbl_801FFCB8; p != 0; p = p->next) {
        if (p->key == k) { h = p->idx | (arg0 & 0x80000000); goto found; }
    }
    h = -1;
found:
    if ((u32)(h + 0x10000) == 0xFFFF) return;
    if (!(h & 0x80000000)) {
        e = (HEnt *)(lbl_801D51D8 + h * 0x1868);
        if (e->state != 1) return;
        if (e->prev != 0) e->prev->next = e->next;
        else lbl_801FFCBC = (HNode *)e->next;
        if (e->next != 0) e->next->prev = e->prev;
        if ((e->next = (HEnt *)lbl_801FFCB8) != 0) ((HEnt *)lbl_801FFCB8)->prev = e;
        e->prev = (HEnt *)(i = 0);
        q = e;
        lbl_801FFCB8 = (HNode *)e;
        e->state = 2;
        for (; i < 2; i++) {
            for (n = *(LNode **)((char *)q + 0xE64); n != 0; n = n->next) voiceKillSound(n->id);
            q = (HEnt *)((char *)q + 4);
        }
        for (m = e->list2; m != 0; m = m->next) voiceKillSound(m->id);
        ResetNotes(e);
        return;
    }
    e = (HEnt *)(lbl_801D51D8 + (h & 0x7FFFFFFF) * 0x1868);
    if (e->state != 0) e->flagsEDA |= 8;
}

typedef struct HEnt_FC94 { struct HEnt_FC94 *next; struct HEnt_FC94 *prev; u8 state; u8 pad9[0xE64 - 9]; LNode *lists[2]; LNode *list2; u8 padE70[0xEDC - 0xE70]; u32 flagsEDC; u8 padEE0[0x1868 - 0xEE0]; } HEnt_FC94;
typedef struct HTab { u8 pad[0x1400]; HEnt_FC94 ents[1]; } HTab;
void seqStop(u32 arg0) {
    extern HNode *lbl_801FFCB8;
    extern HNode *lbl_801FFCBC;
    extern HEnt_FC94 *lbl_801FFCB4;
    extern char lbl_801D3DD8[];
    extern void ResetNotes(HEnt_FC94 *);
    HTab *tbl = (HTab *)lbl_801D3DD8;
    u32 i;
    LNode *n;
    HEnt_FC94 *q;
    HEnt_FC94 *e;
    LNode *m;
    HNode *p;
    s32 h;
    for (p = lbl_801FFCBC; p != 0; p = p->next) {
        if (p->key == (arg0 & 0x7FFFFFFF)) { h = p->idx | (arg0 & 0x80000000); goto found; }
    }
    for (p = lbl_801FFCB8; p != 0; p = p->next) {
        if (p->key == (arg0 & 0x7FFFFFFF)) { h = p->idx | (arg0 & 0x80000000); goto found; }
    }
    h = -1;
found:
    if ((u32)(h + 0x10000) == 0xFFFF) return;
    if (!(h & 0x80000000)) {
        e = &tbl->ents[h];
        switch (e->state) {
        case 1:
            if (e->prev != 0) e->prev->next = e->next;
            else lbl_801FFCBC = (HNode *)e->next;
            q = e;
            for (i = 0; i < 2; i++) {
                for (n = q->lists[0]; n != 0; n = n->next) voiceKillSound(n->id);
                q = (HEnt_FC94 *)((char *)q + 4);
            }
            for (m = tbl->ents[h].list2; m != 0; m = m->next) voiceKillSound(m->id);
            ResetNotes(e);
            break;
        case 2:
            if (e->prev != 0) e->prev->next = e->next;
            else lbl_801FFCB8 = (HNode *)e->next;
            break;
        }
        if (e->next != 0) e->next->prev = e->prev;
        e->state = 0;
        if (lbl_801FFCB4 != 0) lbl_801FFCB4->prev = e;
        e->next = lbl_801FFCB4;
        e->prev = 0;
        lbl_801FFCB4 = e;
        return;
    }
    e = &tbl->ents[h & 0x7FFFFFFF];
    if (e->state != 0) e->flagsEDC = 0;
}

typedef struct N_FE64 { struct N_FE64 *next; int pad[1]; u16 pad2; u16 key; int val; } N_FE64;
void seqKillInstancesByGroupID(u16 arg0) {
    extern N_FE64 *lbl_801FFCB8;
    extern N_FE64 *lbl_801FFCBC;
    extern void seqStop(int);
    N_FE64 *p;
    for (p = lbl_801FFCBC; p != 0; p = p->next) {
        if (p->key == arg0) seqStop(p->val);
    }
    for (p = lbl_801FFCB8; p != 0; p = p->next) {
        if (p->key == arg0) seqStop(p->val);
    }
}

typedef struct HEnt_FEF4 { struct HEnt_FEF4 *next; struct HEnt_FEF4 *prev; u8 state; } HEnt_FEF4;
static inline s32 findHandle(u32 h) {
    extern HNode *lbl_801FFCB8;
    extern HNode *lbl_801FFCBC;
    u32 k = h & 0x7FFFFFFF;
    HNode *p;
    for (p = lbl_801FFCBC; p != 0; p = p->next) {
        if (p->key == k) return p->idx | (h & 0x80000000);
    }
    for (p = lbl_801FFCB8; p != 0; p = p->next) {
        if (p->key == k) return p->idx | (h & 0x80000000);
    }
    return -1;
}

void seqSpeed(u32 arg0, s16 arg1) {
    extern char lbl_801D3DD8[];
    char *tbl = lbl_801D3DD8;
    s32 h = findHandle(arg0);
    char *base;
    if (!(h & 0x80000000)) {
        base = tbl + h * 0x1868;
        *(s16 *)(base + 0x291A) = arg1;
        *(s16 *)(base + 0x2952) = arg1;
        *(s16 *)(base + 0x298A) = arg1;
        *(s16 *)(base + 0x29C2) = arg1;
        *(s16 *)(base + 0x29FA) = arg1;
        *(s16 *)(base + 0x2A32) = arg1;
        *(s16 *)(base + 0x2A6A) = arg1;
        *(s16 *)(base + 0x2AA2) = arg1;
        *(s16 *)(base + 0x2ADA) = arg1;
        *(s16 *)(base + 0x2B12) = arg1;
        *(s16 *)(base + 0x2B4A) = arg1;
        *(s16 *)(base + 0x2B82) = arg1;
        *(s16 *)(base + 0x2BBA) = arg1;
        *(s16 *)(base + 0x2BF2) = arg1;
        *(s16 *)(base + 0x2C2A) = arg1;
        *(s16 *)(base + 0x2C62) = arg1;
        return;
    }
    base = tbl + (h & 0x7FFFFFFF) * 0x1868;
    *(u8 *)(base + 0x22DA) |= 0x20;
    *(s16 *)(base + 0x22D8) = arg1;
}

void seqContinue(u32 arg0) {
    extern HNode *lbl_801FFCB8;
    extern HNode *lbl_801FFCBC;
    extern char lbl_801D51D8[];
    s32 h = findHandle(arg0);
    HEnt_FEF4 *e;
    HEnt_FEF4 *head;
    if (!(h & 0x80000000)) {
        e = (HEnt_FEF4 *)(lbl_801D51D8 + h * 0x1868);
        if (e->state != 2) return;
        if (e->prev != 0) e->prev->next = e->next;
        else lbl_801FFCB8 = (HNode *)e->next;
        if (e->next != 0) e->next->prev = e->prev;
        head = (HEnt_FEF4 *)lbl_801FFCBC;
        e->next = head;
        if (head != 0) ((HEnt_FEF4 *)lbl_801FFCBC)->prev = e;
        e->prev = 0;
        lbl_801FFCBC = (HNode *)e;
        e->state = 1;
        return;
    }
    lbl_801D51D8[(h & 0x7FFFFFFF) * 0x1868 + 0xEDA] &= ~8;
}

void seqMute(u32 arg0, s32 arg1, s32 arg2) {
    extern char lbl_801D3DD8[];
    char *tbl = lbl_801D3DD8;
    s32 h = findHandle(arg0);
    char *base;
    if ((u32)(h + 0x10000) == 0xFFFF) return;
    if (!(h & 0x80000000)) {
        base = tbl + h * 0x1868;
        *(s32 *)(base + 0x151C) = arg1;
        *(s32 *)(base + 0x1520) = arg2;
        return;
    }
    base = tbl + (h & 0x7FFFFFFF) * 0x1868;
    *(u8 *)(base + 0x22DA) |= 0x10;
    *(s32 *)(base + 0x22D0) = arg1;
    *(s32 *)(base + 0x22D4) = arg2;
}

typedef struct LN_0190 { struct LN_0190 *next; u8 pad[5]; u8 b9; u8 pad2[2]; u32 id; } LN_0190;
void synthVolume(s8, s32, u8, s32, s32);
static inline s32 seqVolume_find(u32 arg2) {
    extern LN_0190 *lbl_801FFCB8;
    extern LN_0190 *lbl_801FFCBC;
    u32 key = arg2 & 0x7FFFFFFF;
    LN_0190 *p;

    for (p = lbl_801FFCBC; p != 0; p = p->next) {
        if (p->id == key) {
            return (p->b9 & 0x7FFFFFFF) | (arg2 & 0x80000000);
        }
    }
    for (p = lbl_801FFCB8; p != 0; p = p->next) {
        if (p->id == key) {
            return (p->b9 & 0x7FFFFFFF) | (arg2 & 0x80000000);
        }
    }
    return -1;
}

void seqVolume(s8 arg0, s32 arg1, u32 arg2, s32 arg3) {
    extern LN_0190 *lbl_801FFCB8;
    extern LN_0190 *lbl_801FFCBC;
    extern u8 lbl_801D3DD8[];
    u32 key = arg2 & 0x7FFFFFFF;
    u8 *base = lbl_801D3DD8;
    LN_0190 *p;
    s32 r;
    u8 *e;
    u8 *a;
    u8 *b;
    u8 *q;
    u32 i;
    u32 idx;

    for (p = lbl_801FFCBC; p != 0; p = p->next) {
        if (p->id == key) {
            r = (p->b9 & 0x7FFFFFFF) | (arg2 & 0x80000000);
            goto found;
        }
    }
    for (p = lbl_801FFCB8; p != 0; p = p->next) {
        if (p->id == key) {
            r = (p->b9 & 0x7FFFFFFF) | (arg2 & 0x80000000);
            goto found;
        }
    }
    r = -1;
found:
    if ((u32)(r + 0x10000) != 0xFFFFFFFF) {
        if (!(r & 0x80000000)) {
            e = base + r * 0x1868;
            synthVolume(arg0, arg1, e[0x22B0], arg3, arg2);
            q = e + 0x1400;
            a = q;
            b = q;
            for (i = 0; i < 0x40; i++) {
                if (a[0x324] != q[0xEB0]) {
                    synthVolume(arg0, arg1, b[0x324], 0, -1);
                }
                a++;
                b++;
            }
            return;
        }
        idx = r & 0x7FFFFFFF;
        switch (arg3 & 0xF) {
        case 0:
            (base + idx * 0x1868)[0x22CC] = arg0;
            break;
        case 1:
            *(u32 *)(base + idx * 0x1868 + 0x22DC) = 0;
            break;
        case 2:
            (base + idx * 0x1868)[0x22DA] |= 8;
            (base + idx * 0x1868)[0x22CC] = arg0;
            break;
        case 3:
            (base + idx * 0x1868)[0x22DA] |= 0x80;
            (base + idx * 0x1868)[0x22CC] = arg0;
            break;
        }
    }
}

typedef struct LNode_032C { struct LNode_032C *next; struct LNode_032C *prev; u32 pad; u32 id; } LNode_032C;
typedef struct Req {
    u32 f0; u16 f4; u16 f6; u32 f8; u16 fC; u16 fE;
    u32 f10; u16 f14; u16 f16; u8 f18; u8 f19; u8 pad1A[2];
    u32 f1C; u32 f20; u16 f24; u8 f26;
} Req;
extern void sndSeqVolume(u8, u16, u32, int);
extern void sndSeqContinue(void);
extern void sndSeqMute(u32, u32, u32);
extern void sndSeqSpeed(u32, u16);
extern s32 seqPlaySong(u16, u16, u32, void *, int, u8);
extern s32 sndSeqPlayEx(u16, u16, u32, void *, u8);
typedef struct Spawn { u32 flags; u32 a; u32 b; u16 c; u16 d; u8 e; u8 pad[7]; u8 g; u8 pad2[7]; } Spawn;
typedef struct Copy40 { u32 w[10]; } Copy40;
static inline s32 lookup(u32 h) {
    extern LNode_032C *lbl_801FFCBC;
    extern LNode_032C *lbl_801FFCB8;
    LNode_032C *p;
    for (p = lbl_801FFCBC; p != 0; p = p->next) {
        if (p->id == (h & 0x7FFFFFFF)) return *((u8 *)p + 9) | (h & 0x80000000);
    }
    for (p = lbl_801FFCB8; p != 0; p = p->next) {
        if (p->id == (h & 0x7FFFFFFF)) return *((u8 *)p + 9) | (h & 0x80000000);
    }
    return -1;
}

void seqCrossFade(Req *r, s32 *out, u8 flag) {
    extern u8 lbl_801D3DD8[];
    extern void seqVolume(u8, u16, u32, int);
    extern void seqContinue(void);
    register u8 *tbl = lbl_801D3DD8;
    Spawn sp;
    s32 pad[2];
    u8 *e;
    s32 idx;
    s32 res;
    idx = lookup(r->f0);
    if (r->f26 & 4) {
        e = tbl + idx * 0x1868;
        *(Copy40 *)(e + 0x22B4) = *(Copy40 *)r;
        e[0x22E0] = 1;
        *(s32 **)(e + 0x22DC) = out;
        e[0x22DA] &= ~4;
        *out = r->f0 | 0x80000000;
        return;
    }
    if (flag) {
        u16 v = r->f4 < 5 ? 5 : r->f4;
        if (r->f26 & 1) seqVolume(0, v, r->f0, 2);
        else if (r->f26 & 0x40) seqVolume(0, v, r->f0, 3);
        else seqVolume(0, v, r->f0, 1);
    } else {
        if (r->f26 & 1) sndSeqVolume(0, r->f4, r->f0, 2);
        else if (r->f26 & 0x40) sndSeqVolume(0, r->f4, r->f0, 3);
        else sndSeqVolume(0, r->f4, r->f0, 1);
    }
    if (!out) return;
    if (r->f26 & 2) {
        if (lookup(r->f8) + 0x10000 != -1U) {
            if (flag) {
                seqContinue();
                seqVolume(r->f18, r->fC, r->f8, 0);
                if (r->f26 & 0x10) {
                    u32 a = r->f1C;
                    u32 b = r->f20;
                    s32 i = seqGetPrivateId(r->f8);
                    if (i + 0x10000 != -(s32)1U) {
                        if (!(i & 0x80000000)) {
                            e = tbl + i * 0x1868;
                            *(u32 *)(e + 0x151C) = a;
                            *(u32 *)(e + 0x1520) = b;
                        } else {
                            e = tbl + (i & 0x7FFFFFFF) * 0x1868;
                            e[0x22DA] |= 0x10;
                            *(u32 *)(e + 0x22D0) = a;
                            *(u32 *)(e + 0x22D4) = b;
                        }
                    }
                }
                if (r->f26 & 0x20) {
                    u16 s = r->f24;
                    unsigned i = seqGetPrivateId(r->f8);
                    if (!(i & 0x80000000)) {
                        e = tbl + i * 0x1868;
                        *(u16 *)(e + 0x291A) = s;
                        *(u16 *)(e + 0x2952) = s;
                        *(u16 *)(e + 0x298A) = s;
                        *(u16 *)(e + 0x29C2) = s;
                        *(u16 *)(e + 0x29FA) = s;
                        *(u16 *)(e + 0x2A32) = s;
                        *(u16 *)(e + 0x2A6A) = s;
                        *(u16 *)(e + 0x2AA2) = s;
                        *(u16 *)(e + 0x2ADA) = s;
                        *(u16 *)(e + 0x2B12) = s;
                        *(u16 *)(e + 0x2B4A) = s;
                        *(u16 *)(e + 0x2B82) = s;
                        *(u16 *)(e + 0x2BBA) = s;
                        *(u16 *)(e + 0x2BF2) = s;
                        *(u16 *)(e + 0x2C2A) = s;
                        *(u16 *)(e + 0x2C62) = s;
                    } else {
                        e = tbl + (i & 0x7FFFFFFF) * 0x1868;
                        e[0x22DA] |= 0x20;
                        *(u16 *)(e + 0x22D8) = s;
                    }
                }
            } else {
                sndSeqContinue();
                sndSeqVolume(r->f18, r->fC, r->f8, 0);
                if (r->f26 & 0x10) sndSeqMute(r->f8, r->f1C, r->f20);
                if (r->f26 & 0x20) sndSeqSpeed(r->f8, r->f24);
            }
            *out = r->f8;
        } else {
            *out = -1;
        }
        return;
    }
    sp.flags = 4;
    if (r->f26 & 8) sp.flags |= 0x10;
    if (r->f26 & 0x20) {
        sp.flags |= 2;
        sp.c = r->f24;
    }
    if (r->f26 & 0x10) {
        sp.flags |= 1;
        sp.a = r->f1C;
        sp.b = r->f20;
    }
    sp.d = r->fC;
    sp.e = r->f18;
    sp.g = 0;
    if (flag) {
        res = seqPlaySong(r->f14, r->f16, r->f10, &sp, 1, r->f19);
        *out = res;
        if (res + 0x10000 != -1U && (r->f26 & 0x80)) {
            unsigned i = seqGetPrivateId(*out);
            if (i + 0x10000 != -1U) {
                if (!(i & 0x80000000)) {
                    e = tbl + i * 0x1868;
                    *(u32 *)(e + 0x151C) = 0;
                    *(u32 *)(e + 0x1520) = 0;
                } else {
                    e = tbl + (i & 0x7FFFFFFF) * 0x1868;
                    *(e + 0x22DA) |= 0x10;
                    *(u32 *)(e + 0x22D0) = 0;
                    *(u32 *)(e + 0x22D4) = 0;
                }
            }
        }
    } else {
        *out = sndSeqPlayEx(r->f14, r->f16, r->f10, &sp, r->f19);
        if (*out + 0x10000 != -1U && (r->f26 & 0x80)) sndSeqMute(*out, 0, 0);
    }
}

typedef struct Node_0860 { struct Node_0860 *next; struct Node_0860 *prev; u32 key; } Node_0860;
typedef struct List { char pad[0x1c]; Node_0860 *head; } List;
typedef struct SeqTrack { u32 time; u32 off; u16 *p; u8 pad[0xc]; u32 lim1; u32 pad1[2]; u32 lim2; u32 pad2; } SeqTrack;
typedef struct SeqEvt { u32 pad0; u32 pad4; u32 val; void *ptr; SeqTrack *trk; u8 type; u8 idx; u8 pad16[2]; } SeqEvt;
typedef struct SeqRec { u32 w0; u32 w4; u16 w8; u16 wa; } SeqRec;
typedef struct SeqCur2 { SeqRec *base; SeqRec *pos; } SeqCur2;
static inline s16 sext(s16 v, int n) {
    return (s16)(v << n) >> n;
}

u8 *GetStreamValue(u8 *p, s16 *a, s16 *b) {
    s16 t;
    int n;
    u8 c0 = p[0];
    u8 c1 = p[1];
    if (c0 == 0x80 && c1 == 0) {
        return NULL;
    }
    if (c0 & 0x80) {
        *a = ((c0 << 8) & 0x7F00) | c1;
        p += 2;
    } else {
        *a = c0;
        p += 1;
    }
    c0 = p[0];
    c1 = p[1];
    if (c0 & 0x80) {
        n = 1;
        t = ((c0 << 8) & 0x7F00) | c1;
        t <<= n;
        t >>= n;
        *b = t;
        p += 2;
    } else {
        n = 9;
        t = c0;
        t <<= n;
        t >>= n;
        *b = t;
        p += 1;
    }
    return p;
}

SeqEvt *GenerateNextTrackEvent(u8 id) {
    extern u8 *lbl_801FFCA0;
    u32 arg0 = id;
    SeqCur2 *cur = (SeqCur2 *)(lbl_801FFCA0 + 0x124 + (id << 3));
    SeqTrack *t = (SeqTrack *)(lbl_801FFCA0 + 0x364 + arg0 * 0x2c);
    SeqEvt *e;
    u16 *p;
    u8 *s;
    u8 c;
    u32 time, lim1, lim2;
    if (cur->pos != NULL) {
        e = (SeqEvt *)(lbl_801FFCA0 + 0xee4 + arg0 * 0x18);
        e->idx = id;
        e->trk = t;
        if (t->p != NULL) goto loop;
done:
        if (cur->pos->w8 == 0xffff) {
            cur->pos = NULL;
            return NULL;
        }
        if (cur->pos->w8 == 0xfffe) {
            u8 *g = lbl_801FFCA0;
            u8 *q = *(u8 **)(g + 0x14e4);
            if (q == NULL) {
                if (g[0x151e] != 0) {
                    cur->pos = NULL;
                    return NULL;
                }
            } else {
                if (g[q[arg0] * 0x38 + 0x151e] != 0) {
                    cur->pos = NULL;
                    return NULL;
                }
            }
            e->type = 3;
            e->val = cur->pos->w0;
            cur->pos = (SeqRec *)((u8 *)cur->base + cur->pos->wa * 0xc);
            return e;
        }
        e->type = 4;
        e->val = cur->pos->w0;
        e->ptr = cur->pos;
        cur->pos = (SeqRec *)((u8 *)cur->pos + 0xc);
        return e;
loop:
        lim1 = t->lim1;
        lim2 = t->lim2;
        for (;;) {
            p = t->p;
            time = p[0] + t->time;
            if (time < lim1) {
                if (time < lim2) {
                    if (((u8 *)p)[2] == 0xff && ((u8 *)p)[3] == 0xff) {
                        t->p = NULL;
                        goto done;
                    }
                    e->ptr = p;
                    t->time = time;
                    s = (u8 *)t->p;
                    c = s[2];
                    if (c & 0x80) {
                        t->p = (u16 *)(s + 4);
                    } else if ((c | s[3]) == 0) {
                        t->p = (u16 *)(s + 4);
                        continue;
                    } else {
                        t->p = (u16 *)(s + 6);
                    }
                    e->type = 0;
                    e->val = time + t->off;
                    break;
                }
            } else if (lim1 < lim2) {
                e->val = lim1 + t->off;
                e->type = 2;
                break;
            }
            e->val = lim2 + t->off;
            e->type = 1;
            break;
        }
        return e;
    }
    return NULL;
}

void InsertGlobalEvent(List *list, Node_0860 *n) {
    Node_0860 *cur = list->head;
    Node_0860 *prev = NULL;
    while (cur != NULL) {
        if (cur->key > n->key) {
            n->next = cur;
            n->prev = prev;
            if (prev != NULL) {
                prev->next = n;
            } else {
                list->head = n;
            }
            cur->prev = n;
            return;
        }
        prev = cur;
        cur = cur->next;
    }
    n->prev = prev;
    if (prev != NULL) {
        prev->next = n;
    } else {
        list->head = n;
    }
    n->next = NULL;
}

int HandleEvent(int p, int q, u32 *r)
{
    if (*(u8 *)(p + 0x14) == 3) {
        *r |= 1;
        return 0;
    }
    return 0;
}

typedef struct Pool801212A8 {
    u8 pad0[0x14E4];
    u8 *order;
    u8 nodes[1][0x38];
} Pool801212A8;
void InitTrackEvents(void) {
    extern Pool801212A8 *lbl_801FFCA0;
    extern void *GenerateNextTrackEvent(u8 idx);
    extern void InsertGlobalEvent(void *list, void *n);
    u32 i;
    void *n;
    if (lbl_801FFCA0->order == 0) {
        i = 0;
        do {
            n = GenerateNextTrackEvent(i);
            if (n != 0) {
                InsertGlobalEvent(lbl_801FFCA0->nodes[0], n);
            }
            i++;
        } while (i < 0x40);
    } else {
        i = 0;
        do {
            n = GenerateNextTrackEvent(i);
            if (n != 0) {
                InsertGlobalEvent(lbl_801FFCA0->nodes[lbl_801FFCA0->order[i]], n);
            }
            i++;
        } while (i < 0x40);
    }
}

typedef struct { u8 pad[0x14E4]; u8 *order; u8 nodes[1]; } Pool80121350;
void InitTrackEventsSection(u8 arg0) {
    extern Pool80121350 *lbl_801FFCA0;
    extern void *GenerateNextTrackEvent(u8 idx);
    extern void InsertGlobalEvent(void *list, void *n);
    u32 i;
    void *n;
    if (lbl_801FFCA0->order == 0) {
        i = 0;
        do {
            n = GenerateNextTrackEvent(i);
            if (n != 0) {
                InsertGlobalEvent(lbl_801FFCA0->nodes, n);
            }
            i++;
        } while (i < 0x40);
    } else {
        i = 0;
        do {
            if (arg0 == lbl_801FFCA0->order[i]) {
                n = GenerateNextTrackEvent(i);
                if (n != 0) {
                    InsertGlobalEvent((u8 *)lbl_801FFCA0 + arg0 * 0x38 + 0x14E8, n);
                }
            }
            i++;
        } while (i < 0x40);
    }
}

typedef struct N1414 { struct N1414 *next; struct N1414 *prev; u32 val; } N1414;
int HandleTrackEvents(u8 arg0, u32 arg1) {
    extern u8 *lbl_801FFCA0;
    extern void InsertGlobalEvent(void *, void *);
    extern void *HandleEvent(N1414 *, u8, u32 *);
    u8 *p = lbl_801FFCA0 + arg0 * 0x38 + 0x14E8;
    u32 flag = 0;
    u32 q = (arg1 << 8) / 1000;
    N1414 *n;
    u32 v;
    while ((n = *(N1414 **)(p + 0x1C), v = (n == 0) ? 0 : n->val, v <= *(u32 *)(p + p[0x30] * 8 + 0x24))) {
        if (n != 0) {
            N1414 *nx = n->next;
            *(N1414 **)(p + 0x1C) = nx;
            if (nx != 0) (*(N1414 **)(p + 0x1C))->prev = 0;
        }
        if (n == 0) {
            u8 *b;
            u8 *t;
            u32 s;
            if (flag == 0) return 0;
            flag = 0;
            p[0x30] ^= 1;
            t = *(u8 **)(lbl_801FFCA0 + 0x118) + 0x14;
            *(u32 *)(p + p[0x30] * 8 + 0x24) = *(u32 *)(t + (arg0 << 2));
            *(u32 *)(p + p[0x30] * 8 + 0x20) = *(u32 *)(p + (p[0x30] ^ 1) * 8 + 0x20);
            b = lbl_801FFCA0 + arg0 * 0x38;
            if (*(u32 *)(b + 0x14E8) != 0) {
                *(u32 *)(b + 0x14EC) = *(u32 *)(b + 0x14E8);
                HandleMasterTrack(arg0);
                b = lbl_801FFCA0 + arg0 * 0x38 + 0x14E8;
                s = (q * ((*(u32 *)(b + 8) * 0xC00) / 60) / 8) * *(u16 *)(b + 0x32);
                *(u32 *)(b + b[0x30] * 8 + 0xC) = (s >> 8) & 0xFFFF;
                *(u32 *)(b + b[0x30] * 8 + 0x10) = s >> 24;
            }
            *(u16 *)(p + 0x34) += 1;
            InitTrackEventsSection(arg0);
        } else {
            void *r = HandleEvent(n, arg0, &flag);
            if (r != 0) InsertGlobalEvent(p, r);
        }
    }
    return 1;
}

#define W(p, o) (*(u32 *)((u8 *)(p) + (o)))
typedef struct Ch801215EC {
    u32 act;
    u32 *cur;
    u32 val;
    u32 w[9];
    u8 b30;
    u8 pad31;
    u16 h32;
    u32 pad34;
} Ch801215EC;
#define CH(i) ((Ch801215EC *)(lbl_801FFCA0 + 0x14E8) + (i))
extern u8 lbl_801FFCAC;
extern s32 sndFXCheck();
extern u8 synthIsFadeOutActive(u8);
void seqHandle(u32 arg0) {
    extern u8 *lbl_801FFCA0;
    extern u32 lbl_801FFCA8;
    extern u8 *lbl_801FFCB4;
    extern u8 *lbl_801FFCBC;
    extern u32 HandleNotes();
    extern void seqFreeKeyOffNote(u8 *);
    extern void ResetNotes(u8 *);
    extern void synthSetBpm(u32, u8, u8);
    u8 *n;
    u8 *nx;
    u32 t;
    u32 r22;
    u32 r23;
    Ch801215EC *c;
    u8 *e;
    u8 *en;
    u32 v;
    u32 i;

    if (arg0 == 0) return;
    n = lbl_801FFCBC;
    t = (arg0 << 8) / 1000;
    while (n != 0) {
        nx = *(u8 **)n;
        lbl_801FFCA0 = n;
        lbl_801FFCA8 = n[9];
        lbl_801FFCAC = synthIsFadeOutActive(n[0xEB0]);
        if (W(lbl_801FFCA0, 0x14E4) == 0) {
            c = (Ch801215EC *)(lbl_801FFCA0 + 0x14E8);
            if (c->act != 0) {
                while (*c->cur + 0x10000 != 0xffff) {
                    if (*c->cur > *(u32 *)((u8 *)c + c->b30 * 8 + 0x24)) break;
                    synthSetBpm(c->val = c->cur[1], lbl_801FFCA8, 0);
                    c->cur += 2;
                }
            }
            c = (Ch801215EC *)(lbl_801FFCA0 + 0x14E8);
            v = ((t * ((W(lbl_801FFCA0, 0x14F0) * 0xC00) / 60)) >> 3) * c->h32;
            *(u32 *)((u8 *)c + c->b30 * 8 + 0xC) = (v >> 8) & 0xFFFF;
            *(u32 *)((u8 *)c + c->b30 * 8 + 0x10) = v >> 24;
            r22 = HandleTrackEvents(0, arg0);
            r23 = HandleNotes();
            if (lbl_801FFCA0[0xEE2] == 0) {
                for (e = *(u8 **)(lbl_801FFCA0 + 0xE6C); e != 0; e = en) {
                    en = *(u8 **)e;
                    if (W(e, 8) + 0x10000 != 0xffff) {
                        if (sndFXCheck() + 0x10000 == 0xffff) seqFreeKeyOffNote(e);
                    }
                }
            }
            lbl_801FFCA0[0xEE2] = (lbl_801FFCA0[0xEE2] + 1) % 5;
            v = W(lbl_801FFCA0, 0x1508) + W(lbl_801FFCA0, 0x14F4);
            W(lbl_801FFCA0, 0x1508) = v & 0xFFFF;
            W(lbl_801FFCA0, 0x150C) = (v >> 16) + (W(lbl_801FFCA0, 0x14F8) + W(lbl_801FFCA0, 0x150C));
            v = W(lbl_801FFCA0, 0x1510) + W(lbl_801FFCA0, 0x14FC);
            W(lbl_801FFCA0, 0x1510) = v & 0xFFFF;
            W(lbl_801FFCA0, 0x1514) = (v >> 16) + (W(lbl_801FFCA0, 0x1500) + W(lbl_801FFCA0, 0x1514));
        } else {
            r22 = 0;
            r23 = 0;
            for (i = 0; i < 16; i++) {
                c = (Ch801215EC *)(lbl_801FFCA0 + i * 0x38 + 0x14E8);
                if (c->act != 0) {
                    while (*c->cur + 0x10000 != 0xffff) {
                        if (*c->cur > *(u32 *)((u8 *)c + c->b30 * 8 + 0x24)) break;
                        synthSetBpm(c->val = c->cur[1], lbl_801FFCA8, i);
                        c->cur += 2;
                    }
                }
                c = (Ch801215EC *)(lbl_801FFCA0 + i * 0x38 + 0x14E8);
                v = ((t * ((c->val * 0xC00) / 60)) >> 3) * c->h32;
                *(u32 *)((u8 *)c + c->b30 * 8 + 0xC) = (v >> 8) & 0xFFFF;
                *(u32 *)((u8 *)c + c->b30 * 8 + 0x10) = v >> 24;
                r22 |= HandleTrackEvents(i, arg0);
            }
            r23 = HandleNotes();
            if (lbl_801FFCA0[0xEE2] == 0) {
                for (e = *(u8 **)(lbl_801FFCA0 + 0xE6C); e != 0; e = en) {
                    en = *(u8 **)e;
                    if (W(e, 8) + 0x10000 != 0xffff) {
                        if (sndFXCheck() + 0x10000 == 0xffff) seqFreeKeyOffNote(e);
                    }
                }
            }
            lbl_801FFCA0[0xEE2] = (lbl_801FFCA0[0xEE2] + 1) % 5;
            for (i = 0; i < 16; i++) {
                u32 off = i * 0x38;
                v = W(lbl_801FFCA0 + off, 0x1508) + W(lbl_801FFCA0 + off, 0x14F4);
                W(lbl_801FFCA0 + off, 0x1508) = v & 0xFFFF;
                W(lbl_801FFCA0 + off, 0x150C) = (v >> 16) + (W(lbl_801FFCA0 + off, 0x14F8) + W(lbl_801FFCA0 + off, 0x150C));
                v = W(lbl_801FFCA0 + off, 0x1510) + W(lbl_801FFCA0 + off, 0x14FC);
                W(lbl_801FFCA0 + off, 0x1510) = v & 0xFFFF;
                W(lbl_801FFCA0 + off, 0x1514) = (v >> 16) + (W(lbl_801FFCA0 + off, 0x1500) + W(lbl_801FFCA0 + off, 0x1514));
            }
        }
        if (r22 == 0 && r23 == 0) {
            u8 *pv = *(u8 **)(n + 4);
            if (pv != 0) *(u8 **)pv = nx;
            else lbl_801FFCBC = nx;
            if (nx != 0) *(u8 **)(nx + 4) = *(u8 **)(n + 4);
            ResetNotes(n);
            n[8] = 0;
            *(u8 **)(n + 4) = 0;
            *(u8 **)n = lbl_801FFCB4;
            if (lbl_801FFCB4 != 0) *(u8 **)(lbl_801FFCB4 + 4) = n;
            lbl_801FFCB4 = n;
        }
        n = nx;
    }
}

typedef struct HEnt_1B38 { struct HEnt_1B38 *next; struct HEnt_1B38 *prev; u8 state; u8 idx; u8 pad[0x1868 - 0xA]; } HEnt_1B38;
typedef struct PNode { struct PNode *next; struct PNode *prev; u8 pad[0xC]; } PNode;
typedef struct Pools { PNode nodes[0x100]; HEnt_1B38 ents[8]; u16 fill[128]; } Pools;
extern u32 lbl_801E1618[][16];
void seqInit(void) {
    extern Pools lbl_801D3DD8;
    extern HEnt_1B38 *lbl_801FFCB4;
    extern s32 lbl_801FFCB8;
    extern s32 lbl_801FFCBC;
    extern PNode *lbl_801FFCA4;
    extern s32 lbl_801FFCB0;
    Pools *p = &lbl_801D3DD8;
    u16 *f;
    HEnt_1B38 *e;
    u32 i;
    PNode *n;
    PNode *prev;
    lbl_801FFCBC = 0;
    lbl_801FFCB8 = 0;
    e = p->ents;
    f = p->fill;
    for (i = 0; i < 8; i++) {
        if (i == 0) {
            lbl_801FFCB4 = e;
            e->prev = 0;
        } else {
            e[-1].next = e;
            e->prev = (HEnt_1B38 *)((u8 *)p + (i - 1) * 0x1868 + 0x1400);
        }
        e->idx = i;
        e->state = 0;
        e++;
        f[0] = 0xFFFF; f[1] = 0xFFFF; f[2] = 0xFFFF; f[3] = 0xFFFF;
        f[4] = 0xFFFF; f[5] = 0xFFFF; f[6] = 0xFFFF; f[7] = 0xFFFF;
        f[8] = 0xFFFF; f[9] = 0xFFFF; f[10] = 0xFFFF; f[11] = 0xFFFF;
        f[12] = 0xFFFF; f[13] = 0xFFFF; f[14] = 0xFFFF; f[15] = 0xFFFF;
        f += 16;
    }
    p->ents[i - 1].next = 0;
    lbl_801FFCA4 = p->nodes;
    prev = 0;
    n = p->nodes;
    for (i = 0; i < 256; i++) {
        n->prev = prev;
        if (prev != 0) prev->next = n;
        prev = n;
        n++;
    }
    prev->next = 0;
    lbl_801FFCB0 = 0;
}
