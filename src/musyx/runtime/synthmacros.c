/* musyx/runtime/synthmacros.c: 0x80128DD0-0x8012C8E0. MusyX, the sound library; file and function names from the public MusyX source (AxioDL/musyx), whose compiled code matches (docs/library_functions.tsv). */
#include "common.h"

#pragma push
#pragma pack(push, 4)
typedef struct { u8 pad0[0x90]; u64 unk90; u64 unk98; u64 unkA0; u8 padA8[0x4C]; u32 unkF4; u8 padF8[0x1C]; u64 unk114; } Obj_80128DD0;
#pragma pack(pop)
typedef struct { u32 flags; u32 val; } Arg_80128DD0;
extern u16 sndRand(void);
extern void sndConvertTicks(u32 *, void *);
extern u32 hwIsActive(u8);
s32 mcmdWait(Obj_80128DD0 *obj, Arg_80128DD0 *arg) {
    extern u64 lbl_801FFD60;
    extern void TimeQueueAdd(void *);
    extern void macMakeInactive(void *, int);
    extern void sndConvertMs(u32 *);
    u32 sp10;
    u32 isAbs;
    if ((sp10 = arg->val >> 16) != 0) {
        if ((arg->flags >> 8) & 1) {
            if ((obj->unk114 & 8) != 0) {
                if ((obj->unk114 & 0x10000000000ULL) == 0) {
                    return 0;
                }
                obj->unk114 |= 0x40000000000ULL;
            }
            obj->unk114 |= 4;
        } else {
            obj->unk114 &= ~4ULL;
        }
        if ((arg->flags >> 24) & 1) {
            if ((obj->unk114 & 0x20) == 0 && hwIsActive(obj->unkF4) == 0) {
                return 0;
            }
            obj->unk114 |= 0x40000;
        } else {
            obj->unk114 &= ~0x40000ULL;
        }
        if ((arg->flags >> 16) & 1) {
            sp10 = sndRand() % sp10;
        }
        if (sp10 != 0xFFFF) {
            if ((isAbs = ((arg->val >> 8) & 1) != 0) != 0) {
                sndConvertMs(&sp10);
            } else {
                sndConvertTicks(&sp10, obj);
            }
            if (isAbs) {
                if (arg->val & 1) {
                    obj->unk98 = obj->unk90 + sp10;
                } else {
                    obj->unk98 = lbl_801FFD60 + sp10;
                }
            } else if (arg->val & 1) {
                obj->unk98 = sp10;
            } else {
                obj->unk98 = obj->unkA0 + sp10;
            }
            if (obj->unk98 <= lbl_801FFD60) {
                obj->unkA0 = obj->unk98;
                obj->unk98 = 0;
            }
        } else {
            obj->unk98 = ~0ULL;
        }
        if (obj->unk98 != 0) {
            if (obj->unk98 != ~0ULL) {
                TimeQueueAdd(obj);
            }
            macMakeInactive(obj, 1);
            return 1;
        }
    }
    return 0;
}

#pragma pop

#pragma push
#pragma pack(push, 4)
typedef struct { u8 pad0[0x34]; s32 unk34; s32 unk38; u8 pad3C[0x6E]; u16 unkAA; u8 padAC[0x48]; u32 unkF4; u8 padF8[0x1C]; u64 unk114; } Obj_801290D8;
#pragma pack(pop)
typedef struct { u32 flags; u32 val; } Arg_801290D8;
typedef struct { u32 : 7; u32 f7 : 1; u32 : 7; u32 f15 : 1; u32 : 7; u32 f23 : 1; u32 : 8; u32 val; } Flags_801290D8;
void mcmdLoop(Obj_801290D8 *obj, Arg_801290D8 *arg) {
    u16 t;
    u32 flags;
    if (obj->unkAA == 0) {
        if ((arg->flags >> 16) & 1) {
            obj->unkAA = sndRand() % (s32)(arg->val >> 16);
        } else {
            obj->unkAA = arg->val >> 16;
        }
        if (obj->unkAA != 0xFFFF) {
            obj->unkAA++;
            goto dec;
        }
    } else if (obj->unkAA != 0xFFFF) {
dec:
        t = obj->unkAA - 1;
        obj->unkAA = t;
        if (t == 0) {
            return;
        }
    }
    flags = arg->flags;
    if (((flags >> 8) & 1) && (obj->unk114 & 0x10000000008ULL) == 8) {
        obj->unkAA = 0;
        return;
    }
    if (((flags >> 24) & 1) && (obj->unk114 & 0x20) == 0 && hwIsActive(obj->unkF4) == 0) {
        obj->unkAA = 0;
        return;
    }
    obj->unk38 = obj->unk34 + ((arg->val & 0xFFFF) << 3);
}

#pragma pop

typedef struct { u32 w0; u32 w1; } In129230;
typedef struct { u8 pad[0xEC]; u32 unkEC; u32 unkF0; u32 unkF4; u32 *unkF8; u8 pad2[0x408 - 0xFC]; } Ent129230;
extern void synthFXCloneMidiSetup(void *, void *);
void mcmdPlayMacro(u8 *arg0, In129230 *arg1) {
    extern u32 macStart(u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32);
    extern Ent129230 *lbl_801FFCE8;
    u32 r;
    s32 sum;
    u8 v;

    sum = arg0[0x133] + (s8)((arg1->w0 >> 8) & 0xFF);
    if (0 > sum) {
        v = 0;
    } else if (sum > 0x7F) {
        v = 0x7F;
    } else {
        v = sum;
    }
    if (arg0[0x11D] != 0) {
        v |= 0x80;
    }
    *(arg0 + 0x11C) = 1;
    r = macStart(arg1->w0 >> 16, (arg1->w1 >> 16) & 0xFF, arg1->w1 >> 24, *(u16 *)(arg0 + 0x100), v & 0xFF,
                    (*(u32 *)(arg0 + 0x158) >> 16) & 0xFF, (*(u32 *)(arg0 + 0x174) >> 16) & 0xFF, arg0[0x121],
                    arg0[0x122], arg0[0x123], arg1->w1 & 0xFFFF, arg0[0x120], 0, arg0[0x11E], arg0[0x11F],
                    arg0[0x197] == 0);
    arg0[0x11C] = 0;
    if (r + 0x10000 != 0xFFFF) {
        *(u32 *)(arg0 + 0x108) = lbl_801FFCE8[(u8)r].unkF8[2];
        lbl_801FFCE8[(u8)r].unkF0 = *(u32 *)(arg0 + 0xF4);
        if (*(u32 *)(arg0 + 0xEC) + 0x10000 != 0xFFFF) {
            lbl_801FFCE8[(u8)r].unkEC = *(u32 *)(arg0 + 0xEC);
            lbl_801FFCE8[(u8)*(u32 *)(arg0 + 0xEC)].unkF0 = r;
        }
        *(u32 *)(arg0 + 0xEC) = r;
        if (arg0[0x11D] != 0) {
            synthFXCloneMidiSetup(&lbl_801FFCE8[(u8)r], arg0);
        }
    } else {
        *(s32 *)(arg0 + 0x108) = -1;
    }
}

typedef struct { u32 w0; u32 w4; u32 w8; u32 cur; u32 max; } V801293C8;
typedef struct {
    u8 pad0[0xF4]; s32 f_F4;
    u8 pad1[0x10C - 0xF8]; u8 f_10C;
    u8 pad2[3]; u32 f_110; u32 f_114; u32 f_118;
    u8 pad3[0x124 - 0x11C]; u32 f_124; u32 f_128; s32 f_12C;
    u8 pad4[0x158 - 0x130]; u32 f_158;
    u8 pad5[0x197 - 0x15C]; u8 f_197;
} O801293C8;
extern V801293C8 lbl_801EE568;
extern s32 dataGetSample(u16, V801293C8 *);
extern void hwInitSamplePlayback();
extern void synthKeyStateUpdate(void *);
static inline int flagsClear(u32 a, u32 am, u32 b, u32 bm) {
    return (((a & am) ^ 0) | ((b & bm) ^ 0)) == 0;
}

void mcmdStartSample(O801293C8 *obj, u32 *msg) {
    extern void DoSetPitch(void *);
    V801293C8 *v = &lbl_801EE568;
    u16 id = msg[0] >> 8;
    if (dataGetSample(id, v) != 0) return;
    switch (msg[0] >> 24) {
    case 0:
        v->cur = msg[1];
        break;
    case 1:
        v->cur = (u8)(0x7F - (obj->f_158 >> 16)) * msg[1] / 127;
        break;
    case 2:
        v->cur = (u8)(obj->f_158 >> 16) * msg[1] / 127;
        break;
    default:
        v->cur = 0;
        break;
    }
    if (v->cur >= v->max) {
        v->cur = v->max - 1;
    }
    hwInitSamplePlayback((u8)obj->f_F4, id, v, flagsClear(obj->f_118, 0x100, obj->f_118, 0),
                (obj->f_110 >> 15) | (obj->f_10C << 24),
                flagsClear(obj->f_114, 0x800, obj->f_118, 0), obj->f_197);
    obj->f_128 = v->w0;
    obj->f_124 = v->w4;
    if (obj->f_12C != -0x10000) {
        DoSetPitch(obj);
    }
    obj->f_118 |= 0x20;
    synthKeyStateUpdate(obj);
}

void mcmdVibrato(u8 *arg0, u32 *arg1) {
    extern void sndConvertMs(u32 *);
    u32 sp10;
    s8 var_r3;
    s8 var_r4;
    u32 temp_r3;

    if ((arg1[0] >> 24) & 3) {
        *(u64 *)(arg0 + 0x114) |= 0x4000;
    } else {
        *(u64 *)(arg0 + 0x114) &= ~0x4000ULL;
    }
    sp10 = arg1[1] >> 16;
    if ((arg1[1] >> 8) & 1) {
        sndConvertMs(&sp10);
    } else {
        sndConvertTicks(&sp10, arg0);
    }
    if (sp10 != 0) {
        *(u64 *)(arg0 + 0x114) |= 0x2000;
        *(u32 *)(arg0 + 0x148) = sp10;
        temp_r3 = arg1[0];
        var_r4 = (s8)(temp_r3 >> 8);
        var_r3 = (s8)(temp_r3 >> 16);
        if (var_r4 < 0) {
            if (var_r3 < 0) {
                *(s8 *)(arg0 + 0x145) = -var_r3;
            } else {
                *(s8 *)(arg0 + 0x145) = var_r3;
            }
            *(s8 *)(arg0 + 0x144) = -var_r4;
            *(u32 *)(arg0 + 0x14C) = *(u32 *)(arg0 + 0x148) >> 1;
            return;
        }
        if (var_r3 < 0) {
            if (var_r4 == 0) {
                *(s8 *)(arg0 + 0x145) = -var_r3;
                *(u32 *)(arg0 + 0x14C) = *(u32 *)(arg0 + 0x148) >> 1;
            } else {
                *(s8 *)(arg0 + 0x145) = 0x64 - var_r3;
                var_r4 -= 1;
                *(u32 *)(arg0 + 0x14C) = 0;
            }
        } else {
            *(s8 *)(arg0 + 0x145) = var_r3;
            *(u32 *)(arg0 + 0x14C) = 0;
        }
        *(s8 *)(arg0 + 0x144) = var_r4;
        return;
    }
    *(u64 *)(arg0 + 0x114) &= ~0x2000ULL;
}

typedef struct Unk8012972C {
    u8 pad[0x128];
    u32 a;
    u32 b;
    u16 c;
    s8 d;
} Unk8012972C;
extern u16 lbl_801A1F30[];
void DoSetPitch(Unk8012972C *p) {
    u16 *t = lbl_801A1F30;
    u32 y = p->b & 0xFFFFFF;
    u32 a = p->a;
    u32 x = a & 0xFFFFFF;
    u32 q, r;
    s32 k, j, v;
    if (x == y) {
        p->c = a >> 24;
        p->d = 0;
        return;
    }
    if (x < y) {
        q = (y << 12) / x;
        for (k = 0; k < 11; k++) {
            if ((q >> 12) < (1 << (k + 1))) break;
        }
        r = q / (1 << k);
        j = 11;
        while (1) {
            if (r > t[j]) break;
            j--;
        }
        p->c = (a >> 24) + (k * 12 + j);
        p->d = (r - t[j]) * 100 / (t[j + 1] - t[j]);
        return;
    }
    q = (x << 12) / y;
    for (k = 0; k < 11; k++) {
        if ((q >> 12) < (1 << (k + 1))) break;
    }
    r = q / (1 << k);
    j = 11;
    while (1) {
        if (r > t[j]) break;
        j--;
    }
    v = j + k * 12;
    if (v > (s32)(a >> 24)) {
        p->d = 0;
        p->c = 0;
        return;
    }
    p->c = (a >> 24) - v;
    p->d = (t[j] - r) * 100 / (t[j + 1] - t[j]);
}

#define RD32(p, o) ((p)[o] | ((p)[(o) + 1] << 8) | ((p)[(o) + 2] << 16) | ((p)[(o) + 3] << 24))
extern void hwSetADSR(u8, void *, u8);
extern f32 lbl_801A2CFC[];
extern f32 lbl_80201950;
extern f32 lbl_80201954;
extern f32 lbl_80201958;
void mcmdSetADSR(u8 *arg0, u32 *arg1) {
    extern u8 *dataGetCurve(u16);
    u8 *tbl;
    u16 buf[6];
    u16 h;
    s32 c, d;
    s32 pad[2];

    tbl = dataGetCurve((u16)(arg1[0] >> 8));
    if (tbl != NULL) {
        if ((arg1[0] >> 24) == 0) {
            h = *(u16 *)(tbl + 0);
            buf[0] = (h >> 8) | (h << 8);
            h = *(u16 *)(tbl + 2);
            buf[1] = (h >> 8) | (h << 8);
            h = *(u16 *)(tbl + 4);
            buf[2] = (h >> 8) | (h << 8);
            h = *(u16 *)(tbl + 6);
            buf[3] = (h >> 8) | (h << 8);
            hwSetADSR(*(u32 *)(arg0 + 0xF4), buf, 0);
        } else {
            u16 e;
            f32 t;
            h = *(u16 *)(tbl + 8);
            e = (h >> 8) | (h << 8);
            t = lbl_801A2CFC[(e >> 5) & 0x7FF];
            *(s32 *)&buf[0] = RD32(tbl, 0);
            *(s32 *)&buf[2] = RD32(tbl, 4);
            buf[4] = (s16)(lbl_80201950 * t);
            h = *(u16 *)(tbl + 10);
            buf[5] = (h >> 8) | (h << 8);
            c = RD32(tbl, 12);
            d = RD32(tbl, 16);
            if (c + 0x80000000 != 0) {
                *(s32 *)&buf[0] += (s32)(lbl_80201954 * (f32)*(u32 *)(arg0 + 0x15C) * (f32)c);
            }
            if (d + 0x80000000 != 0) {
                *(s32 *)&buf[2] += (s32)(lbl_80201958 * (f32)*(u8 *)(arg0 + 0x133) * (f32)d);
            }
            hwSetADSR(*(u32 *)(arg0 + 0xF4), buf, 1);
        }
        *(u32 *)(arg0 + 0x118) |= 0x100;
    }
}

#define RD16(p, o) ((u16)((p)[o] | ((p)[(o) + 1] << 8)))
typedef struct { u8 a[4]; u8 b[4]; u8 e[2]; u8 f[2]; u8 c[4]; u8 d[4]; } Tbl80129;
#define RDB(p) ((p)[0] | ((p)[1] << 8) | ((p)[2] << 16) | ((p)[3] << 24))
extern s32 adsrConvertTimeCents(s32);
extern void adsrSetup(void *);
extern u8 lbl_801A28FC[];
void mcmdSetPitchADSR(u8 *arg0, u32 *arg1) {
    extern u8 *dataGetCurve(u16);
    u8 *tbl;
    s32 a, b, c, d;
    u16 e, f, h;
    s32 idx;
    s32 v;

    tbl = dataGetCurve((u16)(arg1[0] >> 8));
    if (tbl != NULL) {
        *(s16 *)(arg0 + 0x208) = (s8)arg1[1] << 8;
        v = *(s16 *)(arg0 + 0x208);
        if (v >= 0) {
            *(s16 *)(arg0 + 0x208) = v + (((s16)(s8)(arg1[1] >> 8) << 8) / 100);
        } else {
            *(s16 *)(arg0 + 0x208) = v - (((s16)(s8)(arg1[1] >> 8) << 8) / 100);
        }
        h = *(u16 *)(tbl + 8);
        a = RD32(tbl, 0);
        b = RD32(tbl, 4);
        e = (h >> 8) | (h << 8);
        h = *(u16 *)(tbl + 10);
        f = (h >> 8) | (h << 8);
        c = RD32(tbl, 12);
        d = RD32(tbl, 16);
        if (c + 0x80000000 != 0) {
            a += (s32)(lbl_80201954 * (f32)*(s32 *)(arg0 + 0x15C) * (f32)c);
        }
        if (d + 0x80000000 != 0) {
            b += (s32)(lbl_80201958 * (f32)*(u8 *)(arg0 + 0x133) * (f32)d);
        }
        *(u8 *)(arg0 + 0x1E0) = 1;
        *(u8 *)(arg0 + 0x206) = 0;
        *(s32 *)(arg0 + 0x1F4) = adsrConvertTimeCents(a);
        *(s32 *)(arg0 + 0x1F8) = adsrConvertTimeCents(b);
        idx = (s32)e >> 2;
        if ((u32)idx > 0x3FF) {
            idx = 0x3FF;
        }
        *(s16 *)(arg0 + 0x1FC) = 0xC1 - lbl_801A28FC[idx];
        *(s32 *)(arg0 + 0x200) = f;
        adsrSetup(arg0 + 0x1E0);
        *(u32 *)(arg0 + 0x114) |= 0x200;
    }
}

#pragma push
typedef struct {
    u8 pad[0x114];
    u32 flags;
    u8 pad2[0x174 - 0x118];
    u32 a[2];
    s32 b[2];
    u32 c[2];
    u32 d[2];
} T129D94;
#pragma scheduling off
void DoPanningSetup(T129D94 *arg0, u32 *arg1, u8 arg2) {
    extern void sndConvertMs(void *);
    s32 temp;
    u32 shift = arg1[0] >> 16;
    arg0->d[arg2] = shift;
    sndConvertMs(&arg0->d[arg2]);
    temp = (s8)arg1[1] << 16;
    arg0->a[arg2] = (arg1[0] << 8) & 0xFF0000;
    arg0->c[arg2] = arg0->a[arg2] + temp;
    if (arg0->d[arg2] != 0) {
        arg0->b[arg2] = temp / (s32)shift;
    } else {
        arg0->b[arg2] = temp;
    }
    arg0->flags |= 0x2000;
}

#pragma scheduling reset
#pragma pop

u32 TranslateVolume(u32 arg0, u16 arg1) {
    extern u8 *dataGetCurve(u16);
    u8 *tbl;
    u32 idx;
    u32 a;
    u32 frac;
    u32 b;

    if (arg1 != 0xFFFF) {
        tbl = dataGetCurve(arg1);
        if (tbl != NULL) {
            idx = arg0 >> 16;
            frac = arg0 & 0xFFFF;
            if (idx < 0x7F) {
                a = tbl[idx];
                b = (tbl + idx)[1];
                arg0 = (a << 16) + frac * (b - a);
            } else {
                arg0 = tbl[idx] << 16;
            }
        }
    }
    return arg0;
}

typedef struct { u8 pad0[0x118]; u32 unk118; u8 pad1[0x158-0x11C]; s32 unk158; u8 pad2[0x198-0x15C]; s32 unk198; s32 unk19C; s32 unk1A0; } T129;
extern s32 sndConvert2Ms(u32);
void DoEnvelopeCalculation(T129* arg0, u32* arg1, s32 arg2) {
    extern u8* dataGetCurve(void);
    extern void sndConvertMs(u32*);
    u32 sp1C;
    u32 pad[2];
    s32 div;
    u32 v;
    u32 r5;
    u8* tbl;
    u32 idx;
    u32 fr;

    sp1C = arg1[1] >> 16;
    if ((arg1[1] >> 8) & 1) {
        sndConvertMs(&sp1C);
    } else {
        sndConvertTicks(&sp1C, arg0);
    }
    div = sndConvert2Ms(sp1C);
    if (div == 0) {
        div = 1;
    }
    r5 = arg1[0];
    v = (arg0->unk158 * ((r5 >> 8) & 0xFF)) >> 7;
    v += (r5 & 0xFF0000);
    if (v > 0x7F0000) {
        v = 0x7F0000;
    }
    if ((u16)((r5 >> 24) + ((arg1[1] & 0xFF) << 8)) != 0xFFFF) {
        tbl = dataGetCurve();
        if (tbl != 0) {
            u32 a;
            idx = v >> 16;
            fr = v & 0xFFFF;
            if (idx < 0x7F) {
                a = tbl[idx];
                v = fr * (tbl[idx + 1] - a) + (a << 16);
            } else {
                v = tbl[idx] << 16;
            }
        }
    }
    arg0->unk19C = v;
    arg0->unk1A0 = arg2;
    arg0->unk198 = ((s32)v - arg2) / div;
    arg0->unk158 = arg2;
    arg0->unk118 = arg0->unk118 | 0x8000;
}

typedef struct Msg {
    u32 a;
    u32 b;
} Msg;
typedef struct Ch {
    u8 unk_0[0x121];
    u8 unk_121;
    u8 unk_122;
    u8 unk_123[0xD];
    u16 val;
    s8 unk_132;
} Ch;
s32 voiceIsLastStarted(void *);
void inpSetMidiLastNote(u8, u8, u8);
void mcmdRandomKey(Ch *arg0, Msg *arg1) {
    extern void mcmdWait(void *, void *);
    s32 x;
    u8 t;
    u8 lo, hi;
    if (((arg1->b >> 8) & 0xFF) == 0) {
        hi = arg1->a >> 24;
        lo = arg1->a >> 8;
        if (lo > (u8) (arg1->a >> 24)) {
            t = lo;
            lo = hi;
            hi = t;
        }
    } else {
        s32 v;
        s32 c = arg0->val + (arg1->a >> 24);
        s32 a = arg0->val - ((arg1->a >> 8) & 0xFF);
        if (a < 0) {
            v = 0;
        } else if (a > 0x7F) {
            v = 0x7F;
        } else {
            v = a;
        }
        lo = v;
        if (c < 0) {
            v = 0;
        } else if (c > 0x7F) {
            v = 0x7F;
        } else {
            v = c;
        }
        hi = v;
    }
    if ((u8) arg1->b != 0) {
        x = (sndRand() % 201) - 100;
    } else {
        x = (arg1->a >> 16) & 0xFF;
    }
    arg1->a = (u8) x << 16 | 0x19 | (lo + sndRand() % (hi - lo + 1)) << 8;
    arg1->b = 0;
    arg0->val = (arg1->a >> 8) & 0x7F;
    arg0->unk_132 = arg1->a >> 16;
    if ((u32) voiceIsLastStarted(arg0) != 0) {
        inpSetMidiLastNote(arg0->unk_121, arg0->unk_122, arg0->val);
    }
    arg1->a = 4;
    mcmdWait(arg0, arg1);
}

#pragma push
#pragma pack(push, 4)
typedef struct Obj8012A180 {
    u8 pad0[0x114];
    u64 bits;
    u8 pad1[0x121 - 0x11C];
    u8 b121;
    u8 b122;
    u8 pad2[0x218 - 0x123];
    u32 flags;
} Obj8012A180;
#pragma pack(pop)
extern void inpSetGlobalMIDIDirtyFlag(u8, u8, s32);
extern void inpAddCtrl(s32, u8, s32, u8, s32, s32);
void SelectSource(Obj8012A180 *arg0, s32 arg1, u32 *arg2, u64 mask, u32 flags) {
    u8 var_r6;
    s32 var_r7;
    u8 temp_r4;

    if ((arg0->bits & mask) == 0) {
        arg0->bits |= mask;
        var_r6 = 0;
    } else {
        var_r6 = (u8)arg2[1];
    }
    var_r7 = (s32)(arg2[0] & 0xFFFF0000) / 100;
    if (var_r7 < 0) {
        var_r7 -= ((s8)(arg2[1] >> 16) << 8) / 100;
    } else {
        var_r7 += ((s8)(arg2[1] >> 16) << 8) / 100;
    }
    temp_r4 = (u8)(arg2[1] >> 8);
    inpAddCtrl(arg1, (u8)(arg2[0] >> 8), var_r7, var_r6, temp_r4 != 0, -(s32)temp_r4);
    if (flags & 0x80000000) {
        inpSetGlobalMIDIDirtyFlag(arg0->b121, arg0->b122, flags);
        return;
    }
    arg0->flags |= flags;
}

#pragma pop

extern void synthInitPortamento(void *);
extern void inpSetMidiPortState(u8, u8, u8);
void mcmdPortamento(u8 *arg0, u32 *arg1) {
    extern void sndConvertMs(u32 *);
    u32 sp10;
    *(u8*)(arg0 + 0x135) = (arg1[0] >> 16) & 0xFF;
    sp10 = arg1[1] >> 16;
    if ((arg1[1] >> 8) & 1) {
        sndConvertMs(&sp10);
    } else {
        sndConvertTicks(&sp10, arg0);
    }
    *(u32*)(arg0 + 0x138) = sp10;
    switch ((arg1[0] >> 8) & 0xFF) {
    case 0:
        *(u64*)(arg0 + 0x114) &= ~0x400ULL;
        *(u64*)(arg0 + 0x114) |= 0x800ULL;
        if (*(u8*)(arg0 + 0x121) != 0xFF) {
            inpSetMidiPortState(*(u8*)(arg0 + 0x121), *(u8*)(arg0 + 0x122), 0);
        }
        break;
    case 1:
        if ((*(u64*)(arg0 + 0x114) & 0x400ULL) == 0) {
            synthInitPortamento(arg0);
        }
        *(u64*)(arg0 + 0x114) |= 0xC00ULL;
        break;
    }
}

#pragma push
#pragma auto_inline off /* needs no auto-inlining: mcmdVarCalculation calls it, and inlines it without this */
u32 varGet32(u8 *arg0, u32 arg1, u32 arg2) {
    extern u16 inpGetExCtrl(u8 *, u32);
    extern u32 lbl_801E226C[];
    if (arg1 != 0) {
        return inpGetExCtrl(arg0, arg2);
    }
    arg2 &= 0x1F;
    if (arg2 < 0x10) {
        return ((u32 *)(arg0 + 0xAC))[arg2];
    }
    return (lbl_801E226C - 0x10)[arg2];
}
#pragma pop

typedef struct { u8 pad[0xAC]; s32 tbl[16]; } T8012A434;
s16 varGet(T8012A434* arg0, u32 arg1, u32 arg2) {
    extern s32 lbl_801E226C[];
    extern u16 inpGetExCtrl(T8012A434*, s32);
    s32 v;
    if (arg1 != 0) {
        v = inpGetExCtrl(arg0, arg2);
    } else {
        arg2 &= 0x1F;
        if (arg2 < 0x10) {
            v = arg0->tbl[arg2];
        } else {
            v = lbl_801E226C[arg2 - 16];
        }
    }
    return v;
}

void inpSetExCtrl();
void varSet32(u8 *arg0, u32 arg1, u32 arg2, s32 arg3) {
    extern s32 lbl_801E226C[];
    extern void inpSetExCtrl(u8 *, s32, s16);
    if (arg1 != 0U) {
        inpSetExCtrl(arg0, arg2, arg3);
        return;
    }
    arg2 &= 0x1F;
    if (arg2 < 0x10U) {
        ((s32 *)(arg0 + 0xAC))[arg2] = arg3;
        return;
    }
    lbl_801E226C[arg2 - 16] = arg3;
}

void mcmdVarCalculation(u8 *arg0, u32 *arg1, u8 op) {
    extern void varSet32(u8 *, u32, u32, s16);
    s32 r;
    s16 a = varGet32(arg0, arg1[0] >> 24, arg1[1] & 0xFF);
    s16 b;
    if (op == 4) {
        b = arg1[1] >> 8;
    } else {
        b = varGet32(arg0, (arg1[1] >> 8) & 0xFF, (arg1[1] >> 16) & 0xFF);
    }
    switch (op) {
    case 4:
    case 0:
        r = a + b;
        break;
    case 1:
        r = a - b;
        break;
    case 2:
        r = a * b;
        break;
    case 3:
        r = b != 0 ? a / b : 0;
        break;
    }
    if (r < -0x8000) {
        r = -0x8000;
    } else if (r > 0x7FFF) {
        r = 0x7FFF;
    }
    varSet32(arg0, (arg1[0] >> 8) & 0xFF, (arg1[0] >> 16) & 0xFF, r);
}

static inline u32 get_8012A630(u8 *obj, u32 idx) {
    extern u32 lbl_801E226C[];
    if (idx < 0x10) {
        return *(u32 *)(obj + idx * 4 + 0xAC);
    }
    return (lbl_801E226C - 0x10)[idx];
}

static inline void push_8012A630(s32 r, u32 val) {
    extern u8 *lbl_801FFCE8;
    extern void macMakeActive(void *, u32);
    u8 *p;
    if ((u32)(r + 0x10000) != 0xFFFF) {
        p = lbl_801FFCE8 + (u8)r * 0x408;
        if (p[0x3F0] < 4) {
            p[0x3F0]++;
            *(u32 *)(p + p[0x3F2] * 4 + 0x3F4) = val;
            p[0x3F2] = (p[0x3F2] + 1) & 3;
            if (p[0x68] != 0 && *(u32 *)(p + 0x58) != 0) {
                *(u32 *)(p + 0x38) = *(u32 *)(p + 0x64);
                *(u32 *)(p + 0x34) = *(u32 *)(p + 0x58);
                *(u32 *)(p + 0x58) = 0;
                macMakeActive(p, *(u32 *)(p + 0x34));
            }
        }
    }
}

extern void (*lbl_801FFCEC)(u32);
extern s32 vidGetInternalId(u32);
void mcmdSendMessage(u8 *arg0, u32 *arg1) {
    extern u8 *lbl_801FFCE8;
    extern u8 lbl_801E19D8[];
    u32 w4 = arg1[1];
    u32 val = get_8012A630(arg0, (w4 >> 8) & 0x1F);
    u32 w0 = arg1[0];
    if ((u8)(w0 >> 8) == 0) {
        u32 key = w0 >> 16;
        if (key != 0xFFFF) {
            u8 i = 0;
            s32 off = 0;
            for (; i < lbl_801E19D8[0x210]; i++, off += 0x408) {
                u8 *e = lbl_801FFCE8 + off;
                if (*(u32 *)(e + 0x34) != 0 && key == *(u16 *)(e + 0x102)) {
                    push_8012A630(vidGetInternalId(*(u32 *)(*(u8 **)(e + 0xF8) + 8)), val);
                }
            }
        } else if (lbl_801FFCEC != 0) {
            lbl_801FFCEC(*(u32 *)(*(u8 **)(arg0 + 0xF8) + 8));
        }
    } else {
        push_8012A630(vidGetInternalId(get_8012A630(arg0, w4 & 0x1F)), val);
    }
}

typedef struct { u8 pad[0x210]; u8 cnt; } H8012A864;
extern void voiceKill(s32);
void mcmdSetKeyGroup(char *arg0, u32 *arg1) {
    extern H8012A864 lbl_801E19D8;
    extern char *lbl_801FFCE8;
    extern void macSetExternalKeyoff();
    u32 off;
    u32 i;
    u32 v;
    u8 id;
    u32 flag;
    off = 0;
    arg0[0x104] = off;
    v = *arg1;
    id = (u8)(v >> 8);
    flag = (u8)(v >> 16) != 0;
    if (id != 0) {
        for (i = 0; i < lbl_801E19D8.cnt; i++) {
            char *p = lbl_801FFCE8 + off;
            if (*(u32 *)(p + 0x34) != 0 && (*(u64 *)(p + 0x114) & 2) == 0 && id == (u8)p[0x104]) {
                if (flag == 0) {
                    macSetExternalKeyoff(p);
                } else {
                    voiceKill(i);
                }
            }
            off += 0x408;
        }
        arg0[0x104] = id;
    }
}

void macHandleActive(int param_1)
{
}

#pragma push
#pragma pack(push, 4)
typedef struct QObj4 {
    u8 pad0[0x34];
    s32 unk34;
    s32 unk38;
    struct QObj4 *next2;
    u8 pad40[4];
    struct QObj4 *next;
    u8 pad48[0x54 - 0x48];
    u32 active;
    u8 pad58[8];
    s32 unk60;
    u8 pad64[4];
    u8 unk68;
    u8 pad69[0x98 - 0x69];
    u64 key;
    u64 unkA0;
    u8 padA8[0xF4 - 0xA8];
    u32 unkF4;
    u8 padF8[0x114 - 0xF8];
    u64 flags;
} QObj4;
#pragma pack(pop)
void macHandle(u32 arg0) {
    extern QObj4 *lbl_801FFD54;
    extern QObj4 *lbl_801FFD58;
    extern u64 lbl_801FFD60;
    extern void macMakeActive(QObj4 *);
    extern void macHandleActive(QObj4 *);
    QObj4 *cur;
    QObj4 *n;
    for (cur = lbl_801FFD58; cur != NULL && cur->key <= lbl_801FFD60; cur = n) {
        u64 k = cur->key;
        n = cur->next;
        macMakeActive(cur);
        cur->unkA0 = k;
    }
    for (cur = lbl_801FFD54; cur != NULL; cur = cur->next2) {
        u32 ok = cur->unk68 ? cur->active != 0 : 0;
        if (ok && (cur->flags & 0x20) == 0
            && hwIsActive(cur->unkF4) == 0 && cur->unk68 != 0 && cur->active != 0) {
            cur->unk38 = cur->unk60;
            cur->unk34 = cur->active;
            cur->active = 0;
            macMakeActive(cur);
        }
        macHandleActive(cur);
    }
    lbl_801FFD60 += arg0;
}

#pragma pop

typedef struct Obj8012BF34 {
    u8 pad0[0x34];
    u32 unk34;
    u32 unk38;
    u8 pad3C[0x10];
    s32 unk4C;
    u8 pad50[4];
    u32 unk54;
    u8 pad58[8];
    u32 unk60;
    u8 pad64[4];
    u8 unk68;
    u8 pad69[0xA7];
    u32 unk110;
    u32 unk114;
} Obj8012BF34;
void macSampleEndNotify(Obj8012BF34 *arg0) {
    extern void macMakeActive(Obj8012BF34 *);
    u32 done;
    if (arg0->unk4C == 1) {
        if (arg0->unk68 != 0 && arg0->unk54 != 0) {
            arg0->unk38 = arg0->unk60;
            arg0->unk34 = arg0->unk54;
            arg0->unk54 = 0;
            macMakeActive(arg0);
            done = 1;
        } else {
            done = 0;
        }
        if (done == 0 && (*(u64 *)&arg0->unk114 & 0x40000) != 0) {
            macMakeActive(arg0);
        }
    }
}

typedef struct Obj8012BFE4 {
    u8 pad0[0x34];
    u32 unk34;
    u32 unk38;
    u8 pad3C[0x14];
    u32 unk50;
    u8 pad54[8];
    u32 unk5C;
    u8 pad60[8];
    u8 unk68;
    u8 pad69[0x114 - 0x69];
    u32 unk114;
    u32 unk118;
} Obj8012BFE4;
void macSetExternalKeyoff(Obj8012BFE4 *arg0) {
    extern void macMakeActive(Obj8012BFE4 *);
    u32 done;
    *(u64 *)&arg0->unk114 |= 8;
    if (arg0->unk34 != 0) {
        if ((*(u64 *)&arg0->unk114 & 0x10000000000ULL) == 0) {
            if (arg0->unk68 != 0 && arg0->unk50 != 0) {
                arg0->unk38 = arg0->unk5C;
                arg0->unk34 = arg0->unk50;
                arg0->unk50 = 0;
                macMakeActive(arg0);
                done = 1;
            } else {
                done = 0;
            }
            if (done == 0 && (*(u64 *)&arg0->unk114 & 4) != 0) {
                macMakeActive(arg0);
            }
        } else {
            *(u64 *)&arg0->unk114 |= 0x40000000000ULL;
        }
    }
}

typedef struct Obj8012C0D8 {
    u8 pad0[0x34];
    u32 unk34;
    u32 unk38;
    u8 pad3C[0x14];
    u32 unk50;
    u8 pad54[8];
    u32 unk5C;
    u8 pad60[8];
    u8 unk68;
    u8 pad69[0x114 - 0x69];
    u32 unk114;
    u32 unk118;
} Obj8012C0D8;
void macSetPedalState(Obj8012C0D8 *arg0, u32 arg1) {
    extern void macMakeActive(Obj8012C0D8 *);
    u32 done;
    if (arg1 != 0) {
        *(u64 *)&arg0->unk114 |= 0x10000000000ULL;
        return;
    }
    if (arg0->unk34 != 0 && (*(u64 *)&arg0->unk114 & 0x40000000000ULL) != 0) {
        if (arg0->unk68 != 0 && arg0->unk50 != 0) {
            arg0->unk38 = arg0->unk5C;
            arg0->unk34 = arg0->unk50;
            arg0->unk50 = 0;
            macMakeActive(arg0);
            done = 1;
        } else {
            done = 0;
        }
        if (done == 0 && (*(u64 *)&arg0->unk114 & 4) != 0) {
            macMakeActive(arg0);
        }
    }
    *(u64 *)&arg0->unk114 &= ~0x50000000000ULL;
}

typedef struct QNode {
    u8 pad0[0x44];
    struct QNode *next;
    struct QNode *prev;
    u8 pad4C[0x98 - 0x4C];
    u64 key;
} QNode;
void TimeQueueAdd(QNode *arg0) {
    extern QNode *lbl_801FFD58;
    QNode *cur;
    QNode *prev;
    QNode *tmp;
    prev = NULL;
    for (cur = lbl_801FFD58; cur != NULL && cur->key < arg0->key; cur = cur->next) {
        prev = cur;
    }
    if (cur == NULL) {
        if (prev == NULL) {
            lbl_801FFD58 = arg0;
            arg0->next = NULL;
            arg0->prev = NULL;
            return;
        }
        prev->next = arg0;
        arg0->prev = prev;
        arg0->next = NULL;
        return;
    }
    arg0->next = cur;
    tmp = cur->prev;
    arg0->prev = tmp;
    if (tmp != NULL) {
        cur->prev->next = arg0;
    } else {
        lbl_801FFD58 = arg0;
    }
    cur->prev = arg0;
}

typedef struct QObj {
    u8 pad0[0x44];
    struct QObj *next;
    struct QObj *prev;
    u8 pad4C[0x98 - 0x4C];
    u64 key;
    u64 unkA0;
    u8 padA8[0x114 - 0xA8];
    u64 flags;
} QObj;
void UnYieldMacro(QObj *arg0, u32 arg1) {
    extern QObj *lbl_801FFD58;
    extern u64 lbl_801FFD60;
    extern void synthForceLowPrecisionUpdate(QObj *);
    if (arg0->key != 0) {
        if (arg0->key != -1) {
            if (arg0->prev == NULL) {
                lbl_801FFD58 = arg0->next;
            } else {
                arg0->prev->next = arg0->next;
            }
            if (arg0->next != NULL) {
                arg0->next->prev = arg0->prev;
            }
        }
        if (arg1 == 0) {
            synthForceLowPrecisionUpdate(arg0);
        }
        arg0->key = 0;
        arg0->unkA0 = lbl_801FFD60;
        *(u64 *)((u8 *)arg0 + 0x114) &= ~0x40004ULL;
    }
}

typedef struct QObj3 {
    u8 pad0[0x3C];
    struct QObj3 *next2;
    struct QObj3 *prev2;
    struct QObj3 *next;
    struct QObj3 *prev;
    s32 active;
    u8 pad50[0x98 - 0x50];
    u64 key;
    u64 unkA0;
    u8 padA8[0x114 - 0xA8];
    u64 flags;
} QObj3;
void macMakeActive(QObj3 *arg0) {
    extern QObj3 *lbl_801FFD54;
    extern QObj3 *lbl_801FFD58;
    extern u64 lbl_801FFD60;
    extern void synthForceLowPrecisionUpdate(QObj3 *);
    QObj3 *head;
    if (arg0->active != 0) {
        if (arg0->key != 0) {
            if (arg0->key != -1) {
                if (arg0->prev == NULL) {
                    lbl_801FFD58 = arg0->next;
                } else {
                    arg0->prev->next = arg0->next;
                }
                if (arg0->next != NULL) {
                    arg0->next->prev = arg0->prev;
                }
            }
            synthForceLowPrecisionUpdate(arg0);
            arg0->key = 0;
            arg0->unkA0 = lbl_801FFD60;
            *(u64 *)((u8 *)arg0 + 0x114) &= ~0x40004ULL;
        }
        head = lbl_801FFD54;
        arg0->next2 = head;
        if (head != NULL) {
            lbl_801FFD54->prev2 = arg0;
        }
        arg0->prev2 = NULL;
        lbl_801FFD54 = arg0;
        arg0->active = 0;
    }
}

typedef struct QObj2 {
    u8 pad0[0x3C];
    struct QObj2 *next;
    struct QObj2 *prev;
    struct QObj2 *next2;
    struct QObj2 *prev2;
    s32 state;
    u8 pad50[0x98 - 0x50];
    u64 key;
    u64 unkA0;
    u8 padA8[0x114 - 0xA8];
    u32 flagsHi;
    u32 flagsLo;
    u64 flags;
} QObj2;
void macMakeInactive(QObj2 *arg0, s32 arg1) {
    extern QObj2 *lbl_801FFD54;
    extern QObj2 *lbl_801FFD58;
    extern u64 lbl_801FFD60;
    if (arg0->state != arg1) {
        if (arg0->state == 0) {
            if (arg0->prev == NULL) {
                lbl_801FFD54 = arg0->next;
            } else {
                arg0->prev->next = arg0->next;
            }
            if (arg0->next != NULL) {
                arg0->next->prev = arg0->prev;
            }
        }
        if (arg1 == 2 && arg0->key != 0) {
            if (arg0->key != -1) {
                if (arg0->prev2 == NULL) {
                    lbl_801FFD58 = arg0->next2;
                } else {
                    arg0->prev2->next2 = arg0->next2;
                }
                if (arg0->next2 != NULL) {
                    arg0->next2->prev2 = arg0->prev2;
                }
            }
            arg0->key = 0;
            arg0->unkA0 = lbl_801FFD60;
            *(u64 *)((u8 *)arg0 + 0x114) &= ~0x40004ULL;
        }
        arg0->state = arg1;
    }
}

typedef struct Slot_C568 Slot_C568;
struct Slot_C568 {
    u8 p00[0x34];
    u8 *unk34;
    u8 *unk38;
    Slot_C568 *unk3C;
    Slot_C568 *unk40;
    u8 p44[8];
    s32 unk4C;
    u8 p50[0x3C];
    u8 unk8C;
    u8 unk8D;
    u8 p8E[0x0A];
    s32 unk98;
    s32 unk9C;
    u8 pA0[0x4C];
    s32 unkEC;
    s32 unkF0;
    u32 unkF4;
    u8 pF8[8];
    s16 unk100;
    s16 unk102;
    u8 p104[4];
    s32 unk108;
    u8 p10C[2];
    s16 unk10E;
    s32 unk110;
    u32 unk114;
    u32 unk118;
    u8 p11C;
    u8 unk11D;
    u8 p11E[0x12];
    s16 unk130;
    u8 unk132;
    u8 unk133;
    u8 p134[0xD8];
    u8 unk20C;
    u8 unk20D;
    u8 unk20E;
    u8 unk20F;
    u8 unk210;
    u8 unk211;
    u8 unk212;
    u8 unk213;
    u8 unk214;
    u8 p215[0x1DB];
    u8 unk3F0;
    u8 unk3F1;
    u8 unk3F2;
};
extern u8 *dataGetMacro();
extern u16 seqGetMIDIPriority(u8, u8);
extern void vidRemoveVoiceReferences(Slot_C568 *);
extern s32 vidMakeNew(Slot_C568 *, u8);
extern void voiceSetPriority(Slot_C568 *, u8);
extern u32 voiceAllocate(u8, s32, s16, u8);
extern void voiceFree(Slot_C568 *);
extern void inpResetMidiCtrl(u8, int, int);
extern void inpResetChannelDefaults(u8, int);
extern void hwBreak(u8);
s32 macStart(s16 arg0, u8 arg1, s32 arg2, s16 arg3, u8 arg4, s8 arg5, s8 arg6, u8 arg7, u8 arg_sp8, u8 arg_spC, u16 arg_sp10, u16 arg_sp14, u8 arg_sp18, u8 arg_sp1C, u8 arg_sp20, u32 arg_sp24) {
    extern void UnYieldMacro(Slot_C568 *, int);
    extern Slot_C568 *lbl_801FFCE8;
    extern Slot_C568 *lbl_801FFD54;
    u8 *base;
    s32 flag;
    u32 id;
    Slot_C568 *s;
    s32 r;
    base = dataGetMacro();
    if (base != 0) {
        flag = arg4 & 0x80;
        if (flag == 0) {
            u16 t = seqGetMIDIPriority(arg_sp8, arg7);
            if (t != 0xFFFF) arg1 = (u8)t;
        }
        id = voiceAllocate(arg1, arg2, arg3, flag ? 1 : 0);
        if (id + 0x10000 != 0xFFFF) {
            s = (Slot_C568 *)((u8 *)lbl_801FFCE8 + id * 0x408);
            vidRemoveVoiceReferences(s);
            if (s->unk4C != 2) {
                if (s->unk4C == 0) {
                    if (s->unk40 == 0) lbl_801FFD54 = s->unk3C;
                    else s->unk40->unk3C = s->unk3C;
                    if (s->unk3C != 0) s->unk3C->unk40 = s->unk40;
                }
                UnYieldMacro(s, 1);
                s->unk4C = 2;
            }
            s->unk118 = (s->unk118 & 0x10) | 2;
            s->unk114 = s->unk114 & 0;
            if (hwIsActive(id)) s->unk118 |= 1;
            s->unk9C = 0;
            s->unk98 = 0;
            if (flag != 0) {
                s->unk11D = 1;
                arg4 &= 0x7F;
                inpResetMidiCtrl(id, 0xFF, 1);
                inpResetChannelDefaults(id, 0xFF);
                s->unk20E = id;
                s->unk20F = 0xFF;
                s->unk210 = 0;
            } else {
                s->unk11D = 0;
                s->unk20E = arg7;
                s->unk20F = arg_sp8;
                s->unk210 = arg_spC;
            }
            s->unk102 = arg0;
            s->unk100 = arg3;
            s->unk110 = 0x75300000;
            s->unk10E = 0x400;
            s->unk34 = base;
            s->unk38 = base + arg_sp10 * 8;
            s->unk133 = arg4;
            s->unk130 = arg4;
            s->unk132 = 0;
            s->unk20C = arg5;
            s->unk20D = arg6;
            s->unk211 = arg_sp14;
            s->unk8C = 0;
            s->unk8D = 0;
            s->unkEC = -1;
            s->unkF0 = -1;
            s->unk108 = -1;
            s->unk212 = arg_sp1C;
            s->unk213 = arg_sp20;
            s->unk214 = (arg_sp24 == 0);
            s->unk3F2 = 0;
            s->unk3F1 = 0;
            s->unk3F0 = 0;
            s->unkF4 = id | ((arg4 << 8) & 0xFF00) | (arg0 << 16);
            voiceSetPriority(s, arg1);
            r = vidMakeNew(s, arg_sp18);
            if (r + 0x10000 != 0xFFFF) {
                if (s->unk4C != 0) {
                    UnYieldMacro(s, 0);
                    s->unk3C = lbl_801FFD54;
                    if (lbl_801FFD54 != 0) lbl_801FFD54->unk40 = s;
                    s->unk40 = 0;
                    lbl_801FFD54 = s;
                    s->unk4C = 0;
                }
                return r;
            }
            if (hwIsActive(id)) hwBreak(id);
            voiceFree(s);
        }
    }
    return -1;
}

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
extern u32 lbl_801FFD64;
extern LN8012 lbl_801EE588[];
extern LN8012 *lbl_801FFD78;
extern u32 lbl_801FFD70;
extern LN8012 *lbl_801FFD74;
#pragma scheduling off
void macInit(void) {
    extern E8012 *lbl_801FFCE8;
    extern u32 lbl_801FFD54;
    extern u32 lbl_801FFD58;
    extern u32 lbl_801FFD60;
    extern T801E19D8 lbl_801E19D8;
    u32 off;
    u32 i;
    lbl_801FFD64 = 0;
    off = 0;
    lbl_801FFD54 = 0;
    lbl_801FFD58 = 0;
    lbl_801FFD60 = 0;
    for (i = 0; i < lbl_801E19D8.cnt; i++) {
        *(u32 *)((u8 *)lbl_801FFCE8 + off + 0x34) = 0;
        *(u32 *)((u8 *)lbl_801FFCE8 + off + 0x4C) = 2;
        *(u16 *)((u8 *)lbl_801FFCE8 + off + 0xAA) = 0;
        off += 0x408;
    }
}

#pragma scheduling reset
#pragma pop
