/* musyx/runtime/synthvoice.c: 0x8012C8E0-0x8012E1F8. MusyX, the sound library; file and function names from the public MusyX source (AxioDL/musyx), whose compiled code matches (docs/library_functions.tsv). */
#include "common.h"

#pragma push
typedef struct LN8012 {
    struct LN8012 *next;
    struct LN8012 *prev;
    u32 key;
    u32 pad;
} LN8012;
typedef struct E8012 {
    u8 pad0[0x34];
    u32 unk34;
    u8 pad38[0x4C - 0x38];
    u32 unk4C;
    u8 pad50[0xAA - 0x50];
    u16 unkAA;
    u8 pad_AC[0x408 - 0xAC];
} E8012;
typedef struct { u8 pad[0x210]; u8 cnt; } T801E19D8;
extern u32 lbl_801FFD54;
extern u32 lbl_801FFD58;
extern u32 lbl_801FFD60;
extern u32 lbl_801FFD64;
extern u32 lbl_801FFD70;
#pragma scheduling off
#pragma scheduling reset
void vidInit(void) {
    extern LN8012 lbl_801EE588[];
    extern LN8012 *lbl_801FFD78;
    extern LN8012 *lbl_801FFD74;
    int i;
    LN8012 *cur;
    LN8012 *prev;
    lbl_801FFD78 = lbl_801EE588;
    lbl_801FFD70 = 0;
    lbl_801FFD74 = 0;
    prev = 0;
    cur = lbl_801EE588;
    for (i = 0; i < 128; i++) {
        cur->prev = prev;
        if (prev != 0) {
            prev->next = cur;
        }
        prev = cur;
        cur++;
    }
    prev->next = 0;
}

void *get_vidlist(u32 arg0) {
    extern LN8012 *lbl_801FFD74;
    LN8012 *n;
    for (n = lbl_801FFD74; n != 0; n = n->next) {
        if (n->key == arg0) {
            return n;
        }
        if (n->key > arg0) {
            break;
        }
    }
    return 0;
}

#pragma pop

typedef struct LNode_8012CA0C { struct LNode_8012CA0C *next; struct LNode_8012CA0C *prev; s32 pad8; s32 c; } LNode_8012CA0C;
typedef struct { u8 pad[0xEC]; s32 ec; s32 f0; s32 f4; LNode_8012CA0C *f8; LNode_8012CA0C *fc; } Ent_8012CA0C;
typedef struct { u8 pad[0xEC]; s32 ec; s32 f0; u8 pad2[4]; LNode_8012CA0C *f8; LNode_8012CA0C *fc; u8 pad3[0x408 - 0x100]; } Slot_8012CA0C;
extern void voiceResetLastStarted(void *);
#define VALID_8012CA0C(x) ((u32)((x) + 0x10000) != 0xFFFF)
#define UNLINK_8012CA0C(f) \
    if ((f)->prev != NULL) { (f)->prev->next = (f)->next; } else { lbl_801FFD74 = (f)->next; } \
    if ((f)->next != NULL) { (f)->next->prev = (f)->prev; } \
    (f)->next = lbl_801FFD78; \
    if (lbl_801FFD78 != NULL) { lbl_801FFD78->prev = (f); } \
    (f)->prev = NULL; \
    lbl_801FFD78 = (f); \
    (f) = NULL;
void vidRemoveVoiceReferences(Ent_8012CA0C *e) {
    extern Slot_8012CA0C *lbl_801FFCE8;
    extern LNode_8012CA0C *lbl_801FFD74;
    extern LNode_8012CA0C *lbl_801FFD78;
    if (VALID_8012CA0C(e->f4)) {
        voiceResetLastStarted(e);
        if (VALID_8012CA0C(e->f0)) {
            lbl_801FFCE8[(u8)e->f0].ec = e->ec;
            if (VALID_8012CA0C(e->ec)) {
                lbl_801FFCE8[(u8)e->ec].f0 = e->f0;
            }
            UNLINK_8012CA0C(e->f8)
        } else if (VALID_8012CA0C(e->ec)) {
            e->f8->c = e->ec;
            lbl_801FFCE8[(u8)e->ec].f0 = -1;
            lbl_801FFCE8[(u8)e->ec].fc = e->fc;
            if (e->f8 != e->fc) {
                UNLINK_8012CA0C(e->f8)
            }
            e->f8 = NULL;
            e->fc = NULL;
        } else if (e->f8 != e->fc) {
            UNLINK_8012CA0C(e->f8)
            UNLINK_8012CA0C(e->fc)
        } else {
            UNLINK_8012CA0C(e->f8)
            e->fc = NULL;
        }
    }
}

typedef struct Node {
    struct Node *next;
    struct Node *prev;
    u32 key;
    s32 val;
} Node;
extern u16 lbl_801FFD7C;
typedef struct Ent {
    u8 prev;
    u8 next;
    u16 state;
} Ent;
typedef struct Link {
    u16 prev;
    u16 next;
} Link;
typedef struct Tbl {
    u8 unk_0[0x8C0];
    Ent ent[64];
    u8 head[0x100];
    Link link[64];
} Tbl;
s32 vidMakeRoot(void *arg0) {
    M2C_FIELD(arg0, void **, 0xFC) = (void *) M2C_FIELD(arg0, void **, 0xF8);
    return M2C_FIELD(M2C_FIELD(arg0, void **, 0xF8), s32 *, 8);
}

s32 vidMakeNew(void *arg0, u32 flag) {
    extern Node *lbl_801FFD74;
    extern Node *lbl_801FFD78;
    register unsigned long id;
    register Node *cur;
    register Node *prev;
    Node *n;
    do { id = lbl_801FFD70++; } while (id == -1);
    prev = NULL;
    cur = lbl_801FFD74;
    while (cur != NULL) {
        if (cur->key > id) {
            break;
        }
        if (cur->key == id) {
            do { id = lbl_801FFD70++; } while (id == -1);
        }
        prev = cur;
        cur = cur->next;
    }
    if ((n = lbl_801FFD78) == NULL) {
        return -1;
    }
    if ((lbl_801FFD78 = lbl_801FFD78->next) != NULL) {
        lbl_801FFD78->prev = NULL;
    }
    if (prev == NULL) {
        lbl_801FFD74 = n;
    } else {
        prev->next = n;
    }
    n->prev = prev;
    n->next = cur;
    if (cur != NULL) {
        cur->prev = n;
    }
    n->key = id;
    n->val = M2C_FIELD(arg0, s32 *, (u32)0xF4);
    M2C_FIELD(arg0, Node **, 0xFC) = flag ? n : NULL;
    M2C_FIELD(arg0, Node **, 0xF8) = n;
    if (flag) {
        return id;
    }
    return M2C_FIELD(arg0, s32 *, 0xF4);
}

s32 vidGetInternalId(u32 key) {
    extern Node *lbl_801FFD74;
    Node *n;
    if (key != -1) {
        n = lbl_801FFD74;
        while (n != NULL) {
            if (n->key == key) {
                goto found;
            }
            if (key < n->key) {
                break;
            }
            n = n->next;
        }
        n = NULL;
found:
        if (n != NULL) {
            return n->val;
        }
    }
    return -1;
}

void voiceRemovePriority(void *arg0) {
    extern u8 lbl_801EE588[];
    Tbl *t = (Tbl *) lbl_801EE588;
    Ent *e = &t->ent[M2C_FIELD(arg0, u32 *, 0xF4) & 0xFF];
    Link *l;
    if (e->state != 1) {
        return;
    }
    if (e->prev != 0xFF) {
        t->ent[e->prev].next = e->next;
    } else {
        t->head[M2C_FIELD(arg0, u8 *, 0x10C)] = e->next;
    }
    if (e->next != 0xFF) {
        t->ent[e->next].prev = e->prev;
    } else if (e->prev == 0xFF) {
        l = &t->link[M2C_FIELD(arg0, u8 *, 0x10C)];
        if (l->next != 0xFFFF) {
            t->link[l->next].prev = l->prev;
        } else {
            lbl_801FFD7C = l->prev;
        }
        if (l->prev != 0xFFFF) {
            t->link[l->prev].next = l->next;
        }
    }
    e->state = 0;
}

void hwSetPriority(s32, s32, s32);
typedef struct Obj {
    u8 unk_0[0xF4];
    u32 id;
    u8 unk_F8[0x14];
    u8 slot;
    u8 unk_10D[3];
    u32 word;
} Obj;
void voiceSetPriority(Obj *arg0, u8 arg1) {
    extern u8 lbl_801EE588[];
    Tbl *t = (Tbl *) lbl_801EE588;
    u32 raw = arg0->id;
    u8 id = raw;
    Ent *e = &t->ent[id];
    u16 cur;
    u16 p;
    u8 nx;
    if (e->state == 1) {
        if (arg0->slot == arg1) {
            return;
        }
        voiceRemovePriority(arg0);
    }
    e->state = 1;
    e->prev = 0xFF;
    nx = t->head[arg1];
    e->next = nx;
    if (nx != 0xFF) {
        t->ent[t->head[arg1]].prev = id;
    } else if (lbl_801FFD7C != 0xFFFF) {
        if (!(arg1 < lbl_801FFD7C)) {
            cur = lbl_801FFD7C;
            do {
                if (cur > arg1) {
                    break;
                }
                p = cur;
                cur = t->link[cur].prev;
            } while (cur != 0xFFFF);
            t->link[p].prev = arg1;
            t->link[arg1].next = p;
            t->link[arg1].prev = cur;
            if (cur != 0xFFFF) {
                t->link[cur].next = arg1;
            }
        } else {
            t->link[arg1].prev = lbl_801FFD7C;
            t->link[arg1].next = 0xFFFF;
            t->link[lbl_801FFD7C].next = arg1;
            lbl_801FFD7C = arg1;
        }
    } else {
        t->link[arg1].prev = 0xFFFF;
        t->link[arg1].next = 0xFFFF;
        lbl_801FFD7C = arg1;
    }
    t->head[arg1] = id;
    arg0->slot = arg1;
    hwSetPriority(arg0->id & 0xFF, (arg0->word >> 15 & 0xFFFFFF) | (arg1 << 24), arg0->id);
}

typedef struct Ent_D130 {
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
} Ent_D130;
typedef struct Lnk { u8 a; u8 next; u16 b; } Lnk;
typedef struct Grp { u16 next; u16 b; } Grp;
typedef struct Tbl_D130 {
    u8 pad0[0x8c0];
    Lnk lnk[0x40];
    u8 head[0x100];
    Grp grp[0x40];
    u8 pad1[0xec0 - 0xbc0];
    Lnk q[0x40];
} Tbl_D130;
extern u8 lbl_801FFCF0;
extern u8 lbl_801FFD7E;
extern u8 lbl_801FFD7F;
extern u8 lbl_801FFD80;
extern u8 lbl_801FFD81;
s32 voiceAllocate(u8 arg0, u8 arg1, u16 arg2, u8 arg3) {
    extern u8 lbl_801E19D8[];
    extern u8 lbl_801EE588[];
    extern u8 *lbl_801FFCE8;
    Tbl_D130 *tbl = (Tbl_D130 *)lbl_801EE588;
    s32 best, cnt;
    u32 flag, fl;
    u16 n;
    u8 e;
    Ent_D130 *p;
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
            p = &((Ent_D130 *)lbl_801FFCE8)[e];
            if (p->used == 0 && p->id == arg2) {
                cnt++;
                if (fl == 0 || arg3 == p->kind) {
                    if (((p->f118 & 2) ^ 0 | ((p->f114 & 0) ^ 0)) == 0) {
                        if (best != -1) {
                            if (p->pri < ((Ent_D130 *)lbl_801FFCE8)[best].pri) best = e;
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
                p = &((Ent_D130 *)lbl_801FFCE8)[e];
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
                p = &((Ent_D130 *)lbl_801FFCE8)[e];
                if (p->used == 0 && (fl == 0 || arg3 == p->kind)) {
                    if (((p->f118 & 2) ^ 0 | ((p->f114 & 0) ^ 0)) == 0) {
                        if (best != -1) {
                            if (((Ent_D130 *)lbl_801FFCE8)[best].pri > p->pri) best = e;
                        } else best = e;
                    }
                }
                e = tbl->lnk[e].next;
            }
            n = tbl->grp[n].next;
        }
        if (best == -1) goto fail;
    }
    if (((Ent_D130 *)lbl_801FFCE8)[best].minLvl > arg0) goto fail;
l64:
    if (best == -1) goto fail;
    if (tbl->q[best].b == 1) {
        Lnk *q = &tbl->q[best];
        if (q->a != 0xFF) tbl->q[q->a].next = q->next;
        else lbl_801FFD81 = q->next;
        if (q->next != 0xFF) tbl->q[q->next].a = q->a;
        if (best == lbl_801FFD80) lbl_801FFD80 = q->a;
        q->b = 0;
    } else if (((Ent_D130 *)lbl_801FFCE8)[best].kind != 0) lbl_801FFD7F--;
    else lbl_801FFD7E--;
    if (arg3 != 0) lbl_801FFD7F++;
    else lbl_801FFD7E++;
    return best;
fail:
    return -1;
}

typedef struct {
    u8 a;
    u8 b;
    u16 c;
} Ent_D578;
extern Ent_D578 lbl_801EF448[];
void voiceFree(u8 *arg0) {
    extern void macMakeInactive(void *, int);
    u32 idx;
    Ent_D578 *e;
    macMakeInactive(arg0, 2);
    voiceRemovePriority(arg0);
    *(s32 *)(arg0 + 0x34) = 0;
    arg0[0x10C] = 0;
    idx = *(u32 *)(arg0 + 0xF4) & 0xFF;
    e = &lbl_801EF448[idx];
    if (e->c == 0) {
        e->c = 1;
        if (lbl_801FFD81 != 0xFF) {
            e->b = 0xFF;
            e->a = lbl_801FFD80;
            lbl_801EF448[lbl_801FFD80].b = idx;
        } else {
            e->b = 0xFF;
            e->a = 0xFF;
            lbl_801FFD81 = idx;
        }
        lbl_801FFD80 = idx;
        if (arg0[0x11D] != 0) {
            lbl_801FFD7F -= 1;
        } else {
            lbl_801FFD7E -= 1;
        }
    }
    *(s32 *)(arg0 + 0xF4) = -1;
}

typedef struct { u8 a; u8 b; u16 c; } Ent_8012D65C;
typedef struct {
    u8 pad0[0x8C0];
    Ent_8012D65C ent[64];
    u8 head[0x100];
    u8 pad_AC0[0x400];
    Ent_8012D65C link[64];
} Tbl_8012D65C;
void synthInitAllocationAids(void) {
    extern Tbl_8012D65C lbl_801EE588;
    extern u8 lbl_801E19D8[];
    u32 i;
    u32 j;
    u32 k;
    u8 n = lbl_801E19D8[0x210];
    lbl_801EE588.head[0] = 0;
    for (i = 0; i < n; i++) {
        lbl_801EE588.link[i].a = i - 1;
        lbl_801EE588.link[i].b = i + 1;
        lbl_801EE588.link[i].c = 1;
    }
    lbl_801EE588.link[0].a = 0xFF;
    lbl_801EE588.link[lbl_801E19D8[0x210] - 1].b = 0xFF;
    lbl_801FFD81 = 0;
    lbl_801FFD80 = lbl_801E19D8[0x210] - 1;
    for (j = 0; j < lbl_801E19D8[0x210]; j++) {
        lbl_801EE588.ent[j].c = 0;
    }
    for (k = 0; k < 0x100; k++) {
        lbl_801EE588.head[k] = 0xFF;
    }
    lbl_801FFD7F = 0;
    lbl_801FFD7C = 0xFFFF;
    lbl_801FFD7E = 0;
}

typedef struct E98C {
    char pad0[0x34];
    u32 unk34;
    char pad38[0xF4 - 0x38];
    u32 unkF4;
    char padF8[0x11C - 0xF8];
    u8 unk11C;
    u8 unk11D;
    char pad11E[0x408 - 0x11E];
} E98C;
u32 hwIsActive(s32);
void hwBreak(s32);
s32 voiceBlock(s32 arg0) {
    extern E98C *lbl_801FFCE8;
    extern s32 voiceAllocate(s32, s32, s32, s32);
    extern void vidRemoveVoiceReferences(E98C *, s32);
    extern void macMakeInactive(E98C *, s32);
    extern void voiceSetPriority(E98C *, s32, s32);
    s32 i = voiceAllocate(arg0, 0xFF, 0xFFFF, 1);
    if ((u32)(i + 0x10000) != 0xFFFF) {
        lbl_801FFCE8[i].unk11C = 1;
        lbl_801FFCE8[i].unk11D = 1;
        vidRemoveVoiceReferences(&lbl_801FFCE8[i], lbl_801FFCE8[i].unk11D);
        lbl_801FFCE8[i].unkF4 = i | 0xFFFFFF00;
        if (hwIsActive(i) != 0) {
            hwBreak(i);
        }
        macMakeInactive(&lbl_801FFCE8[i], 2);
        lbl_801FFCE8[i].unk34 = 0;
        voiceSetPriority(&lbl_801FFCE8[i], arg0, lbl_801FFCE8[i].unk34);
    }
    return i;
}

typedef struct Obj8012DA74 {
    char pad0[0xF4];
    s32 unkF4;
    char padF8[0x11C - 0xF8];
    s8 unk11C;
    char pad11D[0x408 - 0x11D];
} Obj8012DA74;
void voiceUnblock(s32 arg0) {
    u32 hwIsActive(s32);
    void hwBreak(s32);
    void voiceFree(Obj8012DA74 *);
    extern Obj8012DA74 *lbl_801FFCE8;

    if ((u32) (arg0 + 0x10000) != 0xFFFF) {
        if (hwIsActive(arg0) != 0U) {
            hwBreak(arg0);
        }
        lbl_801FFCE8[arg0].unkF4 = arg0;
        voiceFree(&lbl_801FFCE8[arg0]);
        lbl_801FFCE8[arg0].unk11C = 0;
    }
}

typedef struct Obj408 {
    char pad0[0x34];
    u32 unk34;
    char pad38[0x110 - 0x38];
    s32 unk110;
    u32 unk114;
    u32 unk118;
    u8 unk11C;
} Obj408;
void streamKill(s32);
void hwRelease(s32);
void voiceKill(s32 arg0) {
    extern char *lbl_801FFCE8;
    extern void vidRemoveVoiceReferences(void *);
    extern void voiceFree(void *);
    Obj408 *p = (Obj408 *)(lbl_801FFCE8 + arg0 * 0x408);
    if (p->unk34 != 0) {
        vidRemoveVoiceReferences(p);
        *(u64 *)&p->unk114 &= ~3ULL;
        p->unk110 = 0;
        voiceFree(p);
    }
    if (p->unk11C != 0) {
        streamKill(arg0);
    }
    hwRelease(arg0);
}

static inline void clear408(s32 arg0) {
    extern char *lbl_801FFCE8;
    extern void vidRemoveVoiceReferences(void *);
    extern void voiceFree(void *);
    Obj408 *p = (Obj408 *)(lbl_801FFCE8 + arg0 * 0x408);
    if (p->unk34 != 0) {
        vidRemoveVoiceReferences(p);
        *(u64 *)&p->unk114 &= ~3ULL;
        p->unk110 = 0;
        voiceFree(p);
    }
    if (p->unk11C != 0) {
        streamKill(arg0);
    }
    hwRelease(arg0);
}

extern u8 lbl_801FFCC0;
s32 voiceKillSound(u32 arg0) {
    extern char *lbl_801FFCE8;
    extern void vidRemoveVoiceReferences(void *);
    extern void voiceFree(void *);
    extern u8 *get_vidlist();
    u32 v;
    u8 i;
    s32 ret = -1;
    if (lbl_801FFCC0 != 0) {
        u8 *t;
        if (arg0 + 0x10000 != 0xFFFF && (t = get_vidlist()) != 0) {
            v = *(u32 *)(t + 0xC);
        } else {
            v = -1;
        }
        while (v + 0x10000 != 0xFFFF) {
            u32 next;
            Obj408 *p;
            i = v;
            p = (Obj408 *)(lbl_801FFCE8 + i * 0x408);
            next = *(u32 *)((char *)p + 0xEC);
            if (v == *(u32 *)((char *)p + 0xF4)) {
                if (p->unk34 != 0) {
                    vidRemoveVoiceReferences(p);
                    *(u64 *)&p->unk114 &= ~3ULL;
                    p->unk110 = 0;
                    voiceFree(p);
                }
                if (p->unk11C != 0) {
                    streamKill(i);
                }
                hwRelease(i);
                ret = 0;
            }
            v = next;
        }
    }
    return ret;
}

typedef struct Obj408_DCA4 {
    char pad0[0x34];
    u32 unk34;
    char pad38[0xCA];
    u16 unk102;
    char pad104[0xC];
    s32 unk110;
    u32 unk114;
    u32 unk118;
    u8 unk11C;
    char pad11D[0x408 - 0x11D];
} Obj408_DCA4;
typedef struct Tbl_DCA4 { char pad[0x210]; u8 count; } Tbl_DCA4;
static inline void clear408_DCA4(Obj408_DCA4 *p, s32 i) {
    extern void vidRemoveVoiceReferences(void *);
    extern void voiceFree(void *);
    if (p->unk34 != 0) {
        vidRemoveVoiceReferences(p);
        *(u64 *)&p->unk114 &= ~3ULL;
        p->unk110 = 0;
        voiceFree(p);
    }
    if (p->unk11C != 0) {
        streamKill(i);
    }
    hwRelease(i);
}

void synthKillVoicesByMacroReferences(u16 *arg0) {
    extern Tbl_DCA4 lbl_801E19D8;
    extern Obj408_DCA4 *lbl_801FFCE8;
    u32 i;
    Obj408_DCA4 *p;
    s32 off;
    u16 k;
    u32 j;
    for (i = 0, off = 0; i < lbl_801E19D8.count; i++) {
        p = (Obj408_DCA4 *)((char *)lbl_801FFCE8 + off);
        if (p->unk34 == 0 && p->unk11C == 0) {
            clear408_DCA4(p, i);
        }
        off += 0x408;
    }
    while (*arg0 != 0xFFFF) {
        if (*arg0 & 0x8000) {
            for (k = *arg0 & 0x3FFF; k <= arg0[1]; k++) {
                for (j = 0, off = 0; j < lbl_801E19D8.count; j++) {
                    p = (Obj408_DCA4 *)((char *)lbl_801FFCE8 + off);
                    if (p->unk34 != 0 && k == p->unk102) {
                        clear408_DCA4(p, j);
                    }
                    off += 0x408;
                }
            }
            arg0 += 2;
        } else {
            for (j = 0, off = 0; j < lbl_801E19D8.count; j++) {
                p = (Obj408_DCA4 *)((char *)lbl_801FFCE8 + off);
                if (p->unk34 != 0 && *arg0 == p->unk102) {
                    clear408_DCA4(p, j);
                }
                off += 0x408;
            }
            arg0++;
        }
    }
}

extern u8 lbl_801EED88[][16];
extern u8 lbl_801EEE08[];
s32 voiceIsLastStarted(void *arg0) {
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

void voiceSetLastStarted(void *arg0) {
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

void voiceResetLastStarted(void *arg0) {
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

void voiceInitLastStarted(void) {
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
