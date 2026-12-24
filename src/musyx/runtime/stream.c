/* musyx/runtime/stream.c: 0x80125560-0x80127028. MusyX, the sound library; file and function names from the public MusyX source (AxioDL/musyx), whose compiled code matches (docs/library_functions.tsv). */
#include "common.h"

#pragma push
typedef struct { char pad[0x210]; u8 count; } Hdr;
typedef struct { char pad[8]; u8 flag; char pad2[0x57]; } Ent;
extern Ent lbl_801E2730[];
extern u8 lbl_801FFD00;
extern u8 lbl_801FFD01;
#pragma peephole off
void streamInit(void) {
    extern Hdr lbl_801E19D8;
    extern s32 lbl_801FFD04;
    int i;
    lbl_801FFD00 = 0;
    lbl_801FFD01 = 3;
    for (i = 0; i < lbl_801E19D8.count; i++) {
        lbl_801E2730[i].flag = 0;
    }
    lbl_801FFD04 = 0;
}

#pragma peephole reset
void fn_80125628(void) {

}

#pragma pop

typedef struct StreamEntry {
    u32 unk0;
    u32 flags;
    u8 state;
    u8 type;
    u8 pad_A[2];
    u32 (*readCb)(void *, u32, u32, u32, u32);
    u8 *buf;
    u32 size;
    u32 size2;
    u32 pos;
    u8 pad_20[2];
    u8 unk22;
    u8 unk23;
    u8 pad_24[0x24];
    s32 handle;
    u32 user;
    u32 unk50;
    u8 pad_54;
    u8 unk55;
    u8 unk56;
    u8 unk57;
    u8 unk58;
    u8 unk59;
    u8 unk5A;
    u8 unk5B;
} StreamEntry;
typedef struct StreamHdr {
    u32 unk0;
    u8 pad_4[0x20C];
    u8 count;
} StreamHdr;
typedef struct StreamParams {
    u32 unk0;
    u32 unk4;
    u32 unk8;
    u32 unkC;
    u32 unk10;
    u8 unk14;
} StreamParams;
extern f32 lbl_80201940;
extern f32 lbl_80201944;
void DCInvalidateRange(void *, u32);
void hwInitSamplePlayback(s32, u32, void *, u32, s32, s32, u32, u32);
void hwStart(s32, u8);
void hwSetPitch(s32, s32, f32);
u32 hwGetPos(s32);
s32 hwGetStreamPlayBuffer(u8);
void streamHandle(void) {
    extern StreamHdr lbl_801E19D8;
    extern void hwSetStreamLoopPS(s32, u32);
    extern void hwSetVolume(s32, u32, s32, s32, f32, f32, f32);
    extern void hwFlushStream(void *, u32, u32, u8, u32, u32);
    StreamEntry *e;
    u32 newPos;
    u32 i;
    u32 total;
    u32 n;
    u32 start;
    u32 end;
    f32 f30;
    f32 f31;

    if (lbl_801FFD00 != 0) {
        lbl_801FFD00--;
        return;
    }
    lbl_801FFD00 = lbl_801FFD01;
    f30 = lbl_80201940;
    f31 = lbl_80201944;
    e = ((StreamEntry *)lbl_801E2730);
    for (i = 0; i < lbl_801E19D8.count; i++, e++) {
        switch (e->state) {
        case 1: {
            struct {
                u32 a;
                s32 b;
                void *c;
                u32 d;
                u32 f;
                u32 g;
                u32 h;
                s8 k;
            } p;
            f32 v;
            p.a = e->unk50 | 0x40000000;
            p.b = hwGetStreamPlayBuffer(e->unk5B);
            p.d = 0;
            p.f = e->size;
            p.g = 0;
            p.h = e->size;
            e->unk23 = e->unk22 = *e->buf;
            DCInvalidateRange(e->buf, 1);
            switch (e->type) {
            case 0:
                p.k = 2;
                break;
            case 1:
                p.c = (u8 *)e + 0x20;
                p.k = 4;
                break;
            }
            hwInitSamplePlayback(e->handle, 0xFFFF, &p, 1, -1, -1, 1, 1);
            v = (f32)e->unk50;
            hwSetPitch(e->handle, (s32)(f30 * (v / (f32)lbl_801E19D8.unk0)), v);
            hwSetVolume(e->handle, 0, e->unk56 << 16, e->unk57 << 16, f31 * (f32)e->unk55, f31 * (f32)e->unk58, f31 * (f32)e->unk59);
            hwStart(e->handle, e->unk5A);
            e->state = 2;
            if (!(e->flags & 0x20000)) {
                hwFlushStream(e->buf, 0, e->size2, e->unk5B, 0, 0);
            }
            break;
        }
        case 2:
            total = hwGetPos(e->handle);
            if (e->type == 1) {
                total = total / 14 * 14;
            }
            if (e->pos != total) {
                if (e->pos < total) {
                    switch (e->type) {
                    case 0:
                        n = e->readCb(e->buf + e->pos * 2, total - e->pos, 0, 0, e->user);
                        if (n != 0 && e->state == 2) {
                            start = e->pos;
                            newPos = (start + n) % e->size;
                            if (!(e->flags & 0x20000)) {
                                if (newPos != 0) {
                                    hwFlushStream(e->buf, start * 2, (newPos - start) * 2, e->unk5B, 0, 0);
                                } else {
                                    hwFlushStream(e->buf, start * 2, (e->size - start) * 2, e->unk5B, 0, 0);
                                }
                            }
                            e->pos = newPos;
                        }
                        break;
                    case 1:
                        start = e->pos / 14 * 8;
                        n = e->readCb(e->buf + start, total - e->pos, 0, 0, e->user);
                        if (n != 0 && e->state == 2) {
                            newPos = (e->pos + n) % e->size;
                            if (!(e->flags & 0x20000)) {
                                if (newPos != 0) {
                                    hwFlushStream(e->buf, start, (newPos + 13) / 14 * 8 - start, e->unk5B, 0, 0);
                                } else {
                                    hwFlushStream(e->buf, start, e->size2 - start, e->unk5B, 0, 0);
                                }
                            }
                            e->pos = newPos;
                        }
                        break;
                    }
                } else if (total == 0) {
                    switch (e->type) {
                    case 0:
                        n = e->readCb(e->buf + e->pos * 2, e->size - e->pos, 0, 0, e->user);
                        if (n != 0 && e->state == 2) {
                            start = e->pos;
                            newPos = (start + n) % e->size;
                            if (!(e->flags & 0x20000)) {
                                if (newPos == 0) {
                                    hwFlushStream(e->buf, start * 2, e->size2 - start * 2, e->unk5B, 0, 0);
                                } else {
                                    hwFlushStream(e->buf, start * 2, (newPos - start) * 2, e->unk5B, 0, 0);
                                }
                            }
                            e->pos = newPos;
                        }
                        break;
                    case 1:
                        start = e->pos / 14 * 8;
                        n = e->readCb(e->buf + start, e->size - e->pos, 0, 0, e->user);
                        if (n != 0 && e->state == 2) {
                            newPos = (e->pos + n) % e->size;
                            if (!(e->flags & 0x20000)) {
                                if (newPos == 0) {
                                    hwFlushStream(e->buf, start, e->size2 - start, e->unk5B, 0, 0);
                                } else {
                                    hwFlushStream(e->buf, start, (newPos + 13) / 14 * 8 - start, e->unk5B, 0, 0);
                                }
                            }
                            e->pos = newPos;
                        }
                        break;
                    }
                } else {
                    switch (e->type) {
                    case 0:
                        n = e->readCb(e->buf + e->pos * 2, e->size - e->pos, 0, 0, e->user);
                        if (n != 0 && e->state == 2) {
                            start = e->pos;
                            newPos = (start + n) % e->size;
                            if (!(e->flags & 0x20000)) {
                                if (n > e->size - start) {
                                    hwFlushStream(e->buf, start * 2, e->size2 - start * 2, e->unk5B, 0, 0);
                                    hwFlushStream(e->buf, 0, newPos * 2, e->unk5B, 0, 0);
                                } else if (newPos == 0) {
                                    hwFlushStream(e->buf, start * 2, e->size2 - start * 2, e->unk5B, 0, 0);
                                } else {
                                    hwFlushStream(e->buf, start * 2, (newPos - start) * 2, e->unk5B, 0, 0);
                                }
                            }
                            e->pos = newPos;
                        }
                        break;
                    case 1:
                        start = e->pos / 14 * 8;
                        n = e->readCb(e->buf + start, e->size - e->pos, 0, 0, e->user);
                        if (n != 0 && e->state == 2) {
                            end = e->pos;
                            newPos = (end + n) % e->size;
                            if (!(e->flags & 0x20000)) {
                                if (n > e->size - end) {
                                    hwFlushStream(e->buf, start, e->size2 - start, e->unk5B, 0, 0);
                                    hwFlushStream(e->buf, 0, newPos / 14 * 8, e->unk5B, 0, 0);
                                } else if (newPos == 0) {
                                    hwFlushStream(e->buf, start, e->size2 - start, e->unk5B, 0, 0);
                                } else {
                                    hwFlushStream(e->buf, start, (newPos + 13) / 14 * 8 - start, e->unk5B, 0, 0);
                                }
                            }
                            e->pos = newPos;
                        }
                        break;
                    }
                }
                if (e->state == 2 && !(e->flags & 0x20000) && e->type == 1) {
                    hwSetStreamLoopPS(e->handle, *(u32 *)((u32)e->buf + 0x40000000) >> 24);
                }
            }
            break;
        }
    }
}

void streamCorrectLoops(void) {

}

typedef struct Slot {
    u8 pad0[8];
    u8 state;
    u8 pad9[3];
    void (*cb)(int, int, int, int, int);
    u8 pad10[0x38];
    int arg48;
    int arg4C;
    u8 pad50[0x10];
} Slot;
void streamKill(s32 arg0) {
    extern void voiceUnblock(int);
    Slot *s = &((Slot *)lbl_801E2730)[arg0];
    switch (s->state) {
    case 1:
    case 2:
        if (s->state == 2) {
            voiceUnblock(s->arg48);
        }
        s->state = 3;
        s->cb(0, 0, 0, 0, s->arg4C);
        break;
    }
}

typedef struct Slot125F20 {
    u32 id;
    u8 pad4[4];
    u8 used;
    u8 pad9[0x60 - 9];
} Slot125F20;
#pragma push
#pragma auto_inline off /* needs no auto-inlining: sndStreamFree and sndStreamDeactivate call it, and inline it without this */
s32 GetPrivateIndex(u32 arg0) {
    s32 i;
    for (i = 0; i < 64; i++) {
        if (((Slot125F20 *)lbl_801E2730)[i].used != 0 && ((Slot125F20 *)lbl_801E2730)[i].id == arg0) {
            return i;
        }
    }
    return -1;
}
#pragma pop

typedef struct Slot6080 {
    u32 id;
    u8 pad4[4];
    u8 used;
    u8 mode;
    u8 padA[6];
    u32 f10;
    u8 pad14[0x34];
    u32 f48;
    u8 pad4C[0xF];
    u8 f5B;
    s32 next;
} Slot6080;
void hwDisableIrq(void);
void hwEnableIrq(void);
static inline s32 find6080(u32 arg0) {
    s32 i;
    for (i = 0; i < 64; i++) {
        if (((Slot6080 *)lbl_801E2730)[i].used != 0 && ((Slot6080 *)lbl_801E2730)[i].id == arg0) {
            return i;
        }
    }
    return -1;
}

void sndStreamARAMUpdate(u32 arg0, u32 a, u32 b, u32 c, u32 d) {
    extern void hwFlushStream(u32, u32, u32, u8, s32, s32);
    extern void hwSetStreamLoopPS(u32, u32);
    s32 idx;
    Slot6080 *s = ((Slot6080 *)lbl_801E2730);
    Slot6080 *p;
    u8 *m;
    hwDisableIrq();
    idx = find6080(arg0);
    if ((u32)(idx + 0x10000) != 0xFFFF) {
        p = &s[idx];
        m = &p->mode;
        switch (p->mode) {
        case 0:
            a <<= 1;
            b <<= 1;
            c <<= 1;
            d <<= 1;
            break;
        case 1:
            a = ((a / 7) << 2) & ~7;
            b = (((b + 13) / 7) << 2) & ~7;
            c = ((c / 7) << 2) & ~7;
            d = (((d + 13) / 7) << 2) & ~7;
            break;
        }
        if (b != 0) {
            hwFlushStream(s[idx].f10, a, b, s[idx].f5B, 0, 0);
        }
        if (d != 0) {
            hwFlushStream(s[idx].f10, c, d, s[idx].f5B, 0, 0);
        }
        if (*m == 1) {
            hwSetStreamLoopPS(s[idx].f48, *(u32 *)(s[idx].f10 + 0x40000000) >> 24);
        }
    }
    hwEnableIrq();
}

typedef struct Slot632C {
    u32 id;
    u32 flags;
    u8 used;
    u8 state;
    u8 pad_a[2];
    s32 f0C;
    s32 f10;
    s32 f14;
    s32 f18;
    u8 pad1C[4];
    s16 f20;
    u8 pad22[6];
    s16 f28[16];
    s32 f48;
    s32 f4C;
    s32 f50;
    u8 f54;
    u8 f55;
    u8 f56;
    u8 f57;
    u8 f58;
    u8 f59;
    u8 f5A;
    u8 f5B;
    s32 f5C;
} Slot632C;
extern u8 lbl_801FFCE4;
extern u8 lbl_801FFCE5;
s32 sndStreamActivate(u32);
u8 hwInitStream(s32);
u32 sndStreamAllocEx(u8 a0, s32 a1, s32 a2, s32 a3, u8 a4, s8 a5, s8 a6, u8 a7, u8 a8, u8 a9, u32 flags, s32 a11, s32 a12, s16 *a13) {
    extern u32 lbl_801FFD04;
    extern s32 sndStreamAllocLength(s32, s32);
    Slot632C *s = ((Slot632C *)lbl_801E2730);
    Slot632C *p;
    Slot632C *e;
    u32 id;
    u32 i;
    u32 j;
    u32 ret;
    hwDisableIrq();
    for (i = 0, p = s; i < 64; p++, i++) {
        if (p->used == 0) break;
    }
    if (i != 64) {
        do {
            id = lbl_801FFD04++;
            if ((u32)(id + 0x10000) == 0xFFFF) {
                id = lbl_801FFD04;
                lbl_801FFD04 = id + 1;
            }
            for (j = 0, p = s; j < 64; p++, j++) {
                if (p->used != 0 && id == p->id) break;
            }
        } while (j != 64);
        s[i].id = id;
        e = &s[i];
        ret = id;
        e->f10 = a1;
        e->f18 = sndStreamAllocLength(a2, flags);
        e->flags = flags;
        e->f14 = a2;
        e->f0C = a11;
        e->f48 = -1;
        if (flags & 1) {
            if (a13 != NULL) {
                s32 k;
                for (k = 0; k < 16; k++) {
                    e->f28[k] = a13[k];
                }
                e->f20 = 8;
            }
            s[i].state = 1;
        } else {
            e->state = 0;
        }
        s[i].f50 = a3;
        s[i].f5A = a9;
        s[i].f54 = a0;
        if (lbl_801FFCE5 != 0) {
            a5 = 0x40;
            a6 = 0;
        } else if (lbl_801FFCE4 == 0) {
            a6 = 0;
        }
        e = &s[i];
        e->f55 = a4;
        e->f56 = a5;
        e->f57 = a6;
        e->f58 = a7;
        e->f59 = a8;
        e->f4C = a12;
        e->f5C = -1;
        e->used = 3;
        e->f5B = hwInitStream(-1);
        if (e->f5B != 0xFF) {
            if (!(flags & 0x10000) && sndStreamActivate(ret) == 0) {
                ret = -1;
            }
        } else {
            ret = -1;
        }
        if ((u32)(ret + 0x10000) == 0xFFFF) {
            e->used = 0;
        }
    } else {
        ret = -1;
    }
    hwEnableIrq();
    return ret;
}

u32 sndStreamAllocLength(u32 arg0, u32 arg1) {
    if (arg1 & 1) {
        return (((((arg0 + 0xD) / 7) * 4) & ~7) + 0x1F) & ~0x1F;
    }
    return ((arg0 * 2) + 0x1F) & ~0x1F;
}

typedef struct Slot6784 {
    u32 id;
    u8 pad4[4];
    u8 used;
    u8 pad9[0x3F];
    s32 p48;
    u8 pad4C[9];
    u8 f55;
    u8 f56;
    u8 f57;
    u8 f58;
    u8 f59;
    u8 pad5A[2];
    s32 next;
} Slot6784;
static inline s32 find6784(u32 arg0) {
    s32 i;
    for (i = 0; i < 64; i++) {
        if (((Slot6784 *)lbl_801E2730)[i].used != 0 && ((Slot6784 *)lbl_801E2730)[i].id == arg0) {
            return i;
        }
    }
    return -1;
}

void sndStreamMixParameterEx(u32 arg0, u8 arg1, u8 arg2, u8 arg3, u8 arg4, u8 arg5) {
    extern void hwSetVolume(s32, s32, s32, s32, f32, f32, f32, f32);
    s32 idx;
    Slot6784 *s = ((Slot6784 *)lbl_801E2730);
    hwDisableIrq();
    idx = find6784(arg0);
    if ((u32)(idx + 0x10000) != 0xFFFF) {
        u8 *base = (u8 *)s;
        Slot6784 *e = (Slot6784 *)(base + idx * 0x60);
        e->f55 = arg1;
        e->f56 = arg2;
        e->f57 = arg3;
        e->f58 = arg4;
        e->f59 = arg5;
        if (e->used == 2) {
            hwSetVolume(e->p48, 0, arg2 << 16, arg3 << 16, lbl_80201944 * arg1, lbl_80201944 * arg4, lbl_80201944 * arg5, lbl_80201944);
        }
        {
            u8 *q = base + 0x5C;
            s32 nx = *(s32 *)(q + (u32)(idx * 0x60));
            if ((u32)(nx + 0x10000) != 0xFFFF) {
                sndStreamMixParameterEx(*(u32 *)(q + idx * 0x60), arg1, arg2, arg3, arg4, arg5);
            }
        }
    }
    hwEnableIrq();
}

typedef struct Slot2730 {
    u32 id;
    u8 pad4[4];
    u8 used;
    u8 pad9[0x52];
    u8 f5B;
    s32 next;
} Slot2730;
void sndStreamDeactivate(u32);
void hwExitStream(u8);
static inline s32 find2730(u32 arg0) {
    s32 i;
    for (i = 0; i < 64; i++) {
        if (((Slot2730 *)lbl_801E2730)[i].used != 0 && ((Slot2730 *)lbl_801E2730)[i].id == arg0) {
            return i;
        }
    }
    return -1;
}

void sndStreamFree(u32 arg0) {
    s32 i;
    s32 j;
    u32 n;
    u8 *p;
    u8 *q;
    Slot2730 *s = ((Slot2730 *)lbl_801E2730);
    hwDisableIrq();
    i = find2730(arg0);
    if ((u32)(i + 0x10000) != 0xFFFF) {
        s32 *np;
        sndStreamDeactivate(arg0);
        p = (u8 *)s + 0x5B;
        hwExitStream(p[i * 0x60]);
        q = (u8 *)s + 0x5C;
        np = (s32 *)(q + i * 0x60);
        n = *np;
        if ((u32)(n + 0x10000) != 0xFFFF) {
            hwDisableIrq();
            j = GetPrivateIndex(n);
            if ((u32)(j + 0x10000) != 0xFFFF) {
                sndStreamDeactivate(n);
                hwExitStream(p[j * 0x60]);
                np = (s32 *)(q + j * 0x60);
                if ((u32)(*np + 0x10000) != 0xFFFF) {
                    sndStreamFree(*np);
                }
                s[j].used = 0;
            }
            hwEnableIrq();
        }
        s[i].used = 0;
    }
    hwEnableIrq();
}

#pragma push
typedef struct Slot126BE8 {
    u32 id;
    u8 pad4[4];
    u8 used;
    u8 pad9[0x13];
    s32 f1C;
    u8 pad20[0x28];
    s32 f48;
    u8 pad4C[8];
    u8 f54;
    u8 pad55[7];
    s32 next;
} Slot126BE8;
s32 voiceBlock(u8);
static inline s32 find126(u32 arg0) {
    s32 i;
    for (i = 0; i < 64; i++) {
        if (((Slot126BE8 *)lbl_801E2730)[i].used != 0 && ((Slot126BE8 *)lbl_801E2730)[i].id == arg0) {
            return i;
        }
    }
    return -1;
}

s32 sndStreamActivate(u32 arg0) {
    s32 ret = 0;
    s32 i;
    s32 t;
    Slot126BE8 *s = ((Slot126BE8 *)lbl_801E2730);
    hwDisableIrq();
    i = find126(arg0);
    if ((u32)(i + 0x10000) != 0xFFFF) {
        u8 *p;
        if (s[i].used == 3) {
            t = voiceBlock(s[i].f54);
            s[i].f48 = t;
            if ((u32)(t + 0x10000) == 0xFFFF) {
                hwEnableIrq();
                return 0;
            }
            s[i].f1C = 0;
            s[i].used = 1;
        }
        p = (u8 *)s + 0x5C;
        if ((u32)(*(s32 *)(p + i * 0x60) + 0x10000) != 0xFFFF) {
            ret = sndStreamActivate(*(s32 *)(p + i * 0x60));
        } else {
            ret = 1;
        }
    }
    hwEnableIrq();
    return ret;
}

#pragma scheduling reset
#pragma pop

typedef struct Slot126DE8 {
    u32 id;
    u8 pad4[4];
    u8 used;
    u8 pad9[0x3f];
    s32 f48;
    u8 pad4C[0x10];
    s32 next;
} Slot126DE8;
static inline s32 find126DE8(u32 arg0) {
    s32 i;
    for (i = 0; i < 64; i++) {
        if (((Slot126DE8 *)lbl_801E2730)[i].used != 0 && ((Slot126DE8 *)lbl_801E2730)[i].id == arg0) {
            return i;
        }
    }
    return -1;
}

void sndStreamDeactivate(u32 arg0) {
    extern void voiceUnblock(s32);
    s32 i;
    s32 j;
    s32 n;
    Slot126DE8 *s = ((Slot126DE8 *)lbl_801E2730);
    hwDisableIrq();
    i = find126DE8(arg0);
    if ((u32)(i + 0x10000) != 0xFFFF) {
        u8 *u = &s[0].used;
        u8 *e = u + i * 0x60;
        u8 t = *e;
        if (t == 1 || t == 2) {
            if (t == 2) {
                voiceUnblock(s[i].f48);
            }
            *e = 3;
        }
        {
            s32 *q = &s[0].next;
            n = *(s32 *)((u8 *)q + i * 0x60);
            if ((u32)(n + 0x10000) != 0xFFFF) {
                hwDisableIrq();
                j = GetPrivateIndex(n);
                if ((u32)(j + 0x10000) != 0xFFFF) {
                    u8 *f = u + j * 0x60;
                    u8 t2 = *f;
                    if (t2 == 1 || t2 == 2) {
                        if (t2 == 2) {
                            voiceUnblock(s[j].f48);
                        }
                        *f = 3;
                    }
                    n = *(s32 *)((u8 *)q + j * 0x60);
                    if ((u32)(n + 0x10000) != 0xFFFF) {
                        sndStreamDeactivate(n);
                    }
                }
                hwEnableIrq();
            }
        }
    }
    hwEnableIrq();
}
