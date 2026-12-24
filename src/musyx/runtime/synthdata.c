/* musyx/runtime/synthdata.c: 0x80127028-0x80128DD0. MusyX, the sound library; file and function names from the public MusyX source (AxioDL/musyx), whose compiled code matches (docs/library_functions.tsv). */
#include "common.h"

typedef struct Ent { s32 a; u16 id; u16 cnt; } Ent;
typedef struct Tbl { u8 pad[0x4600]; Ent ent[1]; } Tbl;
s32 dataInsertKeymap(u16 arg0, s32 arg1) {
    extern u8 lbl_801E3F30[];
    extern u16 lbl_801FFD0C;
    extern void hwDisableIrq();
    extern void hwEnableIrq(void);
    Tbl *t = (Tbl *)lbl_801E3F30;
    s32 i, n, j;
    Ent *p;
    hwDisableIrq();
    n = lbl_801FFD0C;
    p = t->ent;
    i = 0;
    while (i < n && p->id < arg0) {
        p++;
        i++;
    }
    if (i < n) {
        if (arg0 != t->ent[i].id) {
            if (lbl_801FFD0C < 0x100) {
                j = n - 1;
                p = (Ent *)((char *)t + j * 8);
                for (p = p + 0x8C0; j >= i; j--, p--) {
                    p[1] = p[0];
                }
                lbl_801FFD0C++;
            } else {
                hwEnableIrq();
                return 0;
            }
        } else {
            t->ent[i].cnt++;
            hwEnableIrq();
            return 0;
        }
    } else {
        if (lbl_801FFD0C < 0x100) {
            lbl_801FFD0C++;
        } else {
            hwEnableIrq();
            return 0;
        }
    }
    t->ent[i].id = arg0;
    t->ent[i].a = arg1;
    t->ent[i].cnt = 1;
    hwEnableIrq();
    return 1;
}

s32 dataRemoveKeymap(u16 arg0) {
    extern u8 lbl_801E3F30[];
    extern u16 lbl_801FFD0C;
    extern void hwDisableIrq();
    extern void hwEnableIrq(void);
    Tbl *t = (Tbl *)lbl_801E3F30;
    s32 i, n, cnt;
    Ent *p;
    hwDisableIrq();
    cnt = lbl_801FFD0C;
    p = t->ent;
    i = 0;
    while (i < cnt && arg0 != p->id) {
        p++;
        i++;
    }
    if (i != cnt) {
        if (--t->ent[i].cnt == 0) {
            n = i + 1;
            p = (Ent *)((char *)t + n * 8);
            for (p = p + 0x8C0; n < cnt; n++, p++) {
                p[-1] = p[0];
            }
            lbl_801FFD0C--;
            hwEnableIrq();
            return 1;
        }
    }
    hwEnableIrq();
    return 0;
}

typedef struct Ent_739C { s32 a; u16 id; u16 b; u16 cnt; } Ent_739C;
typedef struct Tbl_739C { u8 pad[0x4E00]; Ent_739C ent[256]; } Tbl_739C;
s32 dataInsertLayer(u16 arg0, s32 arg1, s16 arg2) {
    extern Tbl_739C lbl_801E3F30;
    extern u16 lbl_801FFD0E;
    extern void hwDisableIrq();
    extern void hwEnableIrq(void);
    register Tbl_739C *t = &lbl_801E3F30;
    Ent_739C *p;
    s32 i, j;
    hwDisableIrq();
    p = t->ent;
    i = 0;
    while (i < lbl_801FFD0E && p->id < arg0) {
        p += 1;
        i++;
    }
    if (i < lbl_801FFD0E) {
        if (arg0 != t->ent[i].id) {
            if (0x100 > lbl_801FFD0E) {
                j = lbl_801FFD0E - 1;
                p = (Ent_739C *)((char *)t + j * 12);
                for (p = p + 1664; j >= i; j--, p--) {
                    p[1] = p[0];
                }
                lbl_801FFD0E++;
            } else {
                hwEnableIrq();
                return 0;
            }
        } else {
            t->ent[i].cnt += 1;
            hwEnableIrq();
            return 0;
        }
    } else {
        if (lbl_801FFD0E < 0x100) {
            lbl_801FFD0E++;
        } else {
            hwEnableIrq();
            return 0;
        }
    }
    t->ent[i].id = arg0;
    t->ent[i].a = arg1;
    t->ent[i].b = arg2;
    t->ent[i].cnt = 1;
    hwEnableIrq();
    return 1;
}

typedef struct { u32 a; u16 id; u16 pad6; u16 cnt; u16 padA; } Ent801275E4;
typedef struct { u8 pad[0x4E00]; Ent801275E4 ents[1]; } Grp801275E4;
s32 dataRemoveLayer(u16 id) {
    extern Grp801275E4 lbl_801E3F30;
    extern u16 lbl_801FFD0E;
    extern void hwDisableIrq();
    extern void hwEnableIrq(void);
    s32 i;
    s32 j;
    s32 n;
    Ent801275E4 *p;
    Grp801275E4 *g = &lbl_801E3F30;
    hwDisableIrq();
    n = lbl_801FFD0E;
    i = 0;
    p = g->ents;
    while (i < n && id != p->id) {
        p++;
        i++;
    }
    if (i != n) {
        if (--g->ents[i].cnt == 0) {
            j = i + 1;
            p = (Ent801275E4 *)((char *)g + j * 12);
            for (p = p + 0x680; j < n; j++, p++) {
                p[-1] = *p;
            }
            lbl_801FFD0E--;
            hwEnableIrq();
            return 1;
        }
    }
    hwEnableIrq();
    return 0;
}

typedef struct Tbl_77B0 { u8 pad[0x600]; Ent ent[1]; } Tbl_77B0;
s32 dataInsertCurve(u16 arg0, s32 arg1) {
    extern u8 lbl_801E3F30[];
    extern u16 lbl_801FFD0A;
    extern void hwDisableIrq();
    extern void hwEnableIrq(void);
    Tbl_77B0 *t = (Tbl_77B0 *)lbl_801E3F30;
    s32 i, n, j;
    Ent *p;
    hwDisableIrq();
    n = lbl_801FFD0A;
    p = t->ent;
    i = 0;
    while (i < n && p->id < arg0) {
        p++;
        i++;
    }
    if (i < n) {
        if (arg0 != t->ent[i].id) {
            if (lbl_801FFD0A < 0x800) {
                j = n - 1;
                p = (Ent *)((char *)t + j * 8);
                for (p = p + 0xC0; j >= i; j--, p--) {
                    p[1] = p[0];
                }
                lbl_801FFD0A++;
            } else {
                hwEnableIrq();
                return 0;
            }
        } else {
            hwEnableIrq();
            t->ent[i].cnt++;
            return 0;
        }
    } else {
        if (lbl_801FFD0A < 0x800) {
            lbl_801FFD0A++;
        } else {
            hwEnableIrq();
            return 0;
        }
    }
    t->ent[i].id = arg0;
    t->ent[i].a = arg1;
    t->ent[i].cnt = 1;
    hwEnableIrq();
    return 1;
}

typedef struct Ent801279A8 { u32 w0; u16 id; u16 cnt; } Ent801279A8;
typedef struct Grp801279A8 { u8 pad[0x600]; Ent801279A8 ents[1]; } Grp801279A8;
s32 dataRemoveCurve(u16 arg0) {
    extern Grp801279A8 lbl_801E3F30;
    extern u16 lbl_801FFD0A;
    extern void hwDisableIrq();
    extern void hwEnableIrq(void);
    Grp801279A8 *g = &lbl_801E3F30;
    Ent801279A8 *p;
    s32 i;
    s32 n;
    s32 j;
    hwDisableIrq();
    n = lbl_801FFD0A;
    p = g->ents;
    i = 0;
    while (i < n && arg0 != p->id) { p++; i++; }
    if (i != n) {
        if (--g->ents[i].cnt == 0) {
            j = i + 1;
            p = (Ent801279A8 *)((char *)g + j * 8);
            for (p = p + 0xC0; j < n; j++, p++) {
                p[-1] = *p;
            }
            lbl_801FFD0A--;
            hwEnableIrq();
            return 1;
        }
    }
    hwEnableIrq();
    return 0;
}

typedef struct Ent80127B2C { u16 id; u16 flag; u8 pad[0x1C]; } Ent80127B2C;
typedef struct Grp80127B2C { Ent80127B2C *ents; s32 arg; u16 count; u16 pad; } Grp80127B2C;
s32 dataInsertSDir(Ent80127B2C *ents, s32 arg) {
    extern Grp80127B2C lbl_801E3F30[];
    extern u16 lbl_801FFD08;
    extern void hwDisableIrq(void);
    extern void hwEnableIrq(void);
    Grp80127B2C *base = lbl_801E3F30;
    Grp80127B2C *g;
    s32 i;
    u16 n;
    u16 j;
    Ent80127B2C *e;
    g = base;
    i = 0;
    while (i < lbl_801FFD08 && g->ents != ents) {
        g++;
        i++;
    }
    if (i == lbl_801FFD08) {
        if (lbl_801FFD08 < 0x80) {
            e = ents;
            n = 0;
            while (e->id != 0xFFFF) {
                n++;
                e++;
            }
            hwDisableIrq();
            e = ents;
            for (j = 0; j < n; j++) {
                s32 k;
                g = base;
                for (k = 0; k < lbl_801FFD08; k++, g++) {
                    Ent80127B2C *p = g->ents;
                    u16 m;
                    for (m = 0; m < g->count; m++, p++) {
                        if (e->id == p->id) goto found;
                    }
                }
            found:
                if (k != lbl_801FFD08) {
                    e->flag = 0xFFFF;
                } else {
                    e->flag = 0;
                }
                e++;
            }
            g = base + lbl_801FFD08;
            ((Grp80127B2C *)((char *)base + lbl_801FFD08 * 12))->ents = ents;
            g->count = n;
            g->arg = arg;
            lbl_801FFD08++;
            hwEnableIrq();
            return 1;
        }
        return 0;
    }
    return 1;
}

typedef struct Item { u16 a; u16 b; u8 pad[0x1C]; } Item;
typedef struct Slot { Item *items; s32 unk4; u16 cnt; u16 pad; } Slot;
s32 dataRemoveSDir(Item *arg0) {
    extern Slot lbl_801E3F30[];
    extern u16 lbl_801FFD08;
    extern void hwDisableIrq(void);
    extern void hwEnableIrq(void);
    Slot *tbl;
    s32 i;
    Slot *s;
    Item *p;
    s32 j;
    s32 k;
    Item *q;
    s = tbl = lbl_801E3F30;
    for (i = 0; i < lbl_801FFD08 && s->items != arg0; s++, i++) {
    }
    if (i != lbl_801FFD08) {
        hwDisableIrq();
        for (p = arg0; p->a != 0xFFFF; p++) {
            if (p->b != 0xFFFF && p->b != 0) {
                break;
            }
        }
        if (p->a == 0xFFFF) {
            for (p = arg0; p->a != 0xFFFF; p++) {
                if (p->b == 0xFFFF) {
                    continue;
                }
                s = tbl;
                for (j = 0; j < lbl_801FFD08; s++, j++) {
                    if (s->items == arg0) {
                        continue;
                    }
                    q = s->items;
                    for (k = 0; k < s->cnt; q++, k++) {
                        if (p->a == q->a && q->b == 0xFFFF) {
                            s->items[k].b = 0;
                            break;
                        }
                    }
                    if (k != s->cnt) {
                        break;
                    }
                }
            }
            for (p = arg0; p->a != 0xFFFF; p++) {
                p->b = 0;
            }
            for (j = i + 1; j < lbl_801FFD08; j++) {
                lbl_801E3F30[j - 1] = lbl_801E3F30[j];
            }
            lbl_801FFD08--;
            hwEnableIrq();
            return 1;
        }
    }
    hwEnableIrq();
    return 0;
}

typedef struct Ent80127F58 { u16 id; u16 cnt; s32 pad4; s32 unk8; u8 data[0x14]; } Ent80127F58;
typedef struct Grp80127F58 { Ent80127F58 *ents; s32 a; s32 b; } Grp80127F58;
void hwSaveSample(void **, s32 *);
s32 dataAddSampleReference(u16 id) {
    extern Grp80127F58 lbl_801E3F30[];
    extern u16 lbl_801FFD08;
    u32 i;
    Ent80127F58 *found = NULL;
    for (i = 0; i < lbl_801FFD08; i++) {
        Ent80127F58 *e = lbl_801E3F30[i].ents;
        while (e->id != 0xFFFF) {
            if (e->id == id && e->cnt != 0xFFFF) {
                found = e;
                goto done;
            }
            e++;
        }
    }
done:
    if (found->cnt == 0) {
        void *p;
        found->unk8 = found->pad4 + lbl_801E3F30[i].a;
        p = found->data;
        hwSaveSample(&p, &found->unk8);
    }
    found->cnt++;
    return 1;
}

#pragma push
typedef struct Ent80128030 { u16 id; u16 cnt; s32 pad4; s32 unk8; u8 data[0x14]; } Ent80128030;
typedef struct Grp80128030 { Ent80128030 *ents; s32 a; s32 b; } Grp80128030;
void hwRemoveSample(void *, s32);
#pragma scheduling off
s32 dataRemoveSampleReference(u16 id) {
    extern Grp80128030 lbl_801E3F30[];
    extern u16 lbl_801FFD08;
    u32 i;
    u32 n = lbl_801FFD08;
    for (i = 0; i < n; i++) {
        Ent80128030 *e = lbl_801E3F30[i].ents;
        while (e->id != 0xFFFF) {
            if (e->id == id && e->cnt != 0xFFFF) {
                e->cnt--;
                if (e->cnt == 0) {
                    hwRemoveSample(e->data, e->unk8);
                }
                return 1;
            }
            e++;
        }
    }
    return 0;
}

#pragma scheduling reset
#pragma pop

typedef struct Ent801280C8 {
    u16 id;
    u16 count;
    u8 *data;
} Ent801280C8;
typedef struct Grp801280C8 {
    u8 pad[0xA200];
    Ent801280C8 ents[128];
} Grp801280C8;
s32 dataInsertFX(u16 arg0, u8 *arg1, u16 arg2) {
    extern Grp801280C8 lbl_801E3F30;
    extern u16 lbl_801FFD12;
    extern void hwDisableIrq(void);
    extern void hwEnableIrq(void);
    Grp801280C8 *g = &lbl_801E3F30;
    Ent801280C8 *e = g->ents;
    s32 i = 0;

    while (i < lbl_801FFD12 && arg0 != e->id) {
        e++;
        i++;
    }
    if (i == lbl_801FFD12 && lbl_801FFD12 < 0x80) {
        hwDisableIrq();
        e = (Ent801280C8 *)((u8 *)g + 0x10000) + lbl_801FFD12;
        e[-0xBC0].id = arg0;
        e[-0xBC0].count = arg2;
        e[-0xBC0].data = arg1;
        i = arg2;
        while (i > 0) {
            arg1[9] = 0x1F;
            arg1 += 10;
            i--;
        }
        lbl_801FFD12++;
        hwEnableIrq();
        return 1;
    }
    return 0;
}

typedef struct Ent801281F0 {
    u16 id;
    u16 count;
    u8 *data;
} Ent801281F0;
extern Ent801281F0 lbl_801EE130[];
s32 dataRemoveFX(u16 arg0) {
    extern u16 lbl_801FFD12;
    extern void hwDisableIrq(void);
    extern void hwEnableIrq(void);
    s32 i = 0;
    s32 j;

    while (i < lbl_801FFD12 && arg0 != lbl_801EE130[i].id) {
        i++;
    }
    if (i != lbl_801FFD12) {
        hwDisableIrq();
        for (j = i + 1; j < lbl_801FFD12; j++) {
            lbl_801EE130[j - 1] = lbl_801EE130[j];
        }
        lbl_801FFD12--;
        hwEnableIrq();
        return 1;
    }
    return 0;
}

typedef struct { u16 count; u16 start; } IdxEnt;
typedef struct { s32 val; u16 key; u16 cnt; } CacheEnt;
typedef struct {
    u8 pad[0x5A00];
    IdxEnt idx[512];
    CacheEnt ent[0x800];
} Cache;
s32 dataInsertMacro(u16 key, s32 val) {
    extern Cache lbl_801E3F30;
    extern u16 lbl_801FFD10;
    extern void hwDisableIrq();
    extern void hwEnableIrq();
    Cache *c = &lbl_801E3F30;
    IdxEnt *ix;
    u16 n;
    s32 s;
    s32 pos;
    s32 i;
    s32 j;
    IdxEnt *ip;
    CacheEnt *e;

    hwDisableIrq();
    ix = &c->idx[(key >> 6) & 0x3FF];
    n = ix->count;
    if (n == 0) {
        s = lbl_801FFD10;
        ix->start = s;
        pos = s;
    } else {
        s = ix->start;
        e = c->ent;
        i = 0;
        while (i < n && e[s + i].key < key) {
            i++;
        }
        if (i < n) {
            pos = s + i;
            if (key == e[pos].key) {
                e[pos].cnt++;
                hwEnableIrq();
                return 0;
            }
        } else {
            pos = s + i;
        }
    }
    if (lbl_801FFD10 < 0x800) {
        ip = c->idx;
        for (i = 0; i < 512; i++) {
            if (ip[i].start > s) {
                ip[i].start++;
            }
        }
        e = c->ent;
        for (j = lbl_801FFD10 - 1; j >= pos; j--) {
            e[j + 1] = e[j];
        }
        e[pos].key = key;
        e[pos].val = val;
        e[pos].cnt = 1;
        c->idx[(key >> 6) & 0x3FF].count++;
        lbl_801FFD10++;
        hwEnableIrq();
        return 1;
    }
    hwEnableIrq();
    return 0;
}

typedef struct E8665C { u16 a; u16 b; u16 id; u16 cnt; } E8665C;
typedef struct B8665C { u16 n; u16 start; } B8665C;
typedef struct T8665C { u8 pad[0x5A00]; B8665C bk[0x200]; E8665C ents[1]; } T8665C;
s32 dataRemoveMacro(u16 id) {
    extern E8665C lbl_801E3F30[];
    extern u16 lbl_801FFD10;
    extern void hwDisableIrq(void);
    extern void hwEnableIrq(void);
    T8665C *t = (T8665C *)lbl_801E3F30;
    B8665C *b;
    hwDisableIrq();
    b = &t->bk[(id >> 6) & 0x3FF];
    if (b->n != 0) {
        s32 start = b->start;
        s32 n = b->n;
        s32 i = 0;
        while (i < n && id != t->ents[start + i].id) i++;
        if (i < n) {
            s32 k = start + i;
            if (--t->ents[k].cnt == 0) {
                s32 j;
                E8665C *p;
                for (j = k + 1, p = &t->ents[j]; j < lbl_801FFD10; j++, p++) {
                    p[-1] = p[0];
                }
                for (j = 0; j < 0x200; j++) {
                    if (t->bk[j].start > start) t->bk[j].start--;
                }
                b->n--;
                lbl_801FFD10--;
            }
        }
    }
    hwEnableIrq();
    return 0;
}

s32 maccmp(void *arg0, void *arg1) {
    return M2C_FIELD(arg0, u16 *, 4) - M2C_FIELD(arg1, u16 *, 4);
}

typedef struct { s32 a; s16 b; } Unk1C;
extern s32 lbl_801FFD14;
extern s32 lbl_801FFD18;
extern Unk1C lbl_801FFD1C;
extern s32 *lbl_801FFD24;
s32 dataGetMacro(u16 arg0) {
    extern char lbl_801E3F30[];
    extern s32 *sndBSearch(Unk1C *, char *, u16, s32, s32 (*)(void *, void *));
    u32 n;
    lbl_801FFD18 = (arg0 >> 6) & 0x3FF;
    n = *(u16 *)(lbl_801E3F30 + 0x5A00 + lbl_801FFD18 * 4);
    if (n != 0) {
        lbl_801FFD14 = *(u16 *)(lbl_801E3F30 + 0x5A02 + lbl_801FFD18 * 4);
        lbl_801FFD1C.b = arg0;
        if ((lbl_801FFD24 = sndBSearch(&lbl_801FFD1C, lbl_801E3F30 + 0x6200 + lbl_801FFD14 * 8, n, 8, maccmp)) != NULL) {
            return *lbl_801FFD24;
        }
    }
    return 0;
}

s32 smpcmp(u16 *arg0, u16 *arg1) {
    return *arg0 - *arg1;
}

typedef struct { s32 a; s32 b; u16 n; u16 pad; } G801289AC;
typedef struct { u16 pad0; u16 id; s32 pad4; s32 unk8; s32 d0; u32 d1; s32 d2; s32 d3; u32 unk1C; } R801289AC;
typedef struct { G801289AC arr[3541]; s32 pad; u16 key; } T801289AC;
extern T801289AC lbl_801E3F30_t;
#define lbl_801E3F30_decl
extern R801289AC *lbl_801FFD28;
extern s32 *lbl_801FFD2C;
s32 dataGetSample(s16 arg0, s32 *out) {
    extern char lbl_801E3F30[];
    extern u16 lbl_801FFD08;
    extern void *sndBSearch(void *, void *, u16, s32, s32 (*)(u16 *, u16 *));
    s32 i;
    T801289AC *b = (T801289AC *)lbl_801E3F30;
    b->key = arg0;
    for (i = 0; i < lbl_801FFD08; i++) {
        if ((lbl_801FFD28 = sndBSearch(&b->key, (void *)b->arr[i].a, b->arr[i].n, 0x20, smpcmp)) != NULL && lbl_801FFD28->id != 0xFFFF) {
            lbl_801FFD2C = &lbl_801FFD28->d0;
            out[0] = lbl_801FFD2C[0];
            out[1] = lbl_801FFD28->unk8;
            out[3] = 0;
            out[5] = lbl_801FFD2C[2];
            out[4] = lbl_801FFD2C[1] & 0xFFFFFF;
            out[6] = lbl_801FFD2C[3];
            *(u8 *)&out[7] = (u32)lbl_801FFD2C[1] >> 24;
            if (lbl_801FFD28->unk1C != 0) {
                out[2] = lbl_801FFD28->unk1C + b->arr[i].a;
            }
            return 0;
        }
    }
    return -1;
}

s32 curvecmp(void *arg0, void *arg1) {
    return M2C_FIELD(arg0, u16 *, 4) - M2C_FIELD(arg1, u16 *, 4);
}

typedef struct { s32 a; s16 b; } Unk30;
extern Unk30 lbl_801FFD30;
extern char lbl_801E4530[];
extern s32 *lbl_801FFD38;
s32 dataGetCurve(s16 arg0) {
    extern u16 lbl_801FFD0A;
    extern void curvecmp(void);
    extern s32 *sndBSearch(Unk30 *, char *, u16, s32, void (*)(void));
    lbl_801FFD30.b = arg0;
    if ((lbl_801FFD38 = sndBSearch(&lbl_801FFD30, lbl_801E4530, lbl_801FFD0A, 8, curvecmp)) != NULL) {
        return *lbl_801FFD38;
    }
    return 0;
}

extern Unk30 lbl_801FFD3C;
extern char lbl_801E8530[];
extern s32 *lbl_801FFD44;
s32 dataGetKeymap(s16 arg0) {
    extern u16 lbl_801FFD0C;
    extern void curvecmp(void);
    extern s32 *sndBSearch(Unk30 *, char *, u16, s32, void (*)(void));
    lbl_801FFD3C.b = arg0;
    if ((lbl_801FFD44 = sndBSearch(&lbl_801FFD3C, lbl_801E8530, lbl_801FFD0C, 8, curvecmp)) != NULL) {
        return *lbl_801FFD44;
    }
    return 0;
}

s32 layercmp(void *arg0, void *arg1) {
    return M2C_FIELD(arg0, u16 *, 4) - M2C_FIELD(arg1, u16 *, 4);
}

typedef struct {
    char pad0[0x4E00];
    char unk_4E00[0xA620 - 0x4E00];
    char unk_A620[4];
    s16 unk_A624;
} Unk3F30;
extern u16 *lbl_801FFD48;
s32 dataGetLayer(s16 arg0, u16 *arg1) {
    extern Unk3F30 lbl_801E3F30;
    extern u16 lbl_801FFD0E;
    extern u16 *sndBSearch(void *, void *, u16, s32, s32 (*)(void *, void *), void *);
    Unk3F30 *g = &lbl_801E3F30;
    g->unk_A624 = arg0;
    if ((lbl_801FFD48 = sndBSearch(g->unk_A620, g->unk_4E00, lbl_801FFD0E, 12, layercmp, g)) != NULL) {
        *arg1 = lbl_801FFD48[3];
        return *(s32 *)lbl_801FFD48;
    }
    return 0;
}

s32 fxcmp(u16 *arg0, u16 *arg1) {
    return *arg0 - *arg1;
}

typedef struct { u16 unk0; u16 unk2; void *unk4; } E80128C44;
typedef struct {
    char pad0[0xA200];
    E80128C44 arr[0x80];
    char pad1[0xA62C - 0xA200 - 0x80 * 8];
    s16 unk_A62C;
} Unk3F30C;
void *dataGetFX(s16 arg0) {
    extern Unk3F30C lbl_801E3F30;
    extern u16 lbl_801FFD12;
    extern void *sndBSearch(void *, void *, u16, s32, s32 (*)(u16 *, u16 *));
    s32 i;
    void *r;
    Unk3F30C *g = &lbl_801E3F30;
    g->unk_A62C = arg0;
    for (i = 0; i < lbl_801FFD12; i++) {
        r = sndBSearch(&g->unk_A62C, g->arr[i].unk4, g->arr[i].unk2, 10, fxcmp);
        if (r != NULL) {
            return r;
        }
    }
    return NULL;
}

typedef struct { s16 a, b; } P80128CEC;
extern P80128CEC lbl_801E9930[];
extern void hwInitSampleMem(void);
void dataInit(void) {
    extern s16 lbl_801FFD08;
    extern s16 lbl_801FFD0A;
    extern s16 lbl_801FFD0C;
    extern s16 lbl_801FFD0E;
    extern s16 lbl_801FFD10;
    extern s16 lbl_801FFD12;
    s32 i;
    s32 j;
    lbl_801FFD08 = 0;
    lbl_801FFD0A = 0;
    lbl_801FFD0C = 0;
    lbl_801FFD0E = 0;
    lbl_801FFD12 = 0;
    lbl_801FFD10 = 0;
    for (i = 0, j = 0; i < 0x200; i++) {
        lbl_801E9930[i].a = 0;
        lbl_801E9930[i].b = 0;
    }
    hwInitSampleMem();
}
