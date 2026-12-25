/* 0x80026218-0x8002A980. Original file name unknown; boundaries from constant pools. */
#include "common.h"

void fxSendBeastEnd();
typedef struct Ent80026 { u8 pad0[0x12C]; s32 f12C; u8 pad130[0xEC]; s32 f21C; u8 pad220[0x10]; s32 f230; } Ent80026;
typedef struct St80026 { s32 f0; s32 f4; s32 f8; s32 fC; s32 f10; s32 f14; s32 f18; s32 f1C; s32 w[16][16]; u8 b[16][16]; s32 f520; u8 *f524; } St80026;
extern u32 *scrGetOperand(void *, void *, s32 **, u32 *);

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

static inline s32 isSelected80026(St80026 *s, u8 *arg0) {
    u8 *p = *(u8 **)(*(u8 **)(arg0 + 0x10) + 0x38);
    if ((s->fC & 1) && p != 0 && s->f8 == *(s32 *)(p + 4)
        && ((s->fC & 0x20) || *(s32 *)(p + 0x230) == s->f10)) {
        return 1;
    }
    return 0;
}

static inline s32 isCurrent80026(St80026 *s, u8 *arg0) {
    u8 *p = *(u8 **)(*(u8 **)(arg0 + 0x10) + 0x38);
    if ((s->fC & 0x80) && p != 0 && s->f8 == *(s32 *)(p + 4)) {
        return 1;
    }
    return 0;
}

typedef struct EntryList80026 { s32 pad[6]; s32 n; s32 pad2; u32 a[1]; } EntryList80026;

static inline s32 searchEntry80026(St80026 *s, u32 *arg0) {
    extern s32 lbl_801FDE9C;
    s32 i;
    if (lbl_801FDE9C >= 0 && (s->fC & 2)) {
        s->fC |= 4;
        for (i = 0; i < s->f18; i++) {
            if ((u32)s->w[0][i] == (u32)arg0) {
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

s32 taskSendAll(s32 n);
typedef struct GSt { s32 pad0[4]; s32 f10; u8 pad14[0x40]; s32 f54; } GSt;
extern GSt lbl_801AAFF8;
extern u32 lbl_801A8C34[];
extern void strcpy(void *, u32 *);
extern s32 strlen(const char *);
extern s32 dbgPrintf(const char *, ...);
extern u8 lbl_801A8D78[];
u8 frameWait(void);
void frameDraw(void);
s32 taskSendAll(s32 arg0);
s32 taskSendList(s32 arg0, s32 arg1, s32 arg2);
void dbgSetPos(s32 arg0, s32 arg1, s32 arg2);
void dbgSetColor(u8 a, u8 b, u8 c, u8 d);
void dbgSetCharSize(f32 a, f32 b);
s32 dbgPrintf(const char *fmt, ...);
void padUpdate(void);
s32 chrGetAttackFlagName(s32 arg0);
typedef EntryList80026 Set80026;

/* debug parameter editor state (lbl_801AB6B0) */
typedef St80026 EditState;
static EditState editState;

static inline s32 stateIsSelected(EditState *s, u8 *arg0) {
    u8 *p = *(u8 **)(*(u8 **)(arg0 + 0x10) + 0x38);
    if ((s->fC & 1) && p != 0 && s->f8 == *(s32 *)(p + 4)
        && ((s->fC & 0x20) || *(s32 *)(p + 0x230) == s->f10)) {
        return 1;
    }
    return 0;
}

/* stateIsSelected for a player that is already loaded */
static inline s32 stateIsPlayerSelected(EditState *s, u8 *p) {
    if ((s->fC & 1) && p != 0 && s->f8 == *(s32 *)(p + 4)
        && ((s->fC & 0x20) || *(s32 *)(p + 0x230) == s->f10)) {
        return 1;
    }
    return 0;
}

static inline s32 stateFindEntry(EditState *s, u32 *arg0) {
    extern s32 lbl_801FDE9C;
    s32 i;
    if (lbl_801FDE9C >= 0 && (s->fC & 2)) {
        s->fC |= 4;
        for (i = 0; i < s->f18; i++) {
            if ((u32)editState.w[0][i] == (u32)arg0) {
                return i + 1;
            }
        }
        return -1;
    }
    return 0;
}

static inline u8 *editAddEntry(u32 *entry) {
    extern s32 editAddKey(u32);
    s32 i = editAddKey((u32)entry);
    return (u8 *)&editState + i;
}

/* flag byte of an entry: bit 0 is set once its value was edited */
static inline s32 isEditedFlag(s32 flags) {
    return flags & 1;
}

static inline u32 packHalves(s32 hi, s32 lo) {
    return (hi << 16) | (u16)lo;
}

/* command word: type in bits 8-15; second word: from/to frame */
typedef struct FrameCmd {
    u32 cmd;
    u32 range;
} FrameCmd;

static inline s8 getFrameCmdType(FrameCmd *entry) {
    return entry->cmd >> 8;
}

static inline s16 getFrameCmdFrom(FrameCmd *entry) {
    return entry->range >> 16;
}

static inline s16 getFrameCmdTo(FrameCmd *entry) {
    return entry->range;
}

static inline s32 editAddIndex(u32 *entry) {
    extern s32 editAddKey(u32);
    s32 i = editAddKey((u32)entry);
    return i;
}

static inline u8 *editEntryAt(s32 i) {
    return (u8 *)&editState + i;
}

/* the same frame in both halves */
static inline u32 packSingleFrame(s32 frame) {
    return (u16)frame | (frame << 16);
}

/* four signed halfwords, edited as s32 values */
static inline void unpackHalves4(s32 *v, u32 *entry) {
    v[0] = (s16)(entry[0] >> 16);
    v[1] = (s16)entry[0];
    v[2] = (s16)(entry[1] >> 16);
    v[3] = (s16)entry[1];
}

static inline void copyValues4(s32 *dst, s32 *src) {
    s32 i;
    for (i = 0; i < 4; i++) {
        dst[i] = src[i];
    }
}

static inline void copyFloats3(f32 *dst, f32 *src) {
    s32 i;
    for (i = 0; i < 3; i++) {
        dst[i] = src[i];
    }
}

/* copy src to both the edited values and dst */
static inline void copyFloats3Both(f32 *dst, f32 *v, f32 *src) {
    s32 i;
    for (i = 0; i < 3; i++) {
        dst[i] = v[i] = src[i];
    }
}

static inline void packHalves4(u32 *entry, s32 *v) {
    entry[0] = (v[0] << 16) | (u16)v[1];
    entry[1] = (v[2] << 16) | (u16)v[3];
}

/* two signed halfwords, edited as s32 values */
static inline void unpackHalves2(s32 *v, u32 *entry) {
    v[0] = (s16)(entry[0] >> 16);
    v[1] = (s16)entry[0];
}

static inline void copyValues2(s32 *dst, s32 *src) {
    s32 i;
    for (i = 0; i < 2; i++) {
        dst[i] = src[i];
    }
}

static inline void packHalves2(u32 *entry, s32 *v) {
    entry[0] = (v[0] << 16) | (u16)v[1];
}

extern St80026 lbl_801AB6B0;
void editWaitFrames(void);
s32 editAddKey(u32 arg0) {
    EditState *s = &editState;
    u32 v;
    s32 i, j, n;
    editWaitFrames();
    for (i = 0; i < editState.f18; i++) {
        if ((u32)editState.w[0][i] == arg0) return i;
    }
    s->f18++;
    s->w[0][i] = arg0;
    v = s->w[0][i];
    n = s->f18 - 1;
    for (i = 0; i < n; i++) {
        if ((u32)s->w[0][i] > v) {
            for (j = n; j > i; j--) {
                s->w[0][j] = s->w[0][j - 1];
            }
            s->w[0][i] = v;
            return i;
        }
    }
    return i;
}

void editCheckAction(void) {
    EditState *s = &editState;
    Ent80026 *p = ((Ent80026 **)((char *)&lbl_801AAFF8 + 0x668))[s->f8];
    if ((s->fC & 0x40) && p != NULL && s->f14 != p->f21C) {
        s->fC &= ~0x40;
    }
}

#pragma push
#pragma dont_inline on
void editBeginAction(void) {
    EditState *s = &editState;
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

void editWaitFrames(void) {
    extern St80026 lbl_801AB6B0;
    extern void frameWait();
    St80026 *s = &lbl_801AB6B0;
    while (s->f520 < 0) {
        s->f520++;
        frameDraw();
        frameWait();
        padUpdate();
    }
}

void editPrintText(s32 arg0) {
    extern St80026 lbl_801AB6B0;
    extern s32 lbl_801FDE98;
    St80026 *s = &lbl_801AB6B0;
    if ((s->fC & 0x30) && s->f524 != NULL) {
        s32 i;
        u8 c;
        s32 n;
        dbgSetCharSize(9.0f, 12.0f);
        n = (u32)strlen((char *)s->f524) >> 8;
        i = 0;
        while (i < n) {
            c = s->f524[i * 0x100 + 0x100];
            s->f524[i * 0x100 + 0x100] = 0;
            dbgPrintf((char *)&lbl_801FDE98, s->f524 + i * 0x100);
            i++;
            if (i != 0) {
                s->f524[i * 0x100] = c;
            }
        }
        dbgPrintf((char *)&lbl_801FDE98, s->f524 + i * 0x100);
        if (arg0 != 0) {
            *s->f524 = 0;
        }
        dbgSetCharSize(12.0f, 12.0f);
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

void editLeave(s32 arg0) {
    extern s32 lbl_801FDE9C;
    EditState *s = &editState;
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

/* 8.8 fixed point to hundredths, rounded */
static inline s32 roundToInt(f32 x) {
    if (x > 0.0f) {
        return (s32)(0.5f + x);
    }
    return (s32)(x - 0.5f);
}

#define fixedToPercent(v) roundToInt(100.0f * (f32)(s16)(v) / 256.0f)

static inline u8 *editEntryBase(u32 *entry) {
    extern s32 editAddKey(u32);
    return (u8 *)&editState + editAddKey((u32)entry);
}


static inline s32 getAtkTouchLcm(u32 *entry) {
    return fixedToPercent(entry[1]);
}

static inline u32 packAtkTouch(s32 a, s32 b) {
    return ((u16)a << 16) | (u16)((b << 8) / 100);
}

static inline void editAppendText(char *buf) {
    extern void strcat(u8 *, char *);
    extern void strcpy(u8 *, char *);
    EditState *s = &editState;
    if (s->f520 < 0) {
        s->f520 = 0;
        strcpy(s->f524, buf);
    } else {
        strcat(s->f524, buf);
    }
}

static inline s32 editFindEntry(u32 *entry) {
    extern s32 lbl_801FDE9C;
    EditState *s = &editState;
    s32 i;
    if (lbl_801FDE9C >= 0 && (s->fC & 2)) {
        s->fC |= 4;
        for (i = 0; i < s->f18; i++) {
            if ((u32)s->w[0][i] == (u32)entry) {
                return i + 1;
            }
        }
        return -1;
    }
    return 0;
}

/* an integer and four 8.8 fixed point halfwords, edited as hundredths */
static inline void unpackValues5(s32 *v, u32 *entry) {
    v[0] = (s16)(entry[1] >> 16);
    v[1] = fixedToPercent(entry[1]);
    v[2] = fixedToPercent(entry[2] >> 16);
    v[3] = fixedToPercent(entry[2]);
    v[4] = fixedToPercent(entry[3] >> 16);
}

static inline void copyValues5(s32 *dst, s32 *src) {
    s32 i;
    for (i = 0; i < 5; i++) {
        dst[i] = src[i];
    }
}

static inline void packValues5(u32 *entry, s32 *v) {
    entry[1] = ((u16)v[0] << 16) | (u16)((v[1] << 8) / 100);
    entry[2] = ((u16)((v[2] << 8) / 100) << 16) | (u16)((v[3] << 8) / 100);
    entry[3] = (u16)((v[4] << 8) / 100) << 16;
}


void editAtkTouch(u8 *arg0, s32 arg1, u32 *arg2) {
    extern int sprintf(char *, char *, ...);
    EditState *s;
    char buf[0x80];
    u8 *e;
    u32 orig;
    s32 sel;
    s32 a0;
    s32 b0;
    s32 a;
    s32 b;
    s32 r;

    s = &editState;
    if (stateIsSelected(s, arg0)) {
        a = (s16)(arg2[1] >> 16);
        b = getAtkTouchLcm(arg2);
        editBeginAction();
        if (editState.fC & 0x30) {
            sprintf(buf, "anm_atktouch(%d,LCM(%d))\n", a, b);
            editAppendText(buf);
            return;
        }
        r = editFindEntry(arg2);
        if (r != 0) {
            if (r > 0) {
                sprintf(buf, "\tanm_atktouch(%d,LCM(%d));", a, b);
            }
        } else {
            a0 = a;
            b0 = b;
            sel = 0;
            e = editEntryBase(arg2);
            orig = packAtkTouch(a, b);
            while (chk80029284(s, &lbl_801A8C34[10])) {
                dbgSetPos(0x10, 0x60, 0);
                dbgSetCharSize(9.0f, 12.0f);
                dbgSetColor(0xFF, 0xFF, 0xFF, 0xFF);
                if (lbl_801A8C34[9] & 0x100) {
                    if (lbl_801A8C34[8] & 3) {
                        if (lbl_801A8C34[8] & 1) {
                            if (sel) {
                                b--;
                            } else {
                                a--;
                            }
                        } else {
                            if (sel) {
                                b++;
                            } else {
                                a++;
                            }
                        }
                        arg2[1] = packAtkTouch(a, b);
                        e[0x420] |= 1;
                    }
                } else if (lbl_801A8C34[10] & 3) {
                    sel ^= 1;
                } else if (lbl_801A8C34[10] & 0x800) {
                    arg2[1] = orig;
                    a = a0;
                    b = b0;
                    e[0x420] &= ~1;
                }
                if (e[0x420] & 1) {
                    dbgPrintf(" *          (%d,LCM(%d))\n", a0, b0);
                } else {
                    dbgPrintf("            (%d,LCM(%d))\n", a0, b0);
                }
                dbgPrintf("anm_atktouch(");
                if (sel) {
                    dbgSetColor(0xFF, 0xFF, 0xFF, 0xFF);
                    dbgPrintf("%d,LCM(", a);
                    dbgSetColor(0xFF, 0xFF, 0, 0xFF);
                    dbgPrintf("%d", b);
                    dbgSetColor(0xFF, 0xFF, 0xFF, 0xFF);
                    dbgPrintf("))\n");
                } else {
                    dbgSetColor(0xFF, 0xFF, 0, 0xFF);
                    dbgPrintf("%d", a);
                    dbgSetColor(0xFF, 0xFF, 0xFF, 0xFF);
                    dbgPrintf(",LCM(%d))\n", b);
                }
                dbgSetPos(0, 0, 1);
                dbgSetCharSize(12.0f, 12.0f);
                dbgSetColor(0xFF, 0xFF, 0xFF, 0xFF);
                frameDraw();
                frameWait();
                padUpdate();
            }
        }
    }
}

void editAtkTouchOfs(u8 *arg0, void *arg1, u32 *arg2) {
    extern char lbl_8017D658[];
    extern char lbl_801FDEA8;
    extern char lbl_801FDEAC;
    extern char lbl_801FDEB0;
    extern char lbl_801FDEB8;
    extern f32 lbl_80200420;
    extern f32 lbl_80200424;
    extern int sprintf(char *, char *, ...);
    char *f;
    EditState *s;
    s32 orig[5];
    s32 v[5];
    char buf[0x80];
    s32 r;
    u8 *e;
    s32 *vp;
    s32 sel;
    s32 i;

    s = &editState;
    f = lbl_8017D658;
    if (stateIsSelected(s, arg0)) {
        unpackValues5(v, arg2);
        editBeginAction();
        if (editState.fC & 0x30) {
            sprintf(buf, f + 0x8C, v[0], v[1], v[2], v[3], v[4]);
            appendText80026(s, buf);
            return;
        }
        r = stateFindEntry(s, arg2);
        if (r != 0) {
            if (r > 0) {
                sprintf(buf, f + 0xC4, v[0], v[1], v[2], v[3], v[4]);
            }
        } else {
            vp = v;
            copyValues5(orig, v);
            sel = 0;
            e = editAddEntry(arg2);
            while (chk80029284(s, &lbl_801A8C34[10])) {
                dbgSetPos(0x10, 0x60, 0);
                dbgSetCharSize(lbl_80200420, lbl_80200424);
                dbgSetColor(0xFF, 0xFF, 0xFF, 0xFF);
                if (lbl_801A8C34[9] & 0x100) {
                    if (lbl_801A8C34[8] & 3) {
                        if (lbl_801A8C34[8] & 1) {
                            vp[sel]--;
                        } else {
                            vp[sel]++;
                        }
                        packValues5(arg2, v);
                        e[0x420] |= 1;
                    }
                } else if (lbl_801A8C34[10] & 1) {
                    sel--;
                    if (sel < 0) {
                        sel = 4;
                    }
                } else if (lbl_801A8C34[10] & 2) {
                    sel++;
                    if (sel >= 5) {
                        sel = 0;
                    }
                } else if (lbl_801A8C34[10] & 0x800) {
                    copyValues5(v, orig);
                    packValues5(arg2, v);
                    e[0x420] &= ~1;
                }
                if (e[0x420] & 1) {
                    dbgPrintf(f + 0xFC, orig[0], orig[1], orig[2], orig[3], orig[4]);
                } else {
                    dbgPrintf(f + 0x134, orig[0], orig[1], orig[2], orig[3], orig[4]);
                }
                dbgPrintf(f + 0x16C);
                for (i = 0; i < 5; i++) {
                    if (i == sel) {
                        dbgSetColor(0xFF, 0xFF, 0, 0xFF);
                    } else {
                        dbgSetColor(0xFF, 0xFF, 0xFF, 0xFF);
                    }
                    dbgPrintf(&lbl_801FDEA8, v[i]);
                    dbgSetColor(0xFF, 0xFF, 0xFF, 0xFF);
                    if (i == 4) {
                        dbgPrintf(&lbl_801FDEAC);
                    } else if (i != 0) {
                        dbgPrintf(&lbl_801FDEB0);
                    } else {
                        dbgPrintf(&lbl_801FDEB8);
                    }
                }
                dbgSetPos(0, 0, 1);
                dbgSetCharSize(lbl_80200424, lbl_80200424);
                dbgSetColor(0xFF, 0xFF, 0xFF, 0xFF);
                frameDraw();
                frameWait();
                padUpdate();
            }
        }
    }
}

void editAtkTime(u8 *arg0, void *arg1, u32 *arg2) {
    extern char lbl_8017D658[];
    extern char lbl_801FDEA8;
    extern char lbl_801FDEC0;
    extern char lbl_801FDEC4;
    extern char lbl_801FDEC8;
    extern f32 lbl_80200420;
    extern f32 lbl_80200424;
    extern int sprintf(char *, char *, ...);
    char *f;
    EditState *s;
    char buf[0x80];
    s32 kind;
    u8 *e;
    u32 orig;
    u32 *in10;
    s32 sel;
    s32 a;
    s32 b;
    s32 a0;
    s32 b0;
    s32 r;

    s = &editState;
    f = lbl_8017D658;
    if (stateIsSelected(s, arg0)) {
        kind = (s8)(arg2[0] >> 8);
        a = (s16)(arg2[1] >> 16) + 1;
        b = (s16)arg2[1] + 1;
        editBeginAction();
        if (editState.fC & 0x30) {
            switch (kind) {
            case 0:
                sprintf(buf, f + 0x180, a, b);
                break;
            case 1:
                sprintf(buf, f + 0x194, a, b);
                break;
            }
            appendText80026(s, buf);
            return;
        }
        r = stateFindEntry(s, arg2);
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
            a0 = a;
            b0 = b;
            sel = 0;
            e = editAddEntry(arg2);
            orig = packHalves(a - 1, b - 1);
            in10 = &lbl_801A8C34[10];
            while (chk80029284(s, in10)) {
                dbgSetPos(0x10, 0x60, 0);
                dbgSetCharSize(lbl_80200420, lbl_80200424);
                dbgSetColor(0xFF, 0xFF, 0xFF, 0xFF);
                if (lbl_801A8C34[9] & 0x100) {
                    if (lbl_801A8C34[8] & 3) {
                        if (lbl_801A8C34[8] & 1) {
                            if (sel) {
                                b--;
                            } else {
                                a--;
                            }
                        } else {
                            if (sel) {
                                b++;
                            } else {
                                a++;
                            }
                        }
                        arg2[1] = packHalves(a - 1, b - 1);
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
                    dbgPrintf(f + 0x1E0, a0, b0);
                } else {
                    dbgPrintf(f + 0x1F8, a0, b0);
                }
                switch (kind) {
                case 0:
                    dbgPrintf(f + 0x210);
                    break;
                case 1:
                    dbgPrintf(f + 0x224);
                    break;
                }
                if (sel) {
                    dbgSetColor(0xFF, 0xFF, 0xFF, 0xFF);
                    dbgPrintf(&lbl_801FDEC0, a);
                    dbgSetColor(0xFF, 0xFF, 0, 0xFF);
                    dbgPrintf(&lbl_801FDEA8, b);
                    dbgSetColor(0xFF, 0xFF, 0xFF, 0xFF);
                    dbgPrintf(&lbl_801FDEC4);
                } else {
                    dbgSetColor(0xFF, 0xFF, 0, 0xFF);
                    dbgPrintf(&lbl_801FDEA8, a);
                    dbgSetColor(0xFF, 0xFF, 0xFF, 0xFF);
                    dbgPrintf(&lbl_801FDEC8, b);
                }
                dbgSetPos(0, 0, 1);
                dbgSetCharSize(lbl_80200424, lbl_80200424);
                dbgSetColor(0xFF, 0xFF, 0xFF, 0xFF);
                frameDraw();
                frameWait();
                padUpdate();
            }
        }
    }
}

void editAtkPow(u8 *arg0, void *arg1, FrameCmd *cmd) {
    extern char lbl_8017D658[];
    extern char lbl_801FDEA8;
    extern char lbl_801FDEC0;
    extern char lbl_801FDEC4;
    extern char lbl_801FDEC8;
    extern f32 lbl_80200420;
    extern f32 lbl_80200424;
    extern int sprintf(char *, char *, ...);
    char *f;
    EditState *s;
    char buf[0x80];
    s32 kind;
    u32 orig;
    u8 *e;
    u32 *in10;
    s32 sel;
    s32 a;
    s32 b;
    s32 a0;
    s32 b0;
    s32 r;

    s = &editState;
    f = lbl_8017D658;
    if (stateIsSelected(s, arg0)) {
        kind = getFrameCmdType(cmd);
        a = getFrameCmdFrom(cmd);
        b = getFrameCmdTo(cmd);
        editBeginAction();
        if (editState.fC & 0x30) {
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
            editAppendText(buf);
            return;
        }
        r = editFindEntry((u32 *)cmd);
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
            sel = 0;
            r = editAddIndex((u32 *)cmd);
            orig = packHalves(a, b);
            e = editEntryAt(r);
            in10 = &lbl_801A8C34[10];
            while (chk80029284(s, in10)) {
                dbgSetPos(0x10, 0x60, 0);
                dbgSetCharSize(lbl_80200420, lbl_80200424);
                dbgSetColor(0xFF, 0xFF, 0xFF, 0xFF);
                if (*in10 & 0x800) {
                    cmd->range = orig;
                    a = a0;
                    b = b0;
                    e[0x420] &= ~1;
                } else if (kind == 0 && a0 != b0 && !(lbl_801A8C34[9] & 0x100)) {
                    if (*in10 & 3) {
                        sel ^= 1;
                    }
                } else if (lbl_801A8C34[8] & 3) {
                    if (lbl_801A8C34[8] & 1) {
                        if (sel) {
                            b--;
                        } else {
                            a--;
                        }
                    } else {
                        if (sel) {
                            b++;
                        } else {
                            a++;
                        }
                    }
                    if (a0 == b0) {
                        cmd->range = packSingleFrame(a);
                    } else {
                        cmd->range = packHalves(a, b);
                    }
                    e[0x420] |= 1;
                }
                switch (kind) {
                case 0:
                    if (a0 == b0) {
                        if (e[0x420] & 1) {
                            dbgPrintf(f + 0x304, a);
                        } else {
                            dbgPrintf(f + 0x314, a);
                        }
                        dbgPrintf(f + 0x324);
                        dbgSetColor(0xFF, 0xFF, 0, 0xFF);
                        dbgPrintf(&lbl_801FDEA8, a);
                        dbgSetColor(0xFF, 0xFF, 0xFF, 0xFF);
                        dbgPrintf(&lbl_801FDEC4);
                    } else {
                        if (e[0x420] & 1) {
                            dbgPrintf(f + 0x330, a, b);
                        } else {
                            dbgPrintf(f + 0x344, a, b);
                        }
                        dbgPrintf(f + 0x358);
                        if (sel) {
                            dbgSetColor(0xFF, 0xFF, 0xFF, 0xFF);
                            dbgPrintf(&lbl_801FDEC0, a);
                            dbgSetColor(0xFF, 0xFF, 0, 0xFF);
                            dbgPrintf(&lbl_801FDEA8, b);
                            dbgSetColor(0xFF, 0xFF, 0xFF, 0xFF);
                            dbgPrintf(&lbl_801FDEC4);
                        } else {
                            dbgSetColor(0xFF, 0xFF, 0, 0xFF);
                            dbgPrintf(&lbl_801FDEA8, a);
                            dbgSetColor(0xFF, 0xFF, 0xFF, 0xFF);
                            dbgPrintf(&lbl_801FDEC8, b);
                        }
                    }
                    break;
                case 1:
                    if (e[0x420] & 1) {
                        dbgPrintf(f + 0x368, a);
                    } else {
                        dbgPrintf(f + 0x37C, a);
                    }
                    dbgPrintf(f + 0x390);
                    dbgSetColor(0xFF, 0xFF, 0, 0xFF);
                    dbgPrintf(&lbl_801FDEA8, a);
                    dbgSetColor(0xFF, 0xFF, 0xFF, 0xFF);
                    dbgPrintf(&lbl_801FDEC4);
                    break;
                case 2:
                    if (e[0x420] & 1) {
                        dbgPrintf(f + 0x3A0, a);
                    } else {
                        dbgPrintf(f + 0x3B4, a);
                    }
                    dbgPrintf(f + 0x3C8);
                    dbgSetColor(0xFF, 0xFF, 0, 0xFF);
                    dbgPrintf(&lbl_801FDEA8, a);
                    dbgSetColor(0xFF, 0xFF, 0xFF, 0xFF);
                    dbgPrintf(&lbl_801FDEC4);
                    break;
                case 3:
                    if (e[0x420] & 1) {
                        dbgPrintf(f + 0x3D8, a);
                    } else {
                        dbgPrintf(f + 0x3EC, a);
                    }
                    dbgPrintf(f + 0x400);
                    dbgSetColor(0xFF, 0xFF, 0, 0xFF);
                    dbgPrintf(&lbl_801FDEA8, a);
                    dbgSetColor(0xFF, 0xFF, 0xFF, 0xFF);
                    dbgPrintf(&lbl_801FDEC4);
                    break;
                }
                dbgSetPos(0, 0, 1);
                dbgSetCharSize(lbl_80200424, lbl_80200424);
                dbgSetColor(0xFF, 0xFF, 0xFF, 0xFF);
                frameDraw();
                frameWait();
                padUpdate();
            }
        }
    }
}

void editSetCamRot(u8 *arg0, void *arg1, f32 *arg2) {
    extern char lbl_8017D658[];
    extern char lbl_801FDEC4;
    extern char lbl_801FDED0;
    extern char lbl_801FDED4;
    extern f32 lbl_80200420;
    extern f32 lbl_80200424;
    extern int sprintf(char *, char *, ...);
    char *f;
    EditState *s;
    s32 *tmp;
    s32 gap;
    f32 orig[3];
    f32 v[3];
    char buf[0x80];
    s32 r;
    u8 *e;
    f32 *vp;
    u32 *in10;
    s32 sel;
    s32 i;

    s = &editState;
    f = lbl_8017D658;
    if (isCurrent80026(s, arg0)) {
        arg2 = (f32 *)scrGetOperand(arg0, arg1, &tmp, (u32 *)arg2);
        editBeginAction();
        if (editState.fC & 0x30) {
            sprintf(buf, f + 0x410, arg2[0], arg2[1], arg2[2]);
            appendText80026(s, buf);
            return;
        }
        r = stateFindEntry(s, (u32 *)arg2);
        if (r != 0) {
            if (r > 0) {
                sprintf(buf, f + 0x434, arg2[0], arg2[1], arg2[2]);
            }
        } else {
            vp = v;
            copyFloats3Both(orig, v, arg2);
            sel = 0;
            e = editEntryBase((u32 *)arg2);
            in10 = &lbl_801A8C34[10];
            while (chk80029284(s, in10)) {
                dbgSetPos(0x10, 0x60, 0);
                dbgSetCharSize(lbl_80200420, lbl_80200424);
                dbgSetColor(0xFF, 0xFF, 0xFF, 0xFF);
                if (lbl_801A8C34[9] & 0x100) {
                    if (lbl_801A8C34[8] & 3) {
                        if (lbl_801A8C34[8] & 1) {
                            vp[sel] -= 1.0f;
                        } else {
                            vp[sel] += 1.0f;
                        }
                        copyFloats3(arg2, v);
                        e[0x420] |= 1;
                    }
                } else if (*in10 & 1) {
                    sel--;
                    if (sel < 0) {
                        sel = 2;
                    }
                } else if (*in10 & 2) {
                    sel++;
                    if (sel > 2) {
                        sel = 0;
                    }
                } else if (*in10 & 0x800) {
                    copyFloats3Both(arg2, v, orig);
                    e[0x420] &= ~1;
                }
                if (e[0x420] & 1) {
                    dbgPrintf(f + 0x458);
                } else {
                    dbgPrintf(f + 0x470);
                }
                for (i = 0; i < 3; i++) {
                    dbgPrintf(&lbl_801FDED0, orig[i]);
                    if (i != 2) {
                        dbgPrintf(&lbl_801FDED4);
                    }
                }
                dbgPrintf(&lbl_801FDEC4);
                dbgPrintf(f + 0x488);
                for (i = 0; i < 3; i++) {
                    if (i == sel) {
                        dbgSetColor(0xFF, 0xFF, 0, 0xFF);
                    } else {
                        dbgSetColor(0xFF, 0xFF, 0xFF, 0xFF);
                    }
                    dbgPrintf(&lbl_801FDED0, v[i]);
                    dbgSetColor(0xFF, 0xFF, 0xFF, 0xFF);
                    if (i != 2) {
                        dbgPrintf(&lbl_801FDED4);
                    }
                }
                dbgPrintf(&lbl_801FDEC4);
                dbgSetPos(0, 0, 1);
                dbgSetCharSize(lbl_80200424, lbl_80200424);
                dbgSetColor(0xFF, 0xFF, 0xFF, 0xFF);
                frameDraw();
                frameWait();
                padUpdate();
            }
        }
    }
}

void editSetTarRot(u8 *arg0, void *arg1, f32 *arg2) {
    extern char lbl_8017D658[];
    extern char lbl_801FDEC4;
    extern char lbl_801FDED0;
    extern char lbl_801FDED4;
    extern f32 lbl_80200420;
    extern f32 lbl_80200424;
    extern int sprintf(char *, char *, ...);
    char *f;
    EditState *s;
    s32 *tmp;
    s32 gap;
    f32 orig[3];
    f32 v[3];
    char buf[0x80];
    s32 r;
    u8 *e;
    f32 *vp;
    u32 *in10;
    s32 sel;
    s32 i;

    s = &editState;
    f = lbl_8017D658;
    if (isCurrent80026(s, arg0)) {
        arg2 = (f32 *)scrGetOperand(arg0, arg1, &tmp, (u32 *)arg2);
        editBeginAction();
        if (editState.fC & 0x30) {
            sprintf(buf, f + 0x4A0, arg2[0], arg2[1], arg2[2]);
            appendText80026(s, buf);
            return;
        }
        r = stateFindEntry(s, (u32 *)arg2);
        if (r != 0) {
            if (r > 0) {
                sprintf(buf, f + 0x4C4, arg2[0], arg2[1], arg2[2]);
            }
        } else {
            vp = v;
            copyFloats3Both(orig, v, arg2);
            sel = 0;
            e = editEntryBase((u32 *)arg2);
            in10 = &lbl_801A8C34[10];
            while (chk80029284(s, in10)) {
                dbgSetPos(0x10, 0x60, 0);
                dbgSetCharSize(lbl_80200420, lbl_80200424);
                dbgSetColor(0xFF, 0xFF, 0xFF, 0xFF);
                if (lbl_801A8C34[9] & 0x100) {
                    if (lbl_801A8C34[8] & 3) {
                        if (lbl_801A8C34[8] & 1) {
                            vp[sel] -= 1.0f;
                        } else {
                            vp[sel] += 1.0f;
                        }
                        copyFloats3(arg2, v);
                        e[0x420] |= 1;
                    }
                } else if (*in10 & 1) {
                    sel--;
                    if (sel < 0) {
                        sel = 2;
                    }
                } else if (*in10 & 2) {
                    sel++;
                    if (sel > 2) {
                        sel = 0;
                    }
                } else if (*in10 & 0x800) {
                    copyFloats3Both(arg2, v, orig);
                    e[0x420] &= ~1;
                }
                if (e[0x420] & 1) {
                    dbgPrintf(f + 0x458);
                } else {
                    dbgPrintf(f + 0x470);
                }
                for (i = 0; i < 3; i++) {
                    dbgPrintf(&lbl_801FDED0, orig[i]);
                    if (i != 2) {
                        dbgPrintf(&lbl_801FDED4);
                    }
                }
                dbgPrintf(&lbl_801FDEC4);
                dbgPrintf(f + 0x4E8);
                for (i = 0; i < 3; i++) {
                    if (i == sel) {
                        dbgSetColor(0xFF, 0xFF, 0, 0xFF);
                    } else {
                        dbgSetColor(0xFF, 0xFF, 0xFF, 0xFF);
                    }
                    dbgPrintf(&lbl_801FDED0, v[i]);
                    dbgSetColor(0xFF, 0xFF, 0xFF, 0xFF);
                    if (i != 2) {
                        dbgPrintf(&lbl_801FDED4);
                    }
                }
                dbgPrintf(&lbl_801FDEC4);
                dbgSetPos(0, 0, 1);
                dbgSetCharSize(lbl_80200424, lbl_80200424);
                dbgSetColor(0xFF, 0xFF, 0xFF, 0xFF);
                frameDraw();
                frameWait();
                padUpdate();
            }
        }
    }
}

void editMoveCam(u8 *arg0, void *arg1, u32 *arg2) {
    extern char lbl_8017D658[];
    extern char lbl_801FDEA8;
    extern char lbl_801FDEC4;
    extern char lbl_801FDED4;
    extern f32 lbl_80200420;
    extern f32 lbl_80200424;
    extern int sprintf(char *, char *, ...);
    char *f;
    EditState *s;
    s32 *tmp;
    s32 gap;
    s32 orig[4];
    s32 v[4];
    char buf[0x80];
    s32 r;
    u8 *e;
    u32 *in10;
    s32 *vp;
    s32 sel;
    s32 i;

    s = &editState;
    f = lbl_8017D658;
    if (isCurrent80026(s, arg0)) {
        arg2 = scrGetOperand(arg0, arg1, &tmp, arg2);
        unpackHalves4(v, arg2);
        editBeginAction();
        if (editState.fC & 0x30) {
            sprintf(buf, f + 0x500, v[0], v[1], v[2], v[3]);
            appendText80026(s, buf);
            return;
        }
        r = stateFindEntry(s, arg2);
        if (r != 0) {
            if (r > 0) {
                sprintf(buf, f + 0x524, v[0], v[1], v[2], v[3]);
            }
        } else {
            vp = v;
            copyValues4(orig, v);
            sel = 0;
            e = editAddEntry(arg2);
            in10 = &lbl_801A8C34[10];
            while (chk80029284(s, in10)) {
                dbgSetPos(0x10, 0x60, 0);
                dbgSetCharSize(lbl_80200420, lbl_80200424);
                dbgSetColor(0xFF, 0xFF, 0xFF, 0xFF);
                if (lbl_801A8C34[9] & 0x100) {
                    if (lbl_801A8C34[8] & 3) {
                        if (lbl_801A8C34[8] & 1) {
                            vp[sel]--;
                        } else {
                            vp[sel]++;
                        }
                        packHalves4(arg2, v);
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
                    copyValues4(v, orig);
                    packHalves4(arg2, v);
                    e[0x420] &= ~1;
                }
                if (e[0x420] & 1) {
                    dbgPrintf(f + 0x548);
                } else {
                    dbgPrintf(f + 0x560);
                }
                for (i = 0; i < 4; i++) {
                    dbgPrintf(&lbl_801FDEA8, orig[i]);
                    if (i != 3) {
                        dbgPrintf(&lbl_801FDED4);
                    }
                }
                dbgPrintf(&lbl_801FDEC4);
                dbgPrintf(f + 0x578);
                for (i = 0; i < 4; i++) {
                    if (i == sel) {
                        dbgSetColor(0xFF, 0xFF, 0, 0xFF);
                    } else {
                        dbgSetColor(0xFF, 0xFF, 0xFF, 0xFF);
                    }
                    dbgPrintf(&lbl_801FDEA8, v[i]);
                    dbgSetColor(0xFF, 0xFF, 0xFF, 0xFF);
                    if (i != 3) {
                        dbgPrintf(&lbl_801FDED4);
                    }
                }
                dbgPrintf(&lbl_801FDEC4);
                dbgSetPos(0, 0, 1);
                dbgSetCharSize(lbl_80200424, lbl_80200424);
                dbgSetColor(0xFF, 0xFF, 0xFF, 0xFF);
                frameDraw();
                frameWait();
                padUpdate();
            }
        }
    }
}

void editMoveTar(u8 *arg0, void *arg1, u32 *arg2) {
    extern char lbl_8017D658[];
    extern char lbl_801FDEA8;
    extern char lbl_801FDEC4;
    extern char lbl_801FDED4;
    extern f32 lbl_80200420;
    extern f32 lbl_80200424;
    extern int sprintf(char *, char *, ...);
    char *f;
    EditState *s;
    s32 *tmp;
    s32 gap;
    s32 orig[4];
    s32 v[4];
    char buf[0x80];
    s32 r;
    u8 *e;
    u32 *in10;
    s32 *vp;
    s32 sel;
    s32 i;

    s = &editState;
    f = lbl_8017D658;
    if (isCurrent80026(s, arg0)) {
        arg2 = scrGetOperand(arg0, arg1, &tmp, arg2);
        unpackHalves4(v, arg2);
        editBeginAction();
        if (editState.fC & 0x30) {
            sprintf(buf, f + 0x590, v[0], v[1], v[2], v[3]);
            appendText80026(s, buf);
            return;
        }
        r = stateFindEntry(s, arg2);
        if (r != 0) {
            if (r > 0) {
                sprintf(buf, f + 0x5B4, v[0], v[1], v[2], v[3]);
            }
        } else {
            vp = v;
            copyValues4(orig, v);
            sel = 0;
            e = editAddEntry(arg2);
            in10 = &lbl_801A8C34[10];
            while (chk80029284(s, in10)) {
                dbgSetPos(0x10, 0x60, 0);
                dbgSetCharSize(lbl_80200420, lbl_80200424);
                dbgSetColor(0xFF, 0xFF, 0xFF, 0xFF);
                if (lbl_801A8C34[9] & 0x100) {
                    if (lbl_801A8C34[8] & 3) {
                        if (lbl_801A8C34[8] & 1) {
                            vp[sel]--;
                        } else {
                            vp[sel]++;
                        }
                        packHalves4(arg2, v);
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
                    copyValues4(v, orig);
                    packHalves4(arg2, v);
                    e[0x420] &= ~1;
                }
                if (e[0x420] & 1) {
                    dbgPrintf(f + 0x548);
                } else {
                    dbgPrintf(f + 0x560);
                }
                for (i = 0; i < 4; i++) {
                    dbgPrintf(&lbl_801FDEA8, orig[i]);
                    if (i != 3) {
                        dbgPrintf(&lbl_801FDED4);
                    }
                }
                dbgPrintf(&lbl_801FDEC4);
                dbgPrintf(f + 0x5D8);
                for (i = 0; i < 4; i++) {
                    if (i == sel) {
                        dbgSetColor(0xFF, 0xFF, 0, 0xFF);
                    } else {
                        dbgSetColor(0xFF, 0xFF, 0xFF, 0xFF);
                    }
                    dbgPrintf(&lbl_801FDEA8, v[i]);
                    dbgSetColor(0xFF, 0xFF, 0xFF, 0xFF);
                    if (i != 3) {
                        dbgPrintf(&lbl_801FDED4);
                    }
                }
                dbgPrintf(&lbl_801FDEC4);
                dbgSetPos(0, 0, 1);
                dbgSetCharSize(lbl_80200424, lbl_80200424);
                dbgSetColor(0xFF, 0xFF, 0xFF, 0xFF);
                frameDraw();
                frameWait();
                padUpdate();
            }
        }
    }
}

void editReversal(u8 *arg0, void *arg1, u32 *arg2) {
    extern char lbl_8017D658[];
    extern char lbl_801FDEA8;
    extern char lbl_801FDEC4;
    extern char lbl_801FDED4;
    extern f32 lbl_80200420;
    extern f32 lbl_80200424;
    extern int sprintf(char *, char *, ...);
    char *f;
    EditState *s;
    s32 *tmp;
    s32 gap;
    s32 orig[2];
    s32 v[2];
    char buf[0x80];
    s32 r;
    u8 *e;
    u32 *in10;
    s32 *vp;
    s32 sel;
    s32 i;

    s = &editState;
    f = lbl_8017D658;
    if (stateIsSelected(s, arg0)) {
        arg2 = scrGetOperand(arg0, arg1, &tmp, arg2);
        unpackHalves2(v, arg2);
        editBeginAction();
        if (editState.fC & 0x30) {
            sprintf(buf, f + 0x5F0, v[0], v[1]);
            appendText80026(s, buf);
            return;
        }
        r = stateFindEntry(s, arg2);
        if (r != 0) {
            if (r > 0) {
                sprintf(buf, f + 0x60C, v[0], v[1]);
            }
        } else {
            vp = v;
            copyValues2(orig, v);
            sel = 0;
            e = editAddEntry(arg2);
            in10 = &lbl_801A8C34[10];
            while (chk80029284(s, in10)) {
                dbgSetPos(0x10, 0x60, 0);
                dbgSetCharSize(lbl_80200420, lbl_80200424);
                dbgSetColor(0xFF, 0xFF, 0xFF, 0xFF);
                if (lbl_801A8C34[9] & 0x100) {
                    if (lbl_801A8C34[8] & 3) {
                        if (lbl_801A8C34[8] & 1) {
                            vp[sel]--;
                        } else {
                            vp[sel]++;
                        }
                        packHalves2(arg2, v);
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
                    copyValues2(v, orig);
                    packHalves2(arg2, v);
                    e[0x420] &= ~1;
                }
                if (e[0x420] & 1) {
                    dbgPrintf(f + 0x62C);
                } else {
                    dbgPrintf(f + 0x644);
                }
                for (i = 0; i < 2; i++) {
                    dbgPrintf(&lbl_801FDEA8, orig[i]);
                    if (i != 1) {
                        dbgPrintf(&lbl_801FDED4);
                    }
                }
                dbgPrintf(&lbl_801FDEC4);
                dbgPrintf(f + 0x65C);
                for (i = 0; i < 2; i++) {
                    if (i == sel) {
                        dbgSetColor(0xFF, 0xFF, 0, 0xFF);
                    } else {
                        dbgSetColor(0xFF, 0xFF, 0xFF, 0xFF);
                    }
                    dbgPrintf(&lbl_801FDEA8, v[i]);
                    dbgSetColor(0xFF, 0xFF, 0xFF, 0xFF);
                    if (i != 1) {
                        dbgPrintf(&lbl_801FDED4);
                    }
                }
                dbgPrintf(&lbl_801FDEC4);
                dbgSetPos(0, 0, 1);
                dbgSetCharSize(lbl_80200424, lbl_80200424);
                dbgSetColor(0xFF, 0xFF, 0xFF, 0xFF);
                frameDraw();
                frameWait();
                padUpdate();
            }
        }
    }
}

void editBra(u8 *arg0, void *arg1, u32 *arg2) {
    extern char lbl_8017D658[];
    extern char lbl_801FDED8;
    extern char lbl_801FDEE0;
    extern int sprintf(char *, char *, ...);
    extern void strcpy(char *, char *);
    u8 *p = *(u8 **)(*(u8 **)(arg0 + 0x10) + 0x38);
    char *f;
    EditState *s;
    char buf[0x80];
    char nameA[16];
    char nameB[16];
    s32 t;
    s32 b, a;
    s32 r;

    s = &editState;
    f = lbl_8017D658;
    if (stateIsPlayerSelected(s, p)) {
        t = (s8)(arg2[0] >> 8);
        if (*(u32 *)(p + 0x20) & 0xF) {
            a = 1;
            strcpy(nameA, &lbl_801FDED8);
        } else {
            a = 0;
            strcpy(nameA, &lbl_801FDEE0);
        }
        if (*(u32 *)(*(u8 **)(p + 0x38) + 0x20) & 0xF) {
            b = 1;
            strcpy(nameB, &lbl_801FDED8);
        } else {
            b = 0;
            strcpy(nameB, &lbl_801FDEE0);
        }
        editBeginAction();
        if (editState.fC & 0x30) {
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
            return;
        }
        r = stateFindEntry(s, arg2);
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
            editAddIndex(arg2);
        }
    }
}

void editSe(u8 *arg0, void *arg1, u32 *arg2) {
    extern char lbl_8017D658[];
    extern int sprintf(char *, char *, ...);
    char *f;
    EditState *s;
    char buf[0x80];
    s32 x, y;
    s32 t;
    s32 r;

    s = &editState;
    f = lbl_8017D658;
    if (stateIsSelected(s, arg0)) {
        t = (s8)(arg2[0] >> 8);
        x = (s16)(arg2[1] >> 16);
        y = (s16)arg2[1];
        editBeginAction();
        if (editState.fC & 0x30) {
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
            appendText80026(s, buf);
            return;
        }
        r = stateFindEntry(s, arg2);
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
            editAddIndex(arg2);
        }
    }
}

void editZan(u8 *arg0, void *arg1, u32 *arg2) {
    extern char lbl_8017E038[];
    extern char lbl_8017E050[];
    extern int sprintf(char *, char *, ...);
    EditState *s;
    char buf[0x88];
    s32 a, b, c, d;
    s32 r;

    s = &editState;
    if (stateIsSelected(s, arg0)) {
        a = (s16)(arg2[1] >> 16);
        b = (s16)arg2[1];
        c = (s16)(arg2[2] >> 16);
        d = (s16)arg2[2];
        editBeginAction();
        if (editState.fC & 0x30) {
            sprintf(buf, lbl_8017E038, a, b, c, d);
            appendText80026(s, buf);
            return;
        }
        r = stateFindEntry(s, arg2);
        if (r != 0) {
            if (r > 0) {
                sprintf(buf, lbl_8017E050, a, b, c, d);
            }
        } else {
            editAddIndex(arg2);
        }
    }
}

void editAttackFlags(u8 *arg0, void *arg1, u32 *arg2) {
    u32 *scrGetTwoOperands(void *, void *, s32 **, s32 **, u32 *);
    void editAttackFlagsPrint(s32 *, u32, u32, u32 *);
    s32 *dst;
    s32 *src;
    Ent80026 *p = *(Ent80026 **)(*(u8 **)(arg0 + 0x10) + 0x38);
    EditState *s = &editState;
    s32 op;

    if (stateIsPlayerSelected(s, (u8 *)p)) {
        scrGetTwoOperands(arg0, arg1, &dst, &src, arg2);
        op = (u8)(*arg2 >> 16);
        if (dst == &p->f12C) {
            editAttackFlagsPrint(src, *src, op, arg2);
        }
    }
}

void editAttackFlagsPrint(s32 *arg0, u32 mask, u32 op, u32 *arg3) {
    extern char lbl_8017D658[];
    extern char lbl_801FDEE8;
    extern char lbl_801FDEEC;
    extern char lbl_801FDEF0;
    extern char lbl_801FDEF8;
    extern char lbl_801FDEFC;
    extern f32 lbl_80200420;
    extern f32 lbl_80200424;
    extern void strcat(u8 *, char *);
    extern int sprintf(char *, char *, ...);
    extern void padAdjustWrapH(s32 *, s32, s32);
    char *f;
    EditState *s;
    s32 sel;
    char buf[512];
    char origBuf[512];
    char out[512];
    s32 idx;
    s32 orig;
    s32 r;
    s32 i;

    s = &editState;
    f = lbl_8017D658;
    editBeginAction();
    if (editState.fC & 0x30) {
        s32 n;
        buf[0] = 0;
        for (i = 0, n = 0; i < 32; i++) {
            if ((mask >> i) & 1) {
                if (n != 0) {
                    strcat((u8 *)buf, &lbl_801FDEE8);
                }
                if (n != 0 && n % 8 == 0) {
                    strcat((u8 *)buf, f + 0xA10);
                }
                strcat((u8 *)buf, (char *)chrGetAttackFlagName(i));
                n++;
            }
        }
        switch (op) {
        case 2:
            sprintf(out, f + 0xA1C, buf);
            break;
        case 14:
            sprintf(out, f + 0xA2C, buf);
            break;
        case 4:
            sprintf(out, f + 0xA3C, buf);
            break;
        case 15:
            sprintf(out, f + 0xA4C, buf);
            break;
        case 13:
            sprintf(out, f + 0xA5C, buf);
            break;
        }
        editAppendText(out);
        return;
    }
    r = editFindEntry(arg3);
    if (r != 0) {
        s32 n;
        buf[0] = 0;
        for (i = 0, n = 0; i < 32; i++) {
            if ((mask >> i) & 1) {
                if (n != 0) {
                    strcat((u8 *)buf, &lbl_801FDEE8);
                }
                strcat((u8 *)buf, &lbl_801FDEEC);
                strcat((u8 *)buf, (char *)chrGetAttackFlagName(i));
                n++;
            }
        }
        if (r > 0) {
            switch (op) {
            case 2:
                sprintf(out, f + 0xA6C, buf);
                break;
            case 14:
                sprintf(out, f + 0xA7C, buf);
                break;
            case 4:
                sprintf(out, f + 0xA8C, buf);
                break;
            case 15:
                sprintf(out, f + 0xA9C, buf);
                break;
            case 13:
                sprintf(out, f + 0xAAC, buf);
                break;
            }
        }
    } else {
        sel = 0;
        orig = mask;
        idx = editAddIndex(arg3);
        while (chk80029284(s, &lbl_801A8C34[10])) {
            dbgSetPos(0x10, 0x60, 0);
            dbgSetCharSize(lbl_80200420, lbl_80200424);
            dbgSetColor(0xFF, 0xFF, 0xFF, 0xFF);
            if (lbl_801A8C34[8] & 8) {
                sel -= 8;
                if (sel < 0) {
                    sel += 32;
                }
            } else if (lbl_801A8C34[8] & 4) {
                sel += 8;
                if (sel >= 32) {
                    sel -= 32;
                }
            } else {
                padAdjustWrapH(&sel, 1, 32);
            }
            if (lbl_801A8C34[10] & 0x100) {
                mask ^= 1 << sel;
                *arg0 = mask;
                editState.b[0][idx] |= 1;
            } else if (lbl_801A8C34[10] & 0x800) {
                *arg0 = orig;
                mask = orig;
                editState.b[0][idx] &= ~1;
            }
            {
                s32 n;
                buf[0] = 0;
                for (i = 0, n = 0; i < 32; i++) {
                    if ((mask >> i) & 1) {
                        if (n != 0) {
                            strcat((u8 *)buf, &lbl_801FDEE8);
                        }
                        if (n != 0 && n % 8 == 0) {
                            strcat((u8 *)buf, f + 0xA10);
                        }
                        strcat((u8 *)buf, (char *)chrGetAttackFlagName(i));
                        n++;
                    }
                }
            }
            {
                s32 n;
                origBuf[0] = 0;
                for (i = 0, n = 0; i < 32; i++) {
                    if ((orig >> i) & 1) {
                        if (n != 0) {
                            strcat((u8 *)origBuf, &lbl_801FDEE8);
                        }
                        if (n != 0 && n % 8 == 0) {
                            strcat((u8 *)origBuf, f + 0xA10);
                        }
                        strcat((u8 *)origBuf, (char *)chrGetAttackFlagName(i));
                        n++;
                    }
                }
            }
            switch (op) {
            case 2:
                if (isEditedFlag(editState.b[0][idx])) {
                    dbgPrintf(f + 0xABC, origBuf);
                } else {
                    dbgPrintf(f + 0xACC, origBuf);
                }
                dbgPrintf(f + 0xA1C, buf);
                break;
            case 14:
                if (isEditedFlag(editState.b[0][idx])) {
                    dbgPrintf(f + 0xABC, origBuf);
                } else {
                    dbgPrintf(f + 0xACC, origBuf);
                }
                dbgPrintf(f + 0xA2C, buf);
                break;
            case 4:
                if (isEditedFlag(editState.b[0][idx])) {
                    dbgPrintf(f + 0xABC, origBuf);
                } else {
                    dbgPrintf(f + 0xACC, origBuf);
                }
                dbgPrintf(f + 0xA3C, buf);
                break;
            case 15:
                if (isEditedFlag(editState.b[0][idx])) {
                    dbgPrintf(f + 0xABC, origBuf);
                } else {
                    dbgPrintf(f + 0xACC, origBuf);
                }
                dbgPrintf(f + 0xA4C, buf);
                break;
            case 13:
                if (isEditedFlag(editState.b[0][idx])) {
                    dbgPrintf(f + 0xABC, origBuf);
                } else {
                    dbgPrintf(f + 0xACC, origBuf);
                }
                dbgPrintf(f + 0xA5C, buf);
                break;
            }
            dbgPrintf(&lbl_801FDEF0, chrGetAttackFlagName(sel));
            {
                s32 bit;
                for (bit = 0; bit < 32; bit++) {
                    if (bit != 0 && bit % 8 == 0) {
                        dbgPrintf(&lbl_801FDEF8);
                    }
                    if (bit == sel) {
                        dbgSetColor(0xFF, 0xFF, 0, 0xFF);
                        dbgPrintf(&lbl_801FDEFC, chrGetAttackFlagName(bit));
                    } else {
                        dbgSetColor(0xFF, 0xFF, 0xFF, 0xFF);
                        dbgPrintf(&lbl_801FDEFC, chrGetAttackFlagName(bit));
                    }
                }
            }
            dbgPrintf(&lbl_801FDEF8);
            dbgSetPos(0, 0, 1);
            dbgSetCharSize(lbl_80200424, lbl_80200424);
            dbgSetColor(0xFF, 0xFF, 0xFF, 0xFF);
            frameDraw();
            frameWait();
            padUpdate();
        }
    }
}

extern s32 taskSendAll(s32);
void fxSendClear(void) {
    *(s32 *)(lbl_801A8D78 + 0x58) = 0x3E9;
    taskSendAll(0x800);
}

void fxSendBeastEnd(u8 *arg0) {
    s32 modelGetMappedJointMtx(void *, void *, s32);
    *(void **)(lbl_801A8D78 + 0x860) = arg0;
    *(s32 *)(lbl_801A8D78 + 0x864) = modelGetMappedJointMtx(*(void **)(arg0 + 0x10C), *(void **)(arg0 + 0x108), 5);
    *(s32 *)(lbl_801A8D78 + 0x54) = 0;
    *(s32 *)(lbl_801A8D78 + 0x58) = 0x10;
    taskSendList(0x10, 0x800, 1);
}
