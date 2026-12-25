/* 0x8002E124-0x8002FD08. Original file name unknown; boundaries from constant pools. */
#include "common.h"

extern void textPutPos(s16, s16);
extern void textPutSizeDepth(u8, u8, u8);
extern void textPutColor(u32);
extern void textPutStringPtr(u32);
typedef struct UnkE {
    char pad0[0x8];
    int animFlags;
    char pad1[0x10];
    int animDelay;
    int loopCount;
    int posTime;
    char pad2[0x24];
    int x;
    int destX;
    int y;
    int destY;
    char pad3[0x8];
    int w;
    char pad4[4];
    int h;
} UnkE;
typedef struct UnkD {
    char pad[0x88];
    UnkE* a;
    UnkE* b;
    UnkE* c;
    UnkE* d;
    UnkE* e;
    UnkE* f;
} UnkD;
typedef struct F164Ctx { u8 pad0[0x10]; u8 *ents[0x17]; u8 pad6C[0xC4 - 0x6C]; u8 *pC4; u8 *pC8; u8 padCC[0xD8 - 0xCC]; s32 start; s32 firstSlot; u8 padE0[4]; s32 fE4; } F164Ctx;
typedef struct TblEnt8C { u8 pad[0x30]; u8 a, b, c, d; } TblEnt8C;
s32 taskSendAll(s32 n);
s32 sndRequest(s32, s32, s32, s32);
typedef struct GSt { s32 pad0[4]; s32 mode; u8 pad14[0x40]; s32 playerMax; } GSt;
extern GSt gameWork;
extern s32 txgLoad(s32, s32);
extern s32 aramFileSetCacheFlags(s32);
extern s32 packOpen(void *, s32);
extern s32 packClose(s32);
extern s32 texIdSet(s32, s32);
void *scrCreate(s32 arg0, s32 arg1, s32 arg2);
extern s32 strlen(const char *);
extern s32 dbgPrintf(const char *, ...);
extern u8 sysWork[];
extern s16 optionData[];
extern char lbl_8017E350[];
void taskRun(void *arg0);
s32 taskSendAll(s32 arg0);
s32 dbgPrintf(const char *fmt, ...);
s32 aramFileSetCacheFlags(s32 arg0);
s32 packOpen(void *arg0, s32 flags);
s32 packClose(s32 arg0);
s32 txgLoad(s32 arg0, s32 arg1);
extern s16 optionData[];
extern s32 rankingFind(void *, s32);
void *scrCreate(s32, s32, s32);
s32 gameSaveRanking(s32 arg0, u8 *arg1);
extern void fightCreate(void);
extern void fightCreate();
void fightSend(s32);
extern u8 padStates[];
extern s32 taskSendAll(s32);
void *nameEntryCreate(void *arg0, s32 arg1) {
    extern s32 nameEntryCur;
    s32 t;
    u8 *p;

    aramFileSetCacheFlags(0x2000);
    t = packOpen("fpack/game0002.fpk", 0);
    texIdSet(txgLoad((s32)"game/0140.txg", 0x800), 0x6D);
    packClose(t);
    aramFileSetCacheFlags(0);
    p = scrCreate((s32)"game/entry00", 5, 0);
    if (p != NULL) {
        *(s32 *)(*(u8 **)(p + 0x18) + 0x68) = arg1;
    }
    nameEntryCur = (s32)arg0;
    return p;
}

s32 nameEntryInit(u8 *arg0, u8 *arg1) {
    extern s32 rankingFind(void *);
    extern void nameEntryInitSprites(void *, u8 *);
    extern u8 *nameEntryCur;
    u8 *p = arg1;
    *(s32 *)(arg0 + 0xCC) = 0;
    *(s32 *)(arg0 + 0xD0) = 0;
    *(s32 *)(arg0 + 0xD4) = 0;
    *(s32 *)(arg0 + 0xD8) = 0x1D;
    *(s32 *)(arg0 + 0xDC) = 0;
    *(s32 *)(arg0 + 0xE0) = 0;
    *(s32 *)(arg0 + 0xE4) = 0;
    *(s32 *)(arg0 + 0xF8) = 0;
    arg0[0xFC] = 0x20;
    arg0[0xFD] = 0x20;
    arg0[0xFE] = 0x20;
    arg0[0xFF] = 0;
    *(s32 *)(arg0 + 0xE8) = *(s32 *)(nameEntryCur + 0x3C);
    *(s32 *)(arg0 + 0xEC) = *(s32 *)(nameEntryCur + 0x48);
    *(s32 *)(arg0 + 0xF0) = *(s32 *)(nameEntryCur + 0x58);
    *(s32 *)(arg0 + 0xF4) = rankingFind(nameEntryCur);
    nameEntryInitSprites(arg0, p + 0);
    return 0;
}

typedef struct ResultEnt {
    u8 pad0[4];
    u32 flags;
    u32 animFlags;
    u8 padC[0x10];
    s32 animDelay;
    u8 pad20[4];
    s32 posTime;
    s32 colorTime;
    u8 pad2C[0xC];
    s32 scaleTime;
    u8 pad3C[0x10];
    s32 x;
    s32 destX;
    u8 pad54[4];
    s32 destY;
    s32 color;
    s32 destColor;
    s32 w;
    u8 pad68[0x74];
    s32 text;
    s16 texId;
    u8 padE2[6];
    u8 tex;
    u8 image;
    u8 palette;
    u8 padEB[5];
    f32 scale;
    f32 destScale;
} ResultEnt;
typedef struct ResultCtx {
    ResultEnt *a;
    ResultEnt *b;
    ResultEnt *c;
    ResultEnt *d;
    ResultEnt *list[0x17];
    ResultEnt *g;
    ResultEnt *h;
    ResultEnt *i;
    ResultEnt *j[3];
    u8 pad84[0xCC - 0x84];
    u32 flags;
    u8 padD0[8];
    s32 start;
    s32 firstSlot;
    s32 fE0;
    u8 padE4[0x10];
    s32 rank;
    s32 position;
    u8 fFC[4];
} ResultCtx;
typedef struct ResultCol {
    u8 r, g, b, a;
} ResultCol;

/* name entry wheel: characters, their texture cells, and the depth and scale of the 0x17 visible slots
   (0x801788C8 in the original) */
const char nameChars[0x30] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789.,\xA5!?-/ ";
const ResultCol nameGlyphs[0x2D] = {
    { 'g', 0, 0x0A, 0 }, { 'g', 0, 0x0B, 0 }, { 'g', 0, 0x0C, 0 }, { 'g', 0, 0x0D, 0 }, { 'g', 0, 0x0E, 0 },
    { 'g', 0, 0x0F, 0 }, { 'g', 0, 0x10, 0 }, { 'g', 0, 0x11, 0 }, { 'g', 0, 0x12, 0 }, { 'g', 0, 0x13, 0 },
    { 'g', 0, 0x14, 0 }, { 'g', 0, 0x15, 0 }, { 'g', 0, 0x16, 0 }, { 'g', 0, 0x17, 0 }, { 'g', 0, 0x18, 0 },
    { 'g', 0, 0x19, 0 }, { 'g', 0, 0x1A, 0 }, { 'g', 0, 0x1B, 0 }, { 'g', 0, 0x1C, 0 }, { 'g', 0, 0x1D, 0 },
    { 'g', 0, 0x1E, 0 }, { 'g', 0, 0x1F, 0 }, { 'g', 0, 0x20, 0 }, { 'g', 0, 0x21, 0 }, { 'g', 0, 0x22, 0 },
    { 'g', 0, 0x23, 0 }, { 'g', 0, 0x00, 0 }, { 'g', 0, 0x01, 0 }, { 'g', 0, 0x02, 0 }, { 'g', 0, 0x03, 0 },
    { 'g', 0, 0x04, 0 }, { 'g', 0, 0x05, 0 }, { 'g', 0, 0x06, 0 }, { 'g', 0, 0x07, 0 }, { 'g', 0, 0x08, 0 },
    { 'g', 0, 0x09, 0 }, { 'g', 3, 0x00, 0 }, { 'g', 3, 0x01, 0 }, { 'g', 3, 0x02, 0 }, { 'g', 0, 0x24, 0 },
    { 'g', 0, 0x25, 0 }, { 'g', 0, 0x26, 0 }, { 'g', 3, 0x04, 0 }, { 'g', 0, 0xFF, 0 }, { 'm', 1, 0x00, 0 },
};
const s32 nameSlotZ[0x17] = {
    0, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, 0,
};
const f32 nameSlotScale[0x17] = {
    0.3f, 0.3f, 0.4f, 0.4f, 0.5f, 0.5f, 0.6f, 0.6f, 0.7f, 0.7f, 0.8f, 0.8f,
    0.9f, 0.9f, 1.0f, 1.0f, 1.5f, 1.0f, 1.0f, 0.9f, 0.9f, 0.8f, 0.8f,
};

/* letter n places after start on the wheel of 0x2D letters */
#define WHEEL_LETTER(start, n) ((start) + (n) > 0x2C ? (start) + (n) - 0x2D : (start) + (n))

s32 nameEntryScroll(ResultCtx *arg0) {
    ResultEnt *o;
    s32 idx;
    s32 i;

    if (arg0->flags & 1) {
        arg0->firstSlot--;
        arg0->start--;
        if (arg0->firstSlot < 0) {
            arg0->firstSlot = 0x16;
        }
        if (arg0->start < 0) {
            arg0->start = 0x2C;
        }
        if (arg0->start == 0x1C) {
            arg0->flags &= ~1;
            arg0->flags |= 4;
        }
        for (i = 0; i < 0x17; i++) {
            idx = arg0->firstSlot + i;
            if (idx > 0x16) {
                idx -= 0x17;
            }
            o = arg0->list[idx];
            o->destX = (o->w * i - o->w) << 16;
            o->destY = 0x018C0000;
            o->destColor = nameSlotZ[i];
            o->destScale = nameSlotScale[i];
            o->scaleTime = 3;
            o->colorTime = 3;
            o->posTime = 3;
            o->animFlags |= 0x16;
            if (i == 0) {
                idx = arg0->start;
                o->texId = nameGlyphs[idx].r;
                o->tex = nameGlyphs[idx].g;
                o->image = nameGlyphs[idx].b;
                o->palette = nameGlyphs[idx].a;
                if (o->image == 0xFF) {
                    o->flags |= 0x10000;
                } else {
                    o->flags &= ~0x10000;
                }
            }
        }
        arg0->fE0 = 3;
        *(s32 *)(sysWork + 0x60) = 4;
        taskSendAll(0x10000);
    } else if (arg0->flags & 2) {
        arg0->firstSlot++;
        arg0->start++;
        if (arg0->firstSlot > 0x16) {
            arg0->firstSlot = 0;
        }
        if (arg0->start > 0x2C) {
            arg0->start = 0;
        }
        if (arg0->start == 0x1C) {
            arg0->flags &= ~2;
            arg0->flags |= 4;
        }
        for (i = 0; i < 0x17; i++) {
            idx = arg0->firstSlot + i;
            if (idx > 0x16) {
                idx -= 0x17;
            }
            o = arg0->list[idx];
            o->destX = (o->w * i - o->w) << 16;
            o->destY = 0x018C0000;
            o->destColor = nameSlotZ[i];
            o->destScale = nameSlotScale[i];
            o->scaleTime = 3;
            o->colorTime = 3;
            o->posTime = 3;
            o->animFlags |= 0x16;
            if (i == 0x16) {
                idx = WHEEL_LETTER(arg0->start, 0x16);
                o->texId = nameGlyphs[idx].r;
                o->tex = nameGlyphs[idx].g;
                o->image = nameGlyphs[idx].b;
                o->palette = nameGlyphs[idx].a;
                if (o->image == 0xFF) {
                    o->flags |= 0x10000;
                } else {
                    o->flags &= ~0x10000;
                }
            }
        }
        arg0->fE0 = 3;
        *(s32 *)(sysWork + 0x60) = 5;
        taskSendAll(0x10000);
    }
    return 0;
}

extern s32 nameEntryCur;
extern void *fightLightCreate(u8 *, s32);
extern s32 nameEntryInput();
extern s32 nameEntryFinish(u8 *);
extern s32 gameSaveRanking(s32, u8 *);
extern s32 nameEntryMoveLetters(F164Ctx *, s32);
extern s32 nameEntryScroll();
extern s32 nameEntryShowLetter(void *, s32);
extern u8 lbl_801788C8[];
extern f32 lbl_802004F4;
extern f32 lbl_802004F8;
s32 nameEntryPutLetter(u8 *arg0, s32 arg1) {
    s32 t = *(s32 *)(arg0 + 0xD8);
    s32 w = t + 0x10;
    s32 v;
    if (w > 0x2C) {
        v = t - 0x1D;
    } else {
        v = w;
    }
    if (v == 0x2C) {
        nameEntryFinish(arg0);
        gameSaveRanking(nameEntryCur, arg0 + 0xFC);
        return 1;
    }
    if (*(s32 *)(arg0 + 0xF8) == 3) {
        if (v < 0x16) {
            *(u32 *)(arg0 + 0xCC) |= 1;
        } else {
            *(u32 *)(arg0 + 0xCC) |= 2;
        }
        return 0;
    }
    return 0;
}

typedef struct PadInput8002E64C {
    u8 pad0[0x20];
    u32 repeat;
    u32 held;
    u32 pressed;
    u8 pad2C[0x14];
} PadInput8002E64C;

s32 nameEntryInput(u8 *arg0, s32 arg1) {
    PadInput8002E64C *pad;
    s32 idx;
    s32 res = 0;
    u32 flags = *(u32 *)(arg0 + 0xCC);
    u32 in;

    idx = *(s16 *)((u8 *)nameEntryCur + 4);
    if (flags & 3) {
        nameEntryScroll(arg0, arg1);
        return 0;
    }
    if (!(flags & 4)) {
        if (*(s32 *)(arg0 + 0xE4) == 0) {
            pad = (PadInput8002E64C *)padStates;
            pad += idx;
            in = pad->repeat;
            if (in & 0x40001) {
                sndRequest(0x300, 0, 0x7F00, 0);
                *(s32 *)(arg0 + 0xDC) = *(s32 *)(arg0 + 0xDC) - 1;
                *(s32 *)(arg0 + 0xD8) = *(s32 *)(arg0 + 0xD8) - 1;
                if (*(s32 *)(arg0 + 0xDC) < 0) {
                    *(s32 *)(arg0 + 0xDC) = 0x16;
                }
                if (*(s32 *)(arg0 + 0xD8) < 0) {
                    *(s32 *)(arg0 + 0xD8) = 0x2C;
                }
                nameEntryMoveLetters((F164Ctx *)arg0, 1);
            } else if (in & 0x80002) {
                sndRequest(0x300, 0, 0x7F00, 0);
                *(s32 *)(arg0 + 0xDC) = *(s32 *)(arg0 + 0xDC) + 1;
                *(s32 *)(arg0 + 0xD8) = *(s32 *)(arg0 + 0xD8) + 1;
                if (*(s32 *)(arg0 + 0xDC) > 0x16) {
                    *(s32 *)(arg0 + 0xDC) = 0;
                }
                if (*(s32 *)(arg0 + 0xD8) > 0x2C) {
                    *(s32 *)(arg0 + 0xD8) = 0;
                }
                nameEntryMoveLetters((F164Ctx *)arg0, 0);
            }
        } else {
            *(s32 *)(arg0 + 0xE4) = *(s32 *)(arg0 + 0xE4) - 1;
        }
    }
    pad = (PadInput8002E64C *)padStates;
    pad += idx;
    in = pad->pressed;
    if (in & 0x100) {
        if (*(s32 *)(arg0 + 0xF8) < 4) {
            sndRequest(0x300, 1, 0x7F00, 0);
            *(s32 *)(arg0 + 0xF8) = *(s32 *)(arg0 + 0xF8) + 1;
            if (nameEntryPutLetter(arg0, arg1) != 0) {
                res = 1;
            } else {
                nameEntryShowLetter(arg0, 1);
                res = 0;
            }
        }
    } else if (in & 0x200) {
        if (*(s32 *)(arg0 + 0xF8) > 0) {
            sndRequest(0x300, 3, 0x7F00, 0);
            *(s32 *)(arg0 + 0xF8) = *(s32 *)(arg0 + 0xF8) - 1;
            nameEntryShowLetter(arg0, 0);
        }
        if (*(u32 *)(arg0 + 0xCC) & 4) {
            *(u32 *)(arg0 + 0xCC) &= ~4;
        }
    }
    return res;
}

extern s32 nameEntryClose(u8 *);
s32 nameEntryUpdate(u8 *arg0, s32 arg1) {
    s32 r = 1;
    if (*(s32 *)(arg0 + 0xE0) != 0) {
        *(s32 *)(arg0 + 0xE0) = *(s32 *)(arg0 + 0xE0) - 1;
        return 1;
    }
    switch (*(s32 *)(arg0 + 0xD0)) {
    case 0:
        if (nameEntryInput(arg0, arg1) != 0) {
            *(s32 *)(arg0 + 0xD0) = *(s32 *)(arg0 + 0xD0) + 1;
        }
        break;
    case 1:
        nameEntryClose(arg0);
        *(s32 *)(arg0 + 0xD0) = *(s32 *)(arg0 + 0xD0) + 1;
        break;
    case 2:
        r = 0;
        break;
    }
    return r;
}

extern char lbl_801FDF08, lbl_801FDF10, lbl_801FDF14, lbl_801FDF1C, lbl_801FDF24;
extern void textPutPos(s16, s16);
extern void textPutSizeDepth(u8, u8, u8);
extern void textPutColor(u32);
extern void textPutStringPtr(u32);
s32 nameEntryDrawHelp(void) {
    s32 pad[2];
    textPutPos(0x60, 0x1AE);
    textPutSizeDepth(0x10, 0x10, 0);
    textPutColor(-0x7F01);
    textPutStringPtr((u32)&lbl_801FDF08);
    textPutPos(0xC8, 0x1AE);
    textPutSizeDepth(0x10, 0x10, 0);
    textPutColor(0x40FF40FF);
    textPutStringPtr((u32)&lbl_801FDF10);
    textPutPos(0xE0, 0x1B2);
    textPutSizeDepth(0xC, 0xC, 0);
    textPutColor(0x40FF40FF);
    textPutStringPtr((u32)&lbl_801FDF14);
    textPutPos(0x148, 0x1AE);
    textPutSizeDepth(0x10, 0x10, 0);
    textPutColor(-0x7F01);
    textPutStringPtr((u32)&lbl_801FDF1C);
    textPutPos(0x1C0, 0x1AE);
    textPutSizeDepth(0x10, 0x10, 0);
    textPutColor(0xFF4040FF);
    textPutStringPtr((u32)&lbl_801FDF24);
    textPutPos(0x1D8, 0x1B2);
    textPutSizeDepth(0xC, 0xC, 0);
    textPutColor(0xFF4040FF);
    textPutStringPtr((u32)&lbl_801FDF14);
    return 0;
}

s32 fn_8002EA94(void) {
    return 0;
}

/* result screen texts: game mode, headline per mode, rank */
char *lbl_8017E39C[4] = { "ARCADE", "VERSUS", "SURVIVAL", "TIME ATTACK" };
char *lbl_8017E3D8[4] = { "TIME TO FINISH", "TOTAL WIN ", "STAGES CLEARED", "TIME TO FINISH" };
char *lbl_8017E3E8[10] = {
    " 1st", " 2nd", " 3rd", " 4th", " 5th", " 6th", " 7th", " 8th", " 9th", "10th",
};

s32 sprintf(char *s, const char *fmt, ...);

/* splits a frame count (60 per second) into minutes, seconds and hundredths */
static inline void frames_to_time(s32 frames, s32 *min, s32 *sec, s32 *centi) {
    *centi = frames % 60;
    *centi = *centi * 100 / 60;
    frames /= 60;
    *sec = frames % 60;
    frames /= 60;
    *min = frames;
}

#pragma push
#pragma auto_inline off
char *nameEntryFormatResult(void *arg0, s32 arg1) {
    static char buf[16];
    s32 min, sec, centi;
    switch (arg1) {
    case 3:
    case 0:
        frames_to_time(*(s32 *)((char *)arg0 + 0xF0), &min, &sec, &centi);
        sprintf(buf, "%02d'%02d\"%02d", min, sec, centi);
        break;
    case 1:
        sprintf(buf, "%d WIN", *(s32 *)((char *)arg0 + 0xE8));
        break;
    case 2:
        if (*(s32 *)((char *)arg0 + 0xEC) > 1) {
            sprintf(buf, "%2d STAGES", *(s32 *)((char *)arg0 + 0xEC));
        } else {
            sprintf(buf, "%2d STAGE", *(s32 *)((char *)arg0 + 0xEC));
        }
        break;
    }
    return buf;
}
#pragma pop

extern char* lbl_8017E39C[];
extern char* lbl_8017E3D8[];
int nameEntrySetSizes(UnkD* p, int idx) {
    UnkE* e;
    int n;
    int m;
    n = (strlen(lbl_8017E39C[idx]) / 2) << 5;
    e = p->a;
    e->w = n;
    e->h = 0x20;
    e->x = ((e->w / 2) + 0x20) << 16;
    e->y = 0xFFE00000;
    e->destX = e->x;
    e->destY = 0x300000;
    e->posTime = 0x32;
    e->animFlags |= 0x02000000;
    e->animDelay = 0x32;
    e = p->b;
    e->w = -n;
    e->h = 0x20;
    m = e->w;
    e->x = (((-m / 2) - m) + 0x20) << 16;
    e->y = 0xFFE00000;
    e->destX = e->x;
    e->destY = 0x300000;
    e->posTime = 0x32;
    e->animFlags |= 0x02000000;
    e->animDelay = 0x32;
    e = p->c;
    e->w = 0x48;
    e->h = 0x20;
    e->x = ((e->w / 2) + 0x20) << 16;
    e->y = 0xFFE00000;
    e->destX = e->x;
    e->destY = 0x600000;
    e->posTime = 0x32;
    e->animFlags |= 0x02000000;
    e->animDelay = 0x32;
    e = p->d;
    e->w = -0x48;
    e->h = 0x20;
    m = e->w;
    e->x = (((-m / 2) - m) + 0x20) << 16;
    e->y = 0xFFE00000;
    e->destX = e->x;
    e->destY = 0x600000;
    e->posTime = 0x32;
    e->animFlags |= 0x02000000;
    e->animDelay = 0x32;
    n = (strlen(lbl_8017E3D8[idx]) / 2) * 0xC;
    e = p->e;
    e->w = n;
    e->h = 0x20;
    e->x = ((e->w / 2) + 0x20) << 16;
    e->y = 0xFFE00000;
    e->destX = e->x;
    e->destY = 0xB00000;
    e->posTime = 0x32;
    e->animFlags |= 0x02000000;
    e->animDelay = 0x32;
    e = p->f;
    e->w = -n;
    e->h = 0x20;
    m = e->w;
    e->x = (((-m / 2) - m) + 0x20) << 16;
    e->y = 0xFFE00000;
    e->destX = e->x;
    e->destY = 0xB00000;
    e->posTime = 0x32;
    e->animFlags |= 0x02000000;
    e->animDelay = 0x32;
    return 0;
}

typedef struct EE2CEnt {
    u8 pad0[4];
    u32 flags;
    u32 animFlags;
    u8 padC[0x10];
    s32 animDelay;
    u8 pad20[8];
    s32 colorTime;
    u8 pad2C[0xC];
    s32 scaleTime;
    u8 pad3C[0x10];
    s32 x;
    u8 pad50[0xC];
    s32 color;
    s32 destColor;
    s32 w;
    u8 pad68[0x74];
    s32 text;
    s16 texId;
    u8 padE2[6];
    u8 tex;
    u8 image;
    u8 palette;
    u8 padEB[5];
    f32 scale;
    f32 destScale;
} EE2CEnt;
typedef struct EE2CCtx {
    EE2CEnt *a;
    EE2CEnt *b;
    EE2CEnt *c;
    EE2CEnt *d;
    EE2CEnt *list[0x17];
    EE2CEnt *g;
    EE2CEnt *h;
    EE2CEnt *i;
    EE2CEnt *j[3];
    u8 pad84[0xD8 - 0x84];
    s32 start;
    s32 firstSlot;
    s32 fE0;
    u8 padE4[0x10];
    s32 rank;
    s32 position;
    u8 name[4];
} EE2CCtx;
typedef ResultCol EE2CCol;
typedef struct EE2CTbl {
    u8 pad0[0x30];
    EE2CCol col[0x2D];
    s32 x[0x17];
    f32 y[0x17];
} EE2CTbl;

/* wraps a position on the wheel of 0x2D letters */
static inline s32 wrapLetter(s32 idx) {
    if (idx > 0x2C) {
        idx -= 0x2D;
    }
    return idx;
}

/* letter shown in a slot of the wheel, which holds 0x2D letters */
static inline s32 getSlotLetter(EE2CCtx *ctx, s32 slot) {
    return wrapLetter(ctx->start + slot);
}

/* centres a text on x, half of x further right */
static inline void setTextPosX(EE2CEnt *e, s32 x) {
    x += x / 2;
    x += e->w;
    e->x = (x + 0x20) << 16;
}

#pragma push
#pragma auto_inline off
s32 nameEntryInitSprites(EE2CCtx *arg0, s32 arg1) {
    EE2CEnt *e;
    s32 w;
    s32 idx;
    int k;

    e = arg0->a;
    e->text = (s32)lbl_8017E39C[arg1];
    e = arg0->b;
    e->text = (s32)lbl_8017E3E8[arg0->rank];
    e = arg0->c;
    e->text = (s32)lbl_8017E3D8[arg1];
    e = arg0->d;
    e->text = (s32)nameEntryFormatResult(arg0, arg1);
    {
        EE2CEnt *o;
        int i;
        for (i = 0; i < 0x17; i++) {
            idx = getSlotLetter(arg0, i);
            o = arg0->list[i];
            o->x = (o->w * i - o->w) << 16;
            o->color = 0;
            o->destColor = nameSlotZ[i];
            o->scale = 1.0f;
            o->destScale = nameSlotScale[i];
            o->texId = nameGlyphs[idx].r;
            o->tex = nameGlyphs[idx].g;
            o->image = nameGlyphs[idx].b;
            o->palette = nameGlyphs[idx].a;
            o->scaleTime = 0x32;
            o->colorTime = 0x32;
            o->animFlags |= 0x14;
            o->animDelay = 0x32;
            if (o->image == 0xFF) {
                o->flags |= 0x10000;
            } else {
                o->flags &= ~0x10000;
            }
        }
    }
    e = arg0->g;
    e->x = (e->w + 0x20) << 16;
    e = arg0->h;
    setTextPosX(e, e->w);
    e = arg0->i;
    setTextPosX(e, e->w * 2);
    for (k = 0; k < 3; k++) {
        if (k == arg0->position) {
            w = -1;
        } else {
            w = -0xE0;
        }
        e = arg0->j[k];
        setTextPosX(e, e->w * k);
        e->destColor = w;
        e->colorTime = 0x32;
        e->animFlags |= 4;
        e->animDelay = 0x32;
    }
    nameEntrySetSizes((UnkD *)arg0, arg1);
    arg0->fE0 = 0x64;
    *(s32 *)(sysWork + 0x60) = 0;
    taskSendAll(0x10000);
    return 0;
}
#pragma pop
s32 nameEntryMoveLetters(F164Ctx *arg0, s32 arg1) {
    extern u8 lbl_801788C8[];
    extern u8 sysWork[];
    extern void taskSendAll(s32);
    s32 *var_r6 = (s32 *)(lbl_801788C8 + 0xE4);
    f32 *var_r7 = (f32 *)(lbl_801788C8 + 0x140);
    u8 *e;
    s32 i;
    s32 idx;
    s32 d8;
    u8 *t;
    u8 *a;

    for (i = 0; i < 0x17; i++) {
        s32 v;
        idx = arg0->firstSlot + i;
        if (idx > 0x16) {
            idx -= 0x17;
        }
        e = arg0->ents[idx];
        v = *(s32 *)(e + 0x64);
        *(s32 *)(e + 0x50) = (v * i - v) << 16;
        *(s32 *)(e + 0x58) = 0x018C0000;
        *(s32 *)(e + 0x60) = *var_r6;
        *(f32 *)(e + 0xF4) = *var_r7;
        *(s32 *)(e + 0x38) = 6;
        *(s32 *)(e + 0x28) = 6;
        *(s32 *)(e + 0x24) = 6;
        *(s32 *)(e + 8) |= 0x16;
        if (i == 0x16 && arg1 == 0) {
            d8 = arg0->start;
            idx = d8 + 0x16;
            if (idx > 0x2C) {
                idx = d8 - 0x17;
            }
            t = lbl_801788C8 + idx * 4;
            *(s16 *)(e + 0xE0) = t[0x30];
            e[0xE8] = t[0x31];
            e[0xE9] = t[0x32];
            e[0xEA] = t[0x33];
            if (e[0xE9] == 0xFF) {
                *(s32 *)(e + 4) |= 0x10000;
            } else {
                *(s32 *)(e + 4) &= 0xFFFEFFFF;
            }
        } else if (i == 0 && arg1 == 1) {
            t = lbl_801788C8 + arg0->start * 4;
            *(s16 *)(e + 0xE0) = t[0x30];
            e[0xE8] = t[0x31];
            e[0xE9] = t[0x32];
            e[0xEA] = t[0x33];
            if (e[0xE9] == 0xFF) {
                *(s32 *)(e + 4) |= 0x10000;
            } else {
                *(s32 *)(e + 4) &= 0xFFFEFFFF;
            }
        }
        var_r6++;
        var_r7++;
    }
    if (arg1 != 0) {
        a = arg0->pC4;
        *(s32 *)(a + 0x68) = *(s32 *)(a + 0x64);
        *(s32 *)(a + 0x64) = 0x40;
        *(s32 *)(a + 0x3C) = 6;
        *(s32 *)(a + 8) |= 0x20;
    } else {
        a = arg0->pC8;
        *(s32 *)(a + 0x68) = *(s32 *)(a + 0x64);
        *(s32 *)(a + 0x64) = -0x40;
        *(s32 *)(a + 0x3C) = 6;
        *(s32 *)(a + 8) |= 0x20;
    }
    arg0->fE4 = 6;
    *(s32 *)(sysWork + 0x60) = 1;
    taskSendAll(0x10000);
    return 0;
}

s32 nameEntryShowLetter(void *a0, s32 arg1) {
    EE2CCtx *arg0 = a0;
    EE2CTbl *tbl = (EE2CTbl *)lbl_801788C8;
    EE2CEnt *e;
    s32 w;
    s32 idx;
    s32 v;
    int i;

    if (arg1 != 0) {
        for (i = 0; i < 3; i++) {
            if (i == arg0->position) {
                w = -1;
            } else {
                w = -0xE0;
            }
            e = arg0->j[i];
            e->destColor = w;
            e->colorTime = 0x12;
            e->animFlags |= 4;
        }
        v = arg0->start + 0x10;
        if (v > 0x2C) {
            idx = arg0->start - 0x1D;
        } else {
            idx = v;
        }
        e = (&arg0->g)[arg0->position - 1];
        e->texId = tbl->col[idx].r;
        e->tex = tbl->col[idx].g;
        e->image = tbl->col[idx].b;
        e->palette = tbl->col[idx].a;
        e->color = -0x100;
        e->destColor = -1;
        e->scale = 2.5f;
        e->destScale = 1.2f;
        e->scaleTime = 0x12;
        e->colorTime = 0x12;
        e->animFlags |= 0x14;
        if (e->image == 0xFF) {
            e->flags |= 0x10000;
        } else {
            e->flags &= ~0x10000;
        }
        arg0->name[arg0->position - 1] = tbl->pad0[idx];
        arg0->fE0 = 6;
        *(s32 *)(sysWork + 0x60) = 2;
        taskSendAll(0x10000);
    } else {
        for (i = 0; i < 3; i++) {
            if (i == arg0->position) {
                w = -1;
            } else {
                w = -0xE0;
            }
            e = arg0->j[i];
            e->destColor = w;
            e->colorTime = 0x12;
            e->animFlags |= 4;
        }
        e = (&arg0->g)[arg0->position];
        e->destColor = -0x100;
        e->colorTime = 0x12;
        e->animFlags |= 4;
        arg0->name[arg0->position] = 0x20;
        arg0->fE0 = 6;
        *(s32 *)(sysWork + 0x60) = 3;
        taskSendAll(0x10000);
    }
    return 0;
}

extern u8 lbl_801788C8[];
extern f32 lbl_802004F4;
extern f32 lbl_802004F8;
extern s32 fn_8003E2E0(void *);
s32 nameEntryFinish(u8 *o) {
    s32 pad[2];
    u8 *tbl = lbl_801788C8;
    u8 *t;
    t = *(u8 **)(o + 0x78); *(s32 *)(t + 0x60) = -0xE0; *(s32 *)(t + 0x28) = 0x12; *(u32 *)(t + 8) |= 4;
    t = *(u8 **)(o + 0x7c); *(s32 *)(t + 0x60) = -0xE0; *(s32 *)(t + 0x28) = 0x12; *(u32 *)(t + 8) |= 4;
    t = *(u8 **)(o + 0x80); *(s32 *)(t + 0x60) = -0xE0; *(s32 *)(t + 0x28) = 0x12; *(u32 *)(t + 8) |= 4;
    if (fn_8003E2E0(o + 0xFC) != 0) {
        u8 *q = o;
        s32 *ip = (s32 *)(tbl + 0x19c);
        int i;
        for (i = 0; i < 3; i++) {
            TblEnt8C *e;
            u8 *t2 = *(u8 **)(q + 0x6c);
            q += 4;
            e = (TblEnt8C *)(tbl + *ip * 4);
            *(s16 *)(t2 + 0xE0) = e->a;
            e = (TblEnt8C *)(tbl + *ip * 4);
            *(u8 *)(t2 + 0xE8) = e->b;
            e = (TblEnt8C *)(tbl + *ip * 4);
            *(u8 *)(t2 + 0xE9) = e->c;
            e = (TblEnt8C *)(tbl + *ip++ * 4);
            *(u8 *)(t2 + 0xEA) = e->d;
            *(s32 *)(t2 + 0x5C) = -0x80;
            *(s32 *)(t2 + 0x60) = -1;
            *(f32 *)(t2 + 0xF0) = 2.5f;
            *(f32 *)(t2 + 0xF4) = 1.2f;
            *(s32 *)(t2 + 0x38) = 0x12;
            *(s32 *)(t2 + 0x28) = 0x12;
            *(u32 *)(t2 + 8) |= 0x14;
            *(u32 *)(t2 + 4) &= 0xFFFEFFFF;
        }
    }
    *(s32 *)(o + 0xE0) = 0x12;
    *(s32 *)(sysWork + 0x60) = 6;
    taskSendAll(0x10000);
    return 0;
}

extern s32 roundInit(u8 *, s32);
s32 nameEntryClose(u8 *arg0) {
    *(s32 *)(arg0 + 0xE0) = 0x32;
    *(s32 *)(sysWork + 0x60) = 7;
    taskSendAll(0x10000);
    return 0;
}

extern void cpuUpdateLevel(s32, s32);
extern void fn_8003B7E0(u8 *, s32);
s32 roundInit(u8 *arg, s32 b) {
    u32 *a = (u32 *)arg;
    s32 *st = &gameWork.mode;
    s32 *p68c;
    s32 m;
    s32 s0, s1;
    if (*st == 2 || *st == 9 || (u32)(*st - 5) <= 2) {
        cpuUpdateLevel(0, a[6]);
    }
    p68c = (s32 *)((u8 *)&gameWork + 0x68C);
    if (*p68c != 0 && (*(u32 *)((u8 *)optionData + 0x54) & 0x200)) {
        *(s32 *)((u8 *)&gameWork + 0x50) = 0xFF;
    }
    m = a[0] & 0x400000;
    a[0] = 0;
    if (b == 0 || m != 0) {
        a[0] |= 0x400000;
    }
    if (*st == 7) {
        a[0] |= 0x80000;
    } else {
        s0 = (*(s16 *)((u8 *)&gameWork + 0xAA) == 2);
        s1 = (*(s16 *)((u8 *)&gameWork + 0x21A) == 2);
        if (*(s16 *)((u8 *)&gameWork + 0xAA) == 2) {
            a[0] |= 0x20;
        }
        if (s1) {
            a[0] |= 0x40;
        }
        if (s0 && !s1) {
            a[0] |= 0x10000;
        }
        if (!s0 && s1) {
            a[0] |= 0x20000;
        }
        if (s0 && s1) {
            a[0] |= 0x40000;
        }
        if (!s0 && !s1) {
            a[0] |= 0x80000;
        }
    }
    if ((s32)(a[6] + 1) >= *(s32 *)((u8 *)&gameWork + 0x58) * 2 - 1) {
        a[0] |= 0x100000;
    }
    if ((s32)a[6] < 0) {
        a[0] |= 0x200000;
    }
    if (s0) {
        fn_8003B7E0((u8 *)&gameWork + 0xA4, 0);
    }
    if (s1) {
        fn_8003B7E0((u8 *)&gameWork + 0x214, 0);
    }
    switch (*(u32 *)((u8 *)&gameWork + 0x60)) {
    case 0: a[4] = 0x4B0; break;
    case 1: a[4] = 0x960; break;
    case 2: a[4] = 0xE10; break;
    case 3: a[4] = 0x1518; break;
    case 4: a[4] = -1; break;
    case 5: a[4] = 0x3C; break;
    case 6: a[4] = -1; break;
    }
    if (*st == 5) {
        a[4] = 0xE10;
    }
    if (*p68c != 0 && (*(u32 *)((u8 *)optionData + 0x54) & 0x2000)) {
        a[4] = -1;
    }
    if (*st != 4) {
        a[7] = *(u32 *)((u8 *)&gameWork + 0x50);
    }
    a[8] = *(u32 *)((u8 *)&gameWork + 0x68);
    if (*st == 6) {
        a[4] = 0xE10;
    }
    return 0;
}

void fightInit(u8 *arg0, s32 arg1) {
    *(s32 *)(arg0 + 4) = 0;
    *(s32 *)(arg0 + 8) = 0;
    *(s32 *)(arg0 + 0xC) = 0;
    *(s32 *)(arg0 + 0x14) = *(s32 *)((u8 *)&gameWork + 0x48);
    *(s32 *)(arg0 + 0x18) = 0;
    *(s32 *)(arg0 + 0x24) = 0;
    if (gameWork.mode == 8 || gameWork.mode == 9) {
        *(s32 *)(arg0 + 0x18) = *(s32 *)((u8 *)&gameWork + 0x70);
        if (*(s32 *)(arg0 + 0x18) < 0) {
            *(s32 *)(arg0 + 0x24) = 3;
        }
    }
    roundInit(arg0, arg1);
    *(s32 *)(arg0 + 0x2C) = 0;
    *(s32 *)(arg0 + 0x30) = 0;
    *(s32 *)(arg0 + 0x28) = *(s32 *)((u8 *)&gameWork + 0x6C);
    fightLightCreate(arg0, arg1);
}

void fightCreate(void) {
    extern void *scrCreate(void *, s32, s32);
    extern char lbl_8017E454[];
    *(u32 *)&gameWork |= 0x80;
    taskRun(scrCreate(lbl_8017E454, 3, 0));
}

void fightSend(s32 arg0) {
    *(s32 *)(sysWork + 0x60) = arg0;
    taskSendAll(0x4000);
}

void fightPrint(s32 *arg0, s32 unused) {
    extern void dbgPrintf(void *, ...);
    extern char lbl_8017E460[];
    extern char lbl_8017E490[];
    dbgPrintf(lbl_8017E460, arg0[0], arg0[1], arg0[2], arg0[3], arg0[4], arg0[4] / 60, (arg0[4] % 60) * 100 / 60);
    dbgPrintf(lbl_8017E490, arg0[5], arg0[6], arg0[7], arg0[8], arg0[9], arg0[10], arg0[11], arg0[12]);
}
