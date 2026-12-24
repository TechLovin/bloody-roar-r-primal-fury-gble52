/* musyx/runtime/hw_dspctrl.c: 0x8012F1E4-0x80132478. MusyX, the sound library; file and function names from the public MusyX source (AxioDL/musyx), whose compiled code matches (docs/library_functions.tsv). */
#include "common.h"

#pragma push
#pragma exceptions on
typedef struct Fn8012F1E4Ent {
    u8 *p0;
    u32 w4, w8, wC, w10, w14, w18, w1C, w20, w24;
    u8 *p28;
    u8 *p2C, *p30, *p34, *p38, *p3C, *p40, *p44;
    u8 pad48[8];
    u8 b50;
    u8 pad51[0xBC - 0x51];
} Fn8012F1E4Ent;
typedef struct Fn8012F1E4Voice {
    u16 *p0;
    void *p4;
    u32 addr;
    u8 pad0C[0x18];
    u32 w24, w28, w2C, w30, w34;
    u8 pad38[0xAC];
    u8 bE4, bE5, bE6, bE7, bE8, bE9;
    u8 padEA[6];
} Fn8012F1E4Voice;
extern u8 lbl_801FFDFD;
extern u8 lbl_801FFDFC;
extern s32 lbl_801FFD90;
extern u32 lbl_801FFDB0;
extern u32 lbl_801FFDBC;
extern u32 lbl_801FFDC0;
extern u8 *lbl_801FFDC4;
extern s32 aramGetZeroBuffer(void);
extern void *salMalloc(u32);
extern void DCStoreRangeNoSync();
extern void salInitHRTFBuffer(void);
extern void DCFlushRange(void *, u32);
extern void DCFlushRangeNoSync(void *, u32);
extern void DCInvalidateRange(void *, u32);
s32 salInitDspCtrl(u8 arg0, u8 arg1, u32 arg2) {
    extern Fn8012F1E4Ent lbl_801EFB48[];
    extern u32 lbl_801FFDB8;
    extern void salActivateStudio(s32, s32, s32);
    extern void *memset(void *, int, u32);
    s32 i;
    u32 addr;
    u32 t;
    s32 flag;
    s32 pad[3];
    lbl_801FFDFD = arg0;
    lbl_801FFDFC = arg1;
    lbl_801FFD90 = aramGetZeroBuffer();
    t = (u32)salMalloc(0x800);
    lbl_801FFDB0 = t;
    if (t != 0) {
        t = (u32)salMalloc(0x280);
        lbl_801FFDBC = t;
        if (t != 0) {
            memset((void *)lbl_801FFDBC, 0, 0x280);
            DCFlushRange((void *)lbl_801FFDBC, 0x280);
            t = (u32)salMalloc(lbl_801FFDFD * 0xF0);
            lbl_801FFDC4 = (u8 *)t;
            if (t != 0) {
                t = (u32)salMalloc(lbl_801FFDFD << 6);
                lbl_801FFDC0 = t;
                if (t != 0) {
                    DCInvalidateRange((void *)lbl_801FFDC0, lbl_801FFDFD << 6);
                    addr = lbl_801FFDC0;
                    for (i = 0; (u32)i < lbl_801FFDFD; i++) {
#define V (((Fn8012F1E4Voice *)lbl_801FFDC4)[i])
                        V.bE8 = 0;
                        V.bE9 = 0;
                        V.bE4 = 0xFF;
                        V.bE5 = 0xFF;
                        V.bE6 = 0xFF;
                        V.bE7 = 0xFF;
                        V.p0 = salMalloc(0xBA);
                        memset(V.p0, 0, 0xBA);
                        V.p4 = salMalloc(0x80);
                        V.p0[2] = (u32)V.p0 >> 16;
                        V.p0[3] = (u32)V.p0;
                        V.p0[0x27] = (u32)V.p4 >> 16;
                        V.p0[0x28] = (u32)V.p4;
                        V.p0[0x1C] = addr >> 16;
                        V.p0[0x1D] = addr;
                        V.addr = addr;
                        addr += 0x40;
                        DCStoreRangeNoSync(V.p0, 0xBA);
                        V.w24 = 0;
                        V.w28 = 0;
                        V.w2C = 0;
                        V.w30 = 0;
                        V.w34 = 0;
#undef V
                    }
                    for (i = 0; (u32)i < lbl_801FFDFC; i++) {
#define e (&lbl_801EFB48[i])
                        e->b50 = 0;
                        t = (u32)salMalloc(0x36);
                        e->p0 = (u8 *)t;
                        if (t == 0) return 0;
                        t = (u32)salMalloc(0x3C00);
                        e->p28 = (u8 *)t;
                        if (t == 0) return 0;
                        memset(e->p28, 0, 0x3C00);
                        DCFlushRangeNoSync(e->p28, 0x3C00);
                        e->p2C = e->p28 + 0x780;
                        e->p30 = e->p2C + 0x780;
                        e->p34 = e->p30 + 0x780;
                        e->p38 = e->p34 + 0x780;
                        e->p3C = e->p38 + 0x780;
                        e->p40 = e->p3C + 0x780;
                        e->p44 = e->p40 + 0x780;
                        memset(e->p0, 0, 0x36);
                        e->w4 = e->w8 = e->wC = 0;
                        e->w10 = e->w14 = e->w18 = 0;
                        e->w1C = e->w20 = e->w24 = 0;
                        DCFlushRangeNoSync(e->p0, 0x36);
#undef e
                    }
                    if (arg2 != 0) {
                        flag = 1;
                    } else {
                        flag = 0;
                    }
                    salActivateStudio(0, 1, flag);
                    t = (u32)salMalloc(0x100);
                    lbl_801FFDB8 = t;
                    if (t == 0) return 0;
                    salInitHRTFBuffer();
                    return 1;
                }
            }
        }
    }
    return 0;
}

#pragma pop

void salInitHRTFBuffer(void) {
    M2C_UNK DCFlushRangeNoSync(s32, M2C_UNK);
    M2C_UNK memset(s32, M2C_UNK, M2C_UNK);
    extern s32 lbl_801FFDB8;
    memset(lbl_801FFDB8, 0, 0x100);
    DCFlushRangeNoSync(lbl_801FFDB8, 0x100);
}

#pragma push
typedef struct salActivateStudio_Ent {
    void *p0;
    s32 f4, f8, fc, f10, f14, f18, f1c, f20, f24;
    void *p28;
    s32 pad2c;
    void *p30;
    s32 pad34, pad38;
    void *p3c;
    s32 f40, f44, f48, f4c;
    u8 f50, f51, f52, pad53;
    s32 f54;
    u8 pad58[0xAC - 0x58];
    s32 fac, fb0, fb4, fb8;
} salActivateStudio_Ent;
static inline void salActivateStudio_clr(void **p, u32 n) {
    extern void *memset(void*, int, unsigned long);
    memset(*p, 0, n);
    DCFlushRangeNoSync(*p, n);
}

#pragma peephole reset
#pragma scheduling on
void salActivateStudio(u8 arg0, s8 arg1, s32 arg2) {
    extern salActivateStudio_Ent lbl_801EFB48[];
    extern void *memset(void*, int, unsigned long);
    salActivateStudio_Ent *e;
    void **p;
    void **q;
    s32 pad[2];
    salActivateStudio_clr(&lbl_801EFB48[arg0].p28, 0x3C00);
    e = &lbl_801EFB48[arg0];
    memset(e->p0, 0, 0x36);
    e->fc = 0;
    e->f8 = 0;
    e->f4 = 0;
    e->f18 = 0;
    e->f14 = 0;
    e->f10 = 0;
    e->f24 = 0;
    e->f20 = 0;
    e->f1c = 0;
    DCFlushRangeNoSync(e->p0, 0x36);
    p = &e->p30;
    memset(*p, 0, 0x780);
    DCFlushRangeNoSync(*p, 0x780);
    q = &e->p3c;
    memset(*q, 0, 0x780);
    DCFlushRangeNoSync(*q, 0x780);
    e->f48 = 0;
    e->f4c = 0;
    e->f50 = 1;
    e->f51 = arg1;
    e->f52 = 0;
    e->f54 = arg2;
    e->fb0 = 0;
    e->fac = 0;
}

#pragma scheduling reset
#pragma peephole off
#pragma pop

typedef struct { char pad[0x50]; u8 f50; char pad2[0xBC-0x51]; } Ent_8012F6AC;
typedef struct { char pad0[0xC]; u16 flags; s16 f0E; char pad1[0x52-0x10]; s16 f52, f54, f56, f58, f5A, f5C, f5E, f60, f62; } Fn8012F6CCSrc;
static inline s32 clamp24(s32 v) {
    if (v > 0x7FFFFF) return 0x7FFFFF;
    if (v < -0x7FFFFF) return -0x7FFFFF;
    return v;
}

#define ACC(i, off) do { a[i] += d->off; a[i] = clamp24(a[i]); } while (0)
void salDeactivateStudio(u8 arg0) {
    extern Ent_8012F6AC lbl_801EFB48[];
    lbl_801EFB48[arg0].f50 = 0;
}

void HandleDepopVoice(s32 *a, void *arg1) {
    Fn8012F6CCSrc *d;
    *((u8 *)arg1 + 0xE9) = 0;
    (*(Fn8012F6CCSrc **)arg1)->f0E = 0;
    d = *(Fn8012F6CCSrc **)arg1;
    ACC(1, f52);
    ACC(2, f58);
    if (d->flags & 4) ACC(3, f5E);
    if (d->flags & 1) {
        ACC(4, f54);
        ACC(5, f5A);
        if (d->flags & 0x14) ACC(6, f60);
    }
    if (d->flags & 0x12) {
        ACC(7, f56);
        ACC(8, f5C);
        if (d->flags & 4) ACC(9, f62);
    }
}

typedef struct SortItem { char pad[0x1c]; unsigned int key; } SortItem;
void SortVoices(SortItem **a, int left, int right) {
    int last, i;
    SortItem *t;
    if (left < right) {
        t = a[left];
        a[left] = a[(left + right) / 2];
        a[(left + right) / 2] = t;
        last = left;
        for (i = left + 1; i <= right; i++) {
            if (a[i]->key < a[left]->key) {
                last++;
                t = a[last];
                a[last] = a[i];
                a[i] = t;
            }
        }
        t = a[left];
        a[left] = a[last];
        a[last] = t;
        SortVoices(a, left, last - 1);
        SortVoices(a, last + 1, right);
    }
}

void salBuildCommandList(void) {}

s32 salSynthSendMessage(void *arg0, s32 arg1) {
    extern s32 (*lbl_801FFDC8)(s32, s32);
    if (((s32 (*)(s32, s32)) lbl_801FFDC8) == NULL) {
        return 0;
    }
    return lbl_801FFDC8(arg1, M2C_FIELD(arg0, s32 *, 0x18));
}

typedef struct Node {
    u8 pad0[0xC];
    struct Node *next;
    struct Node *prev;
    u8 pad14[0x24 - 0x14];
    u32 flags;
    u8 pad28[0xE8 - 0x28];
    u8 active;
    u8 unkE9;
    u8 idx;
} Node;
typedef struct ListSub {
    Node *head;
    u8 pad4[0xBC - 0x4C];
} ListSub;
typedef struct List {
    u8 pad0[0x48];
    union {
        Node *head;
        ListSub sub;
    };
} List;
void salActivateVoice(Node *arg0, u8 arg1) {
    extern List lbl_801EFB48[];
    extern void salDeactivateVoice(Node *);
    Node *h;
    if (arg0->active != 0) {
        salDeactivateVoice(arg0);
        arg0->flags |= 0x20;
    }
    arg0->unkE9 = 0;
    h = lbl_801EFB48[arg1].head;
    arg0->next = h;
    if (h != NULL) {
        arg0->next->prev = arg0;
    }
    arg0->prev = NULL;
    lbl_801EFB48[arg1].head = arg0;
    arg0->active = 1;
    arg0->idx = arg1;
}

typedef struct Obj {
    u8 pad0[0xC];
    struct Obj *next;
    struct Obj *prev;
    u8 pad14[0xE8 - 0x14];
    u8 active;
    u8 padE9;
    u8 idx;
} Obj;
typedef struct Head {
    u8 pad[0x48];
    Obj *first;
    u8 pad2[0xBC - 0x4C];
} Head;
typedef struct Ent {
    u8 a;
    u8 pad1;
    u16 r;
    u16 g;
    u16 b;
    u8 *src;
} Ent;
typedef struct Buf {
    u8 pad0[0x52];
    u8 count;
    u8 pad53[5];
    Ent e[7];
} Buf;
typedef struct V {
    u8 pad[0x58];
    Ent cur;
    Ent next;
} V;
void salDeactivateVoice(Obj *o) {
    extern Head lbl_801EFB48[];
    if (o->active != 0) {
        if (o->prev != 0) {
            o->prev->next = o->next;
        } else {
            lbl_801EFB48[o->idx].first = o->next;
        }
        if (o->next != 0) {
            o->next->prev = o->prev;
        }
        o->active = 0;
    }
}

s32 salAddStudioInput(Buf *buf, u8 *src) {
    if (buf->count < 7) {
        buf->e[buf->count].a = src[3];
        buf->e[buf->count].r = (src[0] << 8) | (src[0] << 1);
        buf->e[buf->count].g = (src[1] << 8) | (src[1] << 1);
        buf->e[buf->count].b = (src[2] << 8) | (src[2] << 1);
        buf->e[buf->count].src = src;
        buf->count++;
        return 1;
    }
    return 0;
}

s32 salRemoveStudioInput(Buf *buf, u8 *src) {
    u8 *p = (u8 *)buf;
    s32 i;
    for (i = 0; i < buf->count; p += 0xC, i++) {
        if (((V *)p)->cur.src == src) {
            V *q = (V *)((u8 *)buf + i * 0xC);
            while (i <= buf->count - 2) {
                i++;
                q->cur = q->next;
                q = (V *)((u8 *)q + 0xC);
            }
            buf->count--;
            return 1;
        }
    }
    return 0;
}

typedef void (*Cb80132318)(s32, s32 *, void *, s32);
typedef struct Ent80132318 {
    u8 pad0[0x30];
    s32 buf0[3];
    s32 buf1[3];
    u8 pad1[0x50 - 0x48];
    u8 mode;
    u8 pad2[3];
    s32 flag;
    u8 pad3[0xAC - 0x58];
    Cb80132318 cb0;
    Cb80132318 cb1;
    void *arg0;
    void *arg1;
} Ent80132318;
extern u8 lbl_801FFDFE;
void salHandleAuxProcessing(void) {
    extern Ent80132318 lbl_801EFB48[];
    u8 i;
    Ent80132318 *e = lbl_801EFB48;
    s32 sp[3];
    s32 *buf;

    for (i = 0; i < lbl_801FFDFC; i++, e++) {
        if (e->mode == 1) {
            if (e->cb0 != NULL) {
                buf = (s32 *)e->buf0[(lbl_801FFDFE + 2) % 3];
                sp[0] = (s32)buf;
                sp[1] = (s32)buf + 0x280;
                sp[2] = (s32)buf + 0x500;
                e->cb0(0, sp, e->arg0, lbl_801FFDFE + 2);
                DCFlushRangeNoSync(buf, 0x780);
            }
            if (e->flag == 0 && e->cb1 != NULL) {
                buf = (s32 *)e->buf1[(lbl_801FFDFE + 2) % 3];
                sp[0] = (s32)buf;
                sp[1] = (s32)buf + 0x280;
                sp[2] = (s32)buf + 0x500;
                e->cb1(0, sp, e->arg1, lbl_801FFDFE + 2);
                DCFlushRangeNoSync(buf, 0x780);
            }
        }
    }
}
