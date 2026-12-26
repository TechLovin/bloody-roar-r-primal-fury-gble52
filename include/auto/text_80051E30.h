#ifndef AUTO_TEXT_80051E30_H
#define AUTO_TEXT_80051E30_H

#include "common.h"
#include "auto/text_800885B4.h"

/* The state of a character select screen, also of the debug one (dbgSelectInit). */
typedef struct SelectWork {
    /* 0x000 */ u32 workFlags; /* 1 may go back, 2 aborted, 8 no voice, 0x10 started, 0x20 preview loading, 0x40 later fight */
    /* 0x004 */ s32 unk4;
    /* 0x008 */ s32 state;
    /* 0x00C */ s32 unkC;
    /* 0x010 */ s32 busyCount; /* players still choosing */
    /* 0x014 */ s32 *stages; /* low byte the stage, 0x1000 locked */
    /* 0x018 */ s32 *chars;  /* low byte the character, 0x1000 locked */
    /* 0x01C */ s32 stageCount;
    /* 0x020 */ s32 charCount;
    /* 0x024 */ s32 stage;
    /* 0x028 */ s32 stageDecided;
    /* 0x02C */ u8 pad2C[8];
    /* 0x034 */ s32 decider;
    /* 0x038 */ s32 playerFlags[4]; /* 1 human, 2 computer, 0x10 team, 0x20 a button is held */
    /* 0x048 */ s32 decided[4];
    /* 0x058 */ s32 cursor[4];
    /* 0x068 */ s32 color[4];
    /* 0x078 */ s32 memberCount[4];
    /* 0x088 */ s32 members[4][9];
    /* 0x118 */ s32 memberColors[4][9];
} SelectWork;

/* What the character select screen shows. Index 0 is the left side, 1 the right one. */
typedef struct SelectView {
    /* 0x000 */ Obj2d *icons[2][19]; /* the rings of characters; the last one is the hidden character */
    /* 0x098 */ Obj2d *random[2][3];
    /* 0x0B0 */ Obj2d *unkB0;
    /* 0x0B4 */ Obj2d *unkB4[2];
    /* 0x0BC */ Obj2d *name[2];
    /* 0x0C4 */ Obj2d *picks[2][5];
    /* 0x0EC */ Obj2d *unkEC;
    /* 0x0F0 */ Obj2d *stagePics[3]; /* 1 and 2 slide in and out; no code uses 0 */
    /* 0x0FC */ Obj2d *unkFC[2];
    /* 0x104 */ Obj2d *unk104[2];
    /* 0x10C */ Obj2d *unk10C;
    /* 0x110 */ Obj2d *label[6];
    /* 0x128 */ Obj2d *gauge[2];
    /* 0x130 */ Obj2d *arrow[2];
    /* 0x138 */ Obj2d *sameMark[2]; /* shown when the character and costume are taken */
    /* 0x140 */ Obj2d *stageName;
    /* 0x144 */ Obj2d *deciderName;
    /* 0x148 */ u32 flags;
    /* 0x14C */ s32 option; /* the menu row the cursor is on */
    /* 0x150 */ s32 fightNo;
    /* 0x154 */ s32 players[2];
    /* 0x15C */ s32 previewWait[2];
    /* 0x164 */ s32 wait[2];
    /* 0x16C */ s32 moveWait[2];
    /* 0x174 */ s32 hiddenState[2];
    /* 0x17C */ s32 hiddenIcon[2];
} SelectView; /* 0x184 */

/* Task that loads and shows the 3D characters of the select screen. */
typedef struct SelectLoader {
    /* 0x00 */ s32 flags;
    /* 0x04 */ s32 unk_4;
    /* 0x08 */ s32 state;
    /* 0x0C */ SelectWork *source;
    /* 0x10 */ SelectView *parent;
    /* 0x14 */ s32 chr[4];
    /* 0x24 */ s32 color[4];
    /* 0x34 */ s32 unk_34[4];
    /* 0x44 */ s32 step[4];
    /* 0x54 */ s32 unk_54[4];
    /* 0x64 */ s32 script[4];
} SelectLoader;

struct ScrTask *selectCreate(s32 arg0);
s32 selectInit(SelectWork *obj, SelectView *par, s32 arg2);
s32 fn_80053D18(s32 unused0, s32 unused1, s32 unused2);
s32 selectOptionShown(SelectView *view, s32 idx);
s32 selectUpdate(SelectWork *work, SelectView *view, s32 arg2);
s32 selectDrawHelp(SelectWork *work, SelectView *view, s32 unused2);
void selectCamCreate(void);
void selectCamFree(void);
void selectLightCreate(); /* no parameter list: callers pass different arguments */
void selectLightFree(void);
void selectClearWork(SelectView *view);
void selectInitIcons(SelectWork *work);
s32 selectMoveLeft(SelectWork *obj, SelectView *par, s32 slot, s32 pad);
s32 selectMoveRight(SelectWork *obj, SelectView *par, s32 slot);
s32 selectNextMember(SelectWork *obj, SelectView *par, s32 slot);
s32 selectOpenOptions(SelectWork *obj, SelectView *par, s32 unused2);
s32 selectMoveOption(SelectWork *unused0, SelectView *view, s32 unused2);
s32 selectSlideStage(SelectWork *arg0, SelectView *arg1, s32 arg2);
s32 selectAnimHidden(); /* no parameter list: its caller passes a third argument */
s32 howToLoad(); /* no parameter list: callers pass different arguments */
s32 howToInit(s32 arg0, s32 unused1);
s32 fn_8005A718(s32 unused0, s32 unused1);
s32 fn_8005A720(s32 unused0, s32 unused1);
s32 howToFree(s32 unused0, s32 unused1);
s32 fn_8005A768(void *arg0);

extern s32 lbl_80180530[3];
extern char *lbl_80180B9C[3];
extern char *lbl_80180CA8[11];
extern char *lbl_80180D34[5];

#endif
