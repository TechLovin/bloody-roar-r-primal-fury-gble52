#ifndef AUTO_TEXT_8005C244_H
#define AUTO_TEXT_8005C244_H

#include "common.h"
#include "auto/text_80087A28.h"
#include "auto/text_80089318.h"

/* The options menu: the main page and, on top of it, the page that is open. */
typedef struct OptionMenu {
    /* 0x000 */ Obj2d *mainItems[10]; /* the title and the six items of the main page */
    /* 0x028 */ Obj2d *items[23]; /* the title and the items of the open page; 4 and up: lines of the statistics */
    /* 0x084 */ Obj2d *arrows[2]; /* left and right of the selected item */
    /* 0x08C */ Obj2d *columnIcons[18]; /* the statistics: by character */
    /* 0x0D4 */ Obj2d *rowIcons[18];
    /* 0x11C */ Obj2d *labels[2]; /* what the selected item does */
    /* 0x124 */ Obj2d *shade; /* hidden while the controller page is open */
    /* 0x128 */ s32 *cmdFlash; /* scripts of the items */
    /* 0x12C */ s32 *cmdPress;
    /* 0x130 */ u32 flags; /* 2: leave the page */
    /* 0x134 */ s32 cursor;
    /* 0x138 */ s32 voiceState; /* of optionsLoadVoices */
    /* 0x13C */ s32 page;
    /* 0x140 */ s32 wait; /* frames until it takes input */
    /* 0x144 */ s32 moveWait;
    /* 0x148 */ Obj2d *matrix[18][18]; /* wins against each other */
} OptionMenu; /* size 0x658 */

/* The memory of the script cmn/m_title. */
typedef struct TitleWork {
    /* 0x00 */ Obj2d *items[11];
    /* 0x2C */ Obj2d *back[2][4]; /* the pictures behind the menu */
    /* 0x4C */ Obj2d *unk4C[2];
    /* 0x54 */ Obj2d *unk54;
    /* 0x58 */ Obj2d *unk58;
    /* 0x5C */ Obj2d *bars[11]; /* behind the items */
    /* 0x88 */ s32 *cmdPress; /* scripts of the items */
    /* 0x8C */ s32 *cmdSelected; /* scripts of the bars */
    /* 0x90 */ s32 *cmdIdle;
    /* 0x94 */ u32 flags; /* 2: start the selected item */
    /* 0x98 */ s32 unk98;
    /* 0x9C */ s32 cursor;
    /* 0xA0 */ s32 wait; /* frames until it takes input */
    /* 0xA4 */ s32 moveWait;
    /* 0xA8 */ s32 idle; /* frames without input */
    /* 0xAC */ OptionMenu menu;
} TitleWork; /* size 0x704 */

/* The memory of the script cmn/m_pad: the controller page, a column for each player. */
typedef struct PadPage {
    /* 0x000 */ Obj2d *items[2][13];
    /* 0x068 */ Obj2d *buttons[2][7]; /* names of the buttons */
    /* 0x0A0 */ Obj2d *buttonBacks[2][7];
    /* 0x0D8 */ Obj2d *arrows[2][2];
    /* 0x0E8 */ Obj2d *labels[2][2];
    /* 0x0F8 */ Obj2d *shade[2]; /* over the column of a player who cannot change it */
    /* 0x100 */ s32 *cmdFlash;
    /* 0x104 */ s32 *cmdPress;
    /* 0x108 */ u32 flags; /* 2: leave the page, 4 and 8: the player cannot change anything */
    /* 0x10C */ s32 page;
    /* 0x110 */ s32 cursor[4];
    /* 0x120 */ s32 wait[4];
    /* 0x130 */ s32 moveWait[4];
} PadPage; /* size 0x140 */

extern s32 titleSelection;

void *titleCreate(s32 arg0);
s32 titleInit(TitleWork *arg0, s32 arg1);
s32 titleUpdateLogo(TitleWork *arg0, s32 arg1);
s32 titleUpdateStart(TitleWork *p, s32 arg1);
s32 titleUpdateMenu(TitleWork *p, s32 arg);
s32 optionsUpdate(TitleWork *arg0, void *arg1);
s32 menuStorePage(s32 arg0);
s32 menuSetValues(TitleWork *a, PadPage *b, s32 page, s32 player);
s32 menuSetDefaults(u32 arg0, s32 arg1);
s32 menuSetLabels(TitleWork *a, PadPage *b0, s32 c, s32 d);
s32 menuSetArrows(TitleWork *arg0, PadPage *arg1, s32 mode, s32 val, s32 idx);
s32 menuUpdateArrows(TitleWork *arg0, PadPage *arg1, s32 c, s32 i);
s32 menuChangeValue(TitleWork *a, PadPage *b, void *arg2, s32 delta, s32 player);
s32 optionsUpdateMain(TitleWork *arg0, void *arg1);
s32 optionsUpdateGame(TitleWork *arg0, void *arg1);
s32 optionsLoadVoices(TitleWork *arg0, s32 arg1);
s32 optionsUpdateAudio(TitleWork *arg0, s32 arg1);
s32 statsMoveMatrix(TitleWork *arg0, s32 arg1, void *unused2);
s32 statsShowPage(TitleWork *arg0, s32 arg1);
s32 optionsUpdateStats(TitleWork *arg0, void *arg1);
s32 optionsUpdateCard(TitleWork *arg0, void *arg1);
s32 titleDrawHelp(s32 unused0, s32 unused1);
s32 titleEnd(s32 unused0, s32 unused1);
s32 titleStartLogo(TitleWork *arg0, s32 unused1);
s32 titleSkipLogo(TitleWork *p, s32 arg1);
s32 titleMenuWait(TitleWork *arg0, s32 unused1);
s32 titleReopenMenu(TitleWork *arg0, s32 arg1);
s32 titleMoveMenu(TitleWork *arg0, s32 unused1);
s32 titleOpenOptions(TitleWork *arg0, s32 unused1);
s32 titleCloseOptions(TitleWork *a0, s32 arg1);
s32 titleStartMode(TitleWork *arg0, s32 unused1);
s32 optionsSwitchGame(TitleWork *arg0, s32 arg1);
s32 optionsSwitchPad(TitleWork *arg0, s32 arg1);
s32 optionsSwitchAudio(TitleWork *arg0, s32 arg1);
s32 optionsSwitchStats(TitleWork *arg0, s32 arg1);
s32 optionsSwitchCard(TitleWork *arg0, s32 arg1);
void *padConfigCreate(s32 arg0);
s32 padConfigInit(PadPage *arg0, s32 arg1);
s32 padConfigUpdate(PadPage *menu, void *arg1);
s32 fn_80069380(s32 unused0, s32 unused1);
s32 padConfigEnd(s32 unused0, s32 unused1);
s32 padConfigShow(PadPage *arg0, s32 unused1);
s32 padConfigHide(PadPage *o);
s32 moviePlayerOpen(); /* no parameter list: callers pass different arguments */
s32 moviePlayerIsUnlocked(u32 id);
s32 moviePlayerUpdate(TitleWork *arg0, void *arg1);
s32 cheatsShow(TitleWork *arg0, s32 arg1);
s32 cheatsOpen(); /* no parameter list: callers pass different arguments */
s32 cheatsSetColors(TitleWork *arg0, s32 arg1);
s32 cheatsUpdate(TitleWork *arg0, void *arg1);

#endif
