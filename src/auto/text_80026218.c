/* 0x80026218-0x8002A980. Original file name unknown; boundaries from constant pools. */
#include "common.h"

void fn_8002A918();
typedef struct Ent80026 { u8 pad0[0x21C]; s32 f21C; u8 pad220[0x10]; s32 f230; } Ent80026;
typedef struct St80026 { s32 f0; s32 f4; s32 f8; s32 fC; s32 f10; s32 f14; s32 f18; s32 f1C; s32 w[16][16]; u8 b[16][16]; s32 f520; u8 *f524; } St80026;
extern u32 *fn_8006CC18(void *, void *, s32 **, u32 *);

static inline s32 chk80029284(St80026 *s, u32 *in10) {
    s32 r;
    if (!(*in10 & 0x200) || s->f520 != 0) {
        if (s->f520 != 0) {
            s->f520 = s->f520 - 1;
        }
        r = 1;
    } else {
        s->f520 = 10;
        r = 0;
    }
    return r;
}

static inline s32 isTarget80026(u8 *arg0) {
    extern St80026 lbl_801AB6B0;
    St80026 *s = &lbl_801AB6B0;
    u8 *p = *(u8 **)(*(u8 **)(arg0 + 0x10) + 0x38);
    if ((s->fC & 1) && p != 0 && s->f8 == *(s32 *)(p + 4)
        && ((s->fC & 0x20) || *(s32 *)(p + 0x230) == s->f10)) {
        return 1;
    }
    return 0;
}

static inline s32 findEntry80026(u32 *arg0) {
    extern St80026 lbl_801AB6B0;
    extern s32 lbl_801FDE9C;
    St80026 *s = &lbl_801AB6B0;
    s32 i;
    if (lbl_801FDE9C >= 0 && (s->fC & 2)) {
        s->fC |= 4;
        for (i = 0; i < s->f18; i++) {
            if (((u32 *)s->w)[i] == (u32)arg0) {
                return i + 1;
            }
        }
        return -1;
    }
    return 0;
}

static inline void addText80026(char *buf) {
    extern St80026 lbl_801AB6B0;
    extern void strcat(u8 *, char *);
    extern void strcpy(u8 *, char *);
    St80026 *s = &lbl_801AB6B0;
    if (s->f520 < 0) {
        s->f520 = 0;
        strcpy(s->f524, buf);
    } else {
        strcat(s->f524, buf);
    }
}

static inline s32 isEditTarget(St80026 *s, u8 *arg0) {
    u8 *p = *(u8 **)(*(u8 **)(arg0 + 0x10) + 0x38);
    if ((s->fC & 1) && p != 0 && s->f8 == *(s32 *)(p + 4)
        && ((s->fC & 0x20) || *(s32 *)(p + 0x230) == s->f10)) {
        return 1;
    }
    return 0;
}

static inline s32 findEditEntry(St80026 *s, u32 *arg0) {
    extern s32 lbl_801FDE9C;
    s32 i;
    if (lbl_801FDE9C >= 0 && (s->fC & 2)) {
        u32 *list = (u32 *)s->w;
        s->fC |= 4;
        for (i = 0; i < s->f18; i++) {
            if (list[i] == (u32)arg0) {
                return i + 1;
            }
        }
        return -1;
    }
    return 0;
}

static inline void addEditText(St80026 *s, char *buf) {
    extern void strcat(u8 *, char *);
    extern void strcpy(u8 *, char *);
    if (s->f520 < 0) {
        s->f520 = 0;
        strcpy(s->f524, buf);
    } else {
        strcat(s->f524, buf);
    }
}

static inline s32 isSelected80026(St80026 *s, u8 *arg0) {
    u8 *p = *(u8 **)(*(u8 **)(arg0 + 0x10) + 0x38);
    if ((s->fC & 1) && p != 0 && s->f8 == *(s32 *)(p + 4)
        && ((s->fC & 0x20) || *(s32 *)(p + 0x230) == s->f10)) {
        return 1;
    }
    return 0;
}

static inline s32 searchEntry80026(St80026 *s, u32 *arg0) {
    extern s32 lbl_801FDE9C;
    s32 i;
    if (lbl_801FDE9C >= 0 && (s->fC & 2)) {
        s->fC |= 4;
        for (i = 0; i < s->f18; i++) {
            if (((u32 *)s->w)[i] == (u32)arg0) {
                return i + 1;
            }
        }
        return -1;
    }
    return 0;
}

static inline void appendText80026(St80026 *s, char *buf) {
    extern void strcat(u8 *, char *);
    extern void strcpy(u8 *, char *);
    if (s->f520 < 0) {
        s->f520 = 0;
        strcpy(s->f524, buf);
    } else {
        strcat(s->f524, buf);
    }
}

s32 fn_800083E8(s32 n);
typedef struct GSt { s32 pad0[4]; s32 f10; u8 pad14[0x40]; s32 f54; } GSt;
extern GSt lbl_801AAFF8;
extern u32 lbl_801A8C34[];
extern void strcpy(void *, u32 *);
extern s32 strlen(const char *);
extern s32 fn_80008924(const char *, ...);
extern u8 lbl_801A8D78[];
u8 fn_80007108(void);
void fn_800072EC(void);
s32 fn_800083E8(s32 arg0);
s32 fn_80008544(s32 arg0, s32 arg1, s32 arg2);
void fn_8000885C(s32 arg0, s32 arg1, s32 arg2);
void fn_800088F4(u8 a, u8 b, u8 c, u8 d);
void fn_80008910(f32 a, f32 b);
s32 fn_80008924(const char *fmt, ...);
void fn_80009DF8(void);
s32 fn_8001D3D4(s32 arg0);
typedef struct { s32 pad[6]; s32 n; s32 pad2; u32 a[1]; } Set80026;

static inline s32 findSetEntry(St80026 *s, u32 *arg0) {
    extern s32 lbl_801FDE9C;
    s32 i;
    if (lbl_801FDE9C >= 0 && (s->fC & 2)) {
        Set80026 *set = (Set80026 *)s;
        s->fC |= 4;
        for (i = 0; i < set->n; i++) {
            if (set->a[i] == (u32)arg0) {
                return i + 1;
            }
        }
        return -1;
    }
    return 0;
}

void fn_80026218(u32 arg0) {
    extern Set80026 lbl_801AB6B0;
    extern void fn_80026454();
    Set80026 *s = &lbl_801AB6B0;
    u32 v;
    s32 i, j, n;
    fn_80026454(arg0);
    for (i = 0; i < s->n; i++) {
        if (s->a[i] == arg0) return;
    }
    s->n++;
    s->a[i] = arg0;
    v = s->a[i];
    n = s->n - 1;
    for (i = 0; i < n; i++) {
        if (s->a[i] > v) {
            for (j = n; j > i; j--) {
                s->a[j] = s->a[j - 1];
            }
            s->a[i] = v;
            return;
        }
    }
}

void fn_80026370(void) {
    extern St80026 lbl_801AB6B0;
    St80026 *s = &lbl_801AB6B0;
    Ent80026 *p = ((Ent80026 **)((char *)&lbl_801AAFF8 + 0x668))[s->f8];
    if ((s->fC & 0x40) && p != NULL && s->f14 != p->f21C) {
        s->fC &= ~0x40;
    }
}

#pragma push
#pragma dont_inline on
void fn_800263C0(void) {
    extern St80026 lbl_801AB6B0;
    St80026 *s = &lbl_801AB6B0;
    Ent80026 *p = ((Ent80026 **)((char *)&lbl_801AAFF8 + 0x668))[s->f8];
    if (s->fC & 0x81) {
        if ((s->fC & 0x20) && (s->fC & 0x40) && s->f10 != p->f230) {
            s->fC &= ~0x40;
        }
        if (!(s->fC & 0x40)) {
            s->f520 = -10;
            if (s->fC & 0x20) {
                s->f10 = p->f230;
            }
            s->f14 = p->f21C;
            s->fC |= 0x40;
        }
    }
}
#pragma pop

void fn_80026454(void) {
    extern St80026 lbl_801AB6B0;
    extern void fn_80007108();
    St80026 *s = &lbl_801AB6B0;
    while (s->f520 < 0) {
        s->f520++;
        fn_800072EC();
        fn_80007108();
        fn_80009DF8();
    }
}

void fn_800264A8(s32 arg0) {
    extern St80026 lbl_801AB6B0;
    extern s32 lbl_801FDE98;
    St80026 *s = &lbl_801AB6B0;
    if ((s->fC & 0x30) && s->f524 != NULL) {
        s32 off, i, z;
        u8 c;
        u32 len;
        s32 n;
        fn_80008910(1.0f, 0.0f);
        len = strlen((char *)s->f524);
        off = 0;
        z = off;
        n = len >> 8;
        i = 0;
        while (i < n) {
            c = s->f524[off + 0x100];
            s->f524[off + 0x100] = z;
            fn_80008924((char *)&lbl_801FDE98, s->f524 + off);
            i++;
            off += 0x100;
            if (i != 0) {
                s->f524[off] = c;
            }
        }
        fn_80008924((char *)&lbl_801FDE98, s->f524 + (i << 8));
        if (arg0 != 0) {
            *s->f524 = 0;
        }
        fn_80008910(0.0f, 0.0f);
    }
}

void fn_80026594(void) {
    extern St80026 lbl_801AB6B0;
    extern s32 lbl_801FDE9C;
    St80026 *p = &lbl_801AB6B0;
    if ((p->fC & 1) && p->f10 >= 0) {
        lbl_801FDE9C = -1;
        return;
    }
    if (((s32 *)p)[3] & 0x80) {
        lbl_801FDE9C = -1;
        return;
    }
    lbl_801FDE9C = -1;
}

void fn_800265E4(s32 arg0) {
    extern St80026 lbl_801AB6B0;
    extern s32 lbl_801FDE9C;
    St80026 *s = &lbl_801AB6B0;
    u32 i;

    if (!(s->fC & 0x40) && lbl_801FDE9C >= 0 && (s->fC & 2) && (s->fC & 4) && arg0 != 0) {
        s->f10 = -1;
        s->fC &= ~0x8F;
        s->f18 = 0;
        s->f1C = 0;
        for (i = 0; i < 256; i++) {
            s->w[0][i] = 0;
        }
    }
}

void fn_80026758(u8 *arg0, s32 arg1, u32 *arg2) {
    extern St80026 lbl_801AB6B0;
    extern char lbl_8017D658[];
    extern char lbl_801FDEA8;
    extern char lbl_801FDEA0;
    extern char lbl_801FDEAC;
    extern f32 lbl_80200420;
    extern f32 lbl_80200424;
    extern f32 lbl_80200428;
    extern f32 lbl_8020042C;
    extern f32 lbl_80200430;
    extern f32 lbl_80200434;
    extern s32 lbl_801FDE9C;
    extern int sprintf(char *, char *, ...);
    extern void strcat(u8 *, char *);
    extern void strcpy(u8 *, char *);
    char buf[0x80];
    s32 pad[4];
    s32 b;
    s32 a;
    s32 b0;
    s32 a0;
    s32 sel;
    u32 *in10;
    s32 *fl;
    u8 *e;
    St80026 *s;
    char *f;
    s32 bc;
    u32 *in;
    s32 r;
    s32 i;
    s32 ok;
    u8 *p;
    f32 t;
    s = &lbl_801AB6B0;
    fl = &s->fC;
    f = lbl_8017D658;
    p = *(u8 **)(*(u8 **)(arg0 + 0x10) + 0x38);
    if ((s->fC & 1) && p != 0 && s->f8 == *(s32 *)(p + 4)
        && ((s->fC & 0x20) || *(s32 *)(p + 0x230) == s->f10)) {
        ok = 1;
    } else {
        ok = 0;
    }
    if (ok) {
        a = (s16)(arg2[1] >> 16);
        t = lbl_80200428 * (f32)(s16)arg2[1] * lbl_8020042C;
        if (t > lbl_80200430) {
            bc = (s32)(lbl_80200434 + t);
        } else {
            bc = (s32)(t - lbl_80200434);
        }
        b = bc;
        fn_800263C0();
        if (*fl & 0x30) {
            sprintf(buf, f, a, b);
            if (s->f520 < 0) {
                s->f520 = 0;
                strcpy(s->f524, buf);
                return;
            }
            strcat(s->f524, buf);
            return;
        }
        if (lbl_801FDE9C >= 0 && (s->fC & 2)) {
            u32 *q = (u32 *)s;
            s->fC |= 4;
            r = -1;
            for (i = 0; i < s->f18; i++) {
                if (q[8] == (u32)arg2) {
                    r = i + 1;
                    goto found;
                }
                q++;
            }
            r = -1;
found:;
        } else {
            r = 0;
        }
        if (r != 0) {
            if (r > 0) {
                sprintf(buf, f + 0x1C, a, b);
            }
        } else {
            u32 orig;
            a0 = a;
            b0 = bc;
            sel = 0;
            e = (u8 *)s + ((s32 (*)(u32 *))fn_80026218)(arg2);
            orig = ((u16)((bc << 8) / 100)) | (a << 16);
            in = lbl_801A8C34;
            in10 = &in[10];
            while (chk80029284(s, in10)) {
                fn_8000885C(0x10, 0x60, 0);
                fn_80008910(lbl_80200420, lbl_80200424);
                fn_800088F4(0xFF, 0xFF, 0xFF, 0xFF);
                if (in[9] & 0x100) {
                    if (in[8] & 3) {
                        if (in[8] & 1) {
                            if (sel) b--; else a--;
                        } else {
                            if (sel) b++; else a++;
                        }
                        arg2[1] = ((u16)((b << 8) / 100)) | (a << 16);
                        e[0x420] |= 1;
                    }
                } else if (*in10 & 3) {
                    sel ^= 1;
                } else if (*in10 & 0x800) {
                    arg2[1] = orig;
                    a = a0;
                    b = b0;
                    e[0x420] &= ~1;
                }
                if (e[0x420] & 1) {
                    fn_80008924(f + 0x38, a0, b0);
                } else {
                    fn_80008924(f + 0x54, a0, b0);
                }
                fn_80008924(f + 0x70);
                if (sel) {
                    fn_800088F4(0xFF, 0xFF, 0xFF, 0xFF);
                    fn_80008924(&lbl_801FDEA0, a);
                    fn_800088F4(0xFF, 0xFF, 0, 0xFF);
                    fn_80008924(&lbl_801FDEA8, b);
                    fn_800088F4(0xFF, 0xFF, 0xFF, 0xFF);
                    fn_80008924(&lbl_801FDEAC);
                } else {
                    fn_800088F4(0xFF, 0xFF, 0, 0xFF);
                    fn_80008924(&lbl_801FDEA8, a);
                    fn_800088F4(0xFF, 0xFF, 0xFF, 0xFF);
                    fn_80008924(f + 0x80, b);
                }
                fn_8000885C(0, 0, 1);
                fn_80008910(lbl_80200424, lbl_80200424);
                fn_800088F4(0xFF, 0xFF, 0xFF, 0xFF);
                fn_800072EC();
                fn_80007108();
                fn_80009DF8();
            }
        }
    }
}

void fn_80026C04(u8 *arg0, void *arg1, u32 *arg2) {
    extern St80026 lbl_801AB6B0;
    extern char lbl_8017D658[];
    extern char lbl_801FDEA8;
    extern char lbl_801FDEAC;
    extern char lbl_801FDEB0;
    extern char lbl_801FDEB8;
    extern f32 lbl_80200420;
    extern f32 lbl_80200424;
    extern f32 lbl_80200428;
    extern f32 lbl_8020042C;
    extern f32 lbl_80200430;
    extern f32 lbl_80200434;
    extern s32 lbl_801FDE9C;
    extern int sprintf(char *, char *, ...);
    extern void strcat(u8 *, char *);
    extern void strcpy(u8 *, char *);
    s32 pad[2];
    char buf[0x80];
    s32 v[5];
    s32 o[5];
    s32 r;
    s32 ok;
    s32 i;
    s32 sel;
    u8 *p;
    u8 *e;
    u32 *in;
    u32 *in10;
    s32 *fl;
    char *f;
    St80026 *s;
    f32 t;
    s = &lbl_801AB6B0;
    fl = &s->fC;
    f = lbl_8017D658;
    p = *(u8 **)(*(u8 **)(arg0 + 0x10) + 0x38);
    if ((s->fC & 1) && p != 0 && s->f8 == *(s32 *)(p + 4)
        && ((s->fC & 0x20) || *(s32 *)(p + 0x230) == s->f10)) {
        ok = 1;
    } else {
        ok = 0;
    }
    if (ok) {
        v[0] = (s16)(arg2[1] >> 16);
        t = lbl_80200428 * (f32)(s16)arg2[1] * lbl_8020042C;
        if (t > lbl_80200430) v[1] = (s32)(lbl_80200434 + t);
        else v[1] = (s32)(t - lbl_80200434);
        t = lbl_80200428 * (f32)(s16)(arg2[2] >> 16) * lbl_8020042C;
        if (t > lbl_80200430) v[2] = (s32)(lbl_80200434 + t);
        else v[2] = (s32)(t - lbl_80200434);
        t = lbl_80200428 * (f32)(s16)arg2[2] * lbl_8020042C;
        if (t > lbl_80200430) v[3] = (s32)(lbl_80200434 + t);
        else v[3] = (s32)(t - lbl_80200434);
        t = lbl_80200428 * (f32)(s16)(arg2[3] >> 16) * lbl_8020042C;
        if (t > lbl_80200430) v[4] = (s32)(lbl_80200434 + t);
        else v[4] = (s32)(t - lbl_80200434);
        fn_800263C0();
        if (*fl & 0x30) {
            sprintf(buf, f + 0x8C, v[0], v[1], v[2], v[3], v[4]);
            if (s->f520 < 0) {
                s->f520 = 0;
                strcpy(s->f524, buf);
                return;
            }
            strcat(s->f524, buf);
            return;
        }
        if (lbl_801FDE9C >= 0 && (s->fC & 2)) {
            u32 *q = (u32 *)s;
            s->fC |= 4;
            r = -1;
            for (i = 0; i < s->f18; i++) {
                if (q[8] == (u32)arg2) {
                    r = i + 1;
                    goto found;
                }
                q++;
            }
            r = -1;
found:;
        } else {
            r = 0;
        }
        if (r != 0) {
            if (r > 0) {
                sprintf(buf, f + 0xC4, v[0], v[1], v[2], v[3], v[4]);
            }
        } else {
            sel = 0;
            o[0] = v[0];
            o[1] = v[1];
            o[2] = v[2];
            o[3] = v[3];
            o[4] = v[4];
            e = (u8 *)s + ((s32 (*)(u32 *))fn_80026218)(arg2);
            in = lbl_801A8C34;
            in10 = &in[10];
            while (chk80029284(s, in10)) {
                fn_8000885C(0x10, 0x60, 0);
                fn_80008910(lbl_80200420, lbl_80200424);
                fn_800088F4(0xFF, 0xFF, 0xFF, 0xFF);
                if (in[9] & 0x100) {
                    if (in[8] & 3) {
                        if (in[8] & 1) v[sel]--;
                        else v[sel]++;
                        arg2[1] = ((u16)((v[1] << 8) / 100)) | (v[0] << 16);
                        arg2[2] = ((u16)((v[3] << 8) / 100)) | (((v[2] << 8) / 100) << 16);
                        arg2[3] = ((v[4] << 8) / 100) << 16;
                        e[0x420] |= 1;
                    }
                } else if (*in10 & 1) {
                    sel--;
                    if (sel < 0) sel = 4;
                } else if (*in10 & 2) {
                    sel++;
                    if (sel >= 5) sel = 0;
                } else if (*in10 & 0x800) {
                    v[0] = o[0];
                    v[1] = o[1];
                    v[2] = o[2];
                    v[3] = o[3];
                    v[4] = o[4];
                    arg2[1] = ((u16)((v[1] << 8) / 100)) | (v[0] << 16);
                    arg2[2] = ((u16)((v[3] << 8) / 100)) | (((v[2] << 8) / 100) << 16);
                    arg2[3] = ((v[4] << 8) / 100) << 16;
                    e[0x420] &= ~1;
                }
                if (e[0x420] & 1) {
                    fn_80008924(f + 0xFC, o[0], o[1], o[2], o[3], o[4]);
                } else {
                    fn_80008924(f + 0x134, o[0], o[1], o[2], o[3], o[4]);
                }
                fn_80008924(f + 0x16C);
                for (i = 0; i < 5; i++) {
                    if (i == sel) fn_800088F4(0xFF, 0xFF, 0, 0xFF);
                    else fn_800088F4(0xFF, 0xFF, 0xFF, 0xFF);
                    fn_80008924(&lbl_801FDEA8, v[i]);
                    fn_800088F4(0xFF, 0xFF, 0xFF, 0xFF);
                    if (i == 4) fn_80008924(&lbl_801FDEAC);
                    else if (i != 0) fn_80008924(&lbl_801FDEB0);
                    else fn_80008924(&lbl_801FDEB8);
                }
                fn_8000885C(0, 0, 1);
                fn_80008910(lbl_80200424, lbl_80200424);
                fn_800088F4(0xFF, 0xFF, 0xFF, 0xFF);
                fn_800072EC();
                fn_80007108();
                fn_80009DF8();
            }
        }
    }
}

void fn_8002735C(u8 *arg0, void *arg1, u32 *arg2) {
    extern St80026 lbl_801AB6B0;
    extern char lbl_8017D658[];
    extern char lbl_801FDEA8;
    extern char lbl_801FDEC0;
    extern char lbl_801FDEC4;
    extern char lbl_801FDEC8;
    extern f32 lbl_80200420;
    extern f32 lbl_80200424;
    extern s32 lbl_801FDE9C;
    extern int sprintf(char *, char *, ...);
    extern void strcat(u8 *, char *);
    extern void strcpy(u8 *, char *);
    St80026 *s;
    char *f;
    s32 *fl;
    u32 *in;
    char buf[0x80];
    s32 pad[4];
    s32 r;
    s32 ok;
    s32 i;
    s32 a, b;
    s32 sel;
    s32 kind;
    u8 *p;
    u8 *e;
    u32 orig;
    fl = &lbl_801AB6B0.fC;
    s = &lbl_801AB6B0;
    f = lbl_8017D658;
    p = *(u8 **)(*(u8 **)(arg0 + 0x10) + 0x38);
    if ((s->fC & 1) && p != 0 && s->f8 == *(s32 *)(p + 4)
        && ((s->fC & 0x20) || *(s32 *)(p + 0x230) == s->f10)) {
        ok = 1;
    } else {
        ok = 0;
    }
    if (ok) {
        kind = (s8)(arg2[0] >> 8);
        a = (s16)(arg2[1] >> 16) + 1;
        b = (s16)arg2[1] + 1;
        fn_800263C0();
        if (*fl & 0x30) {
            switch (kind) {
            case 0:
                sprintf(buf, f + 0x180, a, b);
                break;
            case 1:
                sprintf(buf, f + 0x194, a, b);
                break;
            }
            if (s->f520 < 0) {
                s->f520 = 0;
                strcpy(s->f524, buf);
                return;
            }
            strcat(s->f524, buf);
            return;
        }
        if (lbl_801FDE9C >= 0 && (s->fC & 2)) {
            u32 *q = (u32 *)s;
            s->fC |= 4;
            r = -1;
            for (i = 0; i < s->f18; i++) {
                if (q[8] == (u32)arg2) {
                    r = i + 1;
                    goto found;
                }
                q++;
            }
            r = -1;
found:;
        } else {
            r = 0;
        }
        if (r != 0) {
            if (r > 0) {
                switch (kind) {
                case 0:
                    sprintf(buf, f + 0x1AC, a, b);
                    break;
                case 1:
                    sprintf(buf, f + 0x1C4, a, b);
                    break;
                }
            }
        } else {
            s32 a0 = a;
            s32 b0 = b;
            orig = ((u16)(b - 1)) | ((a - 1) << 16);
            sel = 0;
            e = (u8 *)s + ((s32 (*)(u32 *))fn_80026218)(arg2);
            in = lbl_801A8C34;
            while (chk80029284(s, &in[10])) {
                fn_8000885C(0x10, 0x60, 0);
                fn_80008910(lbl_80200420, lbl_80200424);
                fn_800088F4(0xFF, 0xFF, 0xFF, 0xFF);
                if (in[9] & 0x100) {
                    if (in[8] & 3) {
                        if (in[8] & 1) {
                            if (sel) b--; else a--;
                        } else {
                            if (sel) b++; else a++;
                        }
                        arg2[1] = ((u16)(b - 1)) | ((a - 1) << 16);
                        e[0x420] |= 1;
                    }
                } else if (in[10] & 3) {
                    sel ^= 1;
                } else if (in[10] & 0x800) {
                    arg2[1] = orig;
                    a = a0;
                    b = b0;
                    e[0x420] &= ~1;
                }
                if (e[0x420] & 1) {
                    fn_80008924(f + 0x1E0, a0, b0);
                } else {
                    fn_80008924(f + 0x1F8, a0, b0);
                }
                switch (kind) {
                case 0:
                    fn_80008924(f + 0x210);
                    break;
                case 1:
                    fn_80008924(f + 0x224);
                    break;
                }
                if (sel) {
                    fn_800088F4(0xFF, 0xFF, 0xFF, 0xFF);
                    fn_80008924(&lbl_801FDEC0, a);
                    fn_800088F4(0xFF, 0xFF, 0, 0xFF);
                    fn_80008924(&lbl_801FDEA8, b);
                    fn_800088F4(0xFF, 0xFF, 0xFF, 0xFF);
                    fn_80008924(&lbl_801FDEC4);
                } else {
                    fn_800088F4(0xFF, 0xFF, 0, 0xFF);
                    fn_80008924(&lbl_801FDEA8, a);
                    fn_800088F4(0xFF, 0xFF, 0xFF, 0xFF);
                    fn_80008924(&lbl_801FDEC8, b);
                }
                fn_8000885C(0, 0, 1);
                fn_80008910(lbl_80200424, lbl_80200424);
                fn_800088F4(0xFF, 0xFF, 0xFF, 0xFF);
                fn_800072EC();
                fn_80007108();
                fn_80009DF8();
            }
        }
    }
}

void fn_80027820(u8 *arg0, void *arg1, u32 *arg2) {
    extern St80026 lbl_801AB6B0;
    extern char lbl_8017D658[];
    extern char lbl_801FDEA8;
    extern char lbl_801FDEC0;
    extern char lbl_801FDEC4;
    extern char lbl_801FDEC8;
    extern f32 lbl_80200420;
    extern f32 lbl_80200424;
    extern s32 lbl_801FDE9C;
    extern int sprintf(char *, char *, ...);
    extern void strcat(u8 *, char *);
    extern void strcpy(u8 *, char *);
    char buf[0x80];
    s32 pad[8];
    s32 b0, a0;
    s32 b, a;
    s32 sel;
    u32 orig;
    u32 *in;
    s32 kind;
    char *f;
    s32 *fl;
    u8 *e;
    u8 *p;
    s32 r;
    s32 ok;
    s32 i;
    St80026 *s;
    s = &lbl_801AB6B0;
    fl = &s->fC;
    f = lbl_8017D658;
    p = *(u8 **)(*(u8 **)(arg0 + 0x10) + 0x38);
    if ((s->fC & 1) && p != 0 && s->f8 == *(s32 *)(p + 4)
        && ((s->fC & 0x20) || *(s32 *)(p + 0x230) == s->f10)) {
        ok = 1;
    } else {
        ok = 0;
    }
    if (ok) {
        a = (s16)(arg2[1] >> 16);
        b = (s16)arg2[1];
        kind = (s8)(arg2[0] >> 8);
        fn_800263C0();
        if (*fl & 0x30) {
            switch (kind) {
            case 0:
                if (a == b) {
                    sprintf(buf, f + 0x238, a);
                } else {
                    sprintf(buf, f + 0x248, a, b);
                }
                break;
            case 1:
                sprintf(buf, f + 0x25C, a);
                break;
            case 2:
                sprintf(buf, f + 0x270, a);
                break;
            case 3:
                sprintf(buf, f + 0x284, a);
                break;
            }
            if (s->f520 < 0) {
                s->f520 = 0;
                strcpy(s->f524, buf);
                return;
            }
            strcat(s->f524, buf);
            return;
        }
        if (lbl_801FDE9C >= 0 && (s->fC & 2)) {
            u32 *q = (u32 *)s;
            s->fC |= 4;
            for (i = 0; i < s->f18; i++) {
                if (q[8] == (u32)arg2) {
                    r = i + 1;
                    goto found;
                }
                q++;
            }
            r = -1;
found:;
        } else {
            r = 0;
        }
        if (r != 0) {
            if (r > 0) {
                switch (kind) {
                case 0:
                    if (a == b) {
                        sprintf(buf, f + 0x298, a);
                    } else {
                        sprintf(buf, f + 0x2AC, a, b);
                    }
                    break;
                case 1:
                    sprintf(buf, f + 0x2C4, a);
                    break;
                case 2:
                    sprintf(buf, f + 0x2DC, a);
                    break;
                case 3:
                    sprintf(buf, f + 0x2F0, a);
                    break;
                }
            }
        } else {
            a0 = a;
            b0 = b;
            orig = ((u16)b) | (a << 16);
            sel = 0;
            e = (u8 *)s + ((s32 (*)(u32 *))fn_80026218)(arg2);
            in = lbl_801A8C34;
            while (chk80029284(s, &in[10])) {
                fn_8000885C(0x10, 0x60, 0);
                fn_80008910(lbl_80200420, lbl_80200424);
                fn_800088F4(0xFF, 0xFF, 0xFF, 0xFF);
                if (in[10] & 0x800) {
                    arg2[1] = orig;
                    a = a0;
                    b = b0;
                    e[0x420] &= ~1;
                } else if (kind == 0 && a0 != b0 && !(in[9] & 0x100)) {
                    if (in[10] & 3) {
                        sel ^= 1;
                    }
                } else if (in[8] & 3) {
                    if (in[8] & 1) {
                        if (sel) b--; else a--;
                    } else {
                        if (sel) b++; else a++;
                    }
                    if (a0 == b0) {
                        arg2[1] = (a << 16) | (u16)a;
                    } else {
                        arg2[1] = ((u16)b) | (a << 16);
                    }
                    e[0x420] |= 1;
                }
                switch (kind) {
                case 0:
                    if (a0 == b0) {
                        if (e[0x420] & 1) fn_80008924(f + 0x304, a);
                        else fn_80008924(f + 0x314, a);
                        fn_80008924(f + 0x324);
                        fn_800088F4(0xFF, 0xFF, 0, 0xFF);
                        fn_80008924(&lbl_801FDEA8, a);
                        fn_800088F4(0xFF, 0xFF, 0xFF, 0xFF);
                        fn_80008924(&lbl_801FDEC4);
                    } else {
                        if (e[0x420] & 1) fn_80008924(f + 0x330, a, b);
                        else fn_80008924(f + 0x344, a, b);
                        fn_80008924(f + 0x358);
                        if (sel) {
                            fn_800088F4(0xFF, 0xFF, 0xFF, 0xFF);
                            fn_80008924(&lbl_801FDEC0, a);
                            fn_800088F4(0xFF, 0xFF, 0, 0xFF);
                            fn_80008924(&lbl_801FDEA8, b);
                            fn_800088F4(0xFF, 0xFF, 0xFF, 0xFF);
                            fn_80008924(&lbl_801FDEC4);
                        } else {
                            fn_800088F4(0xFF, 0xFF, 0, 0xFF);
                            fn_80008924(&lbl_801FDEA8, a);
                            fn_800088F4(0xFF, 0xFF, 0xFF, 0xFF);
                            fn_80008924(&lbl_801FDEC8, b);
                        }
                    }
                    break;
                case 1:
                    if (e[0x420] & 1) fn_80008924(f + 0x368, a);
                    else fn_80008924(f + 0x37C, a);
                    fn_80008924(f + 0x390);
                    fn_800088F4(0xFF, 0xFF, 0, 0xFF);
                    fn_80008924(&lbl_801FDEA8, a);
                    fn_800088F4(0xFF, 0xFF, 0xFF, 0xFF);
                    fn_80008924(&lbl_801FDEC4);
                    break;
                case 2:
                    if (e[0x420] & 1) fn_80008924(f + 0x3A0, a);
                    else fn_80008924(f + 0x3B4, a);
                    fn_80008924(f + 0x3C8);
                    fn_800088F4(0xFF, 0xFF, 0, 0xFF);
                    fn_80008924(&lbl_801FDEA8, a);
                    fn_800088F4(0xFF, 0xFF, 0xFF, 0xFF);
                    fn_80008924(&lbl_801FDEC4);
                    break;
                case 3:
                    if (e[0x420] & 1) fn_80008924(f + 0x3D8, a);
                    else fn_80008924(f + 0x3EC, a);
                    fn_80008924(f + 0x400);
                    fn_800088F4(0xFF, 0xFF, 0, 0xFF);
                    fn_80008924(&lbl_801FDEA8, a);
                    fn_800088F4(0xFF, 0xFF, 0xFF, 0xFF);
                    fn_80008924(&lbl_801FDEC4);
                    break;
                }
                fn_8000885C(0, 0, 1);
                fn_80008910(lbl_80200424, lbl_80200424);
                fn_800088F4(0xFF, 0xFF, 0xFF, 0xFF);
                fn_800072EC();
                fn_80007108();
                fn_80009DF8();
            }
        }
    }
}

void fn_80027FCC(void *arg0, void *arg1, f32 *arg2) {
    extern u8 lbl_801AB6B0[];
    extern u8 lbl_8017D658[];
    extern u32 lbl_801A8C34[];
    extern s32 lbl_801FDE9C;
    extern u8 lbl_801FDEC4[], lbl_801FDED0[], lbl_801FDED4[];
    extern f32 lbl_80200420, lbl_80200424, lbl_80200440;
    extern f32 *fn_8006CC18(void *, void *, f32 *);
    extern void fn_800263C0(void);
    extern s32 fn_80026218(void *);
    extern void sprintf(void *, void *, ...);
    extern void strcat(s32, void *);
    extern void strcpy(s32, void *);
    extern void fn_80008924(void *, ...);
    extern void fn_8000885C(s32, s32, s32);
    extern void fn_80008910(f32, f32);
    extern void fn_800088F4(u8, u8, u8, u8);
    extern void fn_800072EC(void);
    extern void fn_80007108(void);
    extern void fn_80009DF8(void);
    u8 sp3C[0x80];
    u8 spD8[8];
    f32 cur[3];
    f32 orig[3];
    f32 *p;
    f32 *q;
    f32 *cv;
    f32 step;
    s32 sel, i, found, ok, go;
    u8 *s = lbl_801AB6B0;
    u8 *d = lbl_8017D658;
    u32 *in;
    u32 *kp;
    u8 *base;
    u32 *flags = (u32 *)(s + 0xC);

    {
        s32 *t = *(s32 **)(*(u8 **)((u8 *)arg0 + 0x10) + 0x38);
        if ((*flags & 0x80) && t != NULL && *(s32 *)(s + 8) == t[1]) {
            ok = 1;
        } else {
            ok = 0;
        }
    }
    if (ok == 0) return;
    p = fn_8006CC18(arg0, spD8, arg2);
    fn_800263C0();
    if (*flags & 0x30) {
        sprintf(sp3C, d + 0x410, p[0], p[1], p[2]);
        if (*(s32 *)(s + 0x520) < 0) {
            *(s32 *)(s + 0x520) = 0;
            strcpy(*(s32 *)(s + 0x524), sp3C);
            return;
        }
        strcat(*(s32 *)(s + 0x524), sp3C);
        return;
    }
    found = 0;
    if (lbl_801FDE9C >= 0 && (*flags & 2)) {
        *flags |= 4;
        found = -1;
        for (i = 0; i < *(s32 *)(s + 0x18); i++) {
            if (((s32 *)s)[8 + i] == (s32)p) {
                found = i + 1;
                break;
            }
        }
    }
    if (found != 0) {
        if (found > 0) {
            sprintf(sp3C, d + 0x434, p[0], p[1], p[2]);
        }
        return;
    }
    cur[0] = orig[0] = p[0];
    cur[1] = orig[1] = p[1];
    cur[2] = orig[2] = p[2];
    cv = cur;
    sel = 0;
    step = lbl_80200440;
    base = s + fn_80026218(p);
    in = lbl_801A8C34;
    kp = in + 10;
    do {
        if (!(kp[0] & 0x200) || *(s32 *)(s + 0x520) != 0) {
            if (*(s32 *)(s + 0x520) != 0) *(s32 *)(s + 0x520) = *(s32 *)(s + 0x520) - 1;
            go = 1;
        } else {
            *(s32 *)(s + 0x520) = 10;
            go = 0;
        }
        if (go != 0) {
            fn_8000885C(0x10, 0x60, 0);
            fn_80008910(lbl_80200420, lbl_80200424);
            fn_800088F4(0xFF, 0xFF, 0xFF, 0xFF);
            if (in[9] & 0x100) {
                if (in[8] & 3) {
                    if (in[8] & 1) cv[sel] -= step;
                    else cv[sel] += step;
                    p[0] = cur[0];
                    p[1] = cur[1];
                    p[2] = cur[2];
                    base[0x420] |= 1;
                }
            } else if (kp[0] & 1) {
                sel--;
                if (sel < 0) sel = 2;
            } else if (kp[0] & 2) {
                sel++;
                if (sel > 2) sel = 0;
            } else if (kp[0] & 0x800) {
                cur[0] = orig[0]; p[0] = orig[0];
                cur[1] = orig[1]; p[1] = orig[1];
                cur[2] = orig[2]; p[2] = orig[2];
                base[0x420] &= ~1;
            }
            if (base[0x420] & 1) fn_80008924(d + 0x458);
            else fn_80008924(d + 0x470);
            q = orig;
            for (i = 0; i < 3; i++, q++) {
                fn_80008924(lbl_801FDED0, *q);
                if (i != 2) fn_80008924(lbl_801FDED4);
            }
            fn_80008924(lbl_801FDEC4);
            fn_80008924(d + 0x488);
            q = cur;
            for (i = 0; i < 3; i++, q++) {
                if (i == sel) fn_800088F4(0xFF, 0xFF, 0, 0xFF);
                else fn_800088F4(0xFF, 0xFF, 0xFF, 0xFF);
                fn_80008924(lbl_801FDED0, *q);
                fn_800088F4(0xFF, 0xFF, 0xFF, 0xFF);
                if (i != 2) fn_80008924(lbl_801FDED4);
            }
            fn_80008924(lbl_801FDEC4);
            fn_8000885C(0, 0, 1);
            fn_80008910(lbl_80200424, lbl_80200424);
            fn_800088F4(0xFF, 0xFF, 0xFF, 0xFF);
            fn_800072EC();
            fn_80007108();
            fn_80009DF8();
        }
    } while (go != 0);
}

void fn_80028448(u8 *arg0, s32 arg1, f32 *arg2) {
    extern u8 lbl_801AB6B0[];
    extern u8 lbl_8017D658[];
    extern s32 lbl_801FDE9C;
    extern char lbl_801FDEC4[];
    extern char lbl_801FDED0[];
    extern char lbl_801FDED4[];
    extern f32 lbl_80200420;
    extern f32 lbl_80200424;
    extern f32 lbl_80200440;
    extern void fn_800263C0(void);
    extern void sprintf(void *, void *, ...);
    extern void strcat(void *, void *);
    u8 *base = lbl_801AB6B0;
    u32 *flags = (u32 *)(base + 0xC);
    char *strs = (char *)lbl_8017D658;
    s32 *spD8;
    s32 pad[8];
    f32 orig[3];
    f32 sp[3];
    u8 sp3C[128];
    f32 *q;
    s32 sel;
    s32 i;
    f32 step;
    u8 *ent;
    u32 *in;
    u32 *trig;
    u8 *node = *(u8 **)(*(u8 **)(arg0 + 0x10) + 0x38);
    s32 hit;

    if ((*(u32 *)(base + 0xC) & 0x80) && node != 0 && *(s32 *)(base + 8) == *(s32 *)(node + 4)) {
        hit = 1;
    } else {
        hit = 0;
    }

    if (hit != 0) {
        arg2 = (f32 *)fn_8006CC18(arg0, (void *)arg1, &spD8, (u32 *)arg2);
        fn_800263C0();
        if (*flags & 0x30) {
            sprintf(sp3C, strs + 0x4A0, arg2[0], arg2[1], arg2[2]);
            if (*(s32 *)(base + 0x520) < 0) {
                *(s32 *)(base + 0x520) = 0;
                strcpy(*(void **)(base + 0x524), (u32 *)sp3C);
                return;
            }
            strcat(*(void **)(base + 0x524), sp3C);
            return;
        }
        {
            s32 r;
            if (lbl_801FDE9C >= 0 && (*(u32 *)(base + 0xC) & 2)) {
                s32 n, k;
                u32 *t = (u32 *)base;
                *(u32 *)(base + 0xC) |= 4;
                k = 0;
                r = -1;
                for (n = *(s32 *)(base + 0x18); n > 0; n--) {
                    if (t[8] == (u32)arg2) {
                        r = k + 1;
                        break;
                    }
                    t++;
                    k++;
                }
            } else {
                r = 0;
            }
            if (r != 0) {
                if (r > 0) {
                    sprintf(sp3C, strs + 0x4C4, arg2[0], arg2[1], arg2[2]);
                }
                return;
            }
        }
        orig[0] = sp[0] = arg2[0];
        orig[1] = sp[1] = arg2[1];
        orig[2] = sp[2] = arg2[2];
        sel = 0;
        step = lbl_80200440;
        in = lbl_801A8C34;
        trig = in + 10;
        ent = base + ((s32 (*)(void *))fn_80026218)(arg2);
        for (;;) {
            s32 ok;
            if (!(trig[0] & 0x200) || *(s32 *)(base + 0x520) != 0) {
                if (*(s32 *)(base + 0x520) != 0) {
                    *(s32 *)(base + 0x520) = *(s32 *)(base + 0x520) - 1;
                }
                ok = 1;
            } else {
                *(s32 *)(base + 0x520) = 10;
                ok = 0;
            }
            if (ok == 0) break;
            fn_8000885C(0x10, 0x60, 0);
            fn_80008910(lbl_80200420, lbl_80200424);
            fn_800088F4(0xFF, 0xFF, 0xFF, 0xFF);
            if (in[9] & 0x100) {
                if (in[8] & 3) {
                    if (in[8] & 1) {
                        sp[sel] -= step;
                    } else {
                        sp[sel] += step;
                    }
                    arg2[0] = sp[0];
                    arg2[1] = sp[1];
                    arg2[2] = sp[2];
                    ent[0x420] |= 1;
                }
            } else if (trig[0] & 1) {
                sel--;
                if (sel < 0) sel = 2;
            } else if (trig[0] & 2) {
                sel++;
                if (sel > 2) sel = 0;
            } else if (trig[0] & 0x800) {
                arg2[0] = sp[0] = orig[0];
                arg2[1] = sp[1] = orig[1];
                arg2[2] = sp[2] = orig[2];
                ent[0x420] &= ~1;
            }
            if (ent[0x420] & 1) {
                fn_80008924(strs + 0x458);
            } else {
                fn_80008924(strs + 0x470);
            }
            for (i = 0, q = orig; i < 3; i++, q++) {
                fn_80008924(lbl_801FDED0, *q);
                if (i != 2) fn_80008924(lbl_801FDED4);
            }
            fn_80008924(lbl_801FDEC4);
            fn_80008924(strs + 0x4E8);
            for (i = 0, q = sp; i < 3; i++, q++) {
                if (i == sel) fn_800088F4(0xFF, 0xFF, 0, 0xFF);
                else fn_800088F4(0xFF, 0xFF, 0xFF, 0xFF);
                fn_80008924(lbl_801FDED0, *q);
                fn_800088F4(0xFF, 0xFF, 0xFF, 0xFF);
                if (i != 2) fn_80008924(lbl_801FDED4);
            }
            fn_80008924(lbl_801FDEC4);
            fn_8000885C(0, 0, 1);
            fn_80008910(lbl_80200424, lbl_80200424);
            fn_800088F4(0xFF, 0xFF, 0xFF, 0xFF);
            fn_800072EC();
            fn_80007108();
            fn_80009DF8();
        }
    }
}

void fn_800288C4(u8 *arg0, void *arg1, u32 *arg2) {
    extern St80026 lbl_801AB6B0;
    extern char lbl_8017D658[];
    extern char lbl_801FDEA8;
    extern char lbl_801FDEC4;
    extern char lbl_801FDED4;
    extern f32 lbl_80200420;
    extern f32 lbl_80200424;
    extern s32 lbl_801FDE9C;
    extern s32 fn_80026218(u32);
    extern int sprintf(char *, char *, ...);
    extern void strcat(u8 *, char *);
    extern void strcpy(u8 *, char *);
    St80026 *s = &lbl_801AB6B0;
    s32 *fl = &s->fC;
    char *f = lbl_8017D658;
    s32 *tmp;
    s32 gap;
    s32 orig[4];
    s32 v[4];
    char buf[0x80];
    s32 pad[8];
    s32 i;
    s32 r;
    s32 ok;
    u8 *p;
    s32 sel;
    s32 *vp;
    u32 *in10;
    u8 *e;
    p = *(u8 **)(*(u8 **)(arg0 + 0x10) + 0x38);
    if ((s->fC & 0x80) && p != 0 && s->f8 == *(s32 *)(p + 4)) {
        ok = 1;
    } else {
        ok = 0;
    }
    if (ok) {
        arg2 = fn_8006CC18(arg0, arg1, &tmp, arg2);
        v[0] = (s16)(arg2[0] >> 16);
        v[1] = (s16)arg2[0];
        v[2] = (s16)(arg2[1] >> 16);
        v[3] = (s16)arg2[1];
        fn_800263C0();
        if (*fl & 0x30) {
            sprintf(buf, f + 0x500, v[0], v[1], v[2], v[3]);
            if (s->f520 < 0) {
                s->f520 = 0;
                strcpy((u8 *)s->f524, buf);
                return;
            }
            strcat(s->f524, buf);
            return;
        }
        if (lbl_801FDE9C >= 0 && (s->fC & 2)) {
            u32 *q = (u32 *)s;
            s->fC |= 4;
            r = -1;
            for (i = 0; i < s->f18; i++) {
                if (q[8] == (u32)arg2) {
                    r = i + 1;
                    goto found;
                }
                q++;
            }
            r = -1;
found:;
        } else {
            r = 0;
        }
        if (r != 0) {
            if (r > 0) {
                sprintf(buf, f + 0x524, v[0], v[1], v[2], v[3]);
            }
        } else {
            orig[0] = v[0];
            vp = v;
            orig[1] = v[1];
            orig[2] = v[2];
            orig[3] = v[3];
            sel = 0;
            e = (u8 *)s + fn_80026218((u32)arg2);
            in10 = &lbl_801A8C34[10];
            while (chk80029284(s, in10)) {
                fn_8000885C(0x10, 0x60, 0);
                fn_80008910(lbl_80200420, lbl_80200424);
                fn_800088F4(0xFF, 0xFF, 0xFF, 0xFF);
                if (in10[-1] & 0x100) {
                    if (in10[-2] & 3) {
                        if (in10[-2] & 1) {
                            vp[sel] = vp[sel] - 1;
                        } else {
                            vp[sel] = vp[sel] + 1;
                        }
                        arg2[0] = ((u16)v[1]) | (v[0] << 16);
                        arg2[1] = ((u16)v[3]) | (v[2] << 16);
                        e[0x420] |= 1;
                    }
                } else if (*in10 & 1) {
                    sel--;
                    if (sel < 0) {
                        sel = 3;
                    }
                } else if (*in10 & 2) {
                    sel++;
                    if (sel > 3) {
                        sel = 0;
                    }
                } else if (*in10 & 0x800) {
                    v[0] = orig[0];
                    v[1] = orig[1];
                    v[2] = orig[2];
                    v[3] = orig[3];
                    arg2[0] = ((u16)v[1]) | (v[0] << 16);
                    arg2[1] = ((u16)v[3]) | (v[2] << 16);
                    e[0x420] &= ~1;
                }
                if (e[0x420] & 1) {
                    fn_80008924(f + 0x548);
                } else {
                    fn_80008924(f + 0x560);
                }
                for (i = 0; i < 4; i++) {
                    fn_80008924(&lbl_801FDEA8, orig[i]);
                    if (i != 3) {
                        fn_80008924(&lbl_801FDED4);
                    }
                }
                fn_80008924(&lbl_801FDEC4);
                fn_80008924(f + 0x578);
                for (i = 0; i < 4; i++) {
                    if (i == sel) {
                        fn_800088F4(0xFF, 0xFF, 0, 0xFF);
                    } else {
                        fn_800088F4(0xFF, 0xFF, 0xFF, 0xFF);
                    }
                    fn_80008924(&lbl_801FDEA8, vp[i]);
                    fn_800088F4(0xFF, 0xFF, 0xFF, 0xFF);
                    if (i != 3) {
                        fn_80008924(&lbl_801FDED4);
                    }
                }
                fn_80008924(&lbl_801FDEC4);
                fn_8000885C(0, 0, 1);
                fn_80008910(lbl_80200424, lbl_80200424);
                fn_800088F4(0xFF, 0xFF, 0xFF, 0xFF);
                fn_800072EC();
                fn_80007108();
                fn_80009DF8();
            }
        }
    }
}

void fn_80028DA4(u8 *arg0, void *arg1, u32 *arg2) {
    extern St80026 lbl_801AB6B0;
    extern char lbl_8017D658[];
    extern char lbl_801FDEA8;
    extern char lbl_801FDEC4;
    extern char lbl_801FDED4;
    extern f32 lbl_80200420;
    extern f32 lbl_80200424;
    extern s32 lbl_801FDE9C;
    extern s32 fn_80026218(u32);
    extern int sprintf(char *, char *, ...);
    extern void strcat(u8 *, char *);
    extern void strcpy(u8 *, char *);
    St80026 *s = &lbl_801AB6B0;
    s32 *fl = &s->fC;
    char *f = lbl_8017D658;
    s32 *tmp;
    s32 gap;
    s32 orig[4];
    s32 v[4];
    char buf[0x80];
    s32 pad[8];
    s32 i;
    s32 r;
    s32 ok;
    u8 *p;
    s32 sel;
    s32 *vp;
    u32 *in10;
    u8 *e;
    p = *(u8 **)(*(u8 **)(arg0 + 0x10) + 0x38);
    if ((s->fC & 0x80) && p != 0 && s->f8 == *(s32 *)(p + 4)) {
        ok = 1;
    } else {
        ok = 0;
    }
    if (ok) {
        arg2 = fn_8006CC18(arg0, arg1, &tmp, arg2);
        v[0] = (s16)(arg2[0] >> 16);
        v[1] = (s16)arg2[0];
        v[2] = (s16)(arg2[1] >> 16);
        v[3] = (s16)arg2[1];
        fn_800263C0();
        if (*fl & 0x30) {
            sprintf(buf, f + 0x590, v[0], v[1], v[2], v[3]);
            if (s->f520 < 0) {
                s->f520 = 0;
                strcpy((u8 *)s->f524, buf);
                return;
            }
            strcat(s->f524, buf);
            return;
        }
        if (lbl_801FDE9C >= 0 && (s->fC & 2)) {
            u32 *q = (u32 *)s;
            s->fC |= 4;
            r = -1;
            for (i = 0; i < s->f18; i++) {
                if (q[8] == (u32)arg2) {
                    r = i + 1;
                    goto found;
                }
                q++;
            }
            r = -1;
found:;
        } else {
            r = 0;
        }
        if (r != 0) {
            if (r > 0) {
                sprintf(buf, f + 0x5B4, v[0], v[1], v[2], v[3]);
            }
        } else {
            orig[0] = v[0];
            vp = v;
            orig[1] = v[1];
            orig[2] = v[2];
            orig[3] = v[3];
            sel = 0;
            e = (u8 *)s + fn_80026218((u32)arg2);
            in10 = &lbl_801A8C34[10];
            while (chk80029284(s, in10)) {
                fn_8000885C(0x10, 0x60, 0);
                fn_80008910(lbl_80200420, lbl_80200424);
                fn_800088F4(0xFF, 0xFF, 0xFF, 0xFF);
                if (in10[-1] & 0x100) {
                    if (in10[-2] & 3) {
                        if (in10[-2] & 1) {
                            vp[sel] = vp[sel] - 1;
                        } else {
                            vp[sel] = vp[sel] + 1;
                        }
                        arg2[0] = ((u16)v[1]) | (v[0] << 16);
                        arg2[1] = ((u16)v[3]) | (v[2] << 16);
                        e[0x420] |= 1;
                    }
                } else if (*in10 & 1) {
                    sel--;
                    if (sel < 0) {
                        sel = 3;
                    }
                } else if (*in10 & 2) {
                    sel++;
                    if (sel > 3) {
                        sel = 0;
                    }
                } else if (*in10 & 0x800) {
                    v[0] = orig[0];
                    v[1] = orig[1];
                    v[2] = orig[2];
                    v[3] = orig[3];
                    arg2[0] = ((u16)v[1]) | (v[0] << 16);
                    arg2[1] = ((u16)v[3]) | (v[2] << 16);
                    e[0x420] &= ~1;
                }
                if (e[0x420] & 1) {
                    fn_80008924(f + 0x548);
                } else {
                    fn_80008924(f + 0x560);
                }
                for (i = 0; i < 4; i++) {
                    fn_80008924(&lbl_801FDEA8, orig[i]);
                    if (i != 3) {
                        fn_80008924(&lbl_801FDED4);
                    }
                }
                fn_80008924(&lbl_801FDEC4);
                fn_80008924(f + 0x5D8);
                for (i = 0; i < 4; i++) {
                    if (i == sel) {
                        fn_800088F4(0xFF, 0xFF, 0, 0xFF);
                    } else {
                        fn_800088F4(0xFF, 0xFF, 0xFF, 0xFF);
                    }
                    fn_80008924(&lbl_801FDEA8, vp[i]);
                    fn_800088F4(0xFF, 0xFF, 0xFF, 0xFF);
                    if (i != 3) {
                        fn_80008924(&lbl_801FDED4);
                    }
                }
                fn_80008924(&lbl_801FDEC4);
                fn_8000885C(0, 0, 1);
                fn_80008910(lbl_80200424, lbl_80200424);
                fn_800088F4(0xFF, 0xFF, 0xFF, 0xFF);
                fn_800072EC();
                fn_80007108();
                fn_80009DF8();
            }
        }
    }
}

void fn_80029284(u8 *arg0, void *arg1, u32 *arg2) {
    extern St80026 lbl_801AB6B0;
    extern char lbl_8017D658[];
    extern char lbl_801FDEA8;
    extern char lbl_801FDEC4;
    extern char lbl_801FDED4;
    extern f32 lbl_80200420;
    extern f32 lbl_80200424;
    extern s32 lbl_801FDE9C;
    extern int sprintf(char *, char *, ...);
    extern void strcat(u8 *, char *);
    extern void strcpy(u8 *, char *);
    s32 *tmp;
    s32 orig[2];
    s32 v[2];
    char buf[0x80];
    s32 pad[8];
    s32 i;
    s32 r;
    s32 ok;
    u8 *p;
    s32 sel;
    s32 *vp;
    u32 *in10;
    u8 *e;
    St80026 *s;
    char *f;
    s = &lbl_801AB6B0;
    e = (u8 *)&s->fC;
    f = lbl_8017D658;
    p = *(u8 **)(*(u8 **)(arg0 + 0x10) + 0x38);
    if ((s->fC & 1) && p != 0 && s->f8 == *(s32 *)(p + 4)
        && ((s->fC & 0x20) || *(s32 *)(p + 0x230) == s->f10)) {
        ok = 1;
    } else {
        ok = 0;
    }
    if (ok) {
        arg2 = fn_8006CC18(arg0, arg1, &tmp, arg2);
        v[0] = (s16)(*arg2 >> 16);
        v[1] = (s16)*arg2;
        fn_800263C0();
        if (*(s32 *)e & 0x30) {
            sprintf(buf, f + 0x5F0, v[0], v[1]);
            if (s->f520 < 0) {
                s->f520 = 0;
                strcpy((u8 *)s->f524, buf);
                return;
            }
            strcat(s->f524, buf);
            return;
        }
        if (lbl_801FDE9C >= 0 && (s->fC & 2)) {
            u32 *q = (u32 *)s;
            s->fC |= 4;
            r = -1;
            for (i = 0; i < s->f18; i++) {
                if (q[8] == (u32)arg2) {
                    r = i + 1;
                    goto found;
                }
                q++;
            }
            r = -1;
found:;
        } else {
            r = 0;
        }
        if (r != 0) {
            if (r > 0) {
                sprintf(buf, f + 0x60C, v[0], v[1]);
            }
        } else {
            orig[0] = v[0];
            vp = v;
            orig[1] = v[1];
            sel = 0;
            e = (u8 *)s + ((s32 (*)(u32))fn_80026218)((u32)arg2);
            in10 = &lbl_801A8C34[10];
            while (chk80029284(s, in10)) {
                fn_8000885C(0x10, 0x60, 0);
                fn_80008910(lbl_80200420, lbl_80200424);
                fn_800088F4(0xFF, 0xFF, 0xFF, 0xFF);
                if (lbl_801A8C34[9] & 0x100) {
                    if (lbl_801A8C34[8] & 3) {
                        if (lbl_801A8C34[8] & 1) {
                            vp[sel] = vp[sel] - 1;
                        } else {
                            vp[sel] = vp[sel] + 1;
                        }
                        *arg2 = ((u16)v[1]) | (v[0] << 16);
                        e[0x420] |= 1;
                    }
                } else if (*in10 & 1) {
                    sel--;
                    if (sel < 0) {
                        sel = 1;
                    }
                } else if (*in10 & 2) {
                    sel++;
                    if (sel > 1) {
                        sel = 0;
                    }
                } else if (*in10 & 0x800) {
                    v[0] = orig[0];
                    v[1] = orig[1];
                    *arg2 = ((u16)v[1]) | (v[0] << 16);
                    e[0x420] &= ~1;
                }
                if (e[0x420] & 1) {
                    fn_80008924(f + 0x62C);
                } else {
                    fn_80008924(f + 0x644);
                }
                for (i = 0; i < 2; i++) {
                    fn_80008924(&lbl_801FDEA8, orig[i]);
                    if (i != 1) {
                        fn_80008924(&lbl_801FDED4);
                    }
                }
                fn_80008924(&lbl_801FDEC4);
                fn_80008924(f + 0x65C);
                for (i = 0; i < 2; i++) {
                    if (i == sel) {
                        fn_800088F4(0xFF, 0xFF, 0, 0xFF);
                    } else {
                        fn_800088F4(0xFF, 0xFF, 0xFF, 0xFF);
                    }
                    fn_80008924(&lbl_801FDEA8, vp[i]);
                    fn_800088F4(0xFF, 0xFF, 0xFF, 0xFF);
                    if (i != 1) {
                        fn_80008924(&lbl_801FDED4);
                    }
                }
                fn_80008924(&lbl_801FDEC4);
                fn_8000885C(0, 0, 1);
                fn_80008910(lbl_80200424, lbl_80200424);
                fn_800088F4(0xFF, 0xFF, 0xFF, 0xFF);
                fn_800072EC();
                fn_80007108();
                fn_80009DF8();
            }
        }
    }
}

void fn_8002970C(u8 *arg0, void *arg1, u32 *arg2) {
    extern St80026 lbl_801AB6B0;
    extern char lbl_8017D658[];
    extern char lbl_801FDED8;
    extern char lbl_801FDEE0;
    extern int sprintf(char *, char *, ...);
    extern void strcpy(char *, char *);
    St80026 *s = &lbl_801AB6B0;
    s32 *fl = &s->fC;
    char buf[0x80];
    char nameA[16];
    char nameB[16];
    u8 *p = *(u8 **)(*(u8 **)(arg0 + 0x10) + 0x38);
    s32 a, b;
    s32 t;
    char *f = lbl_8017D658;

    if (isSelected80026(s, arg0)) {
        t = (s8)(arg2[0] >> 8);
        if (*(u32 *)(p + 0x20) & 0xF) {
            a = 1;
            strcpy(nameA, &lbl_801FDED8);
        } else {
            a = 0;
            strcpy(nameA, &lbl_801FDEE0);
        }
        p = *(u8 **)(p + 0x38);
        if (*(u32 *)(p + 0x20) & 0xF) {
            b = 1;
            strcpy(nameB, &lbl_801FDED8);
        } else {
            b = 0;
            strcpy(nameB, &lbl_801FDEE0);
        }
        fn_800263C0();
        if (*fl & 0x30) {
            switch (t) {
            case 0:
                if (a) sprintf(buf, f + 0x674, nameA);
                else sprintf(buf, f + 0x684, nameA);
                break;
            case 1:
                if (a) sprintf(buf, f + 0x694, nameA);
                else sprintf(buf, f + 0x6A4, nameA);
                break;
            case 2:
                if (b) sprintf(buf, f + 0x6B4, nameB);
                else sprintf(buf, f + 0x6C4, nameB);
                break;
            case 3:
                if (b) sprintf(buf, f + 0x6D4, nameB);
                else sprintf(buf, f + 0x6E4, nameB);
                break;
            case 4:
                sprintf(buf, f + 0x6F4);
                break;
            case 5:
                sprintf(buf, f + 0x700);
                break;
            case 6:
                sprintf(buf, f + 0x710);
                break;
            }
            appendText80026(s, buf);
        } else {
            s32 r = searchEntry80026(s, arg2);
            if (r != 0) {
                if (r > 0) {
                    switch (t) {
                    case 0:
                        sprintf(buf, f + 0x720, nameA);
                        break;
                    case 1:
                        sprintf(buf, f + 0x730, nameA);
                        break;
                    case 2:
                        sprintf(buf, f + 0x740, nameB);
                        break;
                    case 3:
                        sprintf(buf, f + 0x750, nameB);
                        break;
                    case 4:
                        sprintf(buf, f + 0x760);
                        break;
                    case 5:
                        sprintf(buf, f + 0x76C);
                        break;
                    case 6:
                        sprintf(buf, f + 0x77C);
                        break;
                    }
                }
            } else {
                fn_80026218((u32)arg2);
            }
        }
    }
}

void fn_80029AC0(u8 *arg0, void *arg1, u32 *arg2) {
    extern St80026 lbl_801AB6B0;
    extern char lbl_8017D658[];
    extern int sprintf(char *, char *, ...);
    St80026 *s = &lbl_801AB6B0;
    s32 *fl = &s->fC;
    char *f = lbl_8017D658;
    char buf[0x80];
    s32 x, y;
    s32 t;
    s32 r;
    if (isEditTarget(s, arg0)) {
        t = (s8)(arg2[0] >> 8);
        x = (s16)(arg2[1] >> 16);
        y = (s16)arg2[1];
        fn_800263C0();
        if (*fl & 0x30) {
            switch (t) {
            case 0: sprintf(buf, f + 0x7C4, x); break;
            case 1: sprintf(buf, f + 0x7D0); break;
            case 2: sprintf(buf, f + 0x7E0, x); break;
            case 3: sprintf(buf, f + 0x7F4, x); break;
            case 4: sprintf(buf, f + 0x804, y); break;
            case 5: sprintf(buf, f + 0x818); break;
            case 6: sprintf(buf, f + 0x828); break;
            case 7: sprintf(buf, f + 0x838, x); break;
            case 8: sprintf(buf, f + 0x84C); break;
            case 9: sprintf(buf, f + 0x85C, x); break;
            case 10: sprintf(buf, f + 0x870, x, y); break;
            case 11: sprintf(buf, f + 0x884, x, y); break;
            }
            addEditText(s, buf);
            return;
        }
        r = findSetEntry(s, arg2);
        if (r != 0) {
            if (r > 0) {
                switch (t) {
                case 0: sprintf(buf, f + 0x898, x); break;
                case 1: sprintf(buf, f + 0x8A8); break;
                case 2: sprintf(buf, f + 0x8B8, x); break;
                case 3: sprintf(buf, f + 0x8CC, x); break;
                case 4: sprintf(buf, f + 0x8DC, y); break;
                case 5: sprintf(buf, f + 0x8F4); break;
                case 6: sprintf(buf, f + 0x904); break;
                case 7: sprintf(buf, f + 0x914, x); break;
                case 8: sprintf(buf, f + 0x928); break;
                case 9: sprintf(buf, f + 0x93C, x); break;
                case 10: sprintf(buf, f + 0x950, x, y); break;
                case 11: sprintf(buf, f + 0x968, x, y); break;
                }
            }
        } else {
            fn_80026218((u32)arg2);
        }
    }
}

void fn_80029EA0(u8 *arg0, void *arg1, u32 *arg2) {
    extern St80026 lbl_801AB6B0;
    extern char lbl_8017E038[];
    extern char lbl_8017E050[];
    extern s32 lbl_801FDE9C;
    extern int sprintf(char *, char *, ...);
    extern void strcat(u8 *, char *);
    extern void strcpy(u8 *, char *);
    u32 *t = (u32 *)&lbl_801AB6B0;
    s32 *fl = (s32 *)(t + 3);
    St80026 *s = (St80026 *)t;
    u8 *p;
    s32 ok;
    s32 r;
    s32 a, b, c, d;
    char buf[0x88];
    s32 pad[1];
    p = *(u8 **)(*(u8 **)(arg0 + 0x10) + 0x38);
    if ((s->fC & 1) && p != 0 && s->f8 == *(s32 *)(p + 4)
        && ((s->fC & 0x20) || *(s32 *)(p + 0x230) == s->f10)) {
        ok = 1;
    } else {
        ok = 0;
    }
    if (ok) {
        a = (s16)(arg2[1] >> 16);
        b = (s16)arg2[1];
        c = (s16)(arg2[2] >> 16);
        d = (s16)arg2[2];
        fn_800263C0();
        if (*fl & 0x30) {
            sprintf(buf, lbl_8017E038, a, b, c, d);
            if (s->f520 < 0) {
                s->f520 = 0;
                strcpy(s->f524, buf);
                return;
            }
            strcat(s->f524, buf);
            return;
        }
        if (lbl_801FDE9C >= 0 && (s->fC & 2)) {
            s32 i;
            s->fC |= 4;
            r = -1;
            for (i = 0; i < s->f18; i++) {
                if (t[8] == (u32)arg2) {
                    r = i + 1;
                    goto found;
                }
                t++;
            }
            r = -1;
found:;
        } else {
            r = 0;
        }
        if (r != 0) {
            if (r > 0) {
                sprintf(buf, lbl_8017E050, a, b, c, d);
            }
        } else {
            fn_80026218((u32)arg2);
        }
    }
}

void fn_8002A064(u8 *arg0, void *arg1, u32 *arg2) {
    extern u8 lbl_801AB6B0[];
    u32 *fn_8006CDC0(void *, void *, s32 **, s32 **, u32 *);
    void fn_8002A130(s32 *, s32, u8, u32 *);
    s32 *sp18;
    s32 *sp14;
    u8 *p = *(u8 **)(*(u8 **)(arg0 + 0x10) + 0x38);
    s32 ok;
    u8 op;
    if ((*(u32 *)(lbl_801AB6B0 + 0xC) & 1) && p != 0 && *(s32 *)(lbl_801AB6B0 + 8) == *(s32 *)(p + 4)
        && ((*(u32 *)(lbl_801AB6B0 + 0xC) & 0x20) || *(s32 *)(p + 0x230) == *(s32 *)(lbl_801AB6B0 + 0x10))) {
        ok = 1;
    } else {
        ok = 0;
    }
    if (ok) {
        fn_8006CDC0(arg0, arg1, &sp18, &sp14, arg2);
        op = *arg2 >> 16;
        if ((u8 *)sp18 == p + 0x12C) {
            fn_8002A130(sp14, *sp14, op, arg2);
        }
    }
}

void fn_8002A130(s32 *arg0, u32 mask, u32 op, u32 id) {
    extern St80026 lbl_801AB6B0;
    extern s32 lbl_801FDE9C;
    extern u32 lbl_801A8C34[];
    extern char lbl_8017D658[];
    extern char lbl_801FDEE8;
    extern char lbl_801FDEEC;
    extern char lbl_801FDEF0;
    extern char lbl_801FDEF8;
    extern char lbl_801FDEFC;
    extern f32 lbl_80200420;
    extern f32 lbl_80200424;
    extern void strcat(void *, void *);
    extern void strcpy(void *, void *);
    extern s32 sprintf(char *, char *, ...);
    extern void fn_8000885C(s32, s32, s32);
    extern void fn_80008910(f32, f32);
    extern void fn_800088F4(s32, s32, s32, s32);
    extern void fn_800B1894(s32 *, s32, s32);
    extern void fn_800072EC();
    extern void fn_80007108();
    extern void fn_80009DF8();
    extern s32 fn_80026218(u32);
    extern s32 fn_8001D3D4(s32);
    extern s32 fn_80008924(const char *, ...);
    St80026 *s = &lbl_801AB6B0;
    char *str = lbl_8017D658;
    s32 sel;
    char buf[512];
    char buf2[512];
    char out[512 + 32];
    s32 i, n, found;
    s32 orig;
    u32 *in;
    u8 *ent;
    fn_800263C0();
    if (s->fC & 0x30) {
        buf[0] = 0;
        n = 0;
        for (i = 0; i < 32; i++) {
            if ((mask >> i) & 1) {
                if (n != 0) {
                    strcat(buf, &lbl_801FDEE8);
                }
                if (n != 0 && n % 8 == 0) strcat(buf, str + 0xa10);
                strcat(buf, (void *)fn_8001D3D4(i));
                n++;
            }
        }
        switch (op) {
        case 2: sprintf(out, str + 0xa1c, buf); break;
        case 14: sprintf(out, str + 0xa2c, buf); break;
        case 4: sprintf(out, str + 0xa3c, buf); break;
        case 15: sprintf(out, str + 0xa4c, buf); break;
        case 13: sprintf(out, str + 0xa5c, buf); break;
        }
        if (s->f520 < 0) {
            s->f520 = 0;
            strcpy(s->f524, out);
        } else {
            strcat(s->f524, out);
        }
    } else {
        if (lbl_801FDE9C >= 0 && (s->fC & 2)) {
            s->fC |= 4;
            found = 0;
            for (i = 0; i < s->f18; i++) {
                if ((u32)s->w[0][i] == id) {
                    found = i + 1;
                    goto found;
                }
            }
            found = -1;
        } else {
            found = 0;
        }
    found:;
        if (found != 0) {
            buf[0] = 0;
            n = 0;
            for (i = 0; i < 32; i++) {
                if ((mask >> i) & 1) {
                    if (n != 0) {
                        strcat(buf, &lbl_801FDEE8);
                        strcat(buf, &lbl_801FDEEC);
                    }
                    strcat(buf, (void *)fn_8001D3D4(i));
                    n++;
                }
            }
            if (found > 0) {
                switch (op) {
                case 2: sprintf(out, str + 0xa6c, buf); break;
                case 14: sprintf(out, str + 0xa7c, buf); break;
                case 4: sprintf(out, str + 0xa8c, buf); break;
                case 15: sprintf(out, str + 0xa9c, buf); break;
                case 13: sprintf(out, str + 0xaac, buf); break;
                }
            }
        } else {
            in = lbl_801A8C34;
            sel = 0;
            orig = mask;
            ent = (u8 *)&lbl_801AB6B0 + fn_80026218(id);
            do {
                fn_8000885C(16, 96, 0);
                fn_80008910(lbl_80200420, lbl_80200424);
                fn_800088F4(255, 255, 255, 255);
                if (in[8] & 8) {
                    sel -= 8;
                    if (sel < 0) sel += 32;
                } else if (in[8] & 4) {
                    sel += 8;
                    if (sel >= 32) sel -= 32;
                } else {
                    fn_800B1894(&sel, 1, 32);
                }
                if (in[10] & 0x100) {
                    mask ^= 1 << sel;
                    *arg0 = mask;
                    ent[0x420] |= 1;
                } else if (in[10] & 0x800) {
                    *arg0 = orig;
                    mask = orig;
                    ent[0x420] &= ~1;
                }
                buf[0] = 0;
                n = 0;
                for (i = 0; i < 32; i++) {
                    if ((mask >> i) & 1) {
                        if (n != 0) {
                            strcat(buf, &lbl_801FDEE8);
                        }
                        if (n != 0 && n % 8 == 0) strcat(buf, str + 0xa10);
                        strcat(buf, (void *)fn_8001D3D4(i));
                        n++;
                    }
                }
                buf2[0] = 0;
                n = 0;
                for (i = 0; i < 32; i++) {
                    if ((orig >> i) & 1) {
                        if (n != 0) {
                            strcat(buf2, &lbl_801FDEE8);
                        }
                        if (n != 0 && n % 8 == 0) strcat(buf2, str + 0xa10);
                        strcat(buf2, (void *)fn_8001D3D4(i));
                        n++;
                    }
                }
                switch (op) {
                case 2:
                    fn_80008924((ent[0x420] & 1) ? str + 0xabc : str + 0xacc, buf2);
                    fn_80008924(str + 0xa1c, buf);
                    break;
                case 14:
                    fn_80008924((ent[0x420] & 1) ? str + 0xabc : str + 0xacc, buf2);
                    fn_80008924(str + 0xa2c, buf);
                    break;
                case 4:
                    fn_80008924((ent[0x420] & 1) ? str + 0xabc : str + 0xacc, buf2);
                    fn_80008924(str + 0xa3c, buf);
                    break;
                case 15:
                    fn_80008924((ent[0x420] & 1) ? str + 0xabc : str + 0xacc, buf2);
                    fn_80008924(str + 0xa4c, buf);
                    break;
                case 13:
                    fn_80008924((ent[0x420] & 1) ? str + 0xabc : str + 0xacc, buf2);
                    fn_80008924(str + 0xa5c, buf);
                    break;
                }
                fn_80008924(&lbl_801FDEF0, fn_8001D3D4(sel));
                for (i = 0; i < 32; i++) {
                    if (i != 0 && i % 8 == 0) fn_80008924(&lbl_801FDEF8);
                    if (i == sel) {
                        fn_800088F4(255, 255, 0, 255);
                        fn_80008924(&lbl_801FDEFC, fn_8001D3D4(i));
                    } else {
                        fn_800088F4(255, 255, 255, 255);
                        fn_80008924(&lbl_801FDEFC, fn_8001D3D4(i));
                    }
                }
                fn_80008924(&lbl_801FDEF8);
                fn_8000885C(0, 0, 1);
                fn_80008910(lbl_80200424, lbl_80200424);
                fn_800088F4(255, 255, 255, 255);
                fn_800072EC();
                fn_80007108();
                fn_80009DF8();
                if (!(in[10] & 0x200) || s->f520 != 0) {
                    if (s->f520 != 0) s->f520--;
                    n = 1;
                } else {
                    s->f520 = 10;
                    n = 0;
                }
            } while (n != 0);
        }
    }
}

extern s32 fn_800083E8(s32);
void fn_8002A8E4(void) {
    *(s32 *)(lbl_801A8D78 + 0x58) = 0x3E9;
    fn_800083E8(0x800);
}

void fn_8002A918(u8 *arg0) {
    s32 fn_800C5B7C(void *, void *, s32);
    *(void **)(lbl_801A8D78 + 0x860) = arg0;
    *(s32 *)(lbl_801A8D78 + 0x864) = fn_800C5B7C(*(void **)(arg0 + 0x10C), *(void **)(arg0 + 0x108), 5);
    *(s32 *)(lbl_801A8D78 + 0x54) = 0;
    *(s32 *)(lbl_801A8D78 + 0x58) = 0x10;
    fn_80008544(0x10, 0x800, 1);
}
