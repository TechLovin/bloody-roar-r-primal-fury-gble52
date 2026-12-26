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

void *titleCreate(s32 scriptArg);
s32 titleInit(TitleWork *work, s32 unused1);
s32 titleUpdateLogo(TitleWork *work, s32 unused1);
s32 titleUpdateStart(TitleWork *p, s32 unused1);
s32 titleUpdateMenu(TitleWork *p, s32 arg);
s32 optionsUpdate(TitleWork *work, void *slide);
s32 menuStorePage(s32 page);
s32 menuSetValues(TitleWork *a, PadPage *b, s32 page, s32 player);
s32 menuSetDefaults(u32 page, s32 player);
s32 menuSetLabels(TitleWork *work, PadPage *b0, s32 c, s32 d);
s32 menuSetArrows(TitleWork *work, PadPage *padPage, s32 mode, s32 val, s32 idx);
s32 menuUpdateArrows(TitleWork *work, PadPage *padPage, s32 c, s32 i);
s32 menuChangeValue(TitleWork *menu, PadPage *menu2, void *slide, s32 delta, s32 player);
s32 optionsUpdateMain(TitleWork *work, void *unused1);
s32 optionsUpdateGame(TitleWork *work, void *slide);
s32 optionsLoadVoices(TitleWork *work, s32 unused1);
s32 optionsUpdateAudio(TitleWork *work, s32 slide);
s32 statsMoveMatrix(TitleWork *work, s32 slot, void *unused2);
s32 statsShowMatrix(TitleWork *work, s32 slot, s32 unused2);
s32 statsShowOverall(TitleWork *work, s32 unused1);
s32 statsShowVersus(TitleWork *work, s32 slot, s32 unused2);
s32 statsShowPage(TitleWork *work, s32 slide);
s32 optionsUpdateStats(TitleWork *work, void *slide);
s32 optionsUpdateCard(TitleWork *work, void *slide);
s32 titleDrawHelp(s32 unused0, s32 unused1);
s32 titleEnd(s32 unused0, s32 unused1);
s32 titleStartLogo(TitleWork *work, s32 unused1);
s32 titleSkipLogo(TitleWork *work, s32 unused1);
s32 titleMenuWait(TitleWork *work, s32 unused1);
s32 titleReopenMenu(TitleWork *work, s32 unused1);
s32 titleMoveMenu(TitleWork *work, s32 unused1);
s32 titleOpenOptions(TitleWork *work, s32 unused1);
s32 titleInitRing(TitleWork *work, s32 unused1);
s32 titleCloseOptions(TitleWork *work, s32 page);
s32 titleStartMode(TitleWork *work, s32 unused1);
s32 optionsSwitchGame(TitleWork *work, s32 show);
s32 optionsSwitchPad(TitleWork *work, s32 show);
s32 optionsSwitchAudio(TitleWork *work, s32 show);
s32 optionsSwitchStats(TitleWork *work, s32 show);
s32 optionsSwitchCard(TitleWork *work, s32 show);
void *padConfigCreate(s32 scriptArg);
s32 padConfigInit(PadPage *page, s32 unused1);
s32 padConfigUpdate(PadPage *menu, void *slide);
s32 fn_80069380(s32 unused0, s32 unused1);
s32 padConfigEnd(s32 unused0, s32 unused1);
s32 padConfigShow(PadPage *page, s32 unused1);
s32 padConfigHide(PadPage *o, s32 unused1);
s32 moviePlayerOpen(TitleWork *work, s32 unused1);
s32 moviePlayerIsUnlocked(u32 id);
s32 moviePlayerUpdate(TitleWork *work, void *slide);
s32 cheatsShow(TitleWork *work, s32 show);
s32 cheatsOpen(TitleWork *work, s32 unused1);
s32 cheatsSetColors(TitleWork *work, s32 cheatsOn);
s32 cheatsUpdate(TitleWork *work, void *slide);

#endif
