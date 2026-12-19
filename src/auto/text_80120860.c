/* Functions from 0x80120860 to 0x80120B90, found by decomp-toolkit. */
#include "common.h"

typedef struct Node { struct Node *next; struct Node *prev; u32 key; } Node;
typedef struct List { char pad[0x1c]; Node *head; } List;

typedef struct SeqTrack { u32 time; u32 off; u16 *p; u8 pad[0xc]; u32 lim1; u32 pad1[2]; u32 lim2; u32 pad2; } SeqTrack;
typedef struct SeqEvt { u32 pad0; u32 pad4; u32 val; void *ptr; SeqTrack *trk; u8 type; u8 idx; u8 pad16[2]; } SeqEvt;
typedef struct SeqRec { u32 w0; u32 w4; u16 w8; u16 wa; } SeqRec;
typedef struct SeqCur2 { SeqRec *base; SeqRec *pos; } SeqCur2;
extern u8 *lbl_801FFCA0;

static inline s16 sext(s16 v, int n) {
    return (s16)(v << n) >> n;
}

u8 *fn_80120860(u8 *p, s16 *a, s16 *b) {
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

SeqEvt *fn_80120904(u8 id) {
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

void fn_80120B1C(List *list, Node *n) {
    Node *cur = list->head;
    Node *prev = NULL;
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
