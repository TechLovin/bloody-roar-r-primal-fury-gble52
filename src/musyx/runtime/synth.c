/* musyx/runtime/synth.c: 0x80121D68-0x80124D70. MusyX, the sound library; file and function names from the public MusyX source (AxioDL/musyx), whose compiled code matches (docs/library_functions.tsv). */
#include "common.h"

typedef struct HEnt { struct HEnt *next; struct HEnt *prev; u8 state; u8 idx; u8 pad[0x1868 - 0xA]; } HEnt;
typedef struct PNode { struct PNode *next; struct PNode *prev; u8 pad[0xC]; } PNode;
typedef struct Pools { PNode nodes[0x100]; HEnt ents[8]; u16 fill[128]; } Pools;
extern Pools lbl_801D3DD8;
extern HEnt *lbl_801FFCB4;
extern s32 lbl_801FFCB8;
extern s32 lbl_801FFCBC;
extern PNode *lbl_801FFCA4;
extern s32 lbl_801FFCB0;
void synthSetBpm(u32 arg0, u8 arg1, u8 arg2) {
    extern u32 lbl_801E1618[][16];
    u32 t;
    if (arg1 == 0xFF) {
        arg1 = 8;
    }
    t = arg0 * 8;
    lbl_801E1618[arg1][arg2] = (t * 0x600) / 240;
}

u32 synthGetTicksPerSecond(u8 *arg0) {
    extern u32 lbl_801E1618[][16];
    u32 idx = arg0[0x122] == 0xFF ? 8 : arg0[0x122];
    return lbl_801E1618[idx][arg0[0x123]];
}

void inpSetMidiPortState(u8, u8, u8);
void synthInitPortamento(u8 *e) {
    u64 f = *(u64 *)(e + 0x114);
    if (!(f & 0x20000)) {
        if (e[0x135] == 1) {
            if (!(f & 0x1000)) {
                *(s32 *)(e + 0x140) = 0;
            } else {
                *(s32 *)(e + 0x140) = *(s32 *)(e + 0x138);
            }
        } else {
            *(s32 *)(e + 0x140) = *(s32 *)(e + 0x138);
        }
        *(s32 *)(e + 0x13C) = e[0x134] << 16;
    }
    if (e[0x121] != 0xFF) {
        inpSetMidiPortState(e[0x121], e[0x122], 1);
    }
}

#pragma push
#pragma pack(push, 4)
typedef struct E1E90 {
    u8 pad0[0xEC];
    s32 ec;
    s32 f0;
    s32 f4;
    u8 pad1[0x114 - 0xF8];
    u64 flags;
    u8 pad2[0x121 - 0x11C];
    u8 b121;
    u8 b122;
    u8 pad3[0x130 - 0x123];
    u16 h130;
    s8 s132;
    u8 b133;
    u8 b134;
    u8 pad4[0x13C - 0x135];
    s32 w13c;
    s32 w140;
    u8 pad5[0x408 - 0x144];
} E1E90;
#pragma pack(pop)
typedef struct T1E90 { u8 pad[0x210]; u8 cnt; } T1E90;
extern T1E90 lbl_801E19D8;
extern void vidRemoveVoiceReferences();
extern s32 vidMakeNew();
extern void voiceSetLastStarted(void *);
extern void inpSetMidiLastNote(u8, u8, u8);
s32 do_voice_portamento(u8 arg0, u8 arg1, u8 arg2) {
    extern E1E90 *lbl_801FFCE8;
    extern u32 hwIsActive(u32);
    E1E90 *found;
    s32 prev;
    s32 res = -1;
    E1E90 *e = lbl_801FFCE8;
    u32 i = 0;
    u32 off = i * 0x408;
    while (i < lbl_801E19D8.cnt) {
        if ((u32)(e->f4 + 0x10000) != 0xFFFF && e->b121 == arg1 && e->b122 == arg2) {
            u64 fl = e->flags;
            if ((fl & 0x10) != 0 && (fl & 0x10000000008ULL) != 0x10000000008ULL && hwIsActive(i) != 0) {
                found = e;
                e->w13c = (e->h130 << 16) + ((e->s132 << 16) / 100);
                e->b134 = e->h130;
                e->h130 = arg0 + ((u8)e->h130 - e->b133);
                e->b133 = arg0;
                e->s132 = 0;
                e->w140 = 0;
                e->flags |= 0x20000;
                vidRemoveVoiceReferences((u8 *)lbl_801FFCE8 + off);
                if ((u32)(res + 0x10000) == 0xFFFF) {
                    e->ec = -1;
                    e->f0 = -1;
                    prev = e->f4;
                    res = vidMakeNew((u8 *)lbl_801FFCE8 + off, 1);
                } else {
                    ((E1E90 *)((u8 *)lbl_801FFCE8))[(u8)prev].ec = e->f4;
                    e->f0 = prev;
                    prev = e->f4;
                    vidMakeNew((u8 *)lbl_801FFCE8 + off, 0);
                }
            }
        }
        off += 0x408;
        i++;
        e++;
    }
    if ((u32)(res + 0x10000) != 0xFFFF) {
        voiceSetLastStarted(found);
        inpSetMidiLastNote(found->b121, found->b122, (u8)found->h130);
    }
    return res;
}

#pragma pop

typedef struct { u16 id; u8 b2; u8 b3; s8 b4; u8 b5; s16 off; u8 b8; u8 pad[3]; } Ent80122088;
extern Ent80122088 *dataGetLayer(u16, u16 *);
extern s32 vidMakeRoot(void *);
static inline u32 chk80122088(s32 nt, s32 a7, u8 p8) {
    extern u8 inpGetMidiPortState(s32, u8);
    extern s32 do_voice_portamento(s32, s32, u8);
    u32 r;
    if (inpGetMidiPortState(a7, p8) != 0) {
        r = do_voice_portamento(nt & 0x7F, a7, p8);
        if (r != 0xFFFFFFFF) {
            return r;
        }
    }
    return 0xFFFFFFFF;
}

s32 StartLayer(u16 a0, s16 a1, s32 a2, s32 a3, u32 a4, u8 a5, u8 a6, s32 a7, u8 p8, u8 pC, u16 p10, u16 p14, u8 p18, u8 p1C, s32 p20) {
    extern s32 StartKeymap();
    extern s32 macStart(u16, u8, s32, s32, s32, s32, u8, s32, u8, u8, u16, u16, u8, u8, u8, s32);
    extern u8 *lbl_801FFCE8;
    u16 cnt;
    Ent80122088 *e;
    u32 res = 0xFFFFFFFF;
    u32 prev;
    e = dataGetLayer(a0, &cnt);
    if (e != NULL) {
        for (; cnt != 0; e++, cnt--) {
            if (e->id != 0xFFFF && e->b2 <= (a4 & 0x7F) && e->b3 >= (a4 & 0x7F)) {
                s32 t, nt;
                u8 pan, v;
                u32 r;
                t = (a4 & 0x7F) + e->b4;
                if (t > 0x7F) nt = 0x7F;
                else if (t < 0) nt = 0;
                else nt = t;
                if (!(e->id & 0xC000)) {
                    r = chk80122088(nt, a7, p8);
                    if (r != 0xFFFFFFFF) return r;
                }
                if (!(e->b8 & 0x80)) {
                    t = e->b8 - 0x40 + a6;
                    if (t < 0) pan = 0;
                    else if (t > 0x7F) pan = 0x7F;
                    else pan = t;
                } else {
                    pan = 0x80;
                }
                v = (a5 * e->b5) / 127;
                a1 += e->off;
                a1 = (a1 > 0xFF) ? 0xFF : (a1 < 0) ? 0 : a1;
                switch (e->id & 0xC000) {
                case 0:
                    if (res == 0xFFFFFFFF) {
                        prev = macStart(e->id, a1, a2, a3, nt | (a4 & 0x80), v, pan, a7, p8, pC, p10, p14, 0, p18, p1C, p20);
                        if (prev != 0xFFFFFFFF) {
                            res = vidMakeRoot(lbl_801FFCE8 + (u8)prev * 0x408);
                        }
                    } else {
                        r = macStart(e->id, a1, a2, a3, nt | (a4 & 0x80), v, pan, a7, p8, pC, p10, p14, 0, p18, p1C, p20);
                        if (r != 0xFFFFFFFF) {
                            *(s32 *)(lbl_801FFCE8 + (u8)prev * 0x408 + 0xEC) = r;
                            *(s32 *)(lbl_801FFCE8 + (u8)r * 0x408 + 0xF0) = prev;
                            prev = r;
                        }
                    }
                    break;
                case 0x4000:
                    if (res == 0xFFFFFFFF) {
                        prev = StartKeymap(e->id, a1, a2, a3, nt | (a4 & 0x80), v, pan, a7, p8, pC, p10, p14, 0, p18, p1C, p20);
                        if (prev != 0xFFFFFFFF) {
                            res = vidMakeRoot(lbl_801FFCE8 + (u8)prev * 0x408);
                        }
                    } else {
                        r = StartKeymap(e->id, a1, a2, a3, nt | (a4 & 0x80), v, pan, a7, p8, pC, p10, p14, 0, p18, p1C, p20);
                        if (r != 0xFFFFFFFF) {
                            *(s32 *)(lbl_801FFCE8 + (u8)prev * 0x408 + 0xEC) = r;
                            *(s32 *)(lbl_801FFCE8 + (u8)r * 0x408 + 0xF0) = prev;
                            prev = r;
                        }
                    }
                    break;
                }
            }
        }
    }
    return res;
}

typedef struct { u16 id; s8 b2; u8 b3; s16 off; s16 pad; } Ent80122474;
extern Ent80122474 *dataGetKeymap();
s32 StartKeymap(s32 a0, s16 a1, s32 a2, s32 a3, u32 a4, s32 a5, u32 a6, s32 a7, u8 p8, u8 pC, u16 p10, u16 p14, u32 p18, u8 p1C, u8 p20, s32 p24) {
    extern u8 inpGetMidiPortState(s32, u8);
    extern s32 do_voice_portamento(s32, s32, u8);
    extern s32 StartLayer(u16, s16, s32, s32, s32, s32, u8, s32, u8, u8, u16, u16, u8, u8, s32);
    extern s32 macStart(u16, u8, s32, s32, s32, s32, u8, s32, u8, u8, u16, u16, u8, u8, u8, s32);
    u8 *tbl = (u8 *)dataGetKeymap();
    if (tbl != 0) {
        u32 off = (a4 & 0x7F) << 3;
        if (*(u16 *)(tbl + off) != 0xFFFF) {
            u8 *e = tbl + off;
            u16 flags = *(u16 *)e;
            s32 kind = flags & 0xC000;
            if (kind != 0x4000) {
                s32 v;
                s32 t;
                s32 idx;
                s16 n;
                if (!(e[3] & 0x80)) {
                    v = (s32)(tbl + (a4 & 0xFF) * 8)[3] - 0x40 + (a6 & 0xFF);
                    if (v < 0) a6 = 0;
                    else if (v > 0x7F) a6 = 0x7F;
                    else a6 = v & 0xFF;
                } else {
                    a6 = 0x80;
                }
                idx = (a4 & 0x7F) + (s8)e[2];
                if (idx > 0x7F) t = 0x7F;
                else if (idx < 0) t = 0;
                else t = idx;
                a1 += *(s16 *)(e + 4);
                n = a1;
                if (n > 0xFF) n = 0xFF;
                else if (a1 < 0) n = 0;
                a1 = n;
                if (kind == 0) {
                    if (p18 != 0) {
                        s32 r;
                        if (inpGetMidiPortState(a7, p8) != 0 && (r = do_voice_portamento(t & 0x7F, a7, p8), r != -1)) {
                        } else {
                            r = -1;
                        }
                        if (r != -1) return r;
                    }
                    return macStart(*(u16 *)e, (u8)a1, a2, a3, t | (a4 & 0x80), a5, a6, a7, p8, pC, p10, p14, (u8)p18, p1C, p20, p24);
                }
                if (p18 != 0) {
                    return StartLayer(flags, a1, a2, a3, t | (a4 & 0x80), a5, a6, a7, p8, pC, p10, p14, p1C, p20, p24);
                }
            }
        }
    }
    return -1;
}

static inline s32 lookup_801226B8(s32 a3, s32 a6, s32 a7) {
    extern s32 do_voice_portamento(s32, s32, s32);
    extern u8 inpGetMidiPortState(s32, s32);
    if (inpGetMidiPortState(a6, a7) != 0) {
        s32 r = do_voice_portamento(a3 & 0x7F, a6, a7);
        if ((u32)(r + 0x10000) == 0xFFFF) {
            return -1;
        }
        return r;
    }
    return -1;
}

s32 synthStartSound(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7, u8 s8, u16 sC, u16 s10, u8 s14, s16 s18, u8 s1C, s32 s20) {
    extern s32 do_voice_portamento(s32, s32, s32);
    extern s32 StartLayer();
    extern s32 StartKeymap();
    extern s32 macStart();
    extern u8 inpGetMidiPortState(s32, s32);
    s32 r;
    s32 v;
    v = a1 + s18;
    if ((u8)v > 0xFF) {
        v = (u8)0xFF;
    }
    switch (a0 & 0xC000) {
    case 0x0:
        if (inpGetMidiPortState(a6, a7) != 0) {
            r = do_voice_portamento(a3 & 0x7F, a6, a7);
            if ((u32)(r + 0x10000) == 0xFFFF) {
                r = -1;
            }
        } else {
            r = -1;
        }
        if ((u32)(r + 0x10000) != 0xFFFF) {
            return r;
        }
        return macStart(a0, v, a2, a0, a3, a4, a5, a6, a7, s8, sC, s10, 1, s14, s1C, s20);
    case 0x4000:
        return StartKeymap(a0, v, a2, a0, a3, a4, a5, a6, a7, s8, sC, s10, 1, s14, s1C, s20);
    case 0x8000:
        return StartLayer(a0, v, a2, a0, a3, a4, a5, a6, a7, s8, sC, s10, s14, s1C, s20);
    default:
        return -1;
    }
}

typedef struct { u32 a; u32 b; u32 c; s16 pos; s16 last; } LfoEnt;
typedef struct Chan {
    u8 _0[0x24];
    u32 t24; u32 t28; u8 _2c[8]; u32 t34;
    u8 _38[0x70];
    u8 a8; u8 _a9[0x6b];
    u64 flags;
    u8 _11c[5]; u8 b121; u8 b122; u8 _123[5];
    u32 _128; u8 _12c[4]; u16 h130; u8 _132pad; s8 b132;
    u8 _133; u8 b134; u8 b135; u8 _136[2];
    u32 w138; u32 w13c; u32 w140; u8 _144[1]; u8 b144; u8 b145; u8 _146[2];
    u32 w148; u32 w14c; u32 w150; s16 h154; u8 _156[0x1e];
    u32 w174; u32 w178; u32 w17c; u32 _180; u32 w184; u32 w188; u32 w18c;
    u8 _190[0x14]; u32 w1a4; u32 w1a8; u32 w1ac; u8 _1b0[4]; u32 w1b4; u8 _1b8[4]; u8 b1bc; u8 b1bd; u8 _1be[2];
    LfoEnt lfo[2];
    u8 _1d8[2]; u8 b1da; u8 b1db; u16 h1dc; u8 _1de[2];
    u8 w1e0[8]; u32 w1e8; u8 _1ec[0x1c]; s16 h208; u16 h20a; u8 _20c[0xc]; u32 w218;
    u8 _21c[0x1ec];
} Chan;
s16 sndSin(u16, u32, u32);
void hwSetPitch(s32, u16);
void LowPrecisionHandler(s32 arg0) {
    extern Chan *lbl_801FFCE8;
    extern u32 lbl_801FFCF8;
    extern u32 lbl_801FFCFC;
    extern u32 hwIsActive(s32);
    extern void synthAddJob(void *, s32, s32);
    Chan *c = (Chan *)((u8 *)lbl_801FFCE8 + arg0 * 0x408);
    if (hwIsActive(arg0) != 0 || c->t34 != 0) {
        u32 dt; u32 r30;
        s32 i;
        c->t24 = lbl_801FFCF8;
        dt = lbl_801FFCFC - c->t28;
        c->t28 = lbl_801FFCFC;
        for (i = 0; i < 2; i++) {
            if (c->lfo[i].b != 0) {
                c->lfo[i].a += dt;
                c->lfo[i].pos = sndSin((u16)(((c->lfo[i].a % c->lfo[i].b) * 16) / (c->lfo[i].b >> 8)), c->lfo[i].a, c->lfo[i].b);
            }
        }
        r30 = 0;
        synthAddJob(c, 0, 0xF00);
        hwSetPitch(arg0, (u16)r30);
    }
    if (c->a8 != 0) {
        c->a8 = 0;
        c->w218 = 0x1fff;
    }
}

#pragma push
#pragma pack(push, 1)
typedef struct Fn80123050Obj {
    u8 pad0[0x2C]; u32 unk2C; u32 unk30; u32 unk34;
    u8 pad38[0xA8 - 0x38]; u8 unkA8;
    u8 padA9[0x10C - 0xA9]; u8 unk10C; u8 pad10D; u16 unk10E; u32 unk110; u64 flags;
    u8 pad11C[0x11D - 0x11C]; u8 unk11D; u8 unk11E; u8 pad11F; u8 unk120;
    u8 pad121[0x158 - 0x121]; u32 unk158; u8 pad15C[4]; f32 unk160; s32 unk164; s32 unk168; f32 unk16C;
    u16 unk170; u16 unk172; s32 unk174; s32 unk178;
    u8 pad17C[0x194 - 0x17C]; u8 unk194; u8 unk195; u8 unk196; u8 pad197[0x198 - 0x197];
    s32 unk198; s32 unk19C; s32 unk1A0;
    u8 pad1A4[0x218 - 0x1A4]; u32 unk218;
    u8 pad21C[0x404 - 0x21C]; s16 unk404; u8 pad406[2];
} Fn80123050Obj;
#pragma pack(pop)
extern u8 lbl_801FFCE4;
extern u8 lbl_801FFCE5;
extern f32 lbl_80201900;
extern f32 lbl_80201904;
extern f32 lbl_80201908;
extern f32 lbl_8020190C;
extern f32 lbl_80201910;
extern f32 lbl_80201914;
extern f32 lbl_80201918;
extern f32 lbl_8020191C;
extern f32 lbl_80201920;
extern u16 inpGetModulation(void *);
extern s16 inpGetTremolo(void *);
extern u16 inpGetPanning(void *);
extern s32 inpGetSurPanning(void *);
extern u16 inpGetVolume(void *);
extern u16 inpGetReverb(void *, f32);
extern u16 inpGetPreAuxA(void *, f32, f32, f32);
extern u16 inpGetPostAuxB(void *, f32, f32, f32);
extern u16 inpGetPreAuxB(void *, f32);
extern void hwSetPriority(s32, u32, u8);
extern void hwSetVolume(s32, u8, s32, s32, f32, f32, f32, f32);
void ZeroOffsetHandler(s32 arg0) {
    extern u8 lbl_801E1618[];
    extern Fn80123050Obj *lbl_801FFCE8;
    extern u32 lbl_801FFCF8;
    extern u32 hwIsActive();
    extern u8 hwGetTimeOffset(void);
    extern void synthAddJob(void *, s32, s32);
    u8 *base = lbl_801E1618;
    Fn80123050Obj *p = &lbl_801FFCE8[arg0];
    u32 dt;
    s32 changed;
    f32 scale, f31;
    s32 idx;
    if (hwIsActive(arg0) != 0 || p->unk34 != 0) {
        dt = (u32)(*(u64 *)&lbl_801FFCF8 - *(u64 *)&p->unk2C);
        *(u64 *)&p->unk2C = *(u64 *)&lbl_801FFCF8;
        if ((p->flags & 0x8000) != 0) {
            p->unk1A0 += p->unk198 * (dt >> 8);
            if (p->unk198 < 0) {
                if (p->unk19C >= p->unk1A0) {
                    p->unk1A0 = p->unk19C;
                    p->flags &= ~0x8000ULL;
                }
            } else {
                if (p->unk19C <= p->unk1A0) {
                    p->unk1A0 = p->unk19C;
                    p->flags &= ~0x8000ULL;
                }
            }
            changed = 1;
            p->unk158 = p->unk1A0;
        } else {
            changed = (p->flags & 0x100000000000ULL) != 0;
        }
        p->flags &= ~0x100000000000ULL;
        if (p->unk11D != 0) {
            idx = 0x16;
        } else {
            idx = 0x15;
        }
        {
            f32 *q = (f32 *)(base + p->unk11E * 0x30);
            scale = q[0x5E8 / 4] * q[0x5D4 / 4] * *(f32 *)(base + idx * 0x30 + 0x5D4);
        }
        if (p->unk120 != 0xFF) {
            scale *= lbl_80201904 * (f32)base[p->unk120 + 0xBD4];
            f31 = lbl_80201900 * (f32)p->unk158 * scale;
        } else {
            f31 = lbl_80201900 * (f32)p->unk158 * scale;
        }
        if (scale != p->unk160) {
            p->unk160 = scale;
            changed = 1;
        }
        if ((p->unk170 | p->unk172) != 0) {
            u16 a = inpGetModulation(p);
            s16 b = inpGetTremolo(p);
            f32 cur = p->unk16C;
            f32 t2 = lbl_80201908 * (f32)(0x2000 - ((0x2000 - (b - 0x2000)) >> 1));
            f32 tgt = lbl_8020190C * ((f32)p->unk170 * (lbl_80201910 - (lbl_80201914 * ((f32)a * (f32)(0x1000 - p->unk172)))));
            if (cur < tgt) {
                f32 n = cur + lbl_80201918;
                p->unk16C = n;
                if (n > tgt) {
                    p->unk16C = tgt;
                }
            } else if (cur > tgt) {
                f32 n = cur - lbl_80201918;
                p->unk16C = n;
                if (n < tgt) {
                    p->unk16C = tgt;
                }
            }
            changed = 1;
            f31 *= lbl_80201910 - (t2 * (lbl_80201910 - p->unk16C));
        }
        if (lbl_801FFCE5 == 0) {
            if ((p->flags & 0x200000000000ULL) != 0 || (p->unk218 & 6)) {
                s32 v;
                p->flags &= ~0x200000000000ULL;
                v = p->unk174 + (((u32)inpGetPanning(p) - 0x2000) << 9);
                if (v < 0) {
                    v = 0;
                } else if (v > 0x7F0000) {
                    v = 0x7F0000;
                }
                p->unk164 = v;
                if (lbl_801FFCE4 != 0) {
                    u32 w = p->unk178 + (((u32)inpGetSurPanning(p) << 9) & 0x01FFFE00);
                    p->unk168 = w;
                    if (w > 0x7F0000) {
                        p->unk168 = 0x7F0000;
                    }
                } else {
                    p->unk168 = 0;
                }
                changed = 1;
            } else if (lbl_801FFCE4 == 0) {
                p->unk168 = 0;
            }
        } else {
            p->unk164 = 0x400000;
            p->unk168 = 0;
        }
        if (changed != 0 || (p->unk218 & 0xF01)) {
            f32 f31b = f31 * (lbl_8020191C * (f32)inpGetVolume(p));
            f32 f3 = f31b * (f32)inpGetReverb(p, 0);
            f32 f2 = lbl_8020191C * f3;
            f32 f1 = (f32)p->unk194 * f2;
            f32 f30 = lbl_80201904 * f1;
            f32 r1 = (f32)inpGetPreAuxA(p, f1, f2, f3);
            f32 f29 = (lbl_80201904 * (f32)p->unk195) + ((lbl_8020191C * r1) + f30);
            f32 g1 = f31b * (f32)inpGetPostAuxB(p, 0, 0, 0);
            f32 g30 = lbl_8020191C * g1;
            f32 g4 = (f32)inpGetPreAuxB(p, 0);
            p->unk404 = (s16)(lbl_80201920 * f31b);
            hwSetVolume(arg0, p->unk196, p->unk164, p->unk168, f31b, f29, (lbl_8020191C * g4) + g30, g4);
        }
        if (p->unk110 != 0) {
            u32 n = p->unk110 - p->unk10E * dt;
            p->unk110 = n;
            if ((s32)n < 0) {
                p->unk110 = 0;
            }
            hwSetPriority(arg0, ((p->unk110 >> 15) & 0xFFFFFF) | (p->unk10C << 24), p->unk10C);
        }
        synthAddJob(p, 1, (5 - hwGetTimeOffset()) << 8);
    }
    if (p->unkA8 != 0) {
        p->unkA8 = 0;
        p->unk218 = 0x1FFF;
    }
}

#pragma pop

#pragma push
#pragma pack(push, 1)
typedef struct Fn801236E8Obj {
    u8 pad0[0x34]; u32 unk34;
    u8 pad38[0xA8 - 0x38]; u8 unkA8;
    u8 padA9[0x114 - 0xA9]; u64 flags;
    u8 pad11C[0x11F - 0x11C]; u8 unk11F;
    u8 pad120[0x1E0 - 0x120]; u8 unk1E0[0x38];
    u32 unk218;
    u8 pad21C[0x408 - 0x21C];
} Fn801236E8Obj;
#pragma pack(pop)
u16 inpGetPedal(Fn801236E8Obj *);
void macSetPedalState(Fn801236E8Obj *, u32);
u32 adsrRelease(void *);
void hwStart(s32, u8);
void hwKeyOff(s32);
void EventHandler(s32 arg0) {
    extern Fn801236E8Obj *lbl_801FFCE8;
    extern u32 hwIsActive();
    Fn801236E8Obj *p = &lbl_801FFCE8[arg0];
    if (hwIsActive(arg0) != 0 || p->unk34 != 0) {
        macSetPedalState(p, (u32)(0x1F80 - inpGetPedal(p)) >> 31);
        if ((p->flags & 0x20) != 0) {
            p->flags &= ~0x20ULL;
            p->flags |= 0x10;
            hwStart(arg0, p->unk11F);
        }
        if ((p->flags & 0x10000000090ULL) == 0x90) {
            p->flags &= ~0x90ULL;
            hwKeyOff(arg0);
            if ((p->flags & 0x20000000000ULL) != 0 && adsrRelease(p->unk1E0) != 0) {
                p->flags &= ~0x20000000000ULL;
            }
        }
    }
    if (p->unkA8 != 0) {
        p->unkA8 = 0;
        p->unk218 = 0x1FFF;
    }
}

#pragma pop

typedef struct LNode { struct LNode *next; struct LNode *prev; u8 pad8; u8 bucket; u16 padA; } LNode;
extern u8 lbl_801FFCC1;
typedef struct LBucket { LNode *h[3]; } LBucket;
typedef struct LTable { char pad[0x240]; LBucket b[32]; } LTable;
void synthAddJob(LNode *arg0, s32 kind, u32 arg2) {
    extern char lbl_801E1618[];
    LTable *t = (LTable *)lbl_801E1618;
    u8 b = ((arg2 >> 8) + lbl_801FFCC1) & 0x1F;
    LNode **head;
    LNode **base = t->b[b].h;
    LNode *node;
    LNode *first;
    switch (kind) {
    case 0:
        node = arg0;
        if (node->bucket != 0xFF) {
            if (node->bucket == b) return;
            if (node->next) node->next->prev = node->prev;
            if (node->prev) node->prev->next = node->next;
            else t->b[node->bucket].h[0] = node->next;
        }
        head = base;
        break;
    case 1:
        node = arg0 + 1;
        if (node->bucket != 0xFF) {
            if (node->bucket == b) return;
            if (node->next) node->next->prev = node->prev;
            if (node->prev) node->prev->next = node->next;
            else t->b[node->bucket].h[2] = node->next;
        }
        head = base + 2;
        break;
    case 2:
        node = arg0 + 2;
        if (node->bucket != 0xFF) return;
        head = base + 1;
        break;
    }
    node->bucket = b;
    first = *head;
    node->next = first;
    if (first) (*head)->prev = node;
    node->prev = 0;
    *head = node;
}

void synthStartSynthJobHandling(void *arg0) {
    extern s32 lbl_801FFCF8;
    extern void synthAddJob(void *, s32, s32);
    *(u64 *)((u8 *)arg0 + 0x24) = *(u64 *)&lbl_801FFCF8;
    *(u64 *)((u8 *)arg0 + 0x2C) = *(u64 *)&lbl_801FFCF8;
    synthAddJob(arg0, 0, 0);
    synthAddJob(arg0, 1, 0);
}

void synthForceLowPrecisionUpdate(s32 arg0) {
    extern void synthAddJob(s32, s32, s32);
    synthAddJob(arg0, 0, 0);
    synthAddJob(arg0, 1, 0);
}

void synthKeyStateUpdate(s32 arg0) {
    M2C_UNK synthAddJob(s32, s32, s32);
    synthAddJob(arg0, 2, 0);
}

typedef struct Node {
    struct Node *next;
    u8 unk4[4];
    u8 unk8;
    u8 unk9;
} Node;
void HandleJobQueue(Node **arg0, void (*arg1)()) {
    extern u8 *lbl_801FFCE8;
    Node *p = *arg0;
    Node *next;
    while (p != NULL) {
        next = p->next;
        p->unk9 = 0xFF;
        p = (Node *)p->unk8;
        if (lbl_801FFCE8[(u32)p * 0x408 + 0x11C] == 0) {
            arg1();
        }
        p = next;
    }
    *arg0 = NULL;
}

void HandleFaderTermination(void *arg0) {
    M2C_UNK seqPause(s32);
    M2C_UNK seqStop(s32);
    M2C_UNK seqMute(s32, M2C_UNK, M2C_UNK);
    u8 temp_r0;

    temp_r0 = M2C_FIELD(arg0, u8 *, 0x2C);
    switch ((s32) temp_r0) {                        /* irregular */
    case 1:
        seqStop(M2C_FIELD(arg0, s32 *, 0x28));
        return;
    case 2:
        seqPause(M2C_FIELD(arg0, s32 *, 0x28));
        return;
    case 3:
        seqMute(M2C_FIELD(arg0, s32 *, 0x28), 0, 0);
        return;
    }
}

typedef struct Ent {
    f32 cur;
    f32 to;
    f32 from;
    f32 t;
    f32 dt;
    f32 cur2;
    f32 to2;
    f32 from2;
    f32 t2;
    f32 dt2;
    s32 arg;
    u8 kind;
} Ent;
extern u8 lbl_801FFCCC[];
extern u8 lbl_801FFCD4[];
extern f32 lbl_80201938;
extern void macHandle(s32);
extern void seqPause(s32);
extern void seqStop(s32);
extern void seqMute(s32, s32, s32);
extern s16 inpGetAuxA(u8, u8, u8, u8);
extern s16 inpGetAuxB(u8, u8, u8, u8);
extern void hwFrameDone();
typedef void (*CbFn)(int, s16 *, u32);
void synthHandle(s32 arg0) {
    extern char lbl_801E1618[];
    extern u8 lbl_801FFCD0[];
    extern u8 lbl_801FFCD8[];
    extern u32 lbl_801FFCDC;
    extern u32 lbl_801FFCE0;
    extern s32 lbl_801FFCF8;
    extern void LowPrecisionHandler();
    extern void ZeroOffsetHandler();
    extern void EventHandler();
    extern void HandleJobQueue(void *, void (*)());
    extern u8 hwGetTimeOffset();
    char *base = lbl_801E1618;
    if (*(u32 *)(base + 0x3C4) != 0) {
        char *t;
        macHandle(arg0);
        t = base + lbl_801FFCC1 * 0xC;
        t += 0x240;
        HandleJobQueue(t, LowPrecisionHandler);
        HandleJobQueue(t + 4, EventHandler);
        HandleJobQueue(t + 8, ZeroOffsetHandler);
        lbl_801FFCC1 = (lbl_801FFCC1 + 1) & 0x1F;
        if (hwGetTimeOffset() == 0) {
            if (lbl_801FFCE0 | lbl_801FFCDC) {
                f32 zero = lbl_80201938;
                char *p = base + 0x5D4;
                u32 j = 0;
                u32 m = 1;
                for (; j < 0x20; j++, m <<= 1, p += 0x30) {
                    if (lbl_801FFCE0 & m) {
                        f32 a = *(f32 *)(p + 4);
                        f32 b;
                        f32 d = a - *(f32 *)(p + 8);
                        d = *(f32 *)(p + 0xC) * d;
                        *(f32 *)(p + 0) = a - d;
                        b = *(f32 *)(p + 0xC) - *(f32 *)(p + 0x10);
                        *(f32 *)(p + 0xC) = b;
                        if (b <= zero) {
                            *(f32 *)(p + 0) = *(f32 *)(p + 4);
                            switch (*(u8 *)(p + 0x2C)) {
                            case 1: seqStop(*(s32 *)(p + 0x28)); break;
                            case 2: seqPause(*(s32 *)(p + 0x28)); break;
                            case 3: seqMute(*(s32 *)(p + 0x28), 0, 0); break;
                            }
                            lbl_801FFCE0 &= ~m;
                            if (lbl_801FFCE0 == 0 && lbl_801FFCDC == 0) break;
                        }
                    }
                    if (lbl_801FFCDC & m) {
                        f32 a = *(f32 *)(p + 0x18);
                        f32 b;
                        f32 d = a - *(f32 *)(p + 0x1C);
                        d = *(f32 *)(p + 0x20) * d;
                        *(f32 *)(p + 0x14) = a - d;
                        b = *(f32 *)(p + 0x20) - *(f32 *)(p + 0x24);
                        *(f32 *)(p + 0x20) = b;
                        if (b <= zero) {
                            *(f32 *)(p + 0x14) = *(f32 *)(p + 0x18);
                            lbl_801FFCDC &= ~m;
                            if (lbl_801FFCDC == 0 && lbl_801FFCE0 == 0) break;
                        }
                    }
                }
            }
            {
                int i;
                for (i = 0; i < 4; i++) {
                    s16 buf1[4];
                    s16 buf2[4];
                    int k;
                    if (lbl_801FFCD8[i] != 0xFF) {
                        for (k = 0; k < 4; k++) {
                            buf1[k] = inpGetAuxA(i, k, lbl_801FFCD8[i], lbl_801FFCD4[i]);
                        }
                        (*(void (**)(int, s16 *, u32))(base + 0xC24 + i * 4))(1, buf1, *(u32 *)(base + 0xC14 + i * 4));
                    }
                    if (lbl_801FFCD0[i] != 0xFF) {
                        for (k = 0; k < 4; k++) {
                            buf2[k] = inpGetAuxB(i, k, lbl_801FFCD0[i], lbl_801FFCCC[i]);
                        }
                        (*(void (**)(int, s16 *, u32))(base + 0xC44 + i * 4))(1, buf2, *(u32 *)(base + 0xC34 + i * 4));
                    }
                }
            }
        }
        hwFrameDone();
        *(u64 *)&lbl_801FFCF8 += arg0;
    }
}

u8 *dataGetFX();
s32 synthFXStart(s32 unused, u8 arg1, u8 arg2, s32 arg3, s32 arg4) {
    extern s32 do_voice_portamento(s32, s32, s32);
    extern s32 StartLayer(u16, u8, u8, u16, s32, u8, u8, s32, s32, s32, s32, s32, s32, s32, s32);
    extern s32 StartKeymap(u16, u8, u8, u16, s32, u8, u8, s32, s32, s32, s32, s32, s32, s32, s32, s32);
    extern s32 macStart(u16, u8, u8, u16, s32, u8, u8, s32, s32, s32, s32, s32, s32, s32, s32, s32);
    extern u8 inpGetMidiPortState(s32, s32);
    s32 var_r27 = -1;
    u8 *p = dataGetFX();
    if (p != NULL) {
        u16 h;
        u8 b4;
        s32 flags;
        u8 b9;
        if (arg1 == 0xFF) {
            arg1 = p[6];
        }
        if (arg2 == 0xFF) {
            arg2 = p[7];
        }
        var_r27 = p[5];
        b9 = p[9];
        b4 = p[4];
        flags = p[8] | 0x80;
        h = *(u16 *)(p + 2);
        if (var_r27 > 0xFF) {
            var_r27 = 0xFF;
        }
        var_r27 = (u8)var_r27;
        switch (h & 0xC000) {
        case 0:
            if (inpGetMidiPortState(0xFF, 0xFF)) {
                s32 t = do_voice_portamento(flags & 0x7F, 0xFF, 0xFF);
                if ((u32)(t + 0x10000) != 0xFFFF) {
                    return t;
                }
            }
            return macStart(h, var_r27, b4, h, flags, arg1, arg2, 0xFF, 0xFF, 0, 0, 0xFF, 1, b9, arg3, arg4);
        case 0x4000:
            return StartKeymap(h, var_r27, b4, h, flags, arg1, arg2, 0xFF, 0xFF, 0, 0, 0xFF, 1, b9, arg3, arg4);
        case 0x8000:
            return StartLayer(h, var_r27, b4, h, flags, arg1, arg2, 0xFF, 0xFF, 0, 0, 0xFF, b9, arg3, arg4);
        default:
            var_r27 = -1;
            break;
        }
    }
    return var_r27;
}

typedef struct Ent_40B4 {
    u8 pad0[0xEC];
    u32 next;
    u32 pad_F0;
    u32 id;
    u8 padF8[0x114 - 0xF8];
    u64 flags;
    u8 pad11C[0x122 - 0x11C];
    u8 b122;
    u8 pad123[0x20F - 0x123];
    u8 b20F;
    u8 pad210[0x408 - 0x210];
} Ent_40B4;
extern void inpSetMidiCtrl(s32, u8, s32);
s32 synthFXSetCtrl(s32 unused, s32 a, s32 b) {
    extern Ent_40B4 *lbl_801FFCE8;
    extern u32 vidGetInternalId(void);
    s32 ret = 0;
    u32 i = vidGetInternalId();
    while (i != -1) {
        s32 off = (u8)i * 0x408;
        u8 *e;
        if (i == *(u32 *)((u8 *)lbl_801FFCE8 + off + 0xF4)) {
            e = (u8 *)lbl_801FFCE8 + off;
            if (*(u64 *)(e + 0x114) & 2) {
                inpSetMidiCtrl(a, *(u8 *)(e + 0x20F), b);
            } else {
                inpSetMidiCtrl(a, *(u8 *)(e + 0x122), b);
            }
            ret = 1;
            i = *(u32 *)((u8 *)lbl_801FFCE8 + off + 0xEC);
        } else {
            return ret;
        }
    }
    return ret;
}

extern void inpSetMidiCtrl14(s32, u8, s32);
typedef struct S8012419C {
    u8 pad0[0xEC];
    u32 unkEC;
    u8 padF0[4];
    u32 unkF4;
    u8 padF8[0x114 - 0xF8];
    u64 flags;
    u8 pad11C[0x122 - 0x11C];
    u8 b122;
    u8 pad123[0x20F - 0x123];
    u8 b20F;
    u8 pad210[0x408 - 0x210];
} S8012419C;
s32 synthFXSetCtrl14(s32 arg1, s32 arg2) {
    extern u32 vidGetInternalId();
    extern u8 *lbl_801FFCE8;
    s32 ret = 0;
    u32 v = vidGetInternalId();
    while (v + 0x10000 != 0xFFFF) {
        u8 i = v;
        if (v == *(u32 *)(lbl_801FFCE8 + i * 0x408 + 0xF4)) {
            u8 *p = lbl_801FFCE8 + i * 0x408;
            if ((*(u64 *)(p + 0x114) & 2LL) != 0) {
                inpSetMidiCtrl14(arg1, *(u8 *)(p + 0x20F), arg2);
            } else {
                inpSetMidiCtrl14(arg1, *(u8 *)(p + 0x122), arg2);
            }
            ret = 1;
            v = *(u32 *)(lbl_801FFCE8 + i * 0x408 + 0xEC);
        } else {
            return ret;
        }
    }
    return ret;
}

void synthFXCloneMidiSetup(s32 arg0, s32 arg1) {
    M2C_UNK inpFXCopyCtrl(M2C_UNK, s32, s32);
    inpFXCopyCtrl(7, arg0, arg1);
    inpFXCopyCtrl(0xA, arg0, arg1);
    inpFXCopyCtrl(0x5B, arg0, arg1);
    inpFXCopyCtrl(0x80, arg0, arg1);
    inpFXCopyCtrl(0x84, arg0, arg1);
}

extern u8 lbl_801FFCC0;
extern void macSetExternalKeyoff(char *);
s32 synthSendKeyOff(void) {
    extern char *lbl_801FFCE8;
    extern u32 vidGetInternalId(void);
    s32 pad[2];
    u8 i;
    s32 ret = 0;
    if (lbl_801FFCC0 != 0) {
        u32 v = vidGetInternalId();
        while (v + 0x10000 != 0xFFFF) {
            i = v;
            if (v == *(u32 *)(lbl_801FFCE8 + i * 0x408 + 0xF4)) {
                macSetExternalKeyoff(lbl_801FFCE8 + i * 0x408);
                ret = 1;
            }
            v = *(u32 *)(lbl_801FFCE8 + i * 0x408 + 0xEC);
        }
    }
    return ret;
}

typedef struct SndEnt {
    f32 cur;
    f32 tgt;
    f32 start;
    f32 fC;
    f32 f10;
    u8 pad14[0x14];
    s32 id;
    s8 f2C;
    u8 type;
    u8 pad2E[2];
} SndEnt;
extern f32 lbl_8020193C;
extern void sndConvertMs(u32 *);
static inline void snd_set(SndEnt *e, f32 v, f32 zero, f32 one, u32 frames, s8 a3, s32 id) {
    e->f2C = a3;
    e->id = id;
    if (frames != 0) {
        e->start = e->cur;
        e->tgt = v;
        e->fC = zero;
        e->f10 = one / (f32)frames;
    } else {
        e->tgt = v;
        e->cur = v;
        if ((u32)(e->id + 0x10000) != 0xFFFF) {
            HandleFaderTermination(e);
        }
    }
}

#define SND_SET(e, i, v, id_) \
    snd_set(e, v, zero, one, sp14, arg3, id_); \
    lbl_801FFCE0 |= 1 << (i);
void synthVolume(u8 arg0, u16 arg1, u8 arg2, s8 arg3, s32 arg4) {
    extern u8 lbl_801E1618[];
    extern u32 lbl_801FFCE0;
    s32 pad[2];
    u32 sp14 = arg1;
    u8 *base = lbl_801E1618;
    u32 i;
    SndEnt *e;
    u8 t;
    f32 v, one, zero;
    if (arg1 != 0) {
        sndConvertMs(&sp14);
    }
    switch (arg2) {
    case 0xFF:
        e = (SndEnt *)(base + 0x5D4);
        v = lbl_80201904 * (f32)arg0;
        zero = lbl_80201910;
        one = lbl_8020193C;
        for (i = 0; i < 0x20; i++, e++) {
            if (e->type == 0 || e->type == 1) {
                SND_SET(e, i, v, -1);
            }
        }
        return;
    case 0xFC:
        e = (SndEnt *)(base + 0x5D4);
        v = lbl_80201904 * (f32)arg0;
        zero = lbl_80201910;
        one = lbl_8020193C;
        for (i = 0; i < 0x20; i++, e++) {
            if (e->type == 2 || e->type == 3) {
                SND_SET(e, i, v, -1);
            }
        }
        return;
    case 0xFA:
        t = 2;
        goto loop;
    case 0xFB:
        t = 3;
        goto loop;
    case 0xFD:
        t = 0;
        goto loop;
    case 0xFE:
        t = 1;
    loop:
        e = (SndEnt *)(base + 0x5D4);
        v = lbl_80201904 * (f32)arg0;
        zero = lbl_80201910;
        one = lbl_8020193C;
        for (i = 0; i < 0x20; i++, e++) {
            if (e->type == t) {
                SND_SET(e, i, v, -1);
            }
        }
        return;
    default:
        e = (SndEnt *)(base + 0x5D4) + arg2;
        zero = lbl_80201910;
        one = lbl_8020193C;
        SND_SET(e, arg2, lbl_80201904 * (f32)arg0, arg4);
        return;
    }
}

typedef struct Obj801247F8 {
    char pad0[0x2D];
    s8 unk2D;
    char pad2E[2];
} Obj801247F8;
extern Obj801247F8 lbl_801E1BEC[];
s32 synthIsFadeOutActive(u8 arg0) {
    extern s32 lbl_801FFCE0;
    extern char lbl_801E1618[];
    char *p = lbl_801E1618 + arg0 * 0x30;
    if (*(u8 *) (p + 0x601) != 4 && (lbl_801FFCE0 & (1 << arg0)) && *(f32 *) (p + 0x5DC) > *(f32 *) (p + 0x5D8)) {
        return 1;
    }
    return 0;
}

void synthSetMusicVolumeType(u8 arg0, s8 arg1) {
    if (lbl_801FFCC0 != 0) {
        lbl_801E1BEC[arg0].unk2D = arg1;
    }
}

typedef struct { char pad[0xF4]; u32 unkF4; char pad2[0x408 - 0xF8]; } Unk408;
s32 synthHWMessageHandler(s32 arg0, u32 arg1) {
    void macSampleEndNotify();
    void voiceKill(u8);
    extern Unk408 *lbl_801FFCE8;
    switch (arg0) {
    case 0:
        if (arg1 == lbl_801FFCE8[(u8) arg1].unkF4) {
            macSampleEndNotify();
        }
        break;
    case 1:
        voiceKill(arg1);
        break;
    }
    return 0;
}

extern s32 lbl_801FFCEC;
extern u8 lbl_801FFCC4[8];
extern void *salMalloc(s32, void *);
extern void *memset(void *, int, u32);
extern void inpInit(s32);
extern void macInit(void *, void *, void *);
extern void vidInit(void);
extern void synthInitAllocationAids(void);
extern void voiceInitLastStarted(void);
extern void hwSetMesgCallback(void *);
void synthInit(s32 arg0, u32 arg1) {
    extern char lbl_801E1618[0xC94];
    extern u8 *lbl_801FFCE8;
    extern s32 lbl_801FFCFC;
    extern s32 lbl_801FFCF8;
    extern s32 lbl_801FFCE0;
    extern s32 lbl_801FFCDC;
    extern u8 lbl_801FFCD0[4];
    extern u8 lbl_801FFCD8[4];
    extern void synthHWMessageHandler();
    s32 pad[6];
    char *base = lbl_801E1618;
    s32 off = 0;
    s32 size = arg1 * 0x408;
    u8 i;
    u32 n;
    s32 k;
    u8 *p;
    u8 j;
    u32 *q;
    s32 *t;

    lbl_801FFCFC = 0;
    lbl_801FFCF8 = 0;
    *(s32 *)(base + 0x3C0) = arg0;
    *(s32 *)(base + 0x200) = 0x1800;
    lbl_801FFCE5 = 0;
    lbl_801FFCE4 = 0;
    lbl_801FFCEC = 0;
    lbl_801FFCE8 = salMalloc(size, base);
    memset(lbl_801FFCE8, 0, size);
    i = 0;
    for (n = 0; n < arg1; n++) {
        *(s32 *)(lbl_801FFCE8 + off + 0xF4) = -1;
        t = (s32 *)(lbl_801FFCE8 + off + 0x114);
        t[1] = 0;
        t[0] = 0;
        *(s32 *)(lbl_801FFCE8 + off + 0x110) = 0;
        *(u8 *)(lbl_801FFCE8 + off + 0x10C) = 0;
        *(u8 *)(lbl_801FFCE8 + off + 0x121) = 0xFF;
        *(s32 *)(lbl_801FFCE8 + off + 0x158) = 0;
        *(u8 *)(lbl_801FFCE8 + off + 0x196) = 0;
        *(u8 *)(lbl_801FFCE8 + off + 0x194) = 0x80;
        *(u8 *)(lbl_801FFCE8 + off + 0x195) = 0;
        *(s32 *)(lbl_801FFCE8 + off + 0x184) = 0x400000;
        *(s32 *)(lbl_801FFCE8 + off + 0x174) = 0x400000;
        *(s32 *)(lbl_801FFCE8 + off + 0x188) = 0;
        *(s32 *)(lbl_801FFCE8 + off + 0x178) = 0;
        *(s32 *)(lbl_801FFCE8 + off + 0x1A4) = 0;
        *(s32 *)(lbl_801FFCE8 + off + 0x1A8) = 0;
        *(u8 *)(lbl_801FFCE8 + off + 0x1BC) = 0;
        *(u8 *)(lbl_801FFCE8 + off + 0x1BD) = 0;
        *(u8 *)(lbl_801FFCE8 + off + 0x11C) = 0;
        *(u8 *)(lbl_801FFCE8 + off + 0x11E) = 0x17;
        *(u8 *)(lbl_801FFCE8 + off + 0x104) = 0;
        *(u8 *)(lbl_801FFCE8 + off + 0x197) = 1;
        *(s32 *)(lbl_801FFCE8 + off + 0x1C4) = 0;
        *(u16 *)(lbl_801FFCE8 + off + 0x1C8) = 0;
        *(u16 *)(lbl_801FFCE8 + off + 0x1CA) = 0x7FFF;
        *(s32 *)(lbl_801FFCE8 + off + 0x1D0) = 0;
        *(u16 *)(lbl_801FFCE8 + off + 0x1D4) = 0;
        *(u16 *)(lbl_801FFCE8 + off + 0x1D6) = 0x7FFF;
        *(s32 *)(lbl_801FFCE8 + off + 0x140) = 100;
        *(u8 *)(lbl_801FFCE8 + off + 0x135) = 0;
        *(u8 *)(lbl_801FFCE8 + off + 0x11F) = 0;
        *(u8 *)(lbl_801FFCE8 + off + 8) = i;
        *(u8 *)(lbl_801FFCE8 + off + 9) = 0xFF;
        *(u8 *)(lbl_801FFCE8 + off + 0x14) = i;
        *(u8 *)(lbl_801FFCE8 + off + 0x15) = 0xFF;
        *(u8 *)(lbl_801FFCE8 + off + 0x20) = i;
        *(u8 *)(lbl_801FFCE8 + off + 0x21) = 0xFF;
        off += 0x408;
        i++;
    }
    p = (u8 *)base + 0x5D4;
    for (k = 0; k < 2; k++) {
        s32 m;
        for (m = 0; m < 16; m++) {
            *(f32 *)(p + m * 0x30) = lbl_80201938;
            *(f32 *)(p + m * 0x30 + 0x14) = lbl_80201910;
            *(u8 *)(p + m * 0x30 + 0x2D) = 4;
        }
        p += 0x300;
    }
    lbl_801FFCE0 = 0;
    lbl_801FFCDC = 0;
    *(u8 *)(base + 0xBD1) = 1;
    *(u8 *)(base + 0xA51) = 0;
    *(u8 *)(base + 0xA81) = 0;
    *(u8 *)(base + 0xAB1) = 0;
    *(u8 *)(base + 0xAE1) = 0;
    *(u8 *)(base + 0xB11) = 0;
    *(u8 *)(base + 0xB41) = 0;
    *(u8 *)(base + 0xB71) = 0;
    *(u8 *)(base + 0xBA1) = 0;
    *(f32 *)(base + 0x9C4) = lbl_80201910;
    *(f32 *)(base + 0x9F4) = lbl_80201910;
    inpInit(0);
    *(s32 *)(base + 0xC24) = 0;
    lbl_801FFCD8[0] = 0xFF;
    *(s32 *)(base + 0xC44) = 0;
    lbl_801FFCD0[0] = 0xFF;
    lbl_801FFCC4[1] = 0;
    lbl_801FFCC4[0] = 0;
    *(s32 *)(base + 0xC28) = 0;
    lbl_801FFCD8[1] = 0xFF;
    *(s32 *)(base + 0xC48) = 0;
    lbl_801FFCD0[1] = 0xFF;
    lbl_801FFCC4[3] = 0;
    lbl_801FFCC4[2] = 0;
    *(s32 *)(base + 0xC2C) = 0;
    lbl_801FFCD8[2] = 0xFF;
    *(s32 *)(base + 0xC4C) = 0;
    lbl_801FFCD0[2] = 0xFF;
    lbl_801FFCC4[5] = 0;
    lbl_801FFCC4[4] = 0;
    *(s32 *)(base + 0xC30) = 0;
    lbl_801FFCD8[3] = 0xFF;
    *(s32 *)(base + 0xC50) = 0;
    lbl_801FFCD0[3] = 0xFF;
    lbl_801FFCC4[7] = 0;
    lbl_801FFCC4[6] = 0;
    macInit(lbl_801FFCD0, lbl_801FFCD8, lbl_801FFCC4);
    vidInit();
    synthInitAllocationAids();
    for (k = 0xC54; k <= 0xC90; k += 4) {
        *(s32 *)(base + k) = 0;
    }
    voiceInitLastStarted();
    q = (u32 *)(base + 0x240);
    for (j = 0; j < 0x20; j += 8) {
        q[0] = 0; q[1] = 0; q[2] = 0; q[3] = 0; q[4] = 0; q[5] = 0;
        q[6] = 0; q[7] = 0; q[8] = 0; q[9] = 0; q[10] = 0; q[11] = 0;
        q[12] = 0; q[13] = 0; q[14] = 0; q[15] = 0; q[16] = 0; q[17] = 0;
        q[18] = 0; q[19] = 0; q[20] = 0; q[21] = 0; q[22] = 0; q[23] = 0;
        q += 24;
    }
    lbl_801FFCC1 = 0;
    hwSetMesgCallback(synthHWMessageHandler);
}
