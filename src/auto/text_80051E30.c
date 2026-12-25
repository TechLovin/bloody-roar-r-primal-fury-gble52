/* 0x80051E30-0x8005A7A4. Original file name unknown; boundaries from constant pools. */
#include "common.h"

extern u32 HSD_Rand();

#define G51F ((s32 *)&gameWork)

#define D51F ((s32 *)sysWork)

static s32 selectChrs[4];
static s32 selectColors[4];
static s32 selectMembers[4][9];
static s32 selectMemberColors[4][9];
static s32 selectModelChrs[4];
static s32 selectRandomChrs[4];

typedef struct { u8 pad[0x18]; s32 *list; } Fn52580Obj;
typedef struct A23CSlot { u8 pad0[0xE9]; u8 image; } A23CSlot;
typedef struct A23CObj { u8 pad0[0xC4]; A23CSlot *s0[5]; A23CSlot *s1[1]; u8 pad_DC[0x6C]; u32 flags; } A23CObj;
typedef struct F5470Obj { u32 workFlags; s32 unk4; s32 state; u8 padC[4]; s32 busyCount; s32 *stages; u32 *chars; s32 stageCount; s32 charCount; s32 stage; s32 unk28; u8 pad2C[8]; s32 decider; s32 flags[4]; s32 decided[4]; s32 cursor[4]; s32 color[4]; s32 memberCount[4]; s32 members[4][9]; s32 memberColors[4][9]; } F5470Obj;
typedef struct F5470Par { u8 pad0[0x148]; u32 flags; u8 pad14C[8]; s32 leftPlayer; s32 rightPlayer; s32 previewWait0; s32 previewWait1; s32 leftWait; s32 rightWait; s32 leftMoveWait; s32 rightMoveWait; } F5470Par;
typedef struct Fn50F90Ent { u8 pad0[0x20]; u32 repeat; u32 held; u32 pressed; u8 pad2C[0x14]; } Fn50F90Ent;
typedef struct Sub5A0A0 { char p0[8]; unsigned animFlags; char p1[0x18]; int posTime; int colorTime; char p2[0x20]; int x; int destX; int y; int destY; int color; int destColor; char p3[0x78]; int text; char p4[8]; unsigned char tex, image, palette; } Sub5A0A0;
typedef struct B5A0A0 { char pad0[0xF0]; Sub5A0A0 *unkF0[2]; char pad1[0x140 - 0xF8]; Sub5A0A0 *unk140; char pad2[4]; unsigned flags; char pad3[0x164 - 0x14C]; int leftWait; } B5A0A0;
typedef struct A5A0A0 { char pad[0x24]; int unk24; } A5A0A0;

typedef struct MenuSprite {
    u32 state;
    u32 flags;
    u32 animFlags;
    u8 padC[0x1C];
    s32 colorTime;
    u8 pad2C[0x20];
    s32 x;
    s32 destX;
    s32 y;
    s32 destY;
    u32 color0;
    u32 color1;
    s32 w;
    s32 destW;
    s32 h;
    u8 pad70[0x6C];
    s32 text;
} MenuSprite;
typedef struct MenuSprites {
    u8 pad0[0x110];
    MenuSprite *label[6];
    MenuSprite *gauge[2];
    MenuSprite *arrow[2];
    u8 pad138[0x10];
    u32 flags;
    s32 cursor;
    u8 pad150[0x14];
    s32 unk164;
} MenuSprites;

/* row placement: the centred layout (flag 1) starts one line lower than the others */
#define MENU_SPRITE_ROW(p, row)                                       \
    if (menu->flags & 1) {                                            \
        (p)->h = 0x14;                                                \
        (p)->y = (y + (p)->h * ((row) + 1) - 12 + gap * (row)) << 16; \
    } else {                                                          \
        (p)->h = 0x18;                                                \
        (p)->y = (y + (p)->h * (row) - 12 + gap * (row)) << 16;       \
    }


struct G801A8D78 { char pad[0x60]; int msgArg0; };
extern s32 lbl_80180CA8[];
extern u8 lbl_80178CB4[];
s32 taskSendAll(s32 n);
s32 sndRequest(s32, s32, s32, s32);
void spriteBegin(s32, s32);
void spriteBeginCentered(s16 arg0, s32 arg1);
void spriteCurSetTex(s8 a, s8 b, s8 c);
void spriteCurSetPos(s16 arg0, s16 arg1);
void spriteCurSetSize(s16 arg0, s16 arg1);
void spriteCurClear(void);
typedef struct SelectLoader { s32 flags; s32 unk_4; s32 state; F5470Obj *source; F5470Par *parent; s32 chr[4]; s32 color[4]; s32 unk_34[4]; s32 step[4]; s32 unk_54[4]; s32 script[4]; } SelectLoader;
typedef struct GStPlayer { u16 flags; u8 pad2[4]; s16 state; u8 pad8[2]; s16 chr; s16 color; u8 padE[0xE]; s32 chrFlags; u8 pad20[0x44]; s32 members[9]; s32 memberColors[9]; u8 padAC[0xC4]; } GStPlayer;
typedef struct GStChar { u8 pad0[0x128]; u32 moveSetFlags; } GStChar;
typedef struct GSt { s32 pad0[4]; s32 mode; u8 pad14[0x1C]; s32 cpuChr; s32 cpuColor; u8 pad38[0x10]; s32 rematchCount; u8 pad4C[8]; s32 playerMax; s32 winsNeeded; u8 pad5C[0x48]; GStPlayer players[4]; s32 *fight; GStChar *chrs[4]; } GSt;
extern GSt gameWork;
typedef struct A53DAC { u8 pad0[0x18]; s32 *tbl; u8 pad1C[8]; s32 stage; u8 pad28[0xC]; s32 decider; s32 playerFlags[8]; s32 cursor[4]; s32 color[4]; s32 memberCount[4]; s32 members[4][9]; s32 memberColors[4][9]; } A53DAC;
typedef struct P53DAC { s32 state; u32 flags; } P53DAC;
typedef struct B53DAC { u8 pad0[0x138]; P53DAC *f138; P53DAC *f13C; u8 pad140[8]; u32 flags; u8 pad14C[8]; s32 leftPlayer; s32 rightPlayer; } B53DAC;
extern s32 lbl_80178B48[];
typedef struct E54 { u8 pad0[0x38]; u32 f38; u8 pad3C[0xc]; s32 f48; } E54;
extern u8 gobjKindLObj;
extern char lbl_80180AFC[];
extern void lightGXProc(void *, u32);
extern s32 lightLoad(void *, s32, s32);
extern s32 HSD_LObjLoadDesc(void *);
extern s32 GObj_Create(s32, s32, s32);
extern void gobjSetObj(s32, s32, s32);
extern void GObj_SetupGXLink(s32, void *, s32, s32);
extern s32 txgLoad(s32, s32);
extern u32 padAll[];
extern s32 aramFileSetCacheFlags(s32);
extern s32 packOpen(void *, s32);
extern s32 packClose(s32);
extern s32 texIdSet(s32, s32);
void *scrCreate(s32 arg0, s32 arg1, s32 arg2);
extern f32 *sinTable;
extern char mainHeap[];
extern int heapAlloc();
extern u8 sysWork[];
extern s16 optionData[];
extern f32 *sinTable;
extern f32 *sinTable;
void *memset(void *, int, unsigned long);
void heapFree();
int heapAlloc();
s32 taskSendAll(s32 arg0);
void taskDelete();
extern void heapFree(void *, s32);
s32 aramFileSetCacheFlags(s32 arg0);
s32 packOpen(void *arg0, s32 flags);
s32 packClose(s32 arg0);
s32 assetFreeByData(u32 arg0, u32 arg1);
s32 assetFreeByFlags(u32 arg0, u32 arg1);
void camGXProc(u8 *arg0);
s32 lightLoad(void *arg0, s32 arg1, s32 arg2);
s32 lightFreeAll(void);
void lightGXProc(void *arg0, u32 arg1);
s32 txgLoad(s32 arg0, s32 arg1);
extern s16 optionData[];
void gamePreload(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5);
extern void *chrCreate(s32, s32, s32, s32, s32, s32, s32);
s32 gameCountActive(s32 unused);
extern Fn50F90Ent padStates[];
extern s32 taskSendAll(s32);
extern void *memset(void *, int, u32);
void *chrCreate(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6);
extern u32 HSD_Rand();
void opponentsForPlayer(void *arg, s32 arg1);
extern u32 HSD_Rand();
s32 HSD_CObjAlloc();
void HSD_CObjSetFlags(s32, s32);
void HSD_CObjSetProjectionType(s32, s32);
void HSD_CObjGetViewportf(s32, void *);
void HSD_CObjGetScissor(s32, void *);
void HSD_CObjSetViewportfx4(s32, f32, f32, f32, f32);
void HSD_CObjSetScissorx4(s32, s32, s32, s32, s32);
void HSD_CObjSetEyePosition(s32, f32 *);
void HSD_CObjSetInterest(s32, f32 *);
void HSD_CObjSetRoll(s32, f32);
void HSD_CObjSetNear(s32, f32);
void HSD_CObjSetFar(s32, f32);
void HSD_CObjSetOrtho(s32, f32, f32, f32, f32);
void HSD_CObjSetPerspective(s32, f32, f32);
char *selectCreate(s32 arg0) {
    extern char lbl_80180428[];
    char *b = lbl_80180428;
    s32 a;
    char *r;
    aramFileSetCacheFlags(0x2000);
    a = packOpen(b + 0xA0, 0);
    texIdSet(txgLoad((s32)(b + 0xB4), 0x800), 0x6A);
    packClose(a);
    aramFileSetCacheFlags(0);
    aramFileSetCacheFlags(0x2000);
    a = packOpen(b + 0xC4, 0);
    texIdSet(txgLoad((s32)(b + 0xD8), 0x800), 0x6B);
    texIdSet(txgLoad((s32)(b + 0xE8), 0x800), 0x69);
    packClose(a);
    aramFileSetCacheFlags(0);
    r = scrCreate((s32)(b + 0xF8), 3, 0);
    if (r != 0) {
        *(s32 *)(*(char **)(r + 0x18) + 0x68) = arg0;
    }
    return r;
}

s32 selectPreviewTask(SelectLoader *loader, u32 flag) {
    extern void selectCamCreate(void);
    extern void selectLightCreate(s32, s32, s32);
    extern void selectCamFree(void);
    extern void selectLightFree(void);
    extern s32 lbl_80180530[];
    extern s32 selectModelChrs[];
    F5470Par *parent = loader->parent;
    F5470Obj *source = loader->source;
    s32 i;

    if (flag != 0) {
        if (flag & 1) {
            loader->state = 0xF0;
            return 1;
        }
        return 0;
    }
    switch (loader->state) {
    case 0xF1:
        break;
    case 0: {
        void *r;
        selectCamCreate();
        selectLightCreate(0, 0, 0);
        gameWork.fight = (s32 *)heapAlloc(mainHeap, 0x148);
        memset(gameWork.fight, 0, 0x148);
        r = scrCreate((s32)lbl_80180530, 0xC, 0);
        if (r != 0) {
            *(s32 **)(*(s32 *)((u8 *)r + 0x18) + 0x68) = gameWork.fight;
        }
        for (i = 0; i < gameWork.playerMax; i++) {
            loader->chr[i] = -1;
            loader->color[i] = -1;
            loader->unk_34[i] = 0;
            loader->step[i] = 0;
            loader->script[i] = 0;
        }
        loader->state++;
        break;
    }
    case 1:
    case 0xF0:
        source->workFlags |= 0x20;
        if (D51F[0x54 / 4] == 0 && D51F[0x58 / 4] == 0) {
            source->workFlags &= ~0x20;
            for (i = 0; i < gameWork.playerMax; i++) {
                s32 status = source->flags[i];
                s32 a;
                s32 b;
                if (status == 0 || source->decided[i] < 0) continue;
                switch (gameWork.mode) {
                case 2:
                case 5:
                case 6:
                case 9:
                    if (status & 2) continue;
                    break;
                }
                switch (loader->step[i]) {
                case 0:
                    if (i == parent->leftPlayer) {
                        if (parent->previewWait0 != 0) {
                            parent->previewWait0--;
                            break;
                        }
                        if (parent->flags & 0x1000000) {
                            loader->chr[i] = 0;
                            loader->step[i]++;
                            break;
                        }
                    } else if (i == parent->rightPlayer) {
                        if (parent->previewWait1 != 0) {
                            parent->previewWait1--;
                            break;
                        }
                        if (parent->flags & 0x2000000) {
                            loader->chr[i] = 0;
                            loader->step[i]++;
                            break;
                        }
                    }
                    a = source->chars[source->cursor[i]] & 0xFF;
                    b = source->color[i];
                    if (status & 0x20) break;
                    if (loader->chr[i] != a || loader->color[i] != b) {
                        if (i == parent->leftPlayer) {
                            parent->flags |= 0x400;
                        } else if (i == parent->rightPlayer) {
                            parent->flags |= 0x800;
                        }
                        loader->unk_34[i] = 0;
                        loader->chr[i] = a;
                        loader->color[i] = b;
                        loader->step[i]++;
                        selectModelChrs[i] = a;
                    } else if (gameWork.chrs[i] != 0) {
                        gameWork.chrs[i]->moveSetFlags &= ~2;
                    }
                    break;
                case 1:
                    gameWork.fight[0x34 / 4] = 0x17;
                    gameWork.fight[0x38 / 4] = i;
                    taskSendAll(0x100);
                    loader->step[i]++;
                    break;
                case 2:
                    loader->step[i]++;
                    break;
                case 3:
                    switch (i) {
                    case 0: assetFreeByFlags(0x4000000, 0x30000); break;
                    case 1: assetFreeByFlags(0x8000000, 0x30000); break;
                    case 2: assetFreeByFlags(0x10000000, 0x30000); break;
                    case 3: assetFreeByFlags(0x20000000, 0x30000); break;
                    }
                    loader->script[i] = 0;
                    loader->step[i]++;
                    if (loader->chr[i] == 0 || loader->chr[i] == 0x12 ||
                        (loader->chr[i] != 5 && (source->chars[source->cursor[i]] & 0x1000))) {
                        loader->step[i] = 0;
                        if (i == parent->leftPlayer) {
                            parent->flags &= ~0x400;
                            if (parent->flags & 0x1000000) loader->step[i] = -1;
                        } else if (i == parent->rightPlayer) {
                            parent->flags &= ~0x800;
                            if (parent->flags & 0x2000000) loader->step[i] = -1;
                        }
                    }
                    break;
                case 4:
                    switch (i) {
                    case 2:
                        break;
                    case 0: gamePreload(-1, loader->chr[i], loader->color[i], -1, -1, 1); break;
                    case 1: gamePreload(-1, -1, -1, loader->chr[i], loader->color[i], 1); break;
                    }
                    loader->step[i]++;
                    break;
                case 5:
                    loader->script[i] = (s32)chrCreate(i, 0, loader->chr[i], loader->color[i],
                                                         gameWork.players[i].chrFlags, parent->flags, 2);
                    loader->step[i]++;
                    break;
                case 6:
                    loader->step[i]++;
                    break;
                case 7:
                    if (loader->chr[i] == (s32)(source->chars[source->cursor[i]] & 0xFF)) {
                        gameWork.chrs[i]->moveSetFlags &= ~2;
                    }
                    if (i == parent->leftPlayer) {
                        parent->flags &= ~0x400;
                    } else if (i == parent->rightPlayer) {
                        parent->flags &= ~0x800;
                    }
                    loader->step[i] = 0;
                    break;
                }
                if (loader->step[i] > 0) source->workFlags |= 0x20;
            }
        }
        break;
    }
    switch (loader->state) {
    case 0:
    case 1:
        break;
    case 0xF0:
        if (!(loader->flags & 0x20)) loader->state = 0xF1;
    case 0xF1:
        selectCamFree();
        selectLightFree();
        heapFree(mainHeap, (s32)gameWork.fight);
        taskDelete(loader);
        break;
    }
    return 0;
}

int selectFindSlot(Fn52580Obj *arg0, int arg1) {
    int i;
    if (arg1 == 5) {
        return 5;
    }
    for (i = 0; i < 18; i++) {
        if (arg1 == arg0->list[i]) {
            return i;
        }
    }
    for (i = 0; i < 18; i++) {
        if (!(arg0->list[i] & 0x1000)) {
            return i;
        }
    }
    return 0;
}

extern const s32 lbl_80178B84[4][9];
const s16 lbl_802009D8[4] = { 0, 1, 0, 0 };
s32 *taskCreate(s32, void *, s32);

/* Slot of a character in the character list, or the first one that isn't locked.
   Same search as selectFindSlot, expanded in place. */
static inline int findChara(F5470Obj *obj, int id) {
    int i;
    if (id == 5) {
        return 5;
    }
    for (i = 0; i < 18; i++) {
        int chara = obj->chars[i];
        if (id == chara) {
            return i;
        }
    }
    for (i = 0; i < 18; i++) {
        if (!(obj->chars[i] & 0x1000)) {
            return i;
        }
    }
    return 0;
}

/* Slot of a stage in the stage list, or the first one that isn't locked. */
static inline int findStage(F5470Obj *obj, int stage) {
    int i;
    for (i = 0; i < 11; i++) {
        int entry = obj->stages[i];
        if (stage == entry) {
            return i;
        }
    }
    for (i = 1; i < 11; i++) {
        if (!(obj->stages[i] & 0x1000)) {
            return i;
        }
    }
    return 0;
}

s32 selectInit(F5470Obj *obj, F5470Par *par, s32 arg2) {
    extern s32 selectStage;
    extern s32 lbl_801FF568;
    extern s32 lbl_801FF56C;
    extern s32 lbl_80180428[];
    extern u32 lbl_80180454[];
    void selectClearWork(char *);
    void selectInitIcons(u8 *);
    int selectInitSprites();
    int i, j;

    if (selectStage < 0) {
        for (i = 0; i < 4; i++) {
            selectChrs[i] = lbl_80178B84[i][0];
            selectColors[i] = lbl_802009D8[i];
            selectRandomChrs[i] = 0;
            for (j = 0; j < 9; j++) {
                selectMembers[i][j] = lbl_80178B84[i][j];
                selectMemberColors[i][j] = lbl_802009D8[i];
            }
        }
        selectStage = 0;
    } else {
        for (i = 0; i < 4; i++) {
            if (gameWork.players[i].flags & 0x40) {
                if (selectRandomChrs[i] != 0) {
                    selectChrs[i] = selectRandomChrs[i];
                }
            } else if (selectRandomChrs[i] != 0) {
                selectChrs[i] = 0;
            }
            if ((selectChrs[i] == 5 || selectChrs[i] == 0x1005) && !(gameWork.players[i].flags & 0x40)) {
                selectChrs[i] = 0x11;
                selectColors[i] = lbl_802009D8[i];
            }
            for (j = 0; j < 9; j++) {
                if (selectMembers[i][j] == 5 || selectMembers[i][j] == 0x1005) {
                    selectMembers[i][j] = 0x11;
                    selectMemberColors[i][j] = lbl_802009D8[i];
                }
            }
        }
    }
    obj->workFlags = 0;
    obj->state = 0;
    obj->unk4 = 0;
    obj->stages = lbl_80180428;
    obj->chars = lbl_80180454;
    obj->stageCount = 11;
    obj->charCount = 19;
    obj->stage = findStage(obj, selectStage);
    obj->unk28 = 0;
    obj->decider = -1;
    for (i = 0; i < gameWork.playerMax; i++) {
        obj->flags[i] = 0;
        obj->decided[i] = -1;
        if (gameWork.players[i].flags & 1) {
            for (j = 0; j < 9; j++) {
                obj->memberCount[i] = 0;
                obj->members[i][j] = -1;
                obj->memberColors[i][j] = -1;
            }
            if (gameWork.players[i].state == 2) {
                obj->flags[i] = 1;
                obj->decided[i] = 0;
                obj->cursor[i] = findChara(obj, selectChrs[i]);
                obj->color[i] = selectColors[i];
                if (gameWork.players[i].flags & 0x40) {
                    obj->decided[i] = 1;
                    obj->decider = i;
                }
                if (gameWork.mode == 8) {
                    obj->flags[i] |= 0x10;
                    obj->cursor[i] = findChara(obj, selectMembers[i][0]);
                    obj->color[i] = selectMemberColors[i][0];
                }
                if (gameWork.mode == 9) {
                    obj->flags[i] |= 0x40;
                    obj->cursor[i] = findChara(obj, selectMembers[i][0]);
                    obj->color[i] = selectMemberColors[i][0];
                }
            } else {
                obj->flags[i] = 2;
                obj->decided[i] = -1;
                obj->cursor[i] = findChara(obj, selectChrs[i]);
                obj->color[i] = gameWork.cpuColor;
                if (gameWork.mode == 4) {
                    obj->flags[i] |= 4;
                    obj->cursor[i] = findChara(obj, selectChrs[i]);
                    obj->color[i] = selectColors[i];
                }
                if (gameWork.mode == 7) {
                    obj->flags[i] |= 8;
                    obj->cursor[i] = findChara(obj, selectChrs[i]);
                    obj->color[i] = selectColors[i];
                }
                if (gameWork.mode == 9) {
                    obj->flags[i] |= 0x40;
                    obj->cursor[i] = findChara(obj, selectMembers[i][0]);
                    obj->color[i] = selectMemberColors[i][0];
                }
            }
        }
    }
    D51F[0x54 / 4] = 0;
    D51F[0x58 / 4] = 0;
    obj->workFlags |= 0x10;
    if (obj->workFlags & 0x10) {
        SelectLoader *loader = (SelectLoader *)taskCreate(5, selectPreviewTask, sizeof(SelectLoader));
        loader->state = 0;
        loader->source = obj;
        loader->parent = par;
    }
    selectClearWork((char *)par);
    selectInitIcons((u8 *)obj);
    selectInitSprites(obj, par, arg2);
    if (gameWork.mode == 2 && gameWork.rematchCount != 0) {
        obj->workFlags |= 0x40;
        obj->workFlags &= ~1;
    } else {
        obj->workFlags |= 1;
    }
    lbl_801FF568 = 0;
    lbl_801FF56C++;
    return 0;
}

s32 fn_80053D18(void) {
    return 0;
}

extern s32 gameCountActive(s32);
extern s32 aramFileSetCacheFlags(s32);
extern s32 packOpen(void *, s32);
extern char lbl_80180D48[];
extern char lbl_80180D5C[];
extern s32 howToTexture;
s32 fn_80053D20(void) {
    switch (gameWork.mode) {
    case 5:
    case 6:
        gameCountActive(0);
        return 0;
    case 2:
        gameCountActive(0);
        return 1;
    case 9:
        gameCountActive(0);
        return 1;
    case 0:
    case 1:
    case 10:
    case 11:
    case 12:
    case 13:
        return 0;
    case 3:
    case 4:
    case 7:
    case 8:
        return 1;
    default:
        return 0;
    }
}

void selectMarkSame(A53DAC *a, B53DAC *b, s32 c) {
    s32 r0 = a->tbl[a->cursor[b->leftPlayer]];
    s32 r8 = a->tbl[a->cursor[b->rightPlayer]];
    s32 r9 = a->color[b->leftPlayer];
    s32 r10 = a->color[b->rightPlayer];
    s32 i, j;
    if (a->playerFlags[c] & 0x50) {
        if (!(b->flags & 0x4000)) {
            P53DAC *p = b->f138;
            p->flags |= 0x10000;
            b->flags &= ~0x10000;
            for (i = 0; i < gameWork.playerMax; i++) {
                if (a->playerFlags[i] != 0) {
                    for (j = 0; j < a->memberCount[i]; j++) {
                        if (r0 == a->tbl[a->members[i][j]]
                            && (i == b->leftPlayer || a->memberColors[i][j] == r9)) {
                            p->flags &= ~0x10000;
                            b->flags |= 0x10000;
                        }
                    }
                }
            }
        }
        if (!(b->flags & 0x8000)) {
            P53DAC *p = b->f13C;
            p->flags |= 0x10000;
            b->flags &= ~0x20000;
            for (i = 0; i < gameWork.playerMax; i++) {
                if (a->playerFlags[i] != 0) {
                    for (j = 0; j < a->memberCount[i]; j++) {
                        if (r8 == a->tbl[a->members[i][j]]
                            && (i == b->rightPlayer || a->memberColors[i][j] == r10)) {
                            p->flags &= ~0x10000;
                            b->flags |= 0x20000;
                        }
                    }
                }
            }
        }
        return;
    }
    if (b->flags & 0x8000) {
        P53DAC *p = b->f138;
        p->flags |= 0x10000;
        b->flags &= ~0x10000;
        if (r0 == r8 && r9 == r10) {
            p->flags &= ~0x10000;
            b->flags |= 0x10000;
        }
    }
    if (b->flags & 0x4000) {
        P53DAC *p = b->f13C;
        p->flags |= 0x10000;
        b->flags &= ~0x20000;
        if (r0 == r8 && r9 == r10) {
            p->flags &= ~0x10000;
            b->flags |= 0x20000;
        }
    }
}

void selectNextPlayer(F5470Obj *obj) {
    s32 i;
    s32 flags;
    for (i = 0; i < gameWork.playerMax; i++) {
        flags = obj->flags[i];
        if (flags != 0 && obj->decided[i] < 0) {
            if (flags & 2) {
                obj->decided[i] = 1;
            }
            flags = obj->flags[i];
            if (flags & 4) {
                obj->decided[i] = 0;
                return;
            }
            if (flags & 8) {
                obj->decided[i] = 0;
                return;
            }
        }
    }
}

static inline s32 isTeamPick(F5470Obj *obj, s32 slot, s32 idx) {
    s32 j;
    for (j = 0; j < obj->memberCount[slot]; j++) {
        if (obj->members[slot][j] == idx) {
            return 1;
        }
    }
    return 0;
}

/* Character id of one entry in the select list. */
static inline s32 getCharaId(F5470Obj *obj, s32 idx) {
    return obj->chars[idx] & 0xFF;
}

s32 selectDecide(F5470Obj *obj, F5470Par *par, s32 slot, s32 color) {
    extern u16 HSD_Rand();
    extern char lbl_80180428[];
    s32 idx, i, j, v;
    char *b = lbl_80180428;
    s32 sp[2] = { 0x10000, 0x20000 };
    u32 random = 0;

    v = obj->chars[obj->cursor[slot]];
    if ((v & 0xFF) == 0) {
        random = 1;
        do {
            do {
                idx = ((obj->charCount - 2) * HSD_Rand()) / 65536 + 1;
                v = obj->chars[idx];
            } while ((v & 0xFF) == 0 || (v & 0xFF) == 0x12 || (v & 0x1000));
        } while (isTeamPick(obj, slot, idx));
        obj->cursor[slot] = idx;
        v = obj->chars[obj->cursor[slot]];
        if (obj->flags[slot] & 0x50) {
            for (i = 0; i < gameWork.playerMax; i++) {
                if (obj->flags[i] != 0 && i != slot) {
                    for (j = 0; j < obj->memberCount[i]; j++) {
                        if (v == (u8)obj->chars[obj->members[i][j]] && obj->memberColors[i][j] == color) {
                            if (color == 0) {
                                color++;
                            } else {
                                color = 0;
                            }
                            break;
                        }
                    }
                }
            }
        } else {
            for (i = 0; i < gameWork.playerMax; i++) {
                if (obj->flags[i] != 0 && obj->decided[i] > 0 && v == (u8)obj->chars[obj->cursor[i]] && obj->color[i] == color) {
                    if (color == 0) {
                        color++;
                    } else {
                        color = 0;
                    }
                    break;
                }
            }
        }
    } else if (v == 0x12) {
        sndRequest(0x300, 3, 0x7F00, 0);
        return 0;
    } else if (par->flags & sp[slot]) {
        sndRequest(0x300, 3, 0x7F00, 0);
        return 0;
    }
    v = obj->chars[obj->cursor[slot]] & 0xFF;
    if (obj->flags[slot] & 0x50) {
        sndRequest(0x300, 1, 0x7F00, 0);
        if (!(obj->workFlags & 8)) {
            if (slot == 0) {
                sndRequest(0x300, ((s16 *)(b + 0x78))[obj->cursor[slot]], 0x7F00, 5);
            } else if (slot == 1) {
                sndRequest(0x300, ((s16 *)(b + 0x78))[obj->cursor[slot]] + 0x30, 0x7F00, 5);
            }
        }
        if (random) {
            selectMembers[slot][obj->memberCount[slot]] = 0;
        } else {
            selectMembers[slot][obj->memberCount[slot]] = v;
        }
        selectMemberColors[slot][obj->memberCount[slot]] = color;
        gameWork.players[slot].members[obj->memberCount[slot]] = v;
        gameWork.players[slot].memberColors[obj->memberCount[slot]] = color;
        obj->members[slot][obj->memberCount[slot]] = obj->cursor[slot];
        obj->memberColors[slot][obj->memberCount[slot]] = color;
        obj->memberCount[slot]++;
        gameWork.players[slot].chr = v;
        opponentsForPlayer(&gameWork.players[slot], 0);
        if (obj->memberCount[slot] >= gameWork.winsNeeded) {
            if (obj->flags[slot] & 0x10) {
                gameWork.players[slot].flags |= 0x40;
            }
            if (obj->decider < 0) {
                obj->decider = slot;
            }
            obj->cursor[slot] = v;
            obj->color[slot] = color;
            obj->decided[slot] = 1;
        } else {
            if (random) {
                obj->cursor[slot] = 0;
                selectMembers[slot][obj->memberCount[slot]] = 0;
            } else {
                selectMembers[slot][obj->memberCount[slot]] = v;
            }
            obj->busyCount++;
        }
    } else {
        if (random) {
            selectChrs[slot] = 0;
            selectRandomChrs[slot] = v;
        } else {
            selectChrs[slot] = v;
            selectRandomChrs[slot] = 0;
        }
        selectColors[slot] = color;
        sndRequest(0x300, 1, 0x7F00, 0);
        if (!(obj->workFlags & 8)) {
            if (slot == 0) {
                sndRequest(0x300, ((s16 *)(b + 0x78))[obj->cursor[slot]], 0x7F00, 5);
            } else if (slot == 1) {
                sndRequest(0x300, ((s16 *)(b + 0x78))[obj->cursor[slot]] + 0x30, 0x7F00, 5);
            }
        }
        if (obj->decider < 0) {
            obj->decider = slot;
        }
        obj->color[slot] = color;
        obj->decided[slot] = 1;
        if (obj->flags[slot] & 4) {
            gameWork.cpuChr = v;
            gameWork.cpuColor = color;
            opponentsForPlayer(&gameWork.players[slot], 0);
        } else if (obj->flags[slot] & 8) {
            gameWork.players[slot].chr = v;
            gameWork.players[slot].color = color;
            opponentsForPlayer(&gameWork.players[slot], 0);
        } else {
            gameWork.players[slot].flags |= 0x40;
            gameWork.players[slot].chr = v;
            gameWork.players[slot].color = color;
            opponentsForPlayer(&gameWork.players[slot], 0);
        }
    }
    return 1;
}

extern s32 selectMoveLeft();
extern s32 selectNextMember();
/* Input words of one entry in the pad table. */
static inline u32 padEntry_unk20(s32 i) {
    return padStates[i].repeat;
}

static inline u32 padEntry_unk24(s32 i) {
    return padStates[i].held;
}

static inline u32 padEntry_unk28(s32 i) {
    return padStates[i].pressed;
}

/* Moves unk58[idx] to the previous or next usable entry; the buttons depend on the side. */
static inline void moveCursor(F5470Obj *obj, F5470Par *par, s32 idx, s32 port) {
    s32 next, prev;
    u32 pad;

    if (idx == par->leftPlayer) {
        if (par->flags & 1) {
            prev = 0x50009;
            next = 0xA0006;
        } else {
            prev = 0x60005;
            next = 0x9000A;
        }
    } else if (idx == par->rightPlayer) {
        if (par->flags & 1) {
            prev = 0x9000A;
            next = 0x60005;
        } else {
            prev = 0xA0006;
            next = 0x50009;
        }
    }
    pad = padEntry_unk20(port);
    if (prev & pad) {
        sndRequest(0x300, 0, 0x7F00, 0);
        do {
            obj->cursor[idx]--;
            if (obj->cursor[idx] < 0) {
                obj->cursor[idx] = obj->charCount - 1;
            }
        } while (obj->chars[obj->cursor[idx]] & 0x1000);
        selectMoveLeft(obj, par, idx, prev);
        selectMarkSame((A53DAC *)obj, (B53DAC *)par, idx);
    } else if (next & pad) {
        sndRequest(0x300, 0, 0x7F00, 0);
        do {
            obj->cursor[idx]++;
            if (obj->cursor[idx] >= obj->charCount) {
                obj->cursor[idx] = 0;
            }
        } while (obj->chars[obj->cursor[idx]] & 0x1000);
        selectMoveLeft(obj, par, idx, next);
        selectMarkSame((A53DAC *)obj, (B53DAC *)par, idx);
    }
}

s32 selectPlayer(F5470Obj *obj, F5470Par *par, s32 idx, s32 unused) {
    s32 i = idx;
    if (obj->flags[idx] == 0) {
        return -1;
    }
    obj->flags[idx] &= ~0x20;
    if (obj->decided[idx] < 0) {
        obj->busyCount++;
        return 0;
    }
    if (obj->decided[idx] != 0) {
        return 0;
    }
    if (idx == par->leftPlayer && par->leftWait != 0) {
        par->leftWait--;
        obj->busyCount++;
        return 0;
    }
    if (idx == par->rightPlayer && par->rightWait != 0) {
        par->rightWait--;
        obj->busyCount++;
        return 0;
    }
    if (obj->flags[idx] & 0xC) {
        i = obj->decider;
    }
    if (idx == par->leftPlayer && par->leftMoveWait != 0) {
        par->leftMoveWait--;
    } else if (idx == par->rightPlayer && par->rightMoveWait != 0) {
        par->rightMoveWait--;
    } else {
        moveCursor(obj, par, idx, i);
    }
    if (idx == par->leftPlayer) {
        if (par->flags & 0x400) {
            goto end;
        }
    } else if (idx == par->rightPlayer) {
        if (par->flags & 0x800) {
            goto end;
        }
    }
    if (padEntry_unk28(i) & 0x100) {
        if (selectDecide(obj, par, idx, obj->color[idx]) != 0) {
            selectNextMember(obj, par, idx);
            selectMarkSame((A53DAC *)obj, (B53DAC *)par, idx);
            return 1;
        }
        selectMarkSame((A53DAC *)obj, (B53DAC *)par, idx);
    }
    if (padEntry_unk28(i) & 0x800) {
        if (obj->color[idx] == 0) {
            obj->color[idx] = 1;
        } else if (obj->color[idx] == 1) {
            obj->color[idx] = 0;
        }
        selectMarkSame((A53DAC *)obj, (B53DAC *)par, idx);
    }
end:
    if (padEntry_unk24(i) & 0xF000F) {
        obj->flags[idx] |= 0x20;
    }
    obj->busyCount++;
    return 0;
}

s32 selectDecideStage(s32 *arg0) {
    extern s32 selectStage;
    extern u16 HSD_Rand();
    u32 *tbl = (u32 *)arg0[5];
    s32 idx;
    u32 v;
    if (tbl[arg0[9]] & 0x1000) {
        sndRequest(0x300, 3, 0x7F00, 0);
        return 0;
    }
    selectStage = -1;
    if ((u8)((u32 *)arg0[5])[arg0[9]] == 0) {
        selectStage = 0;
        do {
            do {
                idx = ((arg0[7] - 2) * HSD_Rand()) / 65536 + 1;
                v = ((u32 *)arg0[5])[idx];
            } while ((u8)v == 0);
        } while (v & 0x1000);
        arg0[9] = idx;
    }
    *(s32 *)((u8 *)&gameWork + 0x44) = (u8)((u32 *)arg0[5])[arg0[9]];
    if (selectStage < 0) {
        selectStage = *(s32 *)((u8 *)&gameWork + 0x44);
    }
    arg0[10] = arg0[10] + 1;
    return 1;
}

s32 selectOptionShown(void *arg0, s32 idx) {
    s32 *p = lbl_80178B48;
    switch (gameWork.mode) {
    case 2:
        if (*(u32 *)((char *)arg0 + 0x148) & 1) {
            return (p + 0x38)[idx];
        }
        return (p + 0x33)[idx];
    case 3:
        return (p + 0x38)[idx];
    case 7:
        return (p + 0x3d)[idx];
    case 8:
        return (p + 0x42)[idx];
    case 9:
        return (p + 0x47)[idx];
    case 4:
        return (p + 0x4c)[idx];
    case 5: return 0;
    case 6: return 0;
    case 10: return 0;
    case 11: return 0;
    case 12: return 0;
    case 13: return 0;
    default:
        return 0;
    }
}

s32 selectSetOptions(void *arg0, MenuSprites *menu, s32 arg2) {
    extern char lbl_80180428[];
    extern s32 selectOption;
    extern s32 lbl_801FE420;
    extern s32 lbl_801FE424;
    extern s32 lbl_801FE45C;
    char *b = lbl_80180428;
    s32 x;
    s32 y;
    s32 gap;
    MenuSprite *p;
    u32 color;
    u32 color1;
    u32 color2;
    s32 left;
    s32 right;

    if (menu->flags & 1) {
        x = 0x140;
        y = 0x12C;
        gap = 0;
    } else if (menu->flags & 2) {
        x = 0xA0;
        y = 0xC2;
        gap = 8;
    } else {
        x = 0x1D0;
        y = 0xC2;
        gap = 8;
    }
    switch (arg2) {
    case 10:
        p = menu->label[0];
        p->x = (x - p->w * 9) << 16;
        MENU_SPRITE_ROW(p, 0);
        p->color0 = 0xFF802000;
        p->color1 = 0xFF8020FF;
        p->colorTime = 0x28;
        p->animFlags |= 4;
        p->text = lbl_801FE420;

        p = menu->arrow[0];
        p->x = (x + p->w) << 16;
        p->w = -p->w;
        if (menu->flags & 1) {
            p->h = 0x14;
        } else {
            p->h = 0x18;
        }
        p->color0 = 0xFF8020FF;
        p->text = lbl_801FE45C;
        p->flags |= 0x10000;

        p = menu->arrow[1];
        p->x = (x + p->w * 9) << 16;
        if (menu->flags & 1) {
            p->h = 0x14;
        } else {
            p->h = 0x18;
        }
        p->color0 = 0xFF8020FF;
        p->text = lbl_801FE45C;
        p->flags |= 0x10000;
        break;
    case 20:
        p = menu->label[0];
        p->color0 = 0xFFFFFFFF;
        p->color1 = 0x808080FF;
        p->colorTime = 0x1E;
        p->animFlags |= 4;
        break;
    case 11:
        if (selectOptionShown(menu, 1)) {
            color = 0x808080FF;
        } else {
            color = 0x202020FF;
        }
        p = menu->label[1];
        p->x = (x - p->w * 9) << 16;
        MENU_SPRITE_ROW(p, 1);
        p->color0 = color - 0xFF;
        p->color1 = color;
        p->colorTime = 0x28;
        p->animFlags |= 4;
        p->text = ((s32 *)(b + 0x294))[*(s32 *)((u8 *)arg0 + 0x24)];
        break;
    case 1:
        p = menu->label[1];
        p->text = ((s32 *)(b + 0x294))[*(s32 *)((u8 *)arg0 + 0x24)];
        break;
    case 12:
        if (selectOptionShown(menu, 2)) {
            color = 0x808080FF;
            color1 = 0xFF4040FF;
            color2 = 0x4040FFFF;
            switch (selectOption) {
            case 0: break;
            case 1: *(s16 *)((u8 *)&gameWork + 0xd0) = 0x46; *(s16 *)((u8 *)&gameWork + 0x240) = 0x82; break;
            case 2: *(s16 *)((u8 *)&gameWork + 0xd0) = 0x50; *(s16 *)((u8 *)&gameWork + 0x240) = 0x78; break;
            case 3: *(s16 *)((u8 *)&gameWork + 0xd0) = 0x5a; *(s16 *)((u8 *)&gameWork + 0x240) = 0x6e; break;
            case 4: *(s16 *)((u8 *)&gameWork + 0xd0) = 0x64; *(s16 *)((u8 *)&gameWork + 0x240) = 0x64; break;
            case 5: *(s16 *)((u8 *)&gameWork + 0xd0) = 0x6e; *(s16 *)((u8 *)&gameWork + 0x240) = 0x5a; break;
            case 6: *(s16 *)((u8 *)&gameWork + 0xd0) = 0x78; *(s16 *)((u8 *)&gameWork + 0x240) = 0x50; break;
            case 7: *(s16 *)((u8 *)&gameWork + 0xd0) = 0x82; *(s16 *)((u8 *)&gameWork + 0x240) = 0x46; break;
            }
        } else {
            color = 0x202020FF;
            color1 = 0x202020FF;
            color2 = 0x202020FF;
        }
        p = menu->label[2];
        p->x = (x - p->w * 9) << 16;
        MENU_SPRITE_ROW(p, 2);
        p->color0 = color - 0xFF;
        p->color1 = color;
        p->colorTime = 0x28;
        p->animFlags |= 4;
        p->text = lbl_801FE424;

        left = selectOption;
        right = 8 - left;
        p = menu->gauge[0];
        p->x = (x + p->w) << 16;
        MENU_SPRITE_ROW(p, 2);
        p->color0 = color1 - 0xFF;
        p->color1 = color1;
        p->colorTime = 0x28;
        p->animFlags |= 4;
        p->text = ((s32 *)(b + 0x3C4))[left];

        p = menu->gauge[1];
        p->x = (x + p->w * left + p->w) << 16;
        MENU_SPRITE_ROW(p, 2);
        p->color0 = color2 - 0xFF;
        p->color1 = color2;
        p->colorTime = 0x28;
        p->animFlags |= 4;
        p->text = ((s32 *)(b + 0x3C4))[right];
        break;
    case 2:
        left = selectOption;
        right = 8 - left;
        p = menu->gauge[0];
        p->text = ((s32 *)(b + 0x3C4))[left];
        p = menu->gauge[1];
        p->x = (x + p->w * left + p->w) << 16;
        p->text = ((s32 *)(b + 0x3C4))[right];
        break;
    case 13:
        if (selectOptionShown(menu, 3)) {
            color = 0x808080FF;
        } else {
            color = 0x202020FF;
        }
        p = menu->label[3];
        p->x = (x - p->w * 9) << 16;
        MENU_SPRITE_ROW(p, 3);
        p->color0 = color - 0xFF;
        p->color1 = color;
        p->colorTime = 0x28;
        p->animFlags |= 4;
        p->text = ((s32 *)(b + 0x320))[*(s32 *)((u8 *)&gameWork + 0x60)];
        break;
    case 3:
        p = menu->label[3];
        p->text = ((s32 *)(b + 0x320))[*(s32 *)((u8 *)&gameWork + 0x60)];
        break;
    case 14:
        if (selectOptionShown(menu, 4)) {
            color = 0x808080FF;
        } else {
            color = 0x202020FF;
        }
        p = menu->label[4];
        p->x = (x - p->w * 9) << 16;
        MENU_SPRITE_ROW(p, 4);
        p->color0 = color - 0xFF;
        p->color1 = color;
        p->colorTime = 0x28;
        p->animFlags |= 4;
        p->text = ((s32 *)(b + 0x394))[gameWork.winsNeeded];
        break;
    case 4:
        p = menu->label[4];
        p->text = ((s32 *)(b + 0x394))[gameWork.winsNeeded];
        break;
    }
    return 0;
}

extern s32 selectOption;
extern int selectSlideStage();
typedef struct { u8 pad0[0x14]; u32 *tab; s32 pad18; s32 cnt; s32 pad20; s32 idx; } S55558;
s32 selectChangeOption(S55558 *arg0, void *arg1, s32 arg2) {
    u8 *p;
    if (arg2 < 0) {
        p = *(u8 **)((u8 *)arg1 + 0x130);
        *(s32 *)(p + 0x68) = *(s32 *)(p + 0x64);
        *(s32 *)(p + 0x64) = *(s32 *)(p + 0x64) << 1;
        *(s32 *)(p + 0x70) = *(s32 *)(p + 0x6c);
        *(s32 *)(p + 0x60) = 0xFF8020FF;
        *(s32 *)(p + 0x5c) = -1;
        *(s32 *)(p + 0x3c) = 4;
        *(s32 *)(p + 0x28) = 4;
        *(u32 *)(p + 8) |= 0x24;
    } else if (arg2 > 0) {
        p = *(u8 **)((u8 *)arg1 + 0x134);
        *(s32 *)(p + 0x68) = *(s32 *)(p + 0x64);
        *(s32 *)(p + 0x64) = *(s32 *)(p + 0x64) << 1;
        *(s32 *)(p + 0x70) = *(s32 *)(p + 0x6c);
        *(s32 *)(p + 0x60) = 0xFF8020FF;
        *(s32 *)(p + 0x5c) = -1;
        *(s32 *)(p + 0x3c) = 4;
        *(s32 *)(p + 0x28) = 4;
        *(u32 *)(p + 8) |= 0x24;
    }
    *(s32 *)((u8 *)arg1 + 0x164) = 4;
    switch (*(s32 *)((u8 *)arg1 + 0x14C)) {
    case 0:
        break;
    case 1:
        sndRequest(0x300, 8, 0x7F00, 0);
        do {
            arg0->idx += arg2;
            if (arg0->idx < 0) {
                arg0->idx = arg0->cnt - 1;
            }
            if (arg0->idx >= arg0->cnt) {
                arg0->idx = 0;
            }
        } while (arg0->tab[arg0->idx] & 0x1000);
        selectSetOptions(arg0, arg1, 1);
        selectSlideStage(arg0, arg1, arg2);
        break;
    case 2:
        sndRequest(0x300, 8, 0x7F00, 0);
        selectOption += arg2;
        if (selectOption < 1) {
            selectOption = 1;
        }
        if (selectOption >= 8) {
            selectOption = 7;
        }
        switch (selectOption) {
        case 0: break;
        case 1: *(s16 *)((u8 *)&gameWork + 0xd0) = 0x46; *(s16 *)((u8 *)&gameWork + 0x240) = 0x82; break;
        case 2: *(s16 *)((u8 *)&gameWork + 0xd0) = 0x50; *(s16 *)((u8 *)&gameWork + 0x240) = 0x78; break;
        case 3: *(s16 *)((u8 *)&gameWork + 0xd0) = 0x5a; *(s16 *)((u8 *)&gameWork + 0x240) = 0x6e; break;
        case 4: *(s16 *)((u8 *)&gameWork + 0xd0) = 0x64; *(s16 *)((u8 *)&gameWork + 0x240) = 0x64; break;
        case 5: *(s16 *)((u8 *)&gameWork + 0xd0) = 0x6e; *(s16 *)((u8 *)&gameWork + 0x240) = 0x5a; break;
        case 6: *(s16 *)((u8 *)&gameWork + 0xd0) = 0x78; *(s16 *)((u8 *)&gameWork + 0x240) = 0x50; break;
        case 7: *(s16 *)((u8 *)&gameWork + 0xd0) = 0x82; *(s16 *)((u8 *)&gameWork + 0x240) = 0x46; break;
        }
        selectSetOptions(arg0, arg1, 2);
        break;
    case 3:
        sndRequest(0x300, 8, 0x7F00, 0);
        *(s32 *)((u8 *)&gameWork + 0x60) += arg2;
        if (*(s32 *)((u8 *)&gameWork + 0x60) < 0) {
            *(s32 *)((u8 *)&gameWork + 0x60) = 4;
        }
        if (*(s32 *)((u8 *)&gameWork + 0x60) >= 5) {
            *(s32 *)((u8 *)&gameWork + 0x60) = 0;
        }
        selectSetOptions(arg0, arg1, 3);
        break;
    case 4:
        sndRequest(0x300, 8, 0x7F00, 0);
        *(s32 *)((u8 *)&gameWork + 0x58) += arg2;
        if (*(s32 *)((u8 *)&gameWork + 0x58) < 1) {
            *(s32 *)((u8 *)&gameWork + 0x58) = 5;
        }
        if (*(s32 *)((u8 *)&gameWork + 0x58) >= 6) {
            *(s32 *)((u8 *)&gameWork + 0x58) = 1;
        }
        selectSetOptions(arg0, arg1, 4);
        break;
    }
    return 0;
}

extern s32 selectMoveOption();
s32 selectUpdateOptions(u8 *arg0, u8 *arg1, s32 arg2) {
    u8 *tab = (u8 *)padStates + 0x20;
    u32 a = *(u32 *)(tab + (*(s32 *)(arg0 + 0x34) << 6));
    u32 b;
    if ((a & 0x10008) && !(a & 0xC0003)) {
        sndRequest(0x300, 7, 0x7F00, 0);
        do {
            *(s32 *)(arg1 + 0x14C) = *(s32 *)(arg1 + 0x14C) - 1;
            if (*(s32 *)(arg1 + 0x14C) < 0) {
                *(s32 *)(arg1 + 0x14C) = 4;
            }
            if (*(s32 *)(arg1 + 0x14C) >= 5) {
                *(s32 *)(arg1 + 0x14C) = 0;
            }
        } while (selectOptionShown(arg1, *(s32 *)(arg1 + 0x14C)) == 0);
        selectMoveOption(arg0, arg1, arg2);
    } else if ((a & 0x20004) && !(a & 0xC0003)) {
        sndRequest(0x300, 7, 0x7F00, 0);
        do {
            *(s32 *)(arg1 + 0x14C) = *(s32 *)(arg1 + 0x14C) + 1;
            if (*(s32 *)(arg1 + 0x14C) < 0) {
                *(s32 *)(arg1 + 0x14C) = 4;
            }
            if (*(s32 *)(arg1 + 0x14C) >= 5) {
                *(s32 *)(arg1 + 0x14C) = 0;
            }
        } while (selectOptionShown(arg1, *(s32 *)(arg1 + 0x14C)) == 0);
        selectMoveOption(arg0, arg1, arg2);
    }
    b = *(u32 *)(tab + (*(s32 *)(arg0 + 0x34) << 6));
    if ((b & 0x80002) && !(b & 0x3000C)) {
        if (selectChangeOption((S55558 *)arg0, arg1, 1) != 0) {
            return 1;
        }
        goto end;
    }
    if ((b & 0x40001) && !(b & 0x3000C)) {
        if (selectChangeOption((S55558 *)arg0, arg1, -1) != 0) {
            return 1;
        }
        goto end;
    }
    if (*(u32 *)((u8 *)padStates + (*(s32 *)(arg0 + 0x34) << 6) + 0x28) & 0x500) {
        if (*(u32 *)(arg1 + 0x148) & 1) {
            if (selectDecideStage((s32 *)arg0) != 0) {
                sndRequest(0x300, 1, 0x7F00, 0);
                *(s32 *)(arg1 + 0x14C) = 0;
                selectMoveOption(arg0, arg1, arg2);
                selectSetOptions(arg0, (MenuSprites *)arg1, 0x14);
                return 1;
            }
            sndRequest(0x300, 3, 0x7F00, 0);
            goto end;
        }
        sndRequest(0x300, 1, 0x7F00, 0);
        *(s32 *)(arg1 + 0x14C) = 0;
        selectMoveOption(arg0, arg1, arg2);
        selectSetOptions(arg0, (MenuSprites *)arg1, 0x14);
        return 1;
    }
end:
    return 0;
}

extern s32 selectChrs[];
extern s32 selectColors[];
s32 selectMoveRight();
s32 selectAnimHidden();
s32 selectOpenOptions();
s32 selectAnimRandom();

static inline s32 checkAbort55BD0(s32 *a, u8 *b) {
    if (a[0] & 0x20) {
        return 0;
    }
    if (gameWork.mode == 2 && *(s32 *)(b + 0x150) != 0) {
        return 0;
    }
    if (padAll[10] & 0x200) {
        sndRequest(0x300, 5, 0x7F00, 0);
        *(u32 *)(sysWork + 0x1370) |= 0x20;
        a[0] |= 2;
        return -1;
    }
    return 0;
}

static inline void updateEntries55BD0(s32 *a, u8 *b) {
    s32 i;
    for (i = 0; i < gameWork.playerMax; i++) {
        u8 *s = (u8 *)&gameWork + i * 0x170;
        if ((*(u16 *)(s + 0xA4) & 1) && a[0xE + i] == 2 && *(s16 *)(s + 0xAA) == 2) {
            a[0xE + i] = 1;
            a[0x12 + i] = 0;
            a[0x16 + i] = selectFindSlot((void *)a, selectChrs[i]);
            a[0x1A + i] = selectColors[i];
            selectMoveRight(a, b, i);
        }
    }
}

static inline s32 hasNextScene55BD0(void) {
    switch (gameWork.mode) {
    case 5:
    case 6:
        gameCountActive(0);
        return 0;
    case 2:
        gameCountActive(0);
        return 1;
    case 9:
        gameCountActive(0);
        return 1;
    case 0:
    case 1:
    case 10:
    case 11:
    case 12:
    case 13:
        return 0;
    case 3:
    case 4:
    case 7:
    case 8:
        return 1;
    default:
        return 0;
    }
}

s32 selectUpdate(s32 *a, u8 *b, s32 c) {
    s32 j;
    s32 n;
    if (checkAbort55BD0(a, b) != 0) {
        return -1;
    }
    updateEntries55BD0(a, b);
    switch (a[2]) {
    case 0:
        a[4] = 0;
        n = 0;
        for (j = 0; j < gameWork.playerMax; j++) {
            if (selectPlayer((void *)a, (void *)b, j, c) > 0) {
                n++;
            }
        }
        if (n != 0) {
            selectNextPlayer((void *)a);
        }
        if (a[4] == 0) {
            *(u32 *)&gameWork |= 1;
            a[2]++;
        }
        if (*(u32 *)(b + 0x148) & 0x30) {
            selectAnimRandom(a, b, c);
        }
        if (*(u32 *)(b + 0x148) & 0xC000000) {
            selectAnimHidden(a, b, c);
        }
        break;
    case 1:
        if (*(s32 *)(b + 0x15C) == 0 && *(s32 *)(b + 0x160) == 0) {
            a[2]++;
        }
        break;
    case 2:
        if (!(*(u32 *)(b + 0x148) & 0xC00)) {
            if (*(u32 *)(b + 0x148) & 1) {
                *(s32 *)(b + 0x164) = 30;
                a[2] = 3;
            } else if (hasNextScene55BD0()) {
                selectOpenOptions(a, b, c);
                a[2] = 5;
            } else {
                a[2] = 0xF0;
            }
        }
        break;
    case 3:
        if (*(s32 *)(b + 0x164) != 0) {
            *(s32 *)(b + 0x164) -= 1;
        } else {
            for (n = 0; n < 2; n++) {
                gameWork.fight[0xD] = 12;
                gameWork.fight[0xE] = ((s32 *)(b + 0x154))[n];
                gameWork.fight[0x11] = 0x10000000;
                taskSendAll(0x100);
                gameWork.fight[0xD] = 11;
                gameWork.fight[0xE] = ((s32 *)(b + 0x154))[n];
                gameWork.fight[0x11] = 0x20000000;
                taskSendAll(0x100);
                gameWork.fight[0xD] = 0x18;
                gameWork.fight[0xE] = ((s32 *)(b + 0x154))[n];
                gameWork.fight[0xF] = 0x26;
                taskSendAll(0x100);
            }
            if (hasNextScene55BD0()) {
                selectOpenOptions(a, b, c);
                a[2] = 5;
            } else {
                a[2] = 0xF0;
            }
        }
        break;
    case 4:
        break;
    case 5:
        if (*(s32 *)(b + 0x164) != 0) {
            *(s32 *)(b + 0x164) -= 1;
        } else if (selectUpdateOptions((u8 *)a, b, c) > 0) {
            a[2]++;
        }
        break;
    case 6:
        if (*(s32 *)(b + 0x164) != 0) {
            *(s32 *)(b + 0x164) -= 1;
        } else {
            a[2] = 0xF0;
        }
        break;
    case 0xF0:
        return 0;
    }
    return 1;
}

s32 selectDrawHelp(s32 *arg0) {
    s32 pad[2];
    switch (arg0[2]) {
    case 0:
        if (arg0[0] & 0x40) {
            spriteBegin(0x69, 4);
            spriteCurSetTex(0xB, 0, 0);
            spriteCurSetPos(0x60, 0x1AC);
            spriteCurSetSize(0x80, 0x10);
            spriteCurClear();
            spriteBegin(0x69, 4);
            spriteCurSetTex(0xD, 0, 0);
            spriteCurSetPos(0x110, 0x1AC);
            spriteCurSetSize(0x110, 0x10);
            spriteCurClear();
        } else {
            spriteBegin(0x69, 4);
            spriteCurSetTex(0xB, 0, 0);
            spriteCurSetPos(0x20, 0x1AC);
            spriteCurSetSize(0x80, 0x10);
            spriteCurClear();
            spriteBeginCentered(0x69, 4);
            spriteCurSetTex(0xD, 0, 0);
            spriteCurSetPos(0x134, 0x1B4);
            spriteCurSetSize(0x110, 0x10);
            spriteCurClear();
            if (arg0[0] & 1) {
                spriteBegin(0x69, 4);
                spriteCurSetTex(0xC, 0, 0);
                spriteCurSetPos(0x1C8, 0x1AC);
                spriteCurSetSize(0x98, 0x10);
                spriteCurClear();
            }
        }
        break;
    default:
        if (gameWork.mode != 5 && gameWork.mode != 6) {
            if (arg0[0] & 1) {
                spriteBegin(0x69, 4);
                spriteCurSetTex(0xB, 0, 0);
                spriteCurSetPos(0x80, 0x1AC);
                spriteCurSetSize(0x80, 0x10);
                spriteCurClear();
                spriteBegin(0x69, 4);
                spriteCurSetTex(0xC, 0, 0);
                spriteCurSetPos(0x168, 0x1AC);
                spriteCurSetSize(0x98, 0x10);
                spriteCurClear();
            } else {
                spriteBeginCentered(0x69, 4);
                spriteCurSetTex(0xB, 0, 0);
                spriteCurSetPos(0x140, 0x1B4);
                spriteCurSetSize(0x80, 0x10);
                spriteCurClear();
            }
        }
        break;
    }
    return 1;
}

void selectCamCreate(void) {
    extern void *GObj_Create(s32, s32, s32);
    extern void GObj_SetupGXLinkMax(void *, void *, s32);
    extern void gobjSetObj(s32 *, u8, s32);
    extern u8 gobjKindCObj;
    extern f32 lbl_802009E8;
    extern f32 lbl_802009EC;
    extern f32 lbl_802009F0;
    extern f32 lbl_802009F4;
    extern f32 lbl_802009F8;
    extern f32 lbl_802009FC;
    extern f32 lbl_80200A00;
    extern f32 lbl_80200A04;
    extern f32 lbl_80200A08;
    extern f32 lbl_80200A0C;
    extern void camGXProc();
    f32 v[3];
    u8 sp18[16];
    u8 sp10[8];
    s32 o;
    f32 *p;
    s32 *q;
    s32 pad[2];

    q = (s32 *)GObj_Create(0, 0, 0x80);
    o = HSD_CObjAlloc();
    HSD_CObjSetFlags(o, 0);
    HSD_CObjSetProjectionType(o, 1);
    HSD_CObjGetViewportf(o, sp18);
    HSD_CObjGetScissor(o, sp10);
    HSD_CObjSetViewportfx4(o, 0.0f, 640.0f, 0.0f, 480.0f);
    HSD_CObjSetScissorx4(o, 0, 0x280, 0, 0x1E0);
    p = v;
    p[0] = 0.0f;
    p[1] = 10.0f;
    p[2] = 40.0f;
    HSD_CObjSetEyePosition(o, p);
    p[0] = 0.0f;
    p[1] = 10.0f;
    p[2] = 35.0f;
    HSD_CObjSetInterest(o, p);
    HSD_CObjSetRoll(o, 0.0f);
    HSD_CObjSetNear(o, 0.1f);
    HSD_CObjSetFar(o, 32768.0f);
    HSD_CObjSetOrtho(o, 0.0f, 480.0f, 0.0f, 640.0f);
    HSD_CObjSetPerspective(o, 25.0f, 1.27f);
    {
        s32 oo = o;
        u8 b = gobjKindCObj;
        gobjSetObj(q, b, oo);
    }
    GObj_SetupGXLinkMax(q, camGXProc, 0xA);
    q[9] = 0x40100401;
    q[8] = 0;
}

void selectCamFree(void) {
    M2C_UNK HSD_GObjFree();
    u32 gobjFind(M2C_UNK);
    if (gobjFind(0) != 0U) {
        HSD_GObjFree();
    }
}

void selectLightCreate(void *arg0) {
    s32 pad[2];
    s32 h2;
    s32 h;
    s32 i;
    s32 r;
    s32 s;
    if (arg0 != 0) {
        for (i = 0;; i++) {
            r = lightLoad(arg0, i, 0);
            if (r == 0) break;
            h = GObj_Create(0x6000, 10, 0x80);
            gobjSetObj(h, gobjKindLObj, r);
            GObj_SetupGXLink(h, (void *)lightGXProc, 0, 0x80);
        }
    } else {
        h2 = GObj_Create(0x6000, 10, 0x80);
        s = HSD_LObjLoadDesc(lbl_80180AFC);
        gobjSetObj(h2, gobjKindLObj, s);
        GObj_SetupGXLink(h2, (void *)lightGXProc, 0, 0x80);
    }
}

void selectLightFree(void) {
    M2C_UNK lightFreeAll();
    lightFreeAll();
}

void selectClearWork(char *a) {
    *(s32 *)(a + 0x148) = 0;
    *(s32 *)(a + 0x14c) = 0;
    *(s32 *)(a + 0x150) = ((s32 *)&gameWork)[0x12];
    *(s32 *)(a + 0x158) = 0;
    *(s32 *)(a + 0x154) = 0;
    *(s32 *)(a + 0x168) = 0;
    *(s32 *)(a + 0x164) = 0;
    *(s32 *)(a + 0x160) = 0;
    *(s32 *)(a + 0x15c) = 0;
    *(s32 *)(a + 0x170) = 0;
    *(s32 *)(a + 0x16c) = 0;
    *(s32 *)(a + 0x178) = 0;
    *(s32 *)(a + 0x174) = 0;
    *(s32 *)(a + 0x180) = 0;
    *(s32 *)(a + 0x17c) = 0;
}

typedef struct Vec5664C { f32 x, y, z; } Vec5664C;
typedef struct Ring5664C {
    s32 ids[4];
    u8 pad10[0x150];
    Vec5664C rings[4][19];
    u32 colors[19];
} Ring5664C;

static Vec5664C selectRingPosOne[19];
static Vec5664C selectRingPosTwo[19];
static Vec5664C selectRingOutOne[19];
static Vec5664C selectRingOutTwo[19];
static u32 selectRingColors[19];

#define SIN_DEG(deg) (sinTable[(((s32)(182.04445f * (deg)) + 2) >> 2) & 0x3FFF])
#define COS_DEG(deg) (sinTable[((((s32)(182.04445f * (deg)) + 2) >> 2) + 0x1000) & 0x3FFF])

static inline f32 sinDeg(f32 deg) {
    s32 angle = 182.04445f * deg;
    return sinTable[((angle + 2) >> 2) & 0x3FFF];
}

void selectInitIcons(u8 *arg0) {
    s32 half;
    s32 j;
    s32 k;
    s32 inc;
    f32 step;
    s32 i;
    s32 n = 0;

    for (i = 0; i < 18; i++) {
        u32 *p = (u32 *)(*(u8 **)(arg0 + 0x18) + i * 4);
        u32 v = *p;
        s32 id = v & 0xFF;
        if (id == 4) {
            if (((u32 *)optionData)[9] & 8) {
                *p = v & ~0x1000;
                n++;
                *(u32 *)(*(u8 **)(arg0 + 0x14) + 0x24) &= ~0x1000;
            } else {
                *p = v | 0x1000;
                *(u32 *)(*(u8 **)(arg0 + 0x14) + 0x24) |= 0x1000;
            }
        } else if (id == 7) {
            if (((u32 *)optionData)[9] & 4) {
                *p = v & ~0x1000;
                n++;
                *(u32 *)(*(u8 **)(arg0 + 0x14) + 0x20) &= ~0x1000;
            } else {
                *p = v | 0x1000;
                *(u32 *)(*(u8 **)(arg0 + 0x14) + 0x20) |= 0x1000;
            }
        } else if (id == 15) {
            if (((u32 *)optionData)[9] & 2) {
                *p = v & ~0x1000;
                n++;
                *(u32 *)(*(u8 **)(arg0 + 0x14) + 0x28) &= ~0x1000;
            } else {
                *p = v | 0x1000;
                *(u32 *)(*(u8 **)(arg0 + 0x14) + 0x28) |= 0x1000;
            }
        } else if (id == 9) {
            if (((u32 *)optionData)[9] & 1) {
                *p = v & ~0x1000;
                n++;
            } else {
                *p = v | 0x1000;
            }
        } else if (id != 5) {
            if (!(v & 0x1000)) {
                n++;
            }
        }
    }
    if (n < 0x11) {
        n++;
        *(u32 *)(*(u8 **)(arg0 + 0x18) + 0x48) &= ~0x1000;
    } else {
        *(u32 *)(*(u8 **)(arg0 + 0x18) + 0x48) |= 0x1000;
    }

    step = 360.0f / n;
    for (i = 0; i < n; i++) {
        selectRingPosOne[i].x = 6.0f * SIN_DEG(45.0f + step * i);
        selectRingPosOne[i].y = 5.5f * SIN_DEG(225.0f + step * i);
        selectRingPosOne[i].z = 7.0f * SIN_DEG(90.0f + step * i);
        selectRingPosOne[i].x += -8.5f - -1.5f * COS_DEG(180.0f + (45.0f + step * i));
        selectRingPosOne[i].y += 8.5f - 0.5f * COS_DEG(180.0f + (225.0f + step * i));
        selectRingPosOne[i].z += -19.0f - 0.0f * COS_DEG(180.0f + (90.0f + step * i));
        selectRingPosTwo[i].x = 7.5f * SIN_DEG(45.0f + step * i);
        selectRingPosTwo[i].y = 0.0f * -sinDeg(step * i);
        selectRingPosTwo[i].z = 13.0f * SIN_DEG(90.0f + step * i);
        selectRingPosTwo[i].x += -9.5f - 0.0f * COS_DEG(180.0f + (45.0f + step * i));
        selectRingPosTwo[i].y += 4.5f - 1.0f * COS_DEG(step * i);
        selectRingPosTwo[i].z += -22.0f - 0.5f * COS_DEG(180.0f + (90.0f + step * i));
        selectRingOutOne[i].x = 36.0f * SIN_DEG(45.0f + step * i);
        selectRingOutOne[i].y = 35.5f * SIN_DEG(225.0f + step * i);
        selectRingOutOne[i].z = 37.0f * SIN_DEG(90.0f + step * i);
        selectRingOutOne[i].x += -8.5f - 28.5f * COS_DEG(180.0f + (45.0f + step * i));
        selectRingOutOne[i].y += 8.5f - 30.5f * COS_DEG(180.0f + (225.0f + step * i));
        selectRingOutOne[i].z += -19.0f - 30.0f * COS_DEG(180.0f + (90.0f + step * i));
        selectRingOutTwo[i].x = 27.5f * SIN_DEG(45.0f + step * i);
        selectRingOutTwo[i].y = 20.0f * SIN_DEG(step * i);
        selectRingOutTwo[i].z = 33.0f * SIN_DEG(90.0f + step * i);
        selectRingOutTwo[i].x += -9.5f - 20.0f * COS_DEG(180.0f + (45.0f + step * i));
        selectRingOutTwo[i].y += 4.5f - 21.0f * COS_DEG(step * i);
        selectRingOutTwo[i].z += -22.0f - 20.5f * COS_DEG(180.0f + (90.0f + step * i));
    }

    half = n / 2;
    inc = 200 / half;
    for (j = 0, k = 0; j < n; j++) {
        s32 m = inc * k;
        selectRingColors[j] = 0xFFFFFFFF - ((m << 24) | ((m << 8) | (m << 16)));
        if (j < half) {
            k++;
        } else {
            k--;
        }
    }
}

typedef struct Icon57A80 {
    s32 state;
    u32 flags;
    u32 animFlags;
    u8 padC[0x18];
    s32 posTime;
    s32 colorTime;
    u8 pad2C[0xC];
    s32 scaleTime;
    u8 pad3C[0x10];
    s32 x;
    s32 destX;
    s32 y;
    s32 destY;
    s32 color;
    u32 destColor;
    s32 w;
    u8 pad68[4];
    s32 h;
    u8 pad70[0x6C];
    s32 text;
    u8 padE0[8];
    u8 tex;
    u8 image;
    u8 palette;
    u8 padEB[5];
    f32 scale;
    f32 destScale;
    u8 padF8[4];
    Vec5664C pos3d;
    Vec5664C destPos3d;
    f32 width3d;
    u8 pad118[0x10];
    s32 primImage;
} Icon57A80;

typedef struct Par57A80 {
    union {
        struct {
            Icon57A80 *left[19];
            Icon57A80 *right[19];
        };
        Icon57A80 *icons[2][19];
    };
    union {
        struct {
            Icon57A80 *leftRandom[3];
            Icon57A80 *rightRandom[3];
        };
        Icon57A80 *random[2][3];
    };
    Icon57A80 *unkB0;
    Icon57A80 *unkB4[2];
    Icon57A80 *name[2];
    union {
        struct {
            Icon57A80 *leftPick[5];
            Icon57A80 *rightPick[5];
        };
        Icon57A80 *picks[2][5];
    };
    Icon57A80 *unkEC;
    u8 padF0[0xC];
    Icon57A80 *unkFC[2];
    Icon57A80 *unk104[2];
    u8 pad10C[0x2C];
    Icon57A80 *unk138[2];
    u8 pad140[8];
    u32 flags;
    u8 pad14C[8];
    union {
        struct {
            s32 unk154;
            s32 unk158;
        };
        s32 slots[2];
    };
    s32 previewWait0;
    s32 previewWait1;
    s32 leftWait;
    s32 rightWait;
    s32 leftMoveWait;
    s32 rightMoveWait;
} Par57A80;

/* Copies a position. */
static inline void copyPos(Vec5664C *in, Vec5664C *out) {
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

/* Wraps an index that ran past the end of the ring. */
static inline s32 ringNext(s32 idx) {
    if (idx >= 19) {
        return idx - 19;
    }
    return idx;
}

/* Wraps an index that ran past the start of the ring. */
static inline s32 ringPrev(s32 idx) {
    if (idx < 0) {
        return idx + 19;
    }
    return idx;
}

/* The character's id in both of the icon's low bytes. */
static inline void setIconChara(Icon57A80 *icon, u16 id) {
    icon->primImage = id | (id << 8);
}

/* Sprite frames of each ring entry: ring icon, picked portrait and name. */
static const u8 charIcons[20] = {
    0x10, 0x01, 0x04, 0x05, 0x0D, 0x14, 0x08, 0x0C, 0x06, 0x0E,
    0x02, 0x0A, 0x09, 0x07, 0x0F, 0x03, 0x0B, 0x00, 0x11, 0x00,
};
static const u8 charPicks[20] = {
    0x10, 0x01, 0x04, 0x05, 0x0D, 0x12, 0x08, 0x0C, 0x06, 0x0E,
    0x02, 0x0A, 0x13, 0x07, 0x0F, 0x03, 0x0B, 0x00, 0x11, 0x00,
};
static const u8 charNames[20] = {
    0x10, 0x01, 0x04, 0x05, 0x0D, 0x00, 0x08, 0x0C, 0x06, 0x0E,
    0x02, 0x0A, 0x09, 0x07, 0x0F, 0x03, 0x0B, 0x00, 0x11, 0x00,
};

/* Sets up the character select sprites for the current mode. */
s32 selectInitSprites(A53DAC *obj, Par57A80 *par) {
    extern char lbl_80180428[];
    int i, j, n;
    int count;
    Vec5664C *ring;
    char *str = lbl_80180428;
    const u8 *chars = charIcons;
    int side;
    s32 idx;
    s32 a, b;
    f32 x;
    Icon57A80 *icon;
    Icon57A80 *other;
    s32 sel[4];

    switch (gameWork.mode) {
    case 0:
    case 1:
        break;
    case 2:
        count = 0;
        for (i = 0; i < gameWork.playerMax; i++) {
            if (obj->playerFlags[i] != 0 && (obj->playerFlags[i] & 1)) {
                count++;
            }
        }
        if (count >= 2) {
            par->flags |= 1;
            ring = selectRingPosTwo;
        } else {
            ring = selectRingPosOne;
        }
        break;
    case 3:
        par->flags |= 1;
        ring = selectRingPosTwo;
        break;
    case 4:
        par->flags |= 1;
        ring = selectRingPosTwo;
        break;
    case 5:
        ring = selectRingPosOne;
        break;
    case 6:
        ring = selectRingPosOne;
        break;
    case 7:
        par->flags |= 1;
        ring = selectRingPosTwo;
        break;
    case 8:
        par->flags |= 1;
        ring = selectRingPosTwo;
        break;
    case 9:
        ring = selectRingPosOne;
        break;
    case 10:
    case 11:
    case 12:
    case 13:
        break;
    }

    par->unk154 = par->unk158 = a = -1;
    b = -1;
    for (i = 0; i < gameWork.playerMax; i++) {
        if (obj->playerFlags[i] != 0) {
            if (par->unk154 == -1) {
                par->unk154 = i;
            } else {
                par->unk158 = i;
            }
            if (obj->playerFlags[i] & 1) {
                a = i;
            } else if (obj->playerFlags[i] & 2) {
                b = i;
            }
        }
    }
    if (par->flags & 1) {
        switch (gameWork.mode) {
        case 4:
        case 7:
            if (!(obj->playerFlags[par->unk154] & 1)) {
                par->flags |= 0x800000;
            } else {
                par->flags |= 0x400000;
            }
            break;
        }
    } else if (b != -1 && a > b) {
        par->flags |= 2;
    }

    sel[0] = obj->cursor[par->unk154];
    sel[1] = obj->cursor[par->unk158];
    if (gameWork.players[par->unk154].flags & 0x40) {
        par->flags |= 0x4000;
    } else if (obj->tbl[sel[0]] == 0) {
        par->flags |= 0x10;
    }
    if (gameWork.players[par->unk158].flags & 0x40) {
        par->flags |= 0x8000;
    } else if (obj->tbl[sel[1]] == 0) {
        par->flags |= 0x20;
    }

    {
        u32 mask[2] = {0x4000, 0x8000};
        for (side = 0; side < 2; side++) {
            if (par->flags & mask[side]) {
                for (j = 0; j < 3; j++) {
                    par->random[side][j]->flags |= 0x10000;
                }
                for (j = 0; j < 19; j++) {
                    par->icons[side][j]->flags |= 0x10000;
                }
            } else {
                for (j = 0; j < 3; j++) {
                    icon = par->random[side][j];
                    copyPos(&ring[0], &icon->pos3d);
                    if (j == 1) {
                        icon->width3d = -icon->width3d;
                        icon->pos3d.x -= 2.5f;
                    }
                    if (j == 2) {
                        icon->pos3d.x += 2.5f;
                    }
                }
                if (par->flags & 1) {
                    for (j = 0, n = 0; j < 19; j++, n++) {
                        idx = ringNext(j + sel[side]);
                        if (obj->tbl[idx] & 0x1000) {
                            n--;
                        } else {
                            icon = par->icons[side][idx];
                            setIconChara(icon, chars[idx]);
                            copyPos(&ring[n], &icon->pos3d);
                            icon->color = selectRingColors[n];
                        }
                    }
                } else {
                    for (j = 0, n = 0; j < 19; j++, n++) {
                        idx = ringPrev(sel[side] - j);
                        if (obj->tbl[idx] & 0x1000) {
                            n--;
                        } else {
                            icon = par->icons[side][idx];
                            setIconChara(icon, chars[idx]);
                            copyPos(&ring[n], &icon->pos3d);
                            icon->color = selectRingColors[n];
                        }
                    }
                }
            }
        }
    }

    if (par->flags & 1) {
        for (i = 0; i < 3; i++) {
            icon = par->rightRandom[i];
            icon->pos3d.x = -icon->pos3d.x;
            if (i == 0) {
                icon->width3d = -icon->width3d;
            }
        }
        icon = par->rightRandom[1];
        other = par->rightRandom[2];
        x = icon->pos3d.x;
        icon->pos3d.x = other->pos3d.x;
        other->pos3d.x = x;
        for (i = 0; i < 19; i++) {
            icon = par->right[i];
            icon->pos3d.x = -icon->pos3d.x;
            if (i == 0) {
                icon->primImage = 0x1313;
            } else {
                icon->width3d = -icon->width3d;
            }
        }
    } else {
        for (i = 0; i < 3; i++) {
            icon = par->leftRandom[i];
            icon->pos3d.x = -icon->pos3d.x;
            if (i == 0) {
                icon->width3d = -icon->width3d;
            }
        }
        icon = par->leftRandom[1];
        other = par->leftRandom[2];
        x = icon->pos3d.x;
        icon->pos3d.x = other->pos3d.x;
        other->pos3d.x = x;
        for (i = 0; i < 19; i++) {
            icon = par->left[i];
            icon->pos3d.x = -icon->pos3d.x;
            if (i == 0) {
                icon->primImage = 0x1313;
            } else {
                icon->width3d = -icon->width3d;
            }
        }
    }

    icon = par->unkB4[0];
    icon->x = 0;
    icon = par->unkB4[1];
    icon->x = 0x2800000;
    icon->w = -icon->w;
    icon = par->unkB0;
    if (par->flags & 1) {
        icon->x = (0x140 - icon->w / 2) << 16;
    } else if (par->flags & 2) {
        icon->x = 0;
        icon->w = icon->w * 3 + 0x18;
    } else {
        icon->x = (0x140 - icon->w / 2) << 16;
        icon->w = icon->w * 3 + 0x18;
    }

    icon = par->unkEC;
    switch (gameWork.mode) {
    case 0:
    case 1:
        break;
    case 2:
        icon->text = *(s32 *)(str + 0x73C);
        break;
    case 3:
        icon->text = *(s32 *)(str + 0x740);
        break;
    case 4:
        icon->text = *(s32 *)(str + 0x744);
        break;
    case 5:
        icon->text = *(s32 *)(str + 0x748);
        break;
    case 6:
        icon->text = *(s32 *)(str + 0x74C);
        break;
    case 7:
        icon->text = *(s32 *)(str + 0x750);
        break;
    case 9:
        icon->text = *(s32 *)(str + 0x754);
        break;
    case 8:
        icon->text = *(s32 *)(str + 0x758);
        break;
    case 10:
    case 11:
    case 12:
    case 13:
        break;
    }

    {
        u32 mask[2] = {0x4000, 0x8000};
        for (i = 0; i < 2; i++) {
            icon = par->name[i];
            icon->image = charNames[sel[i]];
            icon->palette = charNames[sel[i]];
            if (par->flags & mask[i]) {
                icon->flags |= 0x10000;
            }
        }
        icon = par->name[1];
        icon->x = 0x2800000;
        icon->w = -icon->w;
        if (par->flags & 0x20) {
            icon->image = 0x11;
            icon->palette = 0x11;
            icon->w = 0x100;
            icon->x = 0x1800000;
        }
    }
    {
        u32 mask[2] = {0x4000, 0x8000};
        s32 shownX[2] = {-0x5C0000, 0x2DC0000};
        s32 hiddenX[2] = {0x780000, 0x2080000};
        for (i = 0; i < 2; i++) {
            icon = par->unk104[i];
            if (par->flags & mask[i]) {
                icon->x = hiddenX[i];
            } else {
                icon->x = shownX[i];
            }
            icon->y = 0x1A40000;
            if (par->flags & 1) {
                icon->y = 0x1950000;
                icon->scale = 0.75f;
            } else {
                icon->y = 0x1860000;
            }
        }
    }
    {
        u32 mask[2] = {0x4000, 0x8000};
        s32 x0[2] = {-0x60, 0x60};
        s32 x1[2] = {-0x60, 0x60};
        s32 y[2] = {0x92, 0x48};
        s32 hiddenX[2] = {0x780000, 0x2080000};
        f32 scale;
        s32 *px;
        s32 *py;
        if (par->flags & 1) {
            scale = 0.75f;
            px = x1;
            py = &y[1];
        } else {
            scale = 1.0f;
            px = x0;
            py = &y[0];
        }
        for (i = 0; i < 5; i++) {
            for (j = 0; j < 2; j++) {
                icon = par->picks[j][i];
                icon->image = charPicks[sel[j]];
                icon->x = (px[j] + 0x140) << 16;
                icon->y = (*py + 0xF0) << 16;
                icon->scale = scale;
            }
        }
        for (i = 0; i < 2; i++) {
            if (par->flags & mask[i]) {
                icon = par->picks[i][0];
                icon->x = hiddenX[i];
                icon->y = 0x1950000;
            }
        }
    }
    {
        s32 cursorX[2] = {0x500000, 0x1B00000};
        for (i = 0; i < 2; i++) {
            icon = par->unk138[i];
            icon->x = cursorX[i];
            selectMarkSame(obj, (B53DAC *)par, par->slots[i]);
        }
    }
    {
        u32 mask[2] = {0x4000, 0x8000};
        s32 labelX[2] = {0x200000, 0x2000000};
        for (i = 0; i < 2; i++) {
            icon = par->unkFC[i];
            icon->x = labelX[i];
            switch (gameWork.mode) {
            case 7:
                icon->text = ((s32 *)(str + 0x774))[2];
                if (i == 0) {
                    icon->x += 0x3C0000;
                }
                break;
            case 3:
            case 8:
                icon->text = ((s32 *)(str + 0x774))[i];
                break;
            default:
                if (obj->playerFlags[i] & 1) {
                    icon->text = ((s32 *)(str + 0x774))[i];
                } else {
                    icon->text = ((s32 *)(str + 0x774))[2];
                    if (i == 0) {
                        icon->x += 0x3C0000;
                    }
                }
                break;
            }
            if (par->flags & mask[i]) {
                icon->flags |= 0x10000;
            }
        }
    }
    ((struct G801A8D78 *)sysWork)->msgArg0 = 0;
    taskSendAll(0x40000);
    return 0;
}

s32 selectMoveLeft(A53DAC *obj, Par57A80 *par, s32 slot, s32 pad) {
    s32 i, n;
    Vec5664C *ring;
    u8 *chars = (u8 *)lbl_80178B48;
    s32 sel, idx;
    Icon57A80 *icon;

    if (par->flags & 1) {
        ring = selectRingPosTwo;
    } else {
        ring = selectRingPosOne;
    }
    if (slot == par->unk154) {
        sel = obj->cursor[slot];
        if (obj->tbl[sel] == 0) {
            par->flags |= 0x10;
        } else {
            par->flags &= ~0x10;
        }
        if (obj->tbl[sel] == 0x12) {
            par->flags |= 0x4000000;
        } else if (par->flags & 0x4000000) {
            icon = par->left[18];
            icon->primImage = 0x1111;
            icon->color = -1;
            icon->animFlags &= ~4;
            par->flags &= ~0x4000000;
        }
        if (par->flags & 1) {
            for (i = 0, n = 0; i < 19; i++, n++) {
                idx = ringNext(sel + i);
                if (obj->tbl[idx] & 0x1000) {
                    n--;
                } else {
                    icon = par->left[idx];
                    if (par->flags & 1) {
                        icon->destPos3d.x = ring[n].x;
                    } else {
                        icon->destPos3d.x = -ring[n].x;
                    }
                    icon->destPos3d.y = ring[n].y;
                    icon->destPos3d.z = ring[n].z;
                    icon->destColor = selectRingColors[n];
                    icon->posTime = icon->colorTime = 10;
                    icon->animFlags |= 0x1004;
                }
            }
        } else {
            for (i = 0, n = 0; i < 19; i++, n++) {
                idx = ringPrev(sel - i);
                if (obj->tbl[idx] & 0x1000) {
                    n--;
                } else {
                    icon = par->left[idx];
                    if (par->flags & 1) {
                        icon->destPos3d.x = ring[n].x;
                    } else {
                        icon->destPos3d.x = -ring[n].x;
                    }
                    icon->destPos3d.y = ring[n].y;
                    icon->destPos3d.z = ring[n].z;
                    icon->destColor = selectRingColors[n];
                    icon->posTime = icon->colorTime = 10;
                    icon->animFlags |= 0x1004;
                }
            }
        }
        icon = par->name[0];
        icon->image = chars[sel + 0x28];
        icon->palette = chars[sel + 0x28];
        if (sel == 0x12) {
            icon->flags |= 0x10000;
        } else {
            icon->flags &= ~0x10000;
        }
        icon = par->leftPick[obj->memberCount[slot]];
        if (!(par->flags & 0x10)) {
            icon->image = chars[sel + 0x14];
        }
        if (gameWork.chrs[slot] != 0) {
            gameWork.chrs[slot]->moveSetFlags |= 2;
        }
        if (pad & 0x40001) {
            par->flags |= 0x40000;
        } else if (pad & 0x80002) {
            par->flags |= 0x80000;
        }
        par->previewWait0 = 0x32;
        par->leftMoveWait = 10;
    } else if (slot == par->unk158) {
        sel = obj->cursor[slot];
        if (obj->tbl[sel] == 0) {
            par->flags |= 0x20;
        } else {
            par->flags &= ~0x20;
        }
        if (obj->tbl[sel] == 0x12) {
            par->flags |= 0x8000000;
        } else if (par->flags & 0x8000000) {
            icon = par->right[18];
            icon->primImage = 0x1111;
            icon->color = -1;
            icon->animFlags &= ~4;
            par->flags &= ~0x8000000;
        }
        if (par->flags & 1) {
            for (i = 0, n = 0; i < 19; i++, n++) {
                idx = ringNext(sel + i);
                if (obj->tbl[idx] & 0x1000) {
                    n--;
                } else {
                    icon = par->right[idx];
                    if (par->flags & 1) {
                        icon->destPos3d.x = -ring[n].x;
                    } else {
                        icon->destPos3d.x = ring[n].x;
                    }
                    icon->destPos3d.y = ring[n].y;
                    icon->destPos3d.z = ring[n].z;
                    icon->destColor = selectRingColors[n];
                    icon->posTime = icon->colorTime = 10;
                    icon->animFlags |= 0x1004;
                }
            }
        } else {
            for (i = 0, n = 0; i < 19; i++, n++) {
                idx = ringPrev(sel - i);
                if (obj->tbl[idx] & 0x1000) {
                    n--;
                } else {
                    icon = par->right[idx];
                    if (par->flags & 1) {
                        icon->destPos3d.x = -ring[n].x;
                    } else {
                        icon->destPos3d.x = ring[n].x;
                    }
                    icon->destPos3d.y = ring[n].y;
                    icon->destPos3d.z = ring[n].z;
                    icon->destColor = selectRingColors[n];
                    icon->posTime = icon->colorTime = 10;
                    icon->animFlags |= 0x1004;
                }
            }
        }
        icon = par->name[1];
        if (par->flags & 0x20) {
            icon->palette = icon->image = 0x11;
            icon->w = 0x100;
            icon->x = 0x1800000;
        } else {
            icon->image = chars[sel];
            icon->palette = chars[sel];
            icon->w = -0x100;
            icon->x = 0x2800000;
        }
        if (sel == 0x12) {
            icon->flags |= 0x10000;
        } else {
            icon->flags &= ~0x10000;
        }
        icon = par->rightPick[obj->memberCount[slot]];
        if (!(par->flags & 0x20)) {
            icon->image = chars[sel + 0x14];
        }
        if (gameWork.chrs[slot] != 0) {
            gameWork.chrs[slot]->moveSetFlags |= 2;
        }
        if (pad & 0x40001) {
            par->flags |= 0x100000;
        } else if (pad & 0x80002) {
            par->flags |= 0x200000;
        }
        par->previewWait1 = 0x32;
        par->rightMoveWait = 10;
    }
    ((struct G801A8D78 *)sysWork)->msgArg0 = 1;
    taskSendAll(0x40000);
    return 0;
}

extern s32 lbl_80180B9C[];

s32 selectMoveRight(A53DAC *obj, Par57A80 *par, s32 slot) {
    Icon57A80 *icon;
    s32 i;
    u8 *chars = (u8 *)lbl_80178B48;
    s32 sel, n, idx;

    if (par->flags & 2) {
        idx = obj->cursor[par->unk158];
        sel = idx;
        if (idx == 5) {
            sel = 0x11;
        }
        for (i = 0; i < 3; i++) {
            icon = par->rightRandom[i];
            icon->destPos3d.x = -selectRingPosTwo[0].x;
            icon->destPos3d.y = selectRingPosTwo[0].y;
            icon->destPos3d.z = selectRingPosTwo[0].z;
            icon->posTime = 0x28;
            icon->animFlags |= 0x1000;
            if (i == 0) {
                icon->width3d = -3.0f;
            }
            if (i == 1) {
                icon->destPos3d.x -= 2.5f;
            }
            if (i == 2) {
                icon->destPos3d.x += 2.5f;
            }
        }
        for (i = 0, n = 0; i < 19; i++, n++) {
            idx = ringNext(sel + i);
            if (obj->tbl[idx] & 0x1000) {
                n--;
            } else {
                icon = par->right[idx];
                icon->destPos3d.x = -selectRingPosTwo[n].x;
                icon->destPos3d.y = selectRingPosTwo[n].y;
                icon->destPos3d.z = selectRingPosTwo[n].z;
                icon->posTime = 0x28;
                icon->animFlags |= 0x1000;
                if (idx == 0) {
                    icon->primImage = 0x1313;
                } else {
                    icon->width3d = -3.0f;
                }
            }
        }
        icon = par->unk104[1];
        icon->y = 0x1A40000;
        icon->scale = 0.75f;
        icon = par->rightPick[obj->memberCount[slot]];
        icon->destX = 0x1A00000;
        icon->destY = 0x1380000;
        icon->destScale = 0.75f;
        icon->posTime = icon->scaleTime = 0x28;
        icon->animFlags |= 0x12;

        sel = obj->cursor[slot];
        if (obj->tbl[sel] == 0) {
            par->flags |= 0x10;
        } else {
            par->flags &= ~0x10;
        }
        for (i = 0; i < 3; i++) {
            icon = par->leftRandom[i];
            icon->pos3d.x = -9.5f;
            icon->pos3d.y = 4.5f;
            icon->pos3d.z = -22.0f;
            icon->destPos3d.x = selectRingPosTwo[0].x;
            icon->destPos3d.y = selectRingPosTwo[0].y;
            icon->destPos3d.z = selectRingPosTwo[0].z;
            icon->posTime = 0x28;
            icon->animFlags |= 0x1000;
            if (i == 0) {
                icon->width3d = 3.0f;
            }
            if (i == 1) {
                icon->destPos3d.x -= 2.5f;
            }
            if (i == 2) {
                icon->destPos3d.x += 2.5f;
            }
        }
        for (i = 0, n = 0; i < 19; i++, n++) {
            idx = ringNext(sel + i);
            if (obj->tbl[idx] & 0x1000) {
                n--;
            } else {
                icon = par->left[idx];
                setIconChara(icon, chars[idx]);
                icon->pos3d.x = -9.5f;
                icon->pos3d.y = 4.5f;
                icon->pos3d.z = -22.0f;
                icon->destPos3d.x = selectRingPosTwo[n].x;
                icon->destPos3d.y = selectRingPosTwo[n].y;
                icon->destPos3d.z = selectRingPosTwo[n].z;
                icon->color = selectRingColors[n];
                icon->width3d = 3.0f;
                icon->posTime = 0x28;
                icon->animFlags |= 0x1000;
            }
        }
        icon = par->unkB4[0];
        icon->x = -icon->w << 16;
        icon->destX = 0;
        icon->destY = icon->y;
        icon->posTime = 0x28;
        icon->animFlags |= 2;
        icon = par->name[0];
        icon->image = chars[sel + 0x28];
        icon->palette = chars[sel + 0x28];
        icon->x = -icon->w << 16;
        icon->destX = 0;
        icon->destY = icon->y;
        icon->posTime = 0x28;
        icon->animFlags |= 2;
        icon = par->unk104[0];
        icon->y = 0x1A40000;
        icon->scale = 0.75f;
        icon = par->leftPick[obj->memberCount[slot]];
        icon->image = chars[sel + 0x14];
        icon->x = 0xE00000;
        icon->y = 0x1380000;
        icon->color = 0;
        icon->destColor = -1;
        icon->scale = 0.75f;
        icon->colorTime = 0x28;
        icon->animFlags |= 4;
        icon = par->unkFC[0];
        icon->x = 0xFF900000;
        icon->destX = 0x200000;
        icon->destY = icon->y;
        icon->text = lbl_80180B9C[0];
        icon->posTime = 0x28;
        icon->animFlags |= 2;
        ((struct G801A8D78 *)sysWork)->msgArg0 = 2;
        taskSendAll(0x40000);
    } else {
        sel = obj->cursor[par->unk154];
        if (sel == 5) {
            sel = 0x11;
        }
        for (i = 0; i < 3; i++) {
            icon = par->leftRandom[i];
            icon->destPos3d.x = selectRingPosTwo[0].x;
            icon->destPos3d.y = selectRingPosTwo[0].y;
            icon->destPos3d.z = selectRingPosTwo[0].z;
            icon->posTime = 0x28;
            icon->animFlags |= 0x1000;
            if (i == 0) {
                icon->width3d = 3.0f;
            }
            if (i == 1) {
                icon->destPos3d.x -= 2.5f;
            }
            if (i == 2) {
                icon->destPos3d.x += 2.5f;
            }
        }
        for (i = 0, n = 0; i < 19; i++, n++) {
            idx = ringNext(sel + i);
            if (obj->tbl[idx] & 0x1000) {
                n--;
            } else {
                icon = par->left[idx];
                icon->destPos3d.x = selectRingPosTwo[n].x;
                icon->destPos3d.y = selectRingPosTwo[n].y;
                icon->destPos3d.z = selectRingPosTwo[n].z;
                icon->posTime = 0x28;
                icon->animFlags |= 0x1000;
                if (idx == 0) {
                    icon->primImage = 0x1010;
                } else {
                    icon->width3d = 3.0f;
                }
            }
        }
        icon = par->unk104[0];
        icon->y = 0x1A40000;
        icon->scale = 0.75f;
        icon = par->leftPick[obj->memberCount[slot]];
        icon->destX = 0xE00000;
        icon->destY = 0x1380000;
        icon->destScale = 0.75f;
        icon->posTime = icon->scaleTime = 0x28;
        icon->animFlags |= 0x12;

        sel = obj->cursor[slot];
        if (obj->tbl[sel] == 0) {
            par->flags |= 0x20;
        } else {
            par->flags &= ~0x20;
        }
        for (i = 0; i < 3; i++) {
            icon = par->rightRandom[i];
            icon->pos3d.x = 9.5f;
            icon->pos3d.y = 4.5f;
            icon->pos3d.z = -22.0f;
            icon->destPos3d.x = -selectRingPosTwo[0].x;
            icon->destPos3d.y = selectRingPosTwo[0].y;
            icon->destPos3d.z = selectRingPosTwo[0].z;
            icon->posTime = 0x28;
            icon->animFlags |= 0x1000;
            if (i == 0) {
                icon->width3d = -3.0f;
            }
            if (i == 1) {
                icon->destPos3d.x -= 2.5f;
            }
            if (i == 2) {
                icon->destPos3d.x += 2.5f;
            }
        }
        for (i = 0, n = 0; i < 19; i++, n++) {
            idx = ringNext(sel + i);
            if (obj->tbl[idx] & 0x1000) {
                n--;
            } else {
                icon = par->right[idx];
                setIconChara(icon, chars[idx]);
                icon->pos3d.x = 9.5f;
                icon->pos3d.y = 4.5f;
                icon->pos3d.z = -22.0f;
                icon->destPos3d.x = -selectRingPosTwo[n].x;
                icon->destPos3d.y = selectRingPosTwo[n].y;
                icon->destPos3d.z = selectRingPosTwo[n].z;
                icon->color = selectRingColors[n];
                icon->posTime = 0x28;
                icon->animFlags |= 0x1000;
                if (idx == 0) {
                    icon->primImage = 0x1313;
                } else {
                    icon->width3d = -3.0f;
                }
            }
        }
        icon = par->unkB4[1];
        icon->x = (0x280 - icon->w) << 16;
        icon->destX = 0x2800000;
        icon->destY = icon->y;
        icon->posTime = 0x28;
        icon->animFlags |= 2;
        icon = par->name[1];
        icon->image = chars[sel + 0x28];
        icon->palette = chars[sel + 0x28];
        icon->x = (0x280 - icon->w) << 16;
        icon->destX = 0x2800000;
        icon->destY = icon->y;
        icon->posTime = 0x28;
        icon->animFlags |= 2;
        if (par->flags & 0x20) {
            icon->image = 0x11;
            icon->palette = 0x11;
            icon->w = 0x100;
            icon->x = 0x2800000;
            icon->destX = 0x1800000;
        }
        icon = par->unk104[1];
        icon->y = 0x1A40000;
        icon->scale = 0.75f;
        icon = par->rightPick[obj->memberCount[slot]];
        icon->image = chars[sel + 0x14];
        icon->x = 0x1A00000;
        icon->y = 0x1380000;
        icon->color = 0;
        icon->destColor = -1;
        icon->scale = 0.75f;
        icon->colorTime = 0x28;
        icon->animFlags |= 4;
        icon = par->unkFC[1];
        icon->x = 0x2800000;
        icon->destX = 0x2000000;
        icon->destY = icon->y;
        icon->text = lbl_80180B9C[1];
        icon->posTime = 0x28;
        icon->animFlags |= 2;
        ((struct G801A8D78 *)sysWork)->msgArg0 = 3;
        taskSendAll(0x40000);
    }
    par->flags |= 1;
    par->previewWait0 = 0x28;
    par->previewWait1 = 0x28;
    par->leftWait = 0x28;
    par->rightWait = 0x28;
    return 0;
}

s32 selectNextMember(A53DAC *obj, Par57A80 *par, s32 slot) {
    Icon57A80 *icon;
    s32 i, n;
    Vec5664C *ring;
    u8 *chars = (u8 *)lbl_80178B48;
    s32 sel, idx, id;

    if (slot == par->unk154) {
        if ((gameWork.mode == 8 && obj->memberCount[slot] < gameWork.winsNeeded) ||
            (gameWork.mode == 9 && obj->memberCount[slot] < gameWork.winsNeeded)) {
            idx = selectMembers[slot][obj->memberCount[slot]];
            id = idx;
            if (idx == 5) {
                id = 0x11;
            }
            sel = 0;
            for (i = 0; i < 19; i++) {
                if (id == obj->tbl[i]) {
                    sel = i;
                }
            }
            if (obj->tbl[sel] == 0) {
                par->flags |= 0x10;
            } else {
                par->flags &= ~0x10;
            }
            if (gameWork.mode == 8) {
                ring = selectRingPosTwo;
                for (i = 0, n = 0; i < 19; i++, n++) {
                    idx = ringNext(sel + i);
                    if (obj->tbl[idx] & 0x1000) {
                        n--;
                    } else {
                        icon = par->left[idx];
                        icon->destPos3d.x = ring[n].x;
                        icon->destPos3d.y = ring[n].y;
                        icon->destPos3d.z = ring[n].z;
                        icon->destColor = selectRingColors[n];
                        icon->posTime = icon->colorTime = 10;
                        icon->animFlags |= 0x1004;
                    }
                }
            } else if (gameWork.mode == 9) {
                ring = selectRingPosOne;
                for (i = 0, n = 0; i < 19; i++, n++) {
                    idx = ringPrev(sel - i);
                    if (obj->tbl[idx] & 0x1000) {
                        n--;
                    } else {
                        icon = par->left[idx];
                        icon->destPos3d.x = -ring[n].x;
                        icon->destPos3d.y = ring[n].y;
                        icon->destPos3d.z = ring[n].z;
                        icon->destColor = selectRingColors[n];
                        icon->posTime = icon->colorTime = 10;
                        icon->animFlags |= 0x1004;
                    }
                }
            }
            icon = par->name[0];
            icon->image = chars[sel + 0x28];
            icon->palette = chars[sel + 0x28];
            sel = obj->members[slot][obj->memberCount[slot] - 1];
            icon = par->leftPick[obj->memberCount[slot] - 1];
            icon->tex = 0x6A;
            icon->image = chars[sel];
            icon->palette = chars[sel];
            icon->destX = (0x140 - ((s32 *)(chars + 0x140))[obj->memberCount[slot]]) << 16;
            icon->destY = ((s32 *)(chars + 0x154))[obj->memberCount[slot]];
            icon->w = 0x60;
            icon->h = 0x80;
            icon->posTime = 10;
            icon->animFlags |= 2;
            if (gameWork.mode == 9) {
                icon->destScale = 0.75f;
                icon->scaleTime = 10;
                icon->animFlags |= 0x10;
            }
            icon = par->leftPick[obj->memberCount[slot]];
            icon->image = chars[obj->members[slot][obj->memberCount[slot] - 1] + 0x14];
            icon->flags &= ~0x10000;
            par->previewWait0 = par->leftWait = 10;
            par->flags |= 0x100;
            ((struct G801A8D78 *)sysWork)->msgArg0 = 8;
            taskSendAll(0x40000);
        } else {
            sel = obj->cursor[par->unk154];
            if (par->flags & 1) {
                ring = selectRingOutTwo;
                for (i = 0, n = 0; i < 19; i++, n++) {
                    idx = ringNext(sel + i);
                    if (obj->tbl[idx] & 0x1000) {
                        n--;
                    } else {
                        icon = par->left[idx];
                        if (par->flags & 1) {
                            icon->destPos3d.x = ring[n].x;
                        } else {
                            icon->destPos3d.x = -ring[n].x;
                        }
                        icon->destPos3d.y = ring[n].y;
                        icon->destPos3d.z = ring[n].z;
                        icon->posTime = 0x1E;
                        icon->animFlags |= 0x1000;
                    }
                }
            } else {
                ring = selectRingOutOne;
                for (i = 0, n = 0; i < 19; i++, n++) {
                    idx = ringPrev(sel - i);
                    if (obj->tbl[idx] & 0x1000) {
                        n--;
                    } else {
                        icon = par->left[idx];
                        if (par->flags & 1) {
                            icon->destPos3d.x = ring[n].x;
                        } else {
                            icon->destPos3d.x = -ring[n].x;
                        }
                        icon->destPos3d.y = ring[n].y;
                        icon->destPos3d.z = ring[n].z;
                        icon->posTime = 0x1E;
                        icon->animFlags |= 0x1000;
                    }
                }
            }
            if (par->flags & 0x10) {
                sel = obj->cursor[slot];
                icon = par->name[0];
                icon->image = chars[sel + 0x28];
                icon->palette = chars[sel + 0x28];
                icon->flags &= ~0x10000;
                if (gameWork.mode == 8 || gameWork.mode == 9) {
                    sel = obj->members[slot][obj->memberCount[slot] - 1];
                    icon = par->leftPick[obj->memberCount[slot] - 1];
                    icon->tex = 0x6A;
                    icon->image = chars[sel];
                    icon->palette = chars[sel];
                    icon->destX = (0x140 - ((s32 *)(chars + 0x140))[obj->memberCount[slot]]) << 16;
                    icon->destY = ((s32 *)(chars + 0x154))[obj->memberCount[slot]];
                    icon->w = 0x60;
                    icon->h = 0x80;
                    icon->destScale = 0.75f;
                    icon->posTime = icon->scaleTime = 10;
                    icon->animFlags |= 0x12;
                } else {
                    icon = par->leftPick[obj->memberCount[slot]];
                    icon->image = chars[sel + 0x14];
                }
                par->flags &= ~0x10;
            } else if (gameWork.mode == 8 || gameWork.mode == 9) {
                sel = obj->members[slot][obj->memberCount[slot] - 1];
                icon = par->leftPick[obj->memberCount[slot] - 1];
                icon->tex = 0x6A;
                icon->image = chars[sel];
                icon->palette = chars[sel];
                icon->destX = (0x140 - ((s32 *)(chars + 0x140))[obj->memberCount[slot]]) << 16;
                icon->destY = ((s32 *)(chars + 0x154))[obj->memberCount[slot]];
                icon->w = 0x60;
                icon->h = 0x80;
                icon->destScale = 0.75f;
                icon->posTime = icon->scaleTime = 10;
                icon->animFlags |= 0x12;
            }
            if (gameWork.mode == 8 || gameWork.mode == 9) {
                par->flags |= 0x1000000;
            } else {
                if (selectModelChrs[slot] == (obj->tbl[obj->cursor[slot]] & 0xFF)) {
                    gameWork.fight[0x34 / 4] = 0xB;
                    gameWork.fight[0x38 / 4] = par->unk154;
                    gameWork.fight[0x44 / 4] = 0x10000000;
                    taskSendAll(0x100);
                    gameWork.fight[0x34 / 4] = 0x18;
                    gameWork.fight[0x38 / 4] = par->unk154;
                    gameWork.fight[0x3C / 4] = 0x26;
                    taskSendAll(0x100);
                } else {
                    par->flags |= 0x400;
                }
                par->previewWait0 = 0x1E;
                if (gameWork.mode == 4 || gameWork.mode == 7) {
                    par->rightWait = par->previewWait1 = 0x1E;
                }
            }
            par->leftWait = 0x1E;
            par->flags |= 0x4100;
            ((struct G801A8D78 *)sysWork)->msgArg0 = 4;
            taskSendAll(0x40000);
        }
    } else if (slot == par->unk158) {
        if ((gameWork.mode == 8 && obj->memberCount[slot] < gameWork.winsNeeded) ||
            (gameWork.mode == 9 && obj->memberCount[slot] < gameWork.winsNeeded)) {
            idx = selectMembers[slot][obj->memberCount[slot]];
            id = idx;
            if (idx == 5) {
                id = 0x11;
            }
            sel = 0;
            for (i = 0; i < 19; i++) {
                if (id == obj->tbl[i]) {
                    sel = i;
                }
            }
            if (obj->tbl[sel] == 0) {
                par->flags |= 0x20;
            } else {
                par->flags &= ~0x20;
            }
            if (gameWork.mode == 8) {
                ring = selectRingPosTwo;
                for (i = 0, n = 0; i < 19; i++, n++) {
                    idx = ringNext(sel + i);
                    if (obj->tbl[idx] & 0x1000) {
                        n--;
                    } else {
                        icon = par->right[idx];
                        icon->destPos3d.x = -ring[n].x;
                        icon->destPos3d.y = ring[n].y;
                        icon->destPos3d.z = ring[n].z;
                        icon->destColor = selectRingColors[n];
                        icon->posTime = icon->colorTime = 10;
                        icon->animFlags |= 0x1004;
                    }
                }
            } else if (gameWork.mode == 9) {
                ring = selectRingPosOne;
                for (i = 0, n = 0; i < 19; i++, n++) {
                    idx = ringPrev(sel - i);
                    if (obj->tbl[idx] & 0x1000) {
                        n--;
                    } else {
                        icon = par->right[idx];
                        icon->destPos3d.x = ring[n].x;
                        icon->destPos3d.y = ring[n].y;
                        icon->destPos3d.z = ring[n].z;
                        icon->destColor = selectRingColors[n];
                        icon->posTime = icon->colorTime = 10;
                        icon->animFlags |= 0x1004;
                    }
                }
            }
            icon = par->name[1];
            if (par->flags & 0x20) {
                icon->palette = icon->image = 0x11;
                icon->w = 0x100;
                icon->x = 0x1800000;
            } else {
                icon->image = chars[sel + 0x28];
                icon->palette = chars[sel + 0x28];
                icon->w = -0x100;
                icon->x = 0x2800000;
            }
            sel = obj->members[slot][obj->memberCount[slot] - 1];
            icon = par->rightPick[obj->memberCount[slot] - 1];
            icon->tex = 0x6A;
            icon->image = chars[sel];
            icon->palette = chars[sel];
            icon->destX = (((s32 *)(chars + 0x140))[obj->memberCount[slot]] + 0x140) << 16;
            icon->destY = ((s32 *)(chars + 0x154))[obj->memberCount[slot]];
            icon->w = -0x60;
            icon->h = 0x80;
            icon->posTime = 10;
            icon->animFlags |= 2;
            if (gameWork.mode == 9) {
                icon->destScale = 0.75f;
                icon->scaleTime = 10;
                icon->animFlags |= 0x10;
            }
            icon = par->rightPick[obj->memberCount[slot]];
            icon->image = chars[obj->members[slot][obj->memberCount[slot] - 1] + 0x14];
            icon->flags &= ~0x10000;
            par->previewWait1 = par->rightWait = 10;
            par->flags |= 0x200;
            ((struct G801A8D78 *)sysWork)->msgArg0 = 8;
            taskSendAll(0x40000);
        } else {
            sel = obj->cursor[par->unk158];
            if (par->flags & 1) {
                ring = selectRingOutTwo;
                for (i = 0, n = 0; i < 19; i++, n++) {
                    idx = ringNext(sel + i);
                    if (obj->tbl[idx] & 0x1000) {
                        n--;
                    } else {
                        icon = par->right[idx];
                        if (par->flags & 1) {
                            icon->destPos3d.x = -ring[n].x;
                        } else {
                            icon->destPos3d.x = ring[n].x;
                        }
                        icon->destPos3d.y = ring[n].y;
                        icon->destPos3d.z = ring[n].z;
                        icon->posTime = 0x1E;
                        icon->animFlags |= 0x1000;
                    }
                }
            } else {
                ring = selectRingOutOne;
                for (i = 0, n = 0; i < 19; i++, n++) {
                    idx = ringPrev(sel - i);
                    if (obj->tbl[idx] & 0x1000) {
                        n--;
                    } else {
                        icon = par->right[idx];
                        if (par->flags & 1) {
                            icon->destPos3d.x = -ring[n].x;
                        } else {
                            icon->destPos3d.x = ring[n].x;
                        }
                        icon->destPos3d.y = ring[n].y;
                        icon->destPos3d.z = ring[n].z;
                        icon->posTime = 0x1E;
                        icon->animFlags |= 0x1000;
                    }
                }
            }
            if (par->flags & 0x20) {
                sel = obj->cursor[slot];
                icon = par->name[1];
                icon->image = chars[sel + 0x28];
                icon->palette = chars[sel + 0x28];
                icon->w = -0x100;
                icon->x = 0x2800000;
                icon->flags &= ~0x10000;
                if (gameWork.mode == 8 || gameWork.mode == 9) {
                    sel = obj->members[slot][obj->memberCount[slot] - 1];
                    icon = par->rightPick[obj->memberCount[slot] - 1];
                    icon->tex = 0x6A;
                    icon->image = chars[sel];
                    icon->palette = chars[sel];
                    icon->destX = (((s32 *)(chars + 0x140))[obj->memberCount[slot]] + 0x140) << 16;
                    icon->destY = ((s32 *)(chars + 0x154))[obj->memberCount[slot]];
                    icon->w = -0x60;
                    icon->h = 0x80;
                    icon->destScale = 0.75f;
                    icon->posTime = icon->scaleTime = 10;
                    icon->animFlags |= 0x12;
                } else {
                    icon = par->rightPick[obj->memberCount[slot]];
                    icon->image = chars[sel + 0x14];
                }
                par->flags &= ~0x20;
            } else if (gameWork.mode == 8 || gameWork.mode == 9) {
                sel = obj->members[slot][obj->memberCount[slot] - 1];
                icon = par->rightPick[obj->memberCount[slot] - 1];
                icon->tex = 0x6A;
                icon->image = chars[sel];
                icon->palette = chars[sel];
                icon->destX = (((s32 *)(chars + 0x140))[obj->memberCount[slot]] + 0x140) << 16;
                icon->destY = ((s32 *)(chars + 0x154))[obj->memberCount[slot]];
                icon->w = -0x60;
                icon->h = 0x80;
                icon->destScale = 0.75f;
                icon->posTime = icon->scaleTime = 10;
                icon->animFlags |= 0x12;
            }
            if (gameWork.mode == 8 || gameWork.mode == 9) {
                par->flags |= 0x2000000;
            } else {
                if (selectModelChrs[slot] == (obj->tbl[obj->cursor[slot]] & 0xFF)) {
                    gameWork.fight[0x34 / 4] = 0xB;
                    gameWork.fight[0x38 / 4] = par->unk158;
                    gameWork.fight[0x44 / 4] = 0x10000000;
                    taskSendAll(0x100);
                    gameWork.fight[0x34 / 4] = 0x18;
                    gameWork.fight[0x38 / 4] = par->unk158;
                    gameWork.fight[0x3C / 4] = 0x26;
                    taskSendAll(0x100);
                } else {
                    par->flags |= 0x800;
                }
                par->previewWait1 = 0x1E;
                if (gameWork.mode == 4 || gameWork.mode == 7) {
                    par->leftWait = par->previewWait0 = 0x1E;
                }
            }
            par->rightWait = 0x1E;
            par->flags |= 0x8200;
            ((struct G801A8D78 *)sysWork)->msgArg0 = 4;
            taskSendAll(0x40000);
        }
    }
    return 0;
}

s32 selectOpenOptions(F5470Obj *obj, B5A0A0 *par) {
    extern void selectSetOptions(void *, void *, s32);
    extern s32 lbl_80180CA8[];
    extern s32 lbl_80180D34[];
    u8 *chars = (u8 *)lbl_80178B48;
    s32 unused0[2]; /* frame space only; selectSlideStage has the same two arrays */
    s32 unused1[2];
    Sub5A0A0 *t;
    s32 i;

    if (par->flags & 1) {
        t = par->unkF0[1];
        t->image = chars[obj->stage + 0x16C];
        t->palette = chars[obj->stage + 0x16C];
        t->x = 0x01400000;
        t->y = 0xA00000;
        t = par->unkF0[2];
        t->image = chars[obj->stage + 0x16C];
        t->palette = chars[obj->stage + 0x16C];
        t->x = 0x03C00000;
        t->y = 0xA00000;
    } else {
        obj->stage = 0;
    }
    par->unk140->text = lbl_80180CA8[obj->stage];
    ((MenuSprite **)par)[0x144 / 4]->text = lbl_80180D34[obj->decider];
    for (i = 0; i < 5; i++) {
        selectSetOptions(obj, par, i + 0xA);
    }
    par->leftWait = 0x28;
    ((struct G801A8D78 *)sysWork)->msgArg0 = 5;
    taskSendAll(0x40000);
    return 0;
}

extern s32 selectOptionShown(void *, s32);
s32 selectMoveOption(void *unused, MenuSprites *menu) {
    MenuSprite *p;
    s32 i;
    s32 row;
    s32 y;
    s32 gap;

    for (i = 0; i < 5; i++) {
        if (selectOptionShown(menu, i) != 0) {
            u32 color = (i == menu->cursor) ? 0xFF8020FF : 0x808080FF;
            p = menu->label[i];
            p->color1 = color;
            p->colorTime = 4;
            p->animFlags |= 4;
        }
    }
    if (menu->cursor != 0) {
        if (menu->flags & 1) {
            row = menu->cursor + 1;
            y = 0x12C;
            gap = 0;
        } else {
            row = menu->cursor;
            y = 0xC2;
            gap = 8;
        }
        p = menu->arrow[0];
        p->y = (y + p->h * row - 12 + gap * row) << 16;
        p->flags &= ~0x10000;
        p = menu->arrow[1];
        p->y = (y + p->h * row - 12 + gap * row) << 16;
        p->flags &= ~0x10000;
    } else {
        menu->arrow[0]->flags |= 0x10000;
        menu->arrow[1]->flags |= 0x10000;
    }
    menu->unk164 = 4;
    *(s32 *)(sysWork + 0x60) = 0xA;
    taskSendAll(0x40000);
    return 0;
}

int selectSlideStage(A5A0A0* arg0, B5A0A0* arg1, int arg2) {
    int sp1C[2] = { 1, 2 };
    int sp14[2] = { 0x140, -0x140 };
    Sub5A0A0* a;
    Sub5A0A0* b;

    if (arg1->flags & 0x2000) {
        sp1C[0] = 2;
        sp1C[1] = 1;
        arg1->flags &= ~0x2000;
    } else {
        arg1->flags |= 0x2000;
    }
    if (arg2 == 1) {
        sp14[0] = -0x140;
        sp14[1] = 0x140;
    }
    a = arg1->unk140;
    a->color = 0;
    a->destColor = -1;
    a->text = lbl_80180CA8[arg0->unk24];
    a->colorTime = 0x14;
    a->animFlags |= 4;
    a = arg1->unkF0[sp1C[0]];
    a->x = 0x1400000;
    a->y = 0xA00000;
    a->destX = (sp14[0] + 0x140) << 16;
    a->destY = 0xA00000;
    a->posTime = 0x14;
    a->animFlags |= 0x2000000;
    b = arg1->unkF0[sp1C[1]];
    b->tex = 4;
    b->image = lbl_80178CB4[arg0->unk24];
    b->palette = lbl_80178CB4[arg0->unk24];
    b->x = (sp14[1] + 0x140) << 16;
    b->y = 0xA00000;
    b->destX = 0x1400000;
    b->destY = 0xA00000;
    b->posTime = 0x14;
    b->animFlags |= 0x2000000;
    arg1->leftWait = 0x14;
    ((struct G801A8D78*)sysWork)->msgArg0 = 6;
    taskSendAll(0x40000);
    return 0;
}

extern u8 lbl_80178B5C[];
s32 selectAnimRandom(F5470Obj *obj, A23CObj *par) {
    extern u16 HSD_Rand();

    if (par->flags & 0x10) {
        s32 cnt, i, target;
        target = ((obj->charCount - 1) * (s32)HSD_Rand()) / 65536 + 1;
        cnt = 0;
        i = 0;
        for (;;) {
            if (i >= obj->charCount) i = 0;
            if (getCharaId(obj, i) != 0 && !(obj->chars[i] & 0x1000) && getCharaId(obj, i) != 0x12) {
                if (!isTeamPick(obj, 0, i)) {
                    if (cnt == target) {
                        par->s0[obj->memberCount[0]]->image = lbl_80178B5C[i];
                        break;
                    }
                    cnt++;
                }
            }
            i++;
        }
    }
    if (par->flags & 0x20) {
        s32 target, cnt, i;
        target = ((obj->charCount - 1) * (s32)HSD_Rand()) / 65536 + 1;
        cnt = 0;
        i = 0;
        for (;;) {
            if (i >= obj->charCount) i = 0;
            if ((obj->chars[i] & 0xFF) != 0 && !(obj->chars[i] & 0x1000)) {
                if (!isTeamPick(obj, 1, i)) {
                    if (cnt == target) {
                        par->s1[obj->memberCount[1]]->image = lbl_80178B5C[i];
                        break;
                    }
                    cnt++;
                }
            }
            i++;
        }
    }
    *(s32 *)(sysWork + 0x60) = 9;
    taskSendAll(0x40000);
    return 0;
}

extern s32 selectHiddenTimers;
const u8 lbl_80200B20[5] = { 0x15, 0x16, 0x17, 0x18, 0x19 };
s32 selectAnimHidden(void *unused, char *arg) {
    s32 mask[2] = { 0x4000000, 0x8000000 };
    s32 i;
    u32 *pad;
    s32 *a = (s32 *)arg;
    pad = (u32 *)optionData;
    for (i = 0; i < 2; i++) {
        if (a[0x148 / 4] & mask[i]) {
            switch (a[0x174 / 4 + i]) {
            case 0: {
                char *o = *(char **)(arg + i * 0x4C + 0x48);
                *(s32 *)(o + 0x60) = -0xF0;
                *(s32 *)(o + 0x28) = 0x1E;
                *(u32 *)(o + 8) |= 4;
                a[0x174 / 4 + i]++;
                break;
            }
            case 1: {
                char *o = *(char **)(arg + i * 0x4C + 0x48);
                if (!(*(u32 *)(o + 8) & 4)) {
                    do {
                        a[0x17C / 4 + i] += 1;
                        if (a[0x17C / 4 + i] >= 4) a[0x17C / 4 + i] = 0;
                        switch (a[0x17C / 4 + i]) {
                        case 0: if (pad[9] & 4) continue; break;
                        case 1: if (pad[9] & 8) continue; break;
                        case 2: if (pad[9] & 1) continue; break;
                        case 3: if (pad[9] & 2) continue; break;
                        case 4: if (pad[9] & 0x10) continue; break;
                        }
                        break;
                    } while (1);
                    {
                        long c = lbl_80200B20[a[0x17C / 4 + i]];
                        *(u32 *)(o + 0x128) = c | (c << 8);
                    }
                    *(s32 *)(o + 0x60) = -1;
                    *(s32 *)(o + 0x28) = 0x1E;
                    *(u32 *)(o + 8) |= 4;
                    a[0x174 / 4 + i]++;
                }
                break;
            }
            case 2: {
                char *o = *(char **)(arg + i * 0x4C + 0x48);
                if (!(*(u32 *)(o + 8) & 4)) {
                    (&selectHiddenTimers)[i] = 10;
                    a[0x174 / 4 + i] = 3;
                }
                break;
            }
            case 3:
                if ((&selectHiddenTimers)[i] == 0) a[0x174 / 4 + i] = 0;
                else (&selectHiddenTimers)[i] = (&selectHiddenTimers)[i] - 1;
                break;
            }
        }
    }
    *(s32 *)(sysWork + 0x60) = 0xC;
    taskSendAll(0x40000);
    return 0;
}

s32 howToLoad(void) {
    s32 h;
    s32 pad[2];
    if (gameWork.mode != 1) {
        aramFileSetCacheFlags(0x2000);
        h = packOpen(lbl_80180D48, 0);
        howToTexture = txgLoad((s32)lbl_80180D5C, 0x800);
        texIdSet(howToTexture, 0x6e);
        packClose(h);
        aramFileSetCacheFlags(0);
    }
    return 0;
}

s32 howToInit(void *arg0) {
    M2C_UNK fn_8005A768();
    M2C_FIELD(arg0, s32 *, 0) = 0;
    M2C_FIELD(arg0, s32 *, 4) = 0;
    M2C_FIELD(arg0, s32 *, 8) = 0;
    M2C_FIELD(arg0, s32 *, 0xC) = 0;
    fn_8005A768();
    return 0;
}

s32 fn_8005A718(void) {
    return 0;
}

s32 fn_8005A720(void) {
    return 0;
}

s32 howToFree(void) {
    if (gameWork.mode != 1) {
        assetFreeByData(howToTexture, 8);
    }
    return 0;
}

s32 fn_8005A768(void *arg0) {
    *(s32 *)((char *)arg0 + 0xC) = 0;
    *(s32 *)(sysWork + 0x60) = 0;
    taskSendAll(0x20000);
    return 0;
}
