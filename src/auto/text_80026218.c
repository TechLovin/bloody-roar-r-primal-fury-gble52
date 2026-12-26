/* 0x80026218-0x8002A980. Original file name unknown; boundaries from constant pools. */
#include "common.h"
#include "auto/text_8000709C.h"
#include "auto/text_80007778.h"
#include "auto/text_800086DC.h"
#include "auto/text_8000984C.h"
#include "auto/text_8000A300.h"
#include "auto/text_8001BE98.h"
#include "auto/text_80022F58.h"
#include "auto/text_80026218.h"
#include "auto/text_8003CC08.h"
#include "auto/text_8006BEF8.h"
#include "auto/text_800B083C.h"
#include "auto/text_800C5380.h"
#include "stdio.h"
#include "string.h"


static inline s32 chk80029284(EditWork *s, u32 *in10) {
    s32 r;
    if (!(*in10 & 0x200) || s->wait != 0) {
        if (s->wait != 0) {
            s->wait--;
        }
        r = 1;
    } else {
        s->wait = 10;
        r = 0;
    }
    return r;
}

static inline s32 isCurrent80026(EditWork *s, Script *script) {
    Chr *p = SCR_MAIN(script)->chr;
    if ((s->flags & 0x80) && p != 0 && s->chrIndex == p->index) {
        return 1;
    }
    return 0;
}

static inline void appendText80026(EditWork *s, char *buf) {
    if (s->wait < 0) {
        s->wait = 0;
        strcpy((char *) s->text, buf);
    } else {
        strcat((char *) s->text, buf);
    }
}

/* debug parameter editor state */
EditWork editWork;

static inline s32 stateIsSelected(EditWork *s, Script *script) {
    Chr *p = SCR_MAIN(script)->chr;
    if ((s->flags & 1) && p != 0 && s->chrIndex == p->index
        && ((s->flags & 0x20) || p->attack == s->attack)) {
        return 1;
    }
    return 0;
}

/* stateIsSelected for a player that is already loaded */
static inline s32 stateIsPlayerSelected(EditWork *s, Chr *p) {
    if ((s->flags & 1) && p != 0 && s->chrIndex == p->index
        && ((s->flags & 0x20) || p->attack == s->attack)) {
        return 1;
    }
    return 0;
}

static inline s32 stateFindEntry(EditWork *s, u32 *entry) {
    s32 i;
    if (editFoundIndex >= 0 && (s->flags & 2)) {
        s->flags |= 4;
        for (i = 0; i < s->keyCount; i++) {
            if (editWork.keys[i] == (u32)entry) {
                return i + 1;
            }
        }
        return -1;
    }
    return 0;
}

static inline u8 *editAddEntry(u32 *entry) {
    s32 i = editAddKey((u32)entry);
    return (u8 *)&editWork + i;
}

/* flag byte of an entry: bit 0 is set once its value was edited */
static inline s32 isEditedFlag(s32 flags) {
    return flags & 1;
}

static inline u32 packHalves(s32 hi, s32 lo) {
    return (hi << 16) | (u16)lo;
}

/* command word: type in bits 8-15; second word: from/to frame */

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
    s32 i = editAddKey((u32)entry);
    return i;
}

static inline u8 *editEntryAt(s32 i) {
    return (u8 *)&editWork + i;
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

s32 editAddKey(u32 key) {
    EditWork *s = &editWork;
    u32 v;
    s32 i, j, n;
    editWaitFrames();
    for (i = 0; i < editWork.keyCount; i++) {
        if (editWork.keys[i] == key) return i;
    }
    s->keyCount++;
    s->keys[i] = key;
    v = s->keys[i];
    n = s->keyCount - 1;
    for (i = 0; i < n; i++) {
        if (s->keys[i] > v) {
            for (j = n; j > i; j--) {
                s->keys[j] = s->keys[j - 1];
            }
            s->keys[i] = v;
            return i;
        }
    }
    return i;
}

void editCheckAction(void) {
    EditWork *s = &editWork;
    Chr *p = gameWork.chrs[s->chrIndex];
    if ((s->flags & 0x40) && p != NULL && s->action != p->action) {
        s->flags &= ~0x40;
    }
}

void editBeginAction(void) {
    EditWork *s = &editWork;
    Chr *p = gameWork.chrs[s->chrIndex];
    if (s->flags & 0x81) {
        if ((s->flags & 0x20) && (s->flags & 0x40) && s->attack != p->attack) {
            s->flags &= ~0x40;
        }
        if (!(s->flags & 0x40)) {
            s->wait = -10;
            if (s->flags & 0x20) {
                s->attack = p->attack;
            }
            s->action = p->action;
            s->flags |= 0x40;
        }
    }
}

void editWaitFrames(void) {
    EditWork *s = &editWork;
    while (s->wait < 0) {
        s->wait++;
        frameDraw();
        frameWait();
        padUpdate();
    }
}

void editPrintText(s32 clear) {
    EditWork *s = &editWork;
    if ((s->flags & 0x30) && s->text != NULL) {
        s32 i;
        u8 c;
        s32 n;
        dbgSetCharSize(9.0f, 12.0f);
        n = strlen((char *)s->text) >> 8;
        i = 0;
        while (i < n) {
            c = s->text[i * 0x100 + 0x100];
            s->text[i * 0x100 + 0x100] = 0;
            dbgPrintf("%s", s->text + i * 0x100);
            i++;
            if (i != 0) {
                s->text[i * 0x100] = c;
            }
        }
        dbgPrintf("%s", s->text + i * 0x100);
        if (clear != 0) {
            *s->text = 0;
        }
        dbgSetCharSize(12.0f, 12.0f);
    }
}

s32 editFoundIndex = -1;

void fn_80026594(void) {
    EditWork *p = &editWork;
    if ((p->flags & 1) && p->attack >= 0) {
        editFoundIndex = -1;
        return;
    }
    if (p->flags & 0x80) {
        editFoundIndex = -1;
        return;
    }
    editFoundIndex = -1;
}

void editLeave(s32 reset) {
    EditWork *s = &editWork;
    u32 i;

    if (!(s->flags & 0x40) && editFoundIndex >= 0 && (s->flags & 2) && (s->flags & 4) && reset != 0) {
        s->attack = -1;
        s->flags &= ~0x8F;
        s->keyCount = 0;
        s->unk1C = 0;
        for (i = 0; i < 256; i++) {
            s->keys[i] = 0;
        }
    }
}

/* 8.8 fixed point to hundredths, rounded */
static inline s32 roundToInt(f32 x) {
    if (x > 0.0f) {
        return 0.5f + x;
    }
    return x - 0.5f;
}

#define fixedToPercent(v) roundToInt(100.0f * (s16)(v) / 256.0f)

static inline u8 *editEntryBase(u32 *entry) {
    return (u8 *)&editWork + editAddKey((u32)entry);
}

static inline s32 getAtkTouchLcm(u32 *entry) {
    return fixedToPercent(entry[1]);
}

static inline u32 packAtkTouch(s32 a, s32 b) {
    return (a << 16) | (u16)((b << 8) / 100);
}

static inline void editAppendText(char *buf) {
    EditWork *s = &editWork;
    if (s->wait < 0) {
        s->wait = 0;
        strcpy((char *) s->text, buf);
    } else {
        strcat((char *) s->text, buf);
    }
}

static inline s32 editFindEntry(u32 *entry) {
    EditWork *s = &editWork;
    s32 i;
    if (editFoundIndex >= 0 && (s->flags & 2)) {
        s->flags |= 4;
        for (i = 0; i < s->keyCount; i++) {
            if (s->keys[i] == (u32)entry) {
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
    entry[1] = (v[0] << 16) | (u16)((v[1] << 8) / 100);
    entry[2] = ((u16)((v[2] << 8) / 100) << 16) | (u16)((v[3] << 8) / 100);
    entry[3] = ((v[4] << 8) / 100) << 16;
}

void editAtkTouch(Script *script, ScrThread *unused1, u32 *entry) {
    EditWork *s;
    char buf[0x80];
    u8 *e;
    u32 orig;
    s32 sel;
    s32 a0;
    s32 b0;
    s32 a;
    s32 b;
    s32 r;

    s = &editWork;
    if (stateIsSelected(s, script)) {
        a = (s16)(entry[1] >> 16);
        b = getAtkTouchLcm(entry);
        editBeginAction();
        if (editWork.flags & 0x30) {
            sprintf(buf, "anm_atktouch(%d,LCM(%d))\n", a, b);
            editAppendText(buf);
            return;
        }
        r = editFindEntry(entry);
        if (r != 0) {
            if (r > 0) {
                sprintf(buf, "\tanm_atktouch(%d,LCM(%d));", a, b);
            }
        } else {
            a0 = a;
            b0 = b;
            sel = 0;
            e = editEntryBase(entry);
            orig = packAtkTouch(a, b);
            while (chk80029284(s, &padAll.pressed)) {
                dbgSetPos(0x10, 0x60, 0);
                dbgSetCharSize(9.0f, 12.0f);
                dbgSetColor(0xFF, 0xFF, 0xFF, 0xFF);
                if (padAll.held & 0x100) {
                    if (padAll.repeat & 3) {
                        if (padAll.repeat & 1) {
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
                        entry[1] = packAtkTouch(a, b);
                        e[0x420] |= 1;
                    }
                } else if (padAll.pressed & 3) {
                    sel ^= 1;
                } else if (padAll.pressed & 0x800) {
                    entry[1] = orig;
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

void editAtkTouchOfs(Script *script, ScrThread *thread, u32 *entry) {
    EditWork *s;
    s32 orig[5];
    s32 v[5];
    char buf[0x80];
    s32 r;
    u8 *e;
    s32 *vp;
    s32 sel;
    s32 i;

    s = &editWork;
    if (stateIsSelected(s, script)) {
        unpackValues5(v, entry);
        editBeginAction();
        if (editWork.flags & 0x30) {
            sprintf(buf, "anm_atktouchofs(%d,LCM(%d),LCM(%d),LCM(%d),LCM(%d))\n", v[0], v[1], v[2], v[3], v[4]);
            appendText80026(s, buf);
            return;
        }
        r = stateFindEntry(s, entry);
        if (r != 0) {
            if (r > 0) {
                sprintf(buf, "\tanm_atktouchofs(%d,LCM(%d),LCM(%d),LCM(%d),LCM(%d));", v[0], v[1], v[2], v[3], v[4]);
            }
        } else {
            vp = v;
            copyValues5(orig, v);
            sel = 0;
            e = editAddEntry(entry);
            while (chk80029284(s, &padAll.pressed)) {
                dbgSetPos(0x10, 0x60, 0);
                dbgSetCharSize(9.0f, 12.0f);
                dbgSetColor(0xFF, 0xFF, 0xFF, 0xFF);
                if (padAll.held & 0x100) {
                    if (padAll.repeat & 3) {
                        if (padAll.repeat & 1) {
                            vp[sel]--;
                        } else {
                            vp[sel]++;
                        }
                        packValues5(entry, v);
                        e[0x420] |= 1;
                    }
                } else if (padAll.pressed & 1) {
                    sel--;
                    if (sel < 0) {
                        sel = 4;
                    }
                } else if (padAll.pressed & 2) {
                    sel++;
                    if (sel >= 5) {
                        sel = 0;
                    }
                } else if (padAll.pressed & 0x800) {
                    copyValues5(v, orig);
                    packValues5(entry, v);
                    e[0x420] &= ~1;
                }
                if (e[0x420] & 1) {
                    dbgPrintf(" *             (%d,LCM(%d),LCM(%d),LCM(%d),LCM(%d))\n", orig[0], orig[1], orig[2], orig[3], orig[4]);
                } else {
                    dbgPrintf("               (%d,LCM(%d),LCM(%d),LCM(%d),LCM(%d))\n", orig[0], orig[1], orig[2], orig[3], orig[4]);
                }
                dbgPrintf("anm_atktouchofs(");
                for (i = 0; i < 5; i++) {
                    if (i == sel) {
                        dbgSetColor(0xFF, 0xFF, 0, 0xFF);
                    } else {
                        dbgSetColor(0xFF, 0xFF, 0xFF, 0xFF);
                    }
                    dbgPrintf("%d", v[i]);
                    dbgSetColor(0xFF, 0xFF, 0xFF, 0xFF);
                    if (i == 4) {
                        dbgPrintf("))\n");
                    } else if (i != 0) {
                        dbgPrintf("),LCM(");
                    } else {
                        dbgPrintf(",LCM(");
                    }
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

void editAtkTime(Script *script, ScrThread *thread, u32 *entry) {
    EditWork *s;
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

    s = &editWork;
    if (stateIsSelected(s, script)) {
        kind = (s8)(entry[0] >> 8);
        a = (s16)(entry[1] >> 16) + 1;
        b = (s16)entry[1] + 1;
        editBeginAction();
        if (editWork.flags & 0x30) {
            switch (kind) {
            case 0:
                sprintf(buf, "anm_atktime(%d,%d)\n", a, b);
                break;
            case 1:
                sprintf(buf, "anm_atktimeNext(%d,%d)\n", a, b);
                break;
            }
            appendText80026(s, buf);
            return;
        }
        r = stateFindEntry(s, entry);
        if (r != 0) {
            if (r > 0) {
                switch (kind) {
                case 0:
                    sprintf(buf, "\tanm_atktime(%d,%d);", a, b);
                    break;
                case 1:
                    sprintf(buf, "\tanm_atktimeNext(%d,%d);", a, b);
                    break;
                }
            }
        } else {
            a0 = a;
            b0 = b;
            sel = 0;
            e = editAddEntry(entry);
            orig = packHalves(a - 1, b - 1);
            in10 = &padAll.pressed;
            while (chk80029284(s, in10)) {
                dbgSetPos(0x10, 0x60, 0);
                dbgSetCharSize(9.0f, 12.0f);
                dbgSetColor(0xFF, 0xFF, 0xFF, 0xFF);
                if (padAll.held & 0x100) {
                    if (padAll.repeat & 3) {
                        if (padAll.repeat & 1) {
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
                        entry[1] = packHalves(a - 1, b - 1);
                        e[0x420] |= 1;
                    }
                } else if (*in10 & 3) {
                    sel ^= 1;
                } else if (*in10 & 0x800) {
                    entry[1] = orig;
                    a = a0;
                    b = b0;
                    e[0x420] &= ~1;
                }
                if (e[0x420] & 1) {
                    dbgPrintf(" *             (%d,%d)\n", a0, b0);
                } else {
                    dbgPrintf("               (%d,%d)\n", a0, b0);
                }
                switch (kind) {
                case 0:
                    dbgPrintf("    anm_atktime(");
                    break;
                case 1:
                    dbgPrintf("anm_atktimeNext(");
                    break;
                }
                if (sel) {
                    dbgSetColor(0xFF, 0xFF, 0xFF, 0xFF);
                    dbgPrintf("%d,", a);
                    dbgSetColor(0xFF, 0xFF, 0, 0xFF);
                    dbgPrintf("%d", b);
                    dbgSetColor(0xFF, 0xFF, 0xFF, 0xFF);
                    dbgPrintf(")\n");
                } else {
                    dbgSetColor(0xFF, 0xFF, 0, 0xFF);
                    dbgPrintf("%d", a);
                    dbgSetColor(0xFF, 0xFF, 0xFF, 0xFF);
                    dbgPrintf(",%d)\n", b);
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

void editAtkPow(Script *script, ScrThread *unused1, FrameCmd *cmd) {
    EditWork *s;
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

    s = &editWork;
    if (stateIsSelected(s, script)) {
        kind = getFrameCmdType(cmd);
        a = getFrameCmdFrom(cmd);
        b = getFrameCmdTo(cmd);
        editBeginAction();
        if (editWork.flags & 0x30) {
            switch (kind) {
            case 0:
                if (a == b) {
                    sprintf(buf, "anm_atkpow(%d)\n", a);
                } else {
                    sprintf(buf, "anm_atkpow2(%d,%d)\n", a, b);
                }
                break;
            case 1:
                sprintf(buf, "anm_atkaddpowG(%d)\n", a);
                break;
            case 2:
                sprintf(buf, "anm_atkaddpow(%d)\n", a);
                break;
            case 3:
                sprintf(buf, "anm_atkpow3(%d)\n", a);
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
                        sprintf(buf, "\tanm_atkpow(%d);", a);
                    } else {
                        sprintf(buf, "\tanm_atkpow2(%d,%d);", a, b);
                    }
                    break;
                case 1:
                    sprintf(buf, "\tanm_atkaddpowG(%d);", a);
                    break;
                case 2:
                    sprintf(buf, "\tanm_atkaddpow(%d);", a);
                    break;
                case 3:
                    sprintf(buf, "\tanm_atkpow3(%d);", a);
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
            in10 = &padAll.pressed;
            while (chk80029284(s, in10)) {
                dbgSetPos(0x10, 0x60, 0);
                dbgSetCharSize(9.0f, 12.0f);
                dbgSetColor(0xFF, 0xFF, 0xFF, 0xFF);
                if (*in10 & 0x800) {
                    cmd->range = orig;
                    a = a0;
                    b = b0;
                    e[0x420] &= ~1;
                } else if (kind == 0 && a0 != b0 && !(padAll.held & 0x100)) {
                    if (*in10 & 3) {
                        sel ^= 1;
                    }
                } else if (padAll.repeat & 3) {
                    if (padAll.repeat & 1) {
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
                            dbgPrintf(" *        (%d)\n", a);
                        } else {
                            dbgPrintf("          (%d)\n", a);
                        }
                        dbgPrintf("anm_atkpow(");
                        dbgSetColor(0xFF, 0xFF, 0, 0xFF);
                        dbgPrintf("%d", a);
                        dbgSetColor(0xFF, 0xFF, 0xFF, 0xFF);
                        dbgPrintf(")\n");
                    } else {
                        if (e[0x420] & 1) {
                            dbgPrintf(" *         (%d,%d)\n", a, b);
                        } else {
                            dbgPrintf("           (%d,%d)\n", a, b);
                        }
                        dbgPrintf("anm_atkpow2(");
                        if (sel) {
                            dbgSetColor(0xFF, 0xFF, 0xFF, 0xFF);
                            dbgPrintf("%d,", a);
                            dbgSetColor(0xFF, 0xFF, 0, 0xFF);
                            dbgPrintf("%d", b);
                            dbgSetColor(0xFF, 0xFF, 0xFF, 0xFF);
                            dbgPrintf(")\n");
                        } else {
                            dbgSetColor(0xFF, 0xFF, 0, 0xFF);
                            dbgPrintf("%d", a);
                            dbgSetColor(0xFF, 0xFF, 0xFF, 0xFF);
                            dbgPrintf(",%d)\n", b);
                        }
                    }
                    break;
                case 1:
                    if (e[0x420] & 1) {
                        dbgPrintf(" *            (%d)\n", a);
                    } else {
                        dbgPrintf("              (%d)\n", a);
                    }
                    dbgPrintf("anm_atkaddpowG(");
                    dbgSetColor(0xFF, 0xFF, 0, 0xFF);
                    dbgPrintf("%d", a);
                    dbgSetColor(0xFF, 0xFF, 0xFF, 0xFF);
                    dbgPrintf(")\n");
                    break;
                case 2:
                    if (e[0x420] & 1) {
                        dbgPrintf(" *           (%d)\n", a);
                    } else {
                        dbgPrintf("             (%d)\n", a);
                    }
                    dbgPrintf("anm_atkaddpow(");
                    dbgSetColor(0xFF, 0xFF, 0, 0xFF);
                    dbgPrintf("%d", a);
                    dbgSetColor(0xFF, 0xFF, 0xFF, 0xFF);
                    dbgPrintf(")\n");
                    break;
                case 3:
                    if (e[0x420] & 1) {
                        dbgPrintf(" *         (%d)\n", a);
                    } else {
                        dbgPrintf("           (%d)\n", a);
                    }
                    dbgPrintf("anm_atkpow3(");
                    dbgSetColor(0xFF, 0xFF, 0, 0xFF);
                    dbgPrintf("%d", a);
                    dbgSetColor(0xFF, 0xFF, 0xFF, 0xFF);
                    dbgPrintf(")\n");
                    break;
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

void editSetCamRot(Script *script, ScrThread *thread, f32 *entry) {
    EditWork *s;
    s32 *tmp;
    s32 pad; /* needs 4 more bytes of frame here; cause unknown */
    f32 orig[3];
    f32 v[3];
    char buf[0x80];
    s32 r;
    u8 *e;
    f32 *vp;
    u32 *in10;
    s32 sel;
    s32 i;

    s = &editWork;
    if (isCurrent80026(s, script)) {
        entry = (f32 *)scrGetOperand(script, thread, &tmp, (u32 *)entry);
        editBeginAction();
        if (editWork.flags & 0x30) {
            sprintf(buf, "cam_setCAMROTI( cam_p,%f,%f,%f)\n", entry[0], entry[1], entry[2]);
            appendText80026(s, buf);
            return;
        }
        r = stateFindEntry(s, (u32 *)entry);
        if (r != 0) {
            if (r > 0) {
                sprintf(buf, "\tcam_setCAMROTI( cam_p,%f,%f,%f);", entry[0], entry[1], entry[2]);
            }
        } else {
            vp = v;
            copyFloats3Both(orig, v, entry);
            sel = 0;
            e = editEntryBase((u32 *)entry);
            in10 = &padAll.pressed;
            while (chk80029284(s, in10)) {
                dbgSetPos(0x10, 0x60, 0);
                dbgSetCharSize(9.0f, 12.0f);
                dbgSetColor(0xFF, 0xFF, 0xFF, 0xFF);
                if (padAll.held & 0x100) {
                    if (padAll.repeat & 3) {
                        if (padAll.repeat & 1) {
                            vp[sel] -= 1.0f;
                        } else {
                            vp[sel] += 1.0f;
                        }
                        copyFloats3(entry, v);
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
                    copyFloats3Both(entry, v, orig);
                    e[0x420] &= ~1;
                }
                if (e[0x420] & 1) {
                    dbgPrintf(" *            ( cam_p,");
                } else {
                    dbgPrintf("              ( cam_p,");
                }
                for (i = 0; i < 3; i++) {
                    dbgPrintf("%f", orig[i]);
                    if (i != 2) {
                        dbgPrintf(",");
                    }
                }
                dbgPrintf(")\n");
                dbgPrintf("cam_setCAMROTI( cam_p,");
                for (i = 0; i < 3; i++) {
                    if (i == sel) {
                        dbgSetColor(0xFF, 0xFF, 0, 0xFF);
                    } else {
                        dbgSetColor(0xFF, 0xFF, 0xFF, 0xFF);
                    }
                    dbgPrintf("%f", v[i]);
                    dbgSetColor(0xFF, 0xFF, 0xFF, 0xFF);
                    if (i != 2) {
                        dbgPrintf(",");
                    }
                }
                dbgPrintf(")\n");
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

void editSetTarRot(Script *script, ScrThread *thread, f32 *entry) {
    EditWork *s;
    s32 *tmp;
    s32 pad; /* needs 4 more bytes of frame here; cause unknown */
    f32 orig[3];
    f32 v[3];
    char buf[0x80];
    s32 r;
    u8 *e;
    f32 *vp;
    u32 *in10;
    s32 sel;
    s32 i;

    s = &editWork;
    if (isCurrent80026(s, script)) {
        entry = (f32 *)scrGetOperand(script, thread, &tmp, (u32 *)entry);
        editBeginAction();
        if (editWork.flags & 0x30) {
            sprintf(buf, "cam_setTARROTI( cam_p,%f,%f,%f)\n", entry[0], entry[1], entry[2]);
            appendText80026(s, buf);
            return;
        }
        r = stateFindEntry(s, (u32 *)entry);
        if (r != 0) {
            if (r > 0) {
                sprintf(buf, "\tcam_setTARROTI( cam_p,%f,%f,%f);", entry[0], entry[1], entry[2]);
            }
        } else {
            vp = v;
            copyFloats3Both(orig, v, entry);
            sel = 0;
            e = editEntryBase((u32 *)entry);
            in10 = &padAll.pressed;
            while (chk80029284(s, in10)) {
                dbgSetPos(0x10, 0x60, 0);
                dbgSetCharSize(9.0f, 12.0f);
                dbgSetColor(0xFF, 0xFF, 0xFF, 0xFF);
                if (padAll.held & 0x100) {
                    if (padAll.repeat & 3) {
                        if (padAll.repeat & 1) {
                            vp[sel] -= 1.0f;
                        } else {
                            vp[sel] += 1.0f;
                        }
                        copyFloats3(entry, v);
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
                    copyFloats3Both(entry, v, orig);
                    e[0x420] &= ~1;
                }
                if (e[0x420] & 1) {
                    dbgPrintf(" *            ( cam_p,");
                } else {
                    dbgPrintf("              ( cam_p,");
                }
                for (i = 0; i < 3; i++) {
                    dbgPrintf("%f", orig[i]);
                    if (i != 2) {
                        dbgPrintf(",");
                    }
                }
                dbgPrintf(")\n");
                dbgPrintf("cam_setTARROTI( cam_p,");
                for (i = 0; i < 3; i++) {
                    if (i == sel) {
                        dbgSetColor(0xFF, 0xFF, 0, 0xFF);
                    } else {
                        dbgSetColor(0xFF, 0xFF, 0xFF, 0xFF);
                    }
                    dbgPrintf("%f", v[i]);
                    dbgSetColor(0xFF, 0xFF, 0xFF, 0xFF);
                    if (i != 2) {
                        dbgPrintf(",");
                    }
                }
                dbgPrintf(")\n");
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

void editMoveCam(Script *script, ScrThread *thread, u32 *entry) {
    EditWork *s;
    s32 *tmp;
    s32 pad; /* needs 4 more bytes of frame here; cause unknown */
    s32 orig[4];
    s32 v[4];
    char buf[0x80];
    s32 r;
    u8 *e;
    u32 *in10;
    s32 *vp;
    s32 sel;
    s32 i;

    s = &editWork;
    if (isCurrent80026(s, script)) {
        entry = scrGetOperand(script, thread, &tmp, entry);
        unpackHalves4(v, entry);
        editBeginAction();
        if (editWork.flags & 0x30) {
            sprintf(buf, "cam_moveCAMI( cam_p,%d,%d,%d,%d)\n", v[0], v[1], v[2], v[3]);
            appendText80026(s, buf);
            return;
        }
        r = stateFindEntry(s, entry);
        if (r != 0) {
            if (r > 0) {
                sprintf(buf, "\tcam_moveCAMI( cam_p,%d,%d,%d,%d);", v[0], v[1], v[2], v[3]);
            }
        } else {
            vp = v;
            copyValues4(orig, v);
            sel = 0;
            e = editAddEntry(entry);
            in10 = &padAll.pressed;
            while (chk80029284(s, in10)) {
                dbgSetPos(0x10, 0x60, 0);
                dbgSetCharSize(9.0f, 12.0f);
                dbgSetColor(0xFF, 0xFF, 0xFF, 0xFF);
                if (padAll.held & 0x100) {
                    if (padAll.repeat & 3) {
                        if (padAll.repeat & 1) {
                            vp[sel]--;
                        } else {
                            vp[sel]++;
                        }
                        packHalves4(entry, v);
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
                    packHalves4(entry, v);
                    e[0x420] &= ~1;
                }
                if (e[0x420] & 1) {
                    dbgPrintf(" *          ( cam_p,");
                } else {
                    dbgPrintf("            ( cam_p,");
                }
                for (i = 0; i < 4; i++) {
                    dbgPrintf("%d", orig[i]);
                    if (i != 3) {
                        dbgPrintf(",");
                    }
                }
                dbgPrintf(")\n");
                dbgPrintf("cam_moveCAMI( cam_p,");
                for (i = 0; i < 4; i++) {
                    if (i == sel) {
                        dbgSetColor(0xFF, 0xFF, 0, 0xFF);
                    } else {
                        dbgSetColor(0xFF, 0xFF, 0xFF, 0xFF);
                    }
                    dbgPrintf("%d", v[i]);
                    dbgSetColor(0xFF, 0xFF, 0xFF, 0xFF);
                    if (i != 3) {
                        dbgPrintf(",");
                    }
                }
                dbgPrintf(")\n");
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

void editMoveTar(Script *script, ScrThread *thread, u32 *entry) {
    EditWork *s;
    s32 *tmp;
    s32 pad; /* needs 4 more bytes of frame here; cause unknown */
    s32 orig[4];
    s32 v[4];
    char buf[0x80];
    s32 r;
    u8 *e;
    u32 *in10;
    s32 *vp;
    s32 sel;
    s32 i;

    s = &editWork;
    if (isCurrent80026(s, script)) {
        entry = scrGetOperand(script, thread, &tmp, entry);
        unpackHalves4(v, entry);
        editBeginAction();
        if (editWork.flags & 0x30) {
            sprintf(buf, "cam_moveTARI( cam_p,%d,%d,%d,%d)\n", v[0], v[1], v[2], v[3]);
            appendText80026(s, buf);
            return;
        }
        r = stateFindEntry(s, entry);
        if (r != 0) {
            if (r > 0) {
                sprintf(buf, "\tcam_moveTARI( cam_p,%d,%d,%d,%d);", v[0], v[1], v[2], v[3]);
            }
        } else {
            vp = v;
            copyValues4(orig, v);
            sel = 0;
            e = editAddEntry(entry);
            in10 = &padAll.pressed;
            while (chk80029284(s, in10)) {
                dbgSetPos(0x10, 0x60, 0);
                dbgSetCharSize(9.0f, 12.0f);
                dbgSetColor(0xFF, 0xFF, 0xFF, 0xFF);
                if (padAll.held & 0x100) {
                    if (padAll.repeat & 3) {
                        if (padAll.repeat & 1) {
                            vp[sel]--;
                        } else {
                            vp[sel]++;
                        }
                        packHalves4(entry, v);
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
                    packHalves4(entry, v);
                    e[0x420] &= ~1;
                }
                if (e[0x420] & 1) {
                    dbgPrintf(" *          ( cam_p,");
                } else {
                    dbgPrintf("            ( cam_p,");
                }
                for (i = 0; i < 4; i++) {
                    dbgPrintf("%d", orig[i]);
                    if (i != 3) {
                        dbgPrintf(",");
                    }
                }
                dbgPrintf(")\n");
                dbgPrintf("cam_moveTARI( cam_p,");
                for (i = 0; i < 4; i++) {
                    if (i == sel) {
                        dbgSetColor(0xFF, 0xFF, 0, 0xFF);
                    } else {
                        dbgSetColor(0xFF, 0xFF, 0xFF, 0xFF);
                    }
                    dbgPrintf("%d", v[i]);
                    dbgSetColor(0xFF, 0xFF, 0xFF, 0xFF);
                    if (i != 3) {
                        dbgPrintf(",");
                    }
                }
                dbgPrintf(")\n");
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

void editReversal(Script *script, ScrThread *thread, u32 *entry) {
    EditWork *s;
    s32 *tmp;
    s32 pad; /* needs 4 more bytes of frame here; cause unknown */
    s32 orig[2];
    s32 v[2];
    char buf[0x80];
    s32 r;
    u8 *e;
    u32 *in10;
    s32 *vp;
    s32 sel;
    s32 i;

    s = &editWork;
    if (stateIsSelected(s, script)) {
        entry = scrGetOperand(script, thread, &tmp, entry);
        unpackHalves2(v, entry);
        editBeginAction();
        if (editWork.flags & 0x30) {
            sprintf(buf, "act_reversal( plr_p,%d,%d)\n", v[0], v[1]);
            appendText80026(s, buf);
            return;
        }
        r = stateFindEntry(s, entry);
        if (r != 0) {
            if (r > 0) {
                sprintf(buf, "\tact_reversal( plr_p,%d,%d);", v[0], v[1]);
            }
        } else {
            vp = v;
            copyValues2(orig, v);
            sel = 0;
            e = editAddEntry(entry);
            in10 = &padAll.pressed;
            while (chk80029284(s, in10)) {
                dbgSetPos(0x10, 0x60, 0);
                dbgSetCharSize(9.0f, 12.0f);
                dbgSetColor(0xFF, 0xFF, 0xFF, 0xFF);
                if (padAll.held & 0x100) {
                    if (padAll.repeat & 3) {
                        if (padAll.repeat & 1) {
                            vp[sel]--;
                        } else {
                            vp[sel]++;
                        }
                        packHalves2(entry, v);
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
                    packHalves2(entry, v);
                    e[0x420] &= ~1;
                }
                if (e[0x420] & 1) {
                    dbgPrintf(" *          ( plr_p,");
                } else {
                    dbgPrintf("            ( plr_p,");
                }
                for (i = 0; i < 2; i++) {
                    dbgPrintf("%d", orig[i]);
                    if (i != 1) {
                        dbgPrintf(",");
                    }
                }
                dbgPrintf(")\n");
                dbgPrintf("act_reversal( plr_p,");
                for (i = 0; i < 2; i++) {
                    if (i == sel) {
                        dbgSetColor(0xFF, 0xFF, 0, 0xFF);
                    } else {
                        dbgSetColor(0xFF, 0xFF, 0xFF, 0xFF);
                    }
                    dbgPrintf("%d", v[i]);
                    dbgSetColor(0xFF, 0xFF, 0xFF, 0xFF);
                    if (i != 1) {
                        dbgPrintf(",");
                    }
                }
                dbgPrintf(")\n");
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

void editBra(Script *script, ScrThread *thread, u32 *entry) {
    Chr *p = SCR_MAIN(script)->chr;
    EditWork *s;
    char buf[0x80];
    char nameA[16];
    char nameB[16];
    s32 t;
    s32 b, a;
    s32 r;

    s = &editWork;
    if (stateIsPlayerSelected(s, p)) {
        t = (s8)(entry[0] >> 8);
        if (p->form & 0xF) {
            a = 1;
            strcpy(nameA, "BEAST");
        } else {
            a = 0;
            strcpy(nameA, "HUMAN");
        }
        if (p->enemy->form & 0xF) {
            b = 1;
            strcpy(nameB, "BEAST");
        } else {
            b = 0;
            strcpy(nameB, "HUMAN");
        }
        editBeginAction();
        if (editWork.flags & 0x30) {
            switch (t) {
            case 0:
                if (a) sprintf(buf, "br2_braH(%s)", nameA);
                else sprintf(buf, "br2_braH(%s)\n", nameA);
                break;
            case 1:
                if (a) sprintf(buf, "br2_braB(%s)\n", nameA);
                else sprintf(buf, "br2_braB(%s)", nameA);
                break;
            case 2:
                if (b) sprintf(buf, "br2_braTH(%s)", nameB);
                else sprintf(buf, "br2_braTH(%s)\n", nameB);
                break;
            case 3:
                if (b) sprintf(buf, "br2_braTB(%s)\n", nameB);
                else sprintf(buf, "br2_braTB(%s)", nameB);
                break;
            case 4:
                sprintf(buf, "br2_bra()\n");
                break;
            case 5:
                sprintf(buf, "br2_braeq()\n");
                break;
            case 6:
                sprintf(buf, "br2_brane()\n");
                break;
            }
            appendText80026(s, buf);
            return;
        }
        r = stateFindEntry(s, entry);
        if (r != 0) {
            if (r > 0) {
                switch (t) {
                case 0:
                    sprintf(buf, "\tbr2_braH(%s);", nameA);
                    break;
                case 1:
                    sprintf(buf, "\tbr2_braB(%s);", nameA);
                    break;
                case 2:
                    sprintf(buf, "\tbr2_braTH(%s);", nameB);
                    break;
                case 3:
                    sprintf(buf, "\tbr2_braTB(%s);", nameB);
                    break;
                case 4:
                    sprintf(buf, "\tbr2_bra();");
                    break;
                case 5:
                    sprintf(buf, "\tbr2_braeq();");
                    break;
                case 6:
                    sprintf(buf, "\tbr2_brane();");
                    break;
                }
            }
        } else {
            editAddIndex(entry);
        }
    }
}

void editSe(Script *script, ScrThread *thread, u32 *entry) {
    EditWork *s;
    char buf[0x80];
    s32 x, y;
    s32 t;
    s32 r;

    s = &editWork;
    if (stateIsSelected(s, script)) {
        t = (s8)(entry[0] >> 8);
        x = (s16)(entry[1] >> 16);
        y = (s16)entry[1];
        editBeginAction();
        if (editWork.flags & 0x30) {
            switch (t) {
            case 0: sprintf(buf, "anm_se(%d)\n", x); break;
            case 1: sprintf(buf, "anm_sedmg()\n"); break;
            case 2: sprintf(buf, "anm_setsedmg(%d)\n", x); break;
            case 3: sprintf(buf, "anm_seatk(%d)\n", x); break;
            case 4: sprintf(buf, "anm_seatkdelay(%d)\n", y); break;
            case 5: sprintf(buf, "anm_sedash()\n"); break;
            case 6: sprintf(buf, "anm_sekuzu()\n"); break;
            case 7: sprintf(buf, "anm_sekabehit(%d)\n", x); break;
            case 8: sprintf(buf, "anm_setakeon()\n"); break;
            case 9: sprintf(buf, "anm_sebound(%d)\n", x); break;
            case 10: sprintf(buf, "anm_sedelay(%d,%d)\n", x, y); break;
            case 11: sprintf(buf, "anm_sevoice(%d,%d)\n", x, y); break;
            }
            appendText80026(s, buf);
            return;
        }
        r = stateFindEntry(s, entry);
        if (r != 0) {
            if (r > 0) {
                switch (t) {
                case 0: sprintf(buf, "\tanm_se(%d);", x); break;
                case 1: sprintf(buf, "\tanm_sedmg();"); break;
                case 2: sprintf(buf, "\tanm_setsedmg(%d);", x); break;
                case 3: sprintf(buf, "\tanm_seatk(%d);", x); break;
                case 4: sprintf(buf, "\tanm_seatkdelay(%d);", y); break;
                case 5: sprintf(buf, "\tanm_sedash();"); break;
                case 6: sprintf(buf, "\tanm_sekuzu();"); break;
                case 7: sprintf(buf, "\tanm_sekabehit(%d);", x); break;
                case 8: sprintf(buf, "\tanm_setakeon();"); break;
                case 9: sprintf(buf, "\tanm_sebound(%d);", x); break;
                case 10: sprintf(buf, "\tanm_sedelay(%d,%d);", x, y); break;
                case 11: sprintf(buf, "\tanm_sevoice(%d,%d);", x, y); break;
                }
            }
        } else {
            editAddIndex(entry);
        }
    }
}

void editZan(Script *script, ScrThread *thread, u32 *entry) {
    EditWork *s;
    char buf[0x88];
    s32 a, b, c, d;
    s32 r;

    s = &editWork;
    if (stateIsSelected(s, script)) {
        a = (s16)(entry[1] >> 16);
        b = (s16)entry[1];
        c = (s16)(entry[2] >> 16);
        d = (s16)entry[2];
        editBeginAction();
        if (editWork.flags & 0x30) {
            sprintf(buf, "br2_zan(%d,%d,%d,%d)\n", a, b, c, d);
            appendText80026(s, buf);
            return;
        }
        r = stateFindEntry(s, entry);
        if (r != 0) {
            if (r > 0) {
                sprintf(buf, "\tbr2_zan(%d,%d,%d,%d);", a, b, c, d);
            }
        } else {
            editAddIndex(entry);
        }
    }
}

void editAttackFlags(Script *script, ScrThread *thread, u32 *entry) {
    s32 *dst;
    s32 *src;
    Chr *p = SCR_MAIN(script)->chr;
    EditWork *s = &editWork;
    s32 *target;
    s32 op;

    if (stateIsPlayerSelected(s, p)) {
        scrGetTwoOperands(script, thread, &dst, &src, entry);
        op = (u8)(*entry >> 16);
        /* GUESS: target is set here: compared directly, or set before the if, dst gets the register of op */
        if ((target = dst) == (s32 *) &p->attackFlags) {
            editAttackFlagsPrint(src, *src, op, entry);
        }
    }
}

void editAttackFlagsPrint(s32 *src, u32 mask, u32 op, u32 *entry) {
    EditWork *s;
    s32 sel;
    char buf[512];
    char origBuf[512];
    char out[512];
    s32 idx;
    s32 orig;
    s32 r;
    s32 i;

    s = &editWork;
    editBeginAction();
    if (editWork.flags & 0x30) {
        s32 n;
        buf[0] = 0;
        for (i = 0, n = 0; i < 32; i++) {
            if ((mask >> i) & 1) {
                if (n != 0) {
                    strcat(buf, "|");
                }
                if (n != 0 && n % 8 == 0) {
                    strcat(buf, "\n          ");
                }
                strcat(buf, (char *)chrGetAttackFlagName(i));
                n++;
            }
        }
        switch (op) {
        case 2:
            sprintf(out, "anm_setKF(%s)\n", buf);
            break;
        case 14:
            sprintf(out, " anm_orKF(%s)\n", buf);
            break;
        case 4:
            sprintf(out, "anm_clrKF(%s)\n", buf);
            break;
        case 15:
            sprintf(out, "anm_xorKF(%s)\n", buf);
            break;
        case 13:
            sprintf(out, "anm_andKF(%s)\n", buf);
            break;
        }
        editAppendText(out);
        return;
    }
    r = editFindEntry(entry);
    if (r != 0) {
        s32 n;
        buf[0] = 0;
        for (i = 0, n = 0; i < 32; i++) {
            if ((mask >> i) & 1) {
                if (n != 0) {
                    strcat(buf, "|");
                }
                strcat(buf, "KF_");
                strcat(buf, (char *)chrGetAttackFlagName(i));
                n++;
            }
        }
        if (r > 0) {
            switch (op) {
            case 2:
                sprintf(out, "\tanm_setKF(%s);", buf);
                break;
            case 14:
                sprintf(out, "\tanm_orKF(%s);", buf);
                break;
            case 4:
                sprintf(out, "\tanm_clrKF(%s);", buf);
                break;
            case 15:
                sprintf(out, "\tanm_xorKF(%s);", buf);
                break;
            case 13:
                sprintf(out, "\tanm_andKF(%s);", buf);
                break;
            }
        }
    } else {
        sel = 0;
        orig = mask;
        idx = editAddIndex(entry);
        while (chk80029284(s, &padAll.pressed)) {
            dbgSetPos(0x10, 0x60, 0);
            dbgSetCharSize(9.0f, 12.0f);
            dbgSetColor(0xFF, 0xFF, 0xFF, 0xFF);
            if (padAll.repeat & 8) {
                sel -= 8;
                if (sel < 0) {
                    sel += 32;
                }
            } else if (padAll.repeat & 4) {
                sel += 8;
                if (sel >= 32) {
                    sel -= 32;
                }
            } else {
                padAdjustWrapH(&sel, 1, 32);
            }
            if (padAll.pressed & 0x100) {
                mask ^= 1 << sel;
                *src = mask;
                editWork.edited[idx] |= 1;
            } else if (padAll.pressed & 0x800) {
                *src = orig;
                mask = orig;
                editWork.edited[idx] &= ~1;
            }
            {
                s32 n;
                buf[0] = 0;
                for (i = 0, n = 0; i < 32; i++) {
                    if ((mask >> i) & 1) {
                        if (n != 0) {
                            strcat(buf, "|");
                        }
                        if (n != 0 && n % 8 == 0) {
                            strcat(buf, "\n          ");
                        }
                        strcat(buf, (char *)chrGetAttackFlagName(i));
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
                            strcat(origBuf, "|");
                        }
                        if (n != 0 && n % 8 == 0) {
                            strcat(origBuf, "\n          ");
                        }
                        strcat(origBuf, (char *)chrGetAttackFlagName(i));
                        n++;
                    }
                }
            }
            switch (op) {
            case 2:
                if (isEditedFlag(editWork.edited[idx])) {
                    dbgPrintf(" *       (%s)\n", origBuf);
                } else {
                    dbgPrintf("         (%s)\n", origBuf);
                }
                dbgPrintf("anm_setKF(%s)\n", buf);
                break;
            case 14:
                if (isEditedFlag(editWork.edited[idx])) {
                    dbgPrintf(" *       (%s)\n", origBuf);
                } else {
                    dbgPrintf("         (%s)\n", origBuf);
                }
                dbgPrintf(" anm_orKF(%s)\n", buf);
                break;
            case 4:
                if (isEditedFlag(editWork.edited[idx])) {
                    dbgPrintf(" *       (%s)\n", origBuf);
                } else {
                    dbgPrintf("         (%s)\n", origBuf);
                }
                dbgPrintf("anm_clrKF(%s)\n", buf);
                break;
            case 15:
                if (isEditedFlag(editWork.edited[idx])) {
                    dbgPrintf(" *       (%s)\n", origBuf);
                } else {
                    dbgPrintf("         (%s)\n", origBuf);
                }
                dbgPrintf("anm_xorKF(%s)\n", buf);
                break;
            case 13:
                if (isEditedFlag(editWork.edited[idx])) {
                    dbgPrintf(" *       (%s)\n", origBuf);
                } else {
                    dbgPrintf("         (%s)\n", origBuf);
                }
                dbgPrintf("anm_andKF(%s)\n", buf);
                break;
            }
            dbgPrintf("FLAG :\n", chrGetAttackFlagName(sel));
            {
                s32 bit;
                for (bit = 0; bit < 32; bit++) {
                    if (bit != 0 && bit % 8 == 0) {
                        dbgPrintf("\n");
                    }
                    if (bit == sel) {
                        dbgSetColor(0xFF, 0xFF, 0, 0xFF);
                        dbgPrintf("%7s ", chrGetAttackFlagName(bit));
                    } else {
                        dbgSetColor(0xFF, 0xFF, 0xFF, 0xFF);
                        dbgPrintf("%7s ", chrGetAttackFlagName(bit));
                    }
                }
            }
            dbgPrintf("\n");
            dbgSetPos(0, 0, 1);
            dbgSetCharSize(12.0f, 12.0f);
            dbgSetColor(0xFF, 0xFF, 0xFF, 0xFF);
            frameDraw();
            frameWait();
            padUpdate();
        }
    }
}

void fxSendClear(Chr *unused0) {
    sysWork.msg = 0x3E9;
    taskSendAll(0x800);
}

void fxSendBeastEnd(Chr *chr, s32 unused1) {
    sysWork.msgPtrs[0] = chr;
    sysWork.msgPtrs[1] = modelGetMappedJointMtx(chr->motion, chr->model, 5);
    sysWork.msgTarget = 0;
    sysWork.msg = 0x10;
    taskSendList(0x10, 0x800, 1);
}
