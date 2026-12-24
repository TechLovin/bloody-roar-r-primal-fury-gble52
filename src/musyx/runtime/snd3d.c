/* musyx/runtime/snd3d.c: 0x80132C10-0x8013429C. MusyX, the sound library; file and function names from the public MusyX source (AxioDL/musyx), whose compiled code matches (docs/library_functions.tsv). */
#include "common.h"

typedef struct NodeA80132C10 {
    struct NodeA80132C10 *next;
    u8 pad4[0xC];
    f32 x, y, z;
} NodeA80132C10;
typedef struct NodeB80132C10 {
    struct NodeB80132C10 *next;
    u8 pad4[0x8];
    f32 x, y, z;
    f32 avg;
    u8 flag;
} NodeB80132C10;
void UpdateRoomDistances(void) {
    extern NodeA80132C10 *lbl_801FFDD8;
    extern NodeB80132C10 *lbl_801FFDDC;
    extern f32 lbl_802019E0;
    NodeA80132C10 *a;
    NodeB80132C10 *b;
    u32 count = 0;
    for (a = lbl_801FFDD8; a != 0; a = a->next) count++;
    if (count != 0) {
        for (b = lbl_801FFDDC; b != 0; b = b->next) {
            if (b->flag != 0xFF) {
                f32 dz;
                f32 dx;
                f32 dy;
                f32 sum = lbl_802019E0;
                for (a = lbl_801FFDD8; a != 0; a = a->next) {
                    f32 d, e, f;
                    dx = b->x - a->x;
                    dy = b->y - a->y;
                    dz = b->z - a->z;
                    d = dx * dx;
                    e = dy * dy;
                    f = dz * dz;
                    sum += f + (d + e);
                }
                b->avg = sum / (f32)count;
            }
        }
    }
}

typedef struct NodeA {
    struct NodeA *next;
    u32 unk4;
    struct NodeB *owner;
    f32 pad0C;
    f32 x, y, z;
} NodeA;
typedef struct NodeB {
    struct NodeB *next;
    u32 unk4;
    u32 flags;
    f32 x, y, z;
    f32 avg;
    u8 id;
    u8 pad1D[3];
    void (*cbA)(u8, s32);
    void (*cbB)(u8);
    s32 arg;
    u32 vol;
} NodeB;
typedef struct NodeC {
    struct NodeC *next;
    u32 unk4;
    struct NodeB *owner;
    u32 unkC;
    u32 flags;
    u8 pad14[0x28];
    s32 handle;
} NodeC;
extern f32 lbl_802019F4;
extern void synthActivateStudio(u8, s32, s32);
extern void synthDeactivateStudio(u8);
extern f64 lbl_802019E8;
void CheckRoomStatus(void) {
    extern NodeC *lbl_801FFDD4;
    extern NodeA *lbl_801FFDD8;
    extern NodeB *lbl_801FFDDC;
    extern u32 lbl_801FFDE4;
    extern u8 lbl_801FFDE8;
    extern u8 lbl_801FFDE9;
    extern void synthSendKeyOff(s32);
    NodeA *a;
    f32 max;
    NodeB *best;
    NodeB *b;
    NodeC *d;
    u32 count;
    u8 found;
    f32 sum;
    NodeB *c;

    UpdateRoomDistances();
    count = 0;
    for (a = lbl_801FFDD8; a != 0; a = a->next) count++;
    if (count == 0) return;
    for (b = lbl_801FFDDC; b != 0; b = b->next) {
        if (b->id == 0xFF) {
            sum = 0.0f;
            for (a = lbl_801FFDD8; a != 0; a = a->next) {
                f32 dx = b->x - a->x;
                f32 dy = b->y - a->y;
                f32 dz = b->z - a->z;
                f32 e = dx * dx;
                f32 g = dz * dz;
                register f32 h = dy * dy;
                sum += g + (e + h);
            }
            sum = sum / (f32)count;
            found = 0;
            for (a = lbl_801FFDD8; a != 0; a = a->next) {
                if ((u32)a->owner == (u32)b) {
                    found = 1;
                    break;
                }
            }
            {
                u32 mask = ~(-1 << lbl_801FFDE9);
                if (mask != (mask & lbl_801FFDE4)) {
                    u32 i;
                    for (i = 0; i < lbl_801FFDE9; i++) {
                        if (!(lbl_801FFDE4 & (1 << i))) break;
                    }
                    lbl_801FFDE4 |= 1 << i;
                    b->id = i + lbl_801FFDE8;
                    goto setup;
                }
            }
            max = -1.0f;
            for (c = lbl_801FFDDC; c != 0; c = c->next) {
                if (c->id != 0xFF && max < c->avg) {
                    max = c->avg;
                    best = c;
                }
            }
            if (found || max > sum) {
                for (d = lbl_801FFDD4; d != 0; d = d->next) {
                    if ((u32)d->owner == (u32)best) {
                        synthSendKeyOff(d->handle);
                        d->flags |= 0x80000;
                        d->handle = -1;
                    }
                }
                if (best->cbB != 0) best->cbB(best->id);
                synthDeactivateStudio(best->id);
                b->id = best->id;
                best->id = 0xFF;
                best->flags = 0;
setup:
                b->avg = sum;
                b->vol = found ? 0x7F0000 : 0;
                if ((1.0f / 0x7F0000) * (f32)b->vol >= 0.5) synthActivateStudio(b->id, 1, 0);
                else synthActivateStudio(b->id, 0, 0);
                if (b->cbA != 0) b->cbA(b->id, b->arg);
            }
        } else {
            if (b->flags & 0x80000000) {
                b->vol += 0x40000;
                if (b->vol >= 0x7F0000) {
                    b->vol = 0x7F0000;
                    b->flags &= 0x7FFFFFFF;
                }
                if ((1.0f / 0x7F0000) * (f32)b->vol >= 0.5) synthActivateStudio(b->id, 1, 0);
                else synthActivateStudio(b->id, 0, 0);
            }
            if (b->flags & 0x40000000) {
                b->vol -= 0x40000;
                if ((s32)b->vol >= 0) {
                    b->vol = 0;
                    b->flags &= 0xBFFFFFFF;
                }
                if ((1.0f / 0x7F0000) * (f32)b->vol >= 0.5) synthActivateStudio(b->id, 1, 0);
                else synthActivateStudio(b->id, 0, 0);
            }
        }
    }
}

typedef struct Ref {
    u8 pad[0x1c];
    u8 id;
} Ref;
typedef struct Node {
    struct Node* next;
    u8 pad4[0x10];
    f32 scale;
    u8 unk18[4];
    u8 unk1C;
    u8 unk1D;
    u8 pad1E[2];
    Ref* a;
    Ref* b;
    u32 flags;
    u8 pad2C[8];
    u8 col[4];
} Node;
extern void synthAddStudioInput(u8, void*);
extern void synthRemoveStudioInput(u8, void*);
void CheckDoorStatus(void) {
    extern Node* lbl_801FFDE0;
    Node* n;
    for (n = lbl_801FFDE0; n != NULL; n = n->next) {
        if (!(n->flags & 0x80000000)) {
            if (n->a->id != 0xFF && n->b->id != 0xFF) {
                f32 s = n->scale;
                u8 r = 127.0f * s;
                n->col[1] = n->unk1C * s;
                n->col[2] = 0;
                n->col[0] = r;
                if (n->flags & 1) {
                    n->col[3] = n->b->id;
                    synthAddStudioInput(n->a->id, n->col);
                } else {
                    n->col[3] = n->a->id;
                    synthAddStudioInput(n->b->id, n->col);
                }
                n->flags |= 0x80000000;
            }
        } else {
            u8 r4 = n->a->id;
            if (r4 == 0xFF || n->b->id == 0xFF) {
                if ((r4 != 0xFF && r4 == n->unk1D) || (n->b->id != 0xFF && n->b->id == n->unk1D)) {
                    synthRemoveStudioInput(n->unk1D, n->col);
                }
                n->flags &= 0x7FFFFFFF;
            } else {
                f32 s = n->scale;
                u8 r = 127.0f * s;
                n->col[1] = n->unk1C * s;
                n->col[2] = 0;
                n->col[0] = r;
            }
        }
    }
}

#pragma push
#pragma fp_contract off
typedef struct NodeB_328C {
    struct NodeB_328C *next;
    u8 pad4[8];
    u32 flags;
    f32 pos[3];
    u8 pad1C[4];
    f32 vel[3];
    u8 pad2C[0x24];
    f32 mtx[12];
    f32 m80, m84, m88, m8C;
} NodeB_328C;
extern const f64 lbl_80201A08;
extern const f32 lbl_80201A10;
void salApplyMatrix(f32 *m, f32 *v, f32 *out);
void salNormalizeVector(f32 *v);
static inline f32 my_sqrtf(f32 x) {
    extern const f32 lbl_802019E0;
    extern const f64 lbl_802019F8;
    volatile f32 y;
    f64 r;
    if (!(x > lbl_802019E0)) {
        return x;
    }
    r = __frsqrte(x);
    r = lbl_802019F8 * r * (lbl_80201A08 - ((f64)x * (r * r)));
    r = lbl_802019F8 * r * (lbl_80201A08 - ((f64)x * (r * r)));
    r = lbl_802019F8 * r * (lbl_80201A08 - ((f64)x * (r * r)));
    y = (f32)((f64)x * r);
    return y;
}

#define RSQ(res, d) do { \
    volatile f32 yv; \
    f64 r = __frsqrte(d); \
    r = C1 * r * (C2 - ((f64)(d) * (r * r))); \
    r = C1 * r * (C2 - ((f64)(d) * (r * r))); \
    r = C1 * r * (C2 - ((f64)(d) * (r * r))); \
    yv = (f32)((f64)(d) * r); \
    res = yv; \
} while (0)
void CalcEmitter(u8 *o, f32 *a1, f32 *a2, f32 *a3, f32 *a4, f32 *a5) {
    extern NodeB_328C *lbl_801FFDD8;
    extern const f32 lbl_802019E0;
    extern const f32 lbl_802019F0;
    extern const f64 lbl_802019F8;
    extern const f32 lbl_80201A04;
    f32 sp48[3];
    f32 Z, One, H;
    f64 C1, C2;
    f32 sumA, sumB, sumC;
    u32 n = 0;
    NodeB_328C *p;
    Z = lbl_802019E0;
    sumC = Z;
    *a1 = Z;
    One = lbl_80201A04;
    sumB = sumC;
    *a2 = One;
    sumA = sumB;
    p = lbl_801FFDD8;
    H = lbl_80201A10;
    C1 = lbl_802019F8;
    C2 = lbl_80201A08;
    for (; p != 0; p = p->next, n++) {
        f32 dx = *(f32 *)(o + 0x14) - p->pos[0];
        f32 dy = *(f32 *)(o + 0x18) - p->pos[1];
        f32 dz = *(f32 *)(o + 0x1C) - p->pos[2];
        f32 dist = dx * dx + dy * dy + dz * dz;
        f32 rad;
        if (dist > Z) {
            RSQ(dist, dist);
        }
        rad = *(f32 *)(o + 0x2C);
        if (rad >= dist) {
            f32 t = dist / rad;
            f32 k = *(f32 *)(o + 0x38);
            f32 b = *(f32 *)(o + 0x34);
            f32 a = *(f32 *)(o + 0x30);
            if (k >= Z) {
                *a1 += p->m8C * (b + ((a - b) * (One - (((One - k) * t) + (t * (k * t))))));
            } else {
                f32 u = One - t;
                *a1 += p->m8C * (b + ((a - b) * (One - (((One + k) * t) - (k * (One - (u * u)))))));
            }
            if (!(*(u32 *)(o + 0x10) & 0x80000)) {
                if ((*(u32 *)(o + 0x10) & 8) || (p->flags & 1)) {
                    f32 vx = p->vel[0] - *(f32 *)(o + 0x20);
                    f32 vy = p->vel[1] - *(f32 *)(o + 0x24);
                    f32 vz = p->vel[2] - *(f32 *)(o + 0x28);
                    f32 vl = vx * vx + vy * vy + vz * vz;
                    if (vl > Z) {
                        RSQ(vl, vl);
                    }
                    if (vl > Z) {
                        f32 ex = (*(f32 *)(o + 0x14) + *(f32 *)(o + 0x20) * H) - (p->pos[0] + p->vel[0] * H);
                        f32 ey = (*(f32 *)(o + 0x18) + *(f32 *)(o + 0x24) * H) - (p->pos[1] + p->vel[1] * H);
                        f32 ez = (*(f32 *)(o + 0x1C) + *(f32 *)(o + 0x28) * H) - (p->pos[2] + p->vel[2] * H);
                        f32 el = ex * ex + ey * ey + ez * ez;
                        if (el > Z) {
                            RSQ(el, el);
                        }
                        if (el < dist) {
                            *a2 = p->m88 / (p->m88 - vl);
                        } else {
                            *a2 = p->m88 / (p->m88 + vl);
                        }
                    }
                }
                if (Z != dist) {
                    salApplyMatrix(p->mtx, (f32 *)(o + 0x14), sp48);
                    if (sp48[2] <= Z) {
                        sumC += (-p->m80 < sp48[2]) ? -sp48[2] / p->m80 : One;
                    } else {
                        sumC += (p->m84 > sp48[2]) ? -sp48[2] / p->m84 : lbl_802019F0;
                    }
                    if (Z != sp48[0] || Z != sp48[1] || Z != sp48[2]) {
                        salNormalizeVector(sp48);
                    }
                    sumA += sp48[0];
                    sumB -= sp48[1];
                }
            }
        }
    }
    if (n != 0) {
        *a3 = sumA / (f32)n;
        *a4 = sumB / (f32)n;
        *a5 = sumC / (f32)n;
    }
}

#pragma pop

typedef struct SndList { u8 count; u8 pad[3]; u8 *items; } SndList;
typedef struct SndObj { u8 pad0[0xC]; SndList *list; u32 flags; u8 pad1[0x28]; s32 handle; u8 pad2[0xc]; f32 vol; } SndObj;
extern f32 lbl_80201A00;
extern f32 lbl_80201A14;
extern f32 lbl_80201A18;
u32 __cvt_fp2unsigned(f32);
void synthFXSetCtrl(s32, u8, s32);
void synthFXSetCtrl14(s32, u8, u16);
void SetFXParameters(SndObj *obj, f32 a, f32 b, f32 c, f32 d, f32 e) {
    extern f32 lbl_80201A04;
    s32 h = obj->handle;
    u8 i;
    u8 *p;
    f32 t;
    s32 v;
    u16 w;
    if (obj->flags & 0x100000) {
        t = lbl_80201A00 * (obj->vol * a);
        v = (s32)t;
        if ((u8)(s32)t > 0x7F) v = 0x7F;
        synthFXSetCtrl(h, 7, v);
    } else {
        t = lbl_80201A00 * a;
        synthFXSetCtrl(h, 7, ((u8)(s32)t > 0x7F) ? 0x7F : (s32)t);
    }
    t = lbl_80201A14 * (lbl_80201A04 + b);
    synthFXSetCtrl(h, 0xA, ((u8)(s32)t > 0x7F) ? 0x7F : (s32)t);
    t = lbl_80201A14 * (lbl_80201A04 - d);
    synthFXSetCtrl(h, 0x83, ((u8)(s32)t > 0x7F) ? 0x7F : (s32)t);
    t = lbl_80201A18 * e;
    if (__cvt_fp2unsigned(t) > 0x3FFF) {
        w = 0x3FFF;
    } else {
        w = __cvt_fp2unsigned(t);
    }
    synthFXSetCtrl14(h, 0x84, w);
    if (obj->list != 0) {
        p = obj->list->items;
        for (i = 0; i < obj->list->count; i++) {
            if (p[0] < 0x40 || p[0] == 0x80 || p[0] == 0x84) {
                synthFXSetCtrl14(h, p[0], *(u16 *)(p + 2));
            } else {
                synthFXSetCtrl(h, p[0], p[2]);
            }
            p += 4;
        }
    }
}

#pragma push
#pragma auto_inline off /* needs no auto-inlining: s3dKillEmitterByFXID calls it, and inlines it without this */
void EmitterShutdown(void *arg0) {
    extern void *lbl_801FFDD4;
    extern void synthSendKeyOff();
    void **temp_r4_2;
    void *temp_r4;

    temp_r4 = M2C_FIELD(arg0, void **, 0);
    if (temp_r4 != NULL) {
        M2C_FIELD(temp_r4, void ***, 4) = (void **) M2C_FIELD(arg0, void ***, 4);
    }
    temp_r4_2 = M2C_FIELD(arg0, void ***, 4);
    if (temp_r4_2 != NULL) {
        *temp_r4_2 = M2C_FIELD(arg0, void **, 0);
    } else {
        lbl_801FFDD4 = M2C_FIELD(arg0, void **, 0);
    }
    M2C_FIELD(arg0, u32 *, 0x10) = (u16) M2C_FIELD(arg0, u32 *, 0x10);
    if ((u32) (M2C_FIELD(arg0, u32 *, 0x3C) + 0x10000) != 0xFFFF) {
        synthSendKeyOff();
    }
}
#pragma pop

typedef struct Node801339 {
    struct Node801339 *next;
    u8 pad4[0xC];
    u32 flags;
    u8 pad14[0x30];
    u16 id;
} Node801339;
typedef struct Ent801339 {
    u16 id;
    u8 pad[8];
} Ent801339;
extern u8 lbl_801FFCC0;
void hwEnableIrq(void);
void hwDisableIrq(void);
void s3dKillEmitterByFXID(Ent801339 *arg0, u32 arg1) {
    extern Node801339 *lbl_801FFDD4;
    Node801339 *n = lbl_801FFDD4;
    while (n != NULL) {
        Node801339 *next = n->next;
        u32 i;
        Ent801339 *e = arg0;
        for (i = 0; i < arg1; i++, e++) {
            if (n->id == e->id) {
                if (lbl_801FFCC0 != 0) {
                    hwDisableIrq();
                    if (n->flags & 0x10000) {
                        EmitterShutdown(n);
                    }
                    hwEnableIrq();
                }
                break;
            }
        }
        n = next;
    }
}

typedef struct Node80133A88 {
    struct Node80133A88 *next;
    f32 time;
    void *obj;
} Node80133A88;
typedef struct {
    u32 key;
    u32 unk4;
    Node80133A88 *head;
} Key80133A88;
typedef struct {
    char pad0[0x50];
    Key80133A88 keys[0x29];
    char pad1[0x550 - 0x50 - 0x29 * 0xC];
    Node80133A88 nodes[1];
} Tbl80133A88;
typedef struct {
    char pad[0x40];
    u32 id;
} Obj80133A88;
typedef struct Node80133B88 {
    struct Node80133B88 *next;
    f32 key;
    f32 a, b, c, d;
    void *obj;
} Node80133B88;
typedef struct {
    u32 key;
    Node80133B88 *head;
    u32 pad;
} Slot80133B88;
typedef struct {
    u8 pad0[0x50];
    Slot80133B88 slots[0x20];
    Node80133B88 nodes[0x20];
} Tbl80133B88;
extern Tbl80133A88 lbl_801F0228;
void AddRunningEmitter(Obj80133A88 *obj, f32 time) {
    extern u8 lbl_801FFDEA;
    extern u8 lbl_801FFDEC;
    Tbl80133A88 *t = &lbl_801F0228;
    Key80133A88 *p = t->keys;
    Node80133A88 *cur;
    Node80133A88 *prev;
    Node80133A88 *n;
    int cnt = lbl_801FFDEA;
    int i;
    for (i = 0; i < cnt; p++, i++) {
        if (obj->id == p->key) {
            break;
        }
    }
    if (i == cnt) {
        t->keys[i].unk4 = 0;
        t->keys[i].head = NULL;
        t->keys[i].key = obj->id;
        lbl_801FFDEA++;
    }
    cur = t->keys[i].head;
    prev = NULL;
    while (cur != NULL) {
        if (cur->time > time) {
            break;
        }
        prev = cur;
        cur = cur->next;
    }
    if (prev == NULL) {
        t->keys[i].head = &t->nodes[lbl_801FFDEC];
    } else {
        prev->next = &t->nodes[lbl_801FFDEC];
    }
    n = &t->nodes[lbl_801FFDEC];
    n->next = cur;
    n->obj = obj;
    t->nodes[lbl_801FFDEC++].time = time;
}

s32 AddStartingEmitter(Obj80133A88 *arg0, f32 f1, f32 f2, f32 f3, f32 f4, f32 f5) {
    extern u8 lbl_801FFDEA;
    extern u8 lbl_801FFDEB;
    Tbl80133B88 *t = (Tbl80133B88 *)&lbl_801F0228;
    int i;
    u8 cnt = lbl_801FFDEA;
    u8 j;
    Node80133B88 *n, *p, *h;
    Slot80133B88 *q = t->slots;
    for (i = 0; i < cnt; q++, i++) {
        if (arg0->id == q->key) break;
    }
    if (i == cnt) {
        if (cnt == 0x20) return 0;
        t->slots[i].head = 0;
        t->slots[i].pad = 0;
        t->slots[i].key = arg0->id;
        lbl_801FFDEA++;
    }
    j = lbl_801FFDEB;
    if (j == 0x20) return 0;
    h = t->slots[i].head;
    p = h;
    if (p != 0) {
        for (; (n = p->next) != 0; p = n) {
            if (p->key < f1) break;
        }
        t->nodes[j].next = n;
        p->next = &t->nodes[j];
    } else {
        t->nodes[j].next = h;
        t->slots[i].head = &t->nodes[j];
    }
    t->nodes[lbl_801FFDEB].obj = arg0;
    t->nodes[lbl_801FFDEB].d = f5;
    t->nodes[lbl_801FFDEB].a = f2;
    t->nodes[lbl_801FFDEB].b = f3;
    t->nodes[lbl_801FFDEB].c = f4;
    t->nodes[lbl_801FFDEB++].key = f1;
    return 1;
}

#pragma push
typedef struct Fn133Sub { u8 pad[0x1c]; u8 unk_1C; } Fn133Sub;
typedef struct Fn133Obj {
    u8 pad0[8];
    Fn133Sub *unk_8;
    u8 pad1[4];
    u32 flags;
    u8 pad2[0x28];
    s32 unk_3C;
    u8 pad3[4];
    u16 unk_44;
    u8 unk_46;
    u8 pad4;
    u16 unk_48;
    f32 unk_4C;
} Fn133Obj;
typedef struct Fn133Node {
    struct Fn133Node *next;
    f32 f[5];
    Fn133Obj *obj;
} Fn133Node;
typedef struct Fn133Entry {
    u8 pad[4];
    Fn133Node *head;
    Fn133Node *cur;
} Fn133Entry;
extern Fn133Entry lbl_801F0278[];
extern f32 lbl_80201A1C;
extern f32 lbl_80201A20;
extern s32 synthFXStart(u16, s32, s32, u8, s32);
#pragma peephole off
void StartContinousEmitters(void) {
    extern u8 lbl_801FFDEA;
    extern f32 lbl_802019E0;
    extern f32 lbl_80201A04;
    extern void SetFXParameters(Fn133Obj *, f32, f32, f32, f32, f32);
    Fn133Entry *e = lbl_801F0278;
    s32 i;
    f32 a, b, c, d;
    b = lbl_802019E0;
    a = lbl_80201A04;
    c = lbl_80201A20;
    d = lbl_80201A1C;
    for (i = 0; i < lbl_801FFDEA; e++, i++) {
        Fn133Node *n;
        for (n = e->head; n != NULL; n = n->next) {
            Fn133Obj *o;
            u32 r;
            if (e->cur != NULL) {
                f32 diff = n->f[0] - e->cur->f[0];
                if (diff <= d) continue;
                if (diff <= c) {
                    if (++n->obj->unk_48 < 0x14) continue;
                } else {
                    n->obj->unk_48 = 0;
                }
            }
            o = n->obj;
            if (o->unk_8 != NULL && o->unk_8->unk_1C == 0xFF) goto blk;
            {
                u8 v;
                if (o->unk_8 != NULL) v = o->unk_8->unk_1C;
                else v = o->unk_46;
                r = synthFXStart(o->unk_44, 0x7F, 0x40, v, (o->flags & 0x10) != 0);
                o->unk_3C = r;
            }
            if (r + 0x10000 == 0xFFFF) {
blk:
                if (!(o->flags & 2)) {
                    o->flags |= 0x40000;
                    o->flags &= ~0x20000;
                }
            } else {
                if (!(o->flags & 0x20)) {
                    o->flags |= 0x100000;
                    o->unk_4C = b;
                } else {
                    o->unk_4C = a;
                }
                SetFXParameters(o, n->f[0], n->f[1], n->f[2], n->f[3], n->f[4]);
                o->flags &= ~0x20000;
                if (e->cur != NULL) e->cur = e->cur->next;
            }
        }
    }
}

#pragma peephole reset
#pragma pop

typedef struct SndNode_3EA0 SndNode_3EA0;
typedef struct SndInfo {
    u8 pad[0x1c];
    u8 id;
} SndInfo;
struct SndNode_3EA0 {
    SndNode_3EA0 *next;
    SndNode_3EA0 *prev;
    SndInfo *info;
    u8 pad0c[4];
    u32 flags;
    u8 pad14[0x28];
    s32 handle;
    u8 pad40[4];
    u16 unk44;
    u8 unk46;
    u8 pad47[5];
    f32 timer;
};
extern f32 lbl_80201A24;
s32 sndFXCheck(s32);
static inline void SndNode_Remove(SndNode_3EA0 *n) {
    extern SndNode_3EA0 *lbl_801FFDD4;
    extern void synthSendKeyOff(s32);
    if (n->next != NULL) {
        n->next->prev = n->prev;
    }
    if (n->prev != NULL) {
        n->prev->next = n->next;
    } else {
        lbl_801FFDD4 = n->next;
    }
    n->flags = (u16)n->flags;
    if ((u32)(n->handle + 0x10000) != 0xFFFF) {
        synthSendKeyOff(n->handle);
    }
}

void s3dHandle(void) {
    extern u8 lbl_801FFDD0;
    extern SndNode_3EA0 *lbl_801FFDD4;
    extern s8 lbl_801FFDEA;
    extern s8 lbl_801FFDEB;
    extern s8 lbl_801FFDEC;
    extern f32 lbl_802019E0;
    extern f32 lbl_80201A04;
    extern void synthSendKeyOff(s32);
    extern void CalcEmitter(SndNode_3EA0 *, f32 *, f32 *, f32 *, f32 *, f32 *);
    extern void AddRunningEmitter(SndNode_3EA0 *, f32);
    extern void SetFXParameters(SndNode_3EA0 *, f32, f32, f32, f32, f32);
    extern u32 AddStartingEmitter(SndNode_3EA0 *, f32, f32, f32, f32, f32);
    f32 sp18, sp14, sp10, spC, sp8;
    SndNode_3EA0 *n;
    SndNode_3EA0 *next;
    f32 limit, step, zero;
    s32 h;
    if (lbl_801FFDD0 != 0) {
        lbl_801FFDD0 -= 1;
        return;
    }
    n = lbl_801FFDD4;
    lbl_801FFDD0 = 3;
    lbl_801FFDEA = 0;
    lbl_801FFDEB = 0;
    lbl_801FFDEC = 0;
    zero = lbl_802019E0;
    step = lbl_80201A24;
    limit = lbl_80201A04;
    while (n != NULL) {
        next = n->next;
        if (n->flags & 0x40000) {
            SndNode_Remove(n);
        } else {
            if (n->flags & 0x20001) {
                CalcEmitter(n, &sp18, &sp8, &sp14, &sp10, &spC);
            }
            if (!(n->flags & 0x80000)) {
                if (n->flags & 0x20000) {
                    if (zero == sp18 && (n->flags & 4)) {
                        n->flags |= 0x80000;
                        n->flags &= ~0x20000;
                        goto after;
                    }
                    if (zero == sp18 && (n->flags & 0x40)) {
                        SndNode_Remove(n);
                    } else if (n->flags & 1) {
                        if (AddStartingEmitter(n, sp18, sp14, sp10, spC, sp8) != 0) {
                            goto cont;
                        }
                        goto after;
                    } else {
                        SndInfo *info = n->info;
                        if (info == NULL || info->id != 0xFF) {
                            u8 id;
                            if (info != NULL) {
                                id = info->id;
                            } else {
                                id = n->unk46;
                            }
                            h = synthFXStart(n->unk44, 0x7F, 0x40, id, (n->flags & 0x10) != 0);
                            n->handle = h;
                            if ((u32)(h + 0x10000) != 0xFFFF) {
                                goto after;
                            }
                        }
                        if (!(n->flags & 2)) {
                            n->flags |= 0x40000;
                            n->flags &= ~0x20000;
                            goto after;
                        }
                    }
                } else {
                    h = sndFXCheck(n->handle);
                    n->handle = h;
                    if ((u32)(h + 0x10000) == 0xFFFF) {
                        if (n->flags & 2) {
                            n->flags |= 0x20000;
                        } else {
                            n->flags |= 0x40000;
                        }
                    }
                after:
                    if ((u32)(n->handle + 0x10000) != 0xFFFF) {
                        if (n->flags & 1) {
                            AddRunningEmitter(n, sp18);
                        }
                        if (zero == sp18 && (n->flags & 4)) {
                            synthSendKeyOff(n->handle);
                            n->handle = -1;
                            if (n->flags & 2) {
                                n->flags |= 0x80000;
                            } else {
                                n->flags |= 0x40000;
                            }
                        } else {
                            SetFXParameters(n, sp18, sp14, sp10, spC, sp8);
                        }
                    }
                    if (n->flags & 0x100000) {
                        n->timer += step;
                        if (n->timer >= limit) {
                            n->flags &= ~0x100000;
                        }
                    }
                }
            } else {
                SndInfo *info = n->info;
                if ((info == NULL || (info != NULL && info->id != 0xFF)) && zero != sp18) {
                    n->flags &= ~0x80000;
                    n->flags |= 0x20000;
                }
            }
        }
    cont:
        n = next;
    }
    StartContinousEmitters();
    CheckRoomStatus();
    CheckDoorStatus();
}

void s3dInit(void) {
    extern s8 lbl_801FFDD0;
    extern s32 lbl_801FFDD4;
    extern s32 lbl_801FFDD8;
    extern s32 lbl_801FFDDC;
    extern s32 lbl_801FFDE0;
    extern s32 lbl_801FFDE4;
    extern s8 lbl_801FFDE8;
    extern s8 lbl_801FFDE9;
    lbl_801FFDD4 = 0;
    lbl_801FFDD8 = 0;
    lbl_801FFDDC = 0;
    lbl_801FFDE0 = 0;
    lbl_801FFDE4 = 0;
    lbl_801FFDE8 = 1;
    lbl_801FFDE9 = 3;
    lbl_801FFDD0 = 0;
}
