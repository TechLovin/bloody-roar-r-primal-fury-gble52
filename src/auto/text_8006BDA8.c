/* 0x8005C244-0x8006BEF8. Original file name unknown; boundaries from constant pools. */
#include "common.h"

typedef struct { u16 f[25]; } Rec64130;
typedef struct O65 { u8 pad0[4]; u32 flags; u32 animFlags; u8 pad0C[0x18]; s32 posTime; s32 colorTime; u8 pad2C[0x10]; s32 sizeTime; s32 uvTime; u8 pad44[8]; s32 x; s32 destX; s32 y; s32 destY; s32 color; s32 destColor; s32 w; s32 destW; s32 h; s32 destH; u8 pad74[0x40]; f32 destU0; f32 destV0; f32 destU1; f32 destV1; f32 destU2; f32 destV2; f32 destU3; f32 destV3; u8 padD4[8]; char *text; u8 padE0[9]; u8 image; } O65;
/* per-character record: wins[n] counts the wins against character n */
typedef struct CharRecord { u16 unk0[7]; u16 wins[18]; } CharRecord;
/* one row of a ranking table (rankingGetEntry) */
typedef struct RankEntry { char name[8]; s32 unk8; s32 time; s32 unk10; s32 unk14; s16 chr; s16 unk1A; } RankEntry;
/* text at lbl_80181170: line buffers, then the character names */
typedef struct RecordText {
    u8 pad0[0x3260]; char *lines[1][23]; char *ranks[10]; char *unk32E4[24]; char *names[18]; union { char *cells[18][36]; char cellText[18][18][8]; };
    char tableTitleFmt[0x10]; char tableRowFmt[0xC];
    char usageTitleFmt[0x24]; char usageHeadFmt[0x24]; char usageRowFmt[0x1C];
    char titleFmt[0x28]; char rowFmt[0x24]; char timeFmt[0x24];
} RecordText;
typedef struct B65 { u8 pad0[0x28]; O65 *a28[23]; u8 pad84[8]; O65 *a8C[18]; O65 *aD4[18]; u8 pad11C[8]; O65 *a124; u8 pad128[0xC]; s32 f134; u8 pad138[8]; s32 f140; u8 pad144[4]; O65 *a148[18][18]; } B65;
extern s32 mcRunSave(s32);

#define FLD(p, o, t) (*(t *)((u8 *)(p) + (o)))

typedef struct SelB { u32 pad0; u32 f4; u32 pad8[2]; s32 f10; s32 f14; s32 f18; u8 pad1c[0x40]; u32 f5C; } SelB;
typedef struct SelA {
    u8 pad0[0x38]; SelB *f38; SelB *f3C; u8 pad40[4]; SelB *f44; SelB *f48; SelB *f4C;
    u8 pad50[0xD8]; s32 f128; s32 f12C; u32 f130; s32 f134; s32 f138; s32 f13C; s32 f140; s32 f144;
} SelA;

#define GS ((s32 *)&gameWork)

#define RT ((s32 *)menuWork)

typedef struct S69984Ent { u8 pad0[8]; u32 flags; u8 pad1[0x18]; s32 unk24; u8 pad2[0x30]; s32 unk58; u8 pad3[0x10]; s32 unk6C; } S69984Ent;
typedef struct S69984Obj { S69984Ent *a[2][13]; S69984Ent *b[14]; S69984Ent *c[14]; } S69984Obj;

#define S69984_SETUP(e) do { (e)->unk58 = ((e)->unk6C * 4 + 0x1e0) << 16; (e)->unk24 = 20; (e)->flags |= 0x2000000; } while (0)

typedef struct Item60 {
    char pad0[4];
    u32 f4;
    u32 f8;
    char pad0C[0x24 - 0xC];
    s32 f24;
    char pad28[0x4C - 0x28];
    s32 f4C;
    s32 f50;
    s32 f54;
    s32 f58;
    s32 f5C;
    char pad60[4];
    s32 f64;
    char pad68[4];
    s32 f6C;
    char pad70[0xDC - 0x70];
    s32 fDC;
    char padE0[4];
    s32 fE4;
} Item60;
typedef struct Menu69DF4 {
    char pad0[0x28];
    Item60 *items[23];
    char pad84[0x134 - 0x84];
    s32 sel134;
} Menu69DF4;
extern void *memcpy(void *, const void *, unsigned long);
extern void *memcpy(void *, const void *, u32);

static inline void cp8003F018(u32 n, void *src, void *dst) {
    memcpy(dst, src, n);
}

struct G801A8D78 { char pad[0x60]; int unk60; };
typedef struct O67554 { u8 pad0[4]; u32 unk4; u32 unk8; u8 padC[0xC]; s32 unk18; u8 pad1C[0x40]; u32 unk5C; u8 pad60[0x2C]; f32 unk8C; u8 pad90[0x60]; f32 unkF0; } O67554;
typedef struct P67554 { u8 pad0[0x2C]; O67554 *objs[8]; O67554 *unk4C; O67554 *unk50; O67554 *unk54; O67554 *unk58; u8 pad5C[0x44]; s32 unkA0; } P67554;
extern f32 lbl_80200B44, lbl_80200B58;
s32 sndBankUnload(void);
typedef struct PageRange {
    s16 start, end;
} PageRange;
typedef struct Lbl80178CE8 {
    s16 charOrder[24];
    s16 voices[33][50];
    u8 padD14[0x20];
    PageRange ranges[10];
    u8 unkD5C[20];
    u8 unkD70[20];
    s32 rowPos[18];
    s32 unkDCC[18];
    u8 rowShow[18];
} Lbl80178CE8;
extern Lbl80178CE8 lbl_80178CE8;
typedef struct ColorItem {
    u8 pad[0x5C];
    u32 color;
} ColorItem;
typedef struct SelMenuA {
    u8 pad_00[0xAC];
    ColorItem *items[0x4D];
    s32 sel;
    s32 unk_1E4;
    s32 page;
} SelMenuA;
typedef struct SelInner {
    ColorItem *items[0x4D];
    s32 sel;
} SelInner;
typedef struct SelMenuB {
    ColorItem *items[0x43];
    s32 page;
    s32 sel[2];
} SelMenuB;
s32 taskSendAll(s32 n);
s32 sndRequest(s32, s32, s32, s32);
void spriteBegin(s32, s32);
void spriteCurSetTex(s8 a, s8 b, s8 c);
void spriteCurSetPos(s16 arg0, s16 arg1);
void spriteCurSetSize(s16 arg0, s16 arg1);
void spriteCurClear(void);
s32 movieGetState(void);
typedef struct Obj6C { s32 f0, f4, f8, fC; void *f10; char *f14; char *f18; } Obj6C;
typedef struct GStPlayer { u8 pad0[0x4C]; u16 f4C; u8 pad4E[0x170 - 0x4E]; } GStPlayer;
typedef struct GStObj { u8 pad0[0x10]; s32 f10; } GStObj;
typedef struct GSt {
    s32 pad0[4]; s32 mode; u8 pad14[0x40]; s32 playerMax;
    GStPlayer players[2]; /* start is a GUESS, stride 0x170 is not */
    u8 pad338[0x668 - 0x338]; GStObj *chrs[2];
} GSt;
extern GSt gameWork;
/* one entry per player */
typedef struct PadInput { u8 pad0[0x20]; u32 f20; u32 f24; u32 f28; u8 pad2C[0xC]; s32 f38; u8 pad3C[4]; } PadInput;
#define PLAYER_INPUT ((PadInput *)padStates)
/* two-player menu: same object as SelMenuB, one item list and cursor per player */
typedef struct SelMenu2P {
    SelB *items[2][13];
    u8 pad68[0xF8 - 0x68];
    Item60 *cursor[2];
    s32 f100; s32 f104; u32 flags; s32 page;
    s32 sel[2];
    u8 pad118[8];
    s32 wait[2];
    u8 pad128[8];
    s32 lock[2];
} SelMenu2P;
typedef struct F68E90Pair { u32 a, b; } F68E90Pair;
extern F68E90Pair lbl_80200B5C;
s32 padConfigHide();
s32 padConfigShow();
extern s32 txgLoad(s32, s32);
extern u8 lbl_80181170[];
extern s32 titleSelection;
extern u32 padAll[];
extern s32 aramFileSetCacheFlags(s32);
extern s32 packOpen(void *, s32);
extern s32 packClose(s32);
extern s32 texIdSet(s32, s32);
s32 titleSkipLogo();
extern s32 titleReopenMenu(u8 *, s32);
extern u8 lbl_8018508C[];
extern s32 titleMenuCount;
s32 titleStartLogo();
void *scrCreate(s32 arg0, s32 arg1, s32 arg2);
s32 rankViewStart(void *arg0, s32 arg1);
extern u8 sysWork[];
extern s16 optionData[];

typedef struct Unlocks12C { u8 pad0[0x24]; u32 unlockedChrs; } Unlocks12C;
#define UNLOCKS (((Unlocks12C *)optionData)->unlockedChrs)
/* slot 5 is never listed; 4, 7, 9 and 14 only once their bit is set */
#define SLOT_HIDDEN(i, f) (((i) == 4 && !((f) & 8)) || (i) == 5 || ((i) == 7 && !((f) & 4)) || ((i) == 9 && !((f) & 1)) || ((i) == 14 && !((f) & 2)))

/* GUESS: inlined in statsMoveMatrix */
static inline s32 prevVisibleSlot(s32 sel, u32 flags) {
    do {
        sel--;
        if (sel < 0) {
            sel = 17;
        }
    } while (sel <= 0 || SLOT_HIDDEN(sel, flags));
    return sel;
}

/* trade the records of characters a and b; slot 0 is unused and serves as the temporary */
static inline void swapRecords(CharRecord *rec, int a, int b) {
    int i;
    u16 t;
    memcpy(&rec[0], &rec[a], 0x32);
    memcpy(&rec[a], &rec[b], 0x32);
    memcpy(&rec[b], &rec[0], 0x32);
    for (i = 0; i < 18; i++) {
        t = rec[i].wins[a];
        rec[i].wins[a] = rec[i].wins[b];
        rec[i].wins[b] = t;
    }
}

/* set an item's text and show it */
static inline void setItemText(O65 *o, char *str) {
    o->text = str;
    o->flags &= ~0x10000;
}



static inline s32 wrapSlot(s32 sel) {
    if (sel >= 18) {
        sel = 0;
    }
    return sel;
}

/* GUESS: inlined twice in statsMoveMatrix */
static inline s32 placeSlots(O65 **items, s32 first, Lbl80178CE8 *tbl) {
    s32 sel;
    s32 k;
    u8 *show;
    s32 *alpha;
    s32 *pos;
    sel = first;
    pos = tbl->rowPos;
    alpha = tbl->unkDCC;
    show = tbl->rowShow;
    for (k = 0; k < 18; k++, pos++, alpha++, show++, sel++) {
        O65 *o;
        sel = wrapSlot(sel);
        if (sel == 0 || SLOT_HIDDEN(sel, UNLOCKS)) continue;
        o = items[sel];
        o->destX = *pos;
        o->destY = o->y;
        o->destColor = (o->color & ~0xFF) + *alpha;
        o->posTime = o->colorTime = 4;
        o->animFlags |= 6;
        if (*show != 0) {
            o->flags &= ~0x10000;
        } else {
            o->flags |= 0x10000;
        }
    }
    return 0;
}

extern s16 dbgOptions[];
s32 taskSendAll(s32 arg0);
s32 aramFileSetCacheFlags(s32 arg0);
s32 packOpen(void *arg0, s32 flags);
s32 packClose(s32 arg0);
s32 txgLoad(s32 arg0, s32 arg1);
extern u8 saveData[];
void *memcpy(void *, const void *, unsigned long);
extern u8 saveData[];
extern s16 optionData[];
extern s16 dbgOptions[];
void *memcpy(void *, const void *, unsigned long);
extern void *movieStart(s32, s32);
extern u8 padStates[];
extern s32 taskSendAll(s32);
s32 sprintf(char *s, const char *fmt, ...);
extern char *chrNames[];

/* one line of a time ranking: rank, name, character, minutes, seconds, hundredths */
static inline void formatRankTime(RecordText *text, char **line, char **rank, RankEntry *e) {
    int min, sec, frac;
    frac = e->time % 60 * 100 / 60;
    sec = e->time / 60;
    min = sec / 60;
    sec = sec % 60;
    if (min > 99) {
        frac = 99;
        min = 99;
        sec = 59;
    }
    sprintf(*line, text->timeFmt, *rank, e->name, chrNames[e->chr], min, sec, frac);
}

#define memcpy(d, s, n) cp8003F018(n, s, d)

#undef memcpy

extern s32 aramFileSetCacheFlags(s32);
extern s32 packOpen(void *, s32);

void *rankViewCreate(s32 arg0) {
    s32 t;
    u8 *p;

    aramFileSetCacheFlags(0x2000);
    t = packOpen("fpack/game0003.fpk", 0);
    texIdSet(txgLoad((s32)"game/0150.txg", 0x800), 0x6E);
    packClose(t);
    aramFileSetCacheFlags(0);
    p = scrCreate((s32)"cmn/m_rank", 5, 0);
    if (p != NULL) {
        *(s32 *)(*(u8 **)(p + 0x18) + 0x68) = arg0;
    }
    return p;
}

s32 rankViewInit(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0x7C) = 0;
    M2C_FIELD(arg0, s32 *, 0x80) = 0;
    M2C_FIELD(arg0, s32 *, 0x84) = 0;
    M2C_FIELD(arg0, s32 *, 0x88) = 0;
    return 0;
}

s32 rankViewUpdate(void *a) {
    extern s32 rankViewPage;
    if (!(*(u32 *)&gameWork & 0x81)) {
        rankViewStart(a, rankViewPage);
        rankViewPage += 1;
        return 0;
    }
    return 1;
}

s32 fn_8006BEAC(void) {
    return 0;
}

s32 fn_8006BEB4(void) {
    return 0;
}

s32 rankViewStart(void *arg0, s32 arg1) {
    *(s32 *)((u8 *)arg0 + 0x88) = 0;
    *(s32 *)(sysWork + 0x60) = 0;
    taskSendAll(0x10000);
    return 0;
}
