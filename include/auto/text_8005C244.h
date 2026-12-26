#ifndef AUTO_TEXT_8005C244_H
#define AUTO_TEXT_8005C244_H

#include "common.h"
#include "auto/text_80087A28.h"
#include "auto/text_80089318.h"

typedef struct S69984Obj { Obj2d *a[2][13]; Obj2d *b[14]; Obj2d *c[14]; } S69984Obj;
typedef struct SelMenu2P {
    Obj2d *items[2][13];
    u8 pad68[0xF8 - 0x68];
    Obj2d *cursor[2];
    s32 *cmdFlash; s32 *cmdPress; u32 flags; s32 page;
    s32 sel[2];
    u8 pad118[8];
    s32 wait[2];
    u8 pad128[8];
    s32 lock[2];
} SelMenu2P;

extern s32 titleSelection;

void *titleCreate(s32 arg0);
s32 titleInit(u8 *arg0, s32 arg1);
s32 titleUpdateLogo(u8 *arg0, s32 arg1);
s32 titleUpdateStart(u8 *p, s32 arg1);
s32 titleUpdateMenu(s32 *p, s32 arg);
s32 optionsUpdate(u8 *arg0, void *arg1);
s32 menuStorePage(s32 arg0);
s32 menuSetValues(void *a, s32 b, s32 page, s32 player);
s32 menuSetDefaults(u32 arg0, s32 arg1);
s32 menuSetLabels(void *a, s32 b0, s32 c, s32 d);
s32 menuSetArrows(u8 *arg0, u8 *arg1, s32 mode, s32 val, s32 idx);
s32 menuUpdateArrows(u8 *arg0, u8 *arg1, s32 c, s32 i);
s32 menuChangeValue(void *a, s32 b, void *arg2, s32 delta, s32 player);
s32 optionsUpdateMain(u8 *arg0, void *arg1);
s32 optionsUpdateGame(u8 *arg0, void *arg1);
s32 optionsLoadVoices(u8 *arg0, s32 arg1);
s32 optionsUpdateAudio(void *arg0, s32 arg1);
s32 statsMoveMatrix(u8 *arg0, s32 arg1, void *unused2);
s32 statsShowPage(u8 *arg0, s32 arg1);
s32 optionsUpdateStats(u8 *arg0, void *arg1);
s32 optionsUpdateCard(u8 *arg0, void *arg1);
s32 titleDrawHelp(s32 unused0, s32 unused1);
s32 titleEnd(s32 unused0, s32 unused1);
s32 titleStartLogo(void *arg0, s32 unused1);
s32 titleSkipLogo(void *p, s32 arg1);
s32 titleMenuWait(void *arg0, s32 unused1);
s32 titleReopenMenu(u8 *arg0, s32 arg1);
s32 titleMoveMenu(u8 *arg0, s32 unused1);
s32 titleOpenOptions(u8 *arg0, s32 unused1);
s32 titleCloseOptions(void *a0, s32 arg1);
s32 titleStartMode(void *arg0, s32 unused1);
s32 optionsSwitchGame(void *arg0, s32 arg1);
s32 optionsSwitchPad(void *arg0, s32 arg1);
s32 optionsSwitchAudio(void *arg0, s32 arg1);
s32 optionsSwitchStats(void *arg0, s32 arg1);
s32 optionsSwitchCard(void *arg0, s32 arg1);
void *padConfigCreate(s32 arg0);
s32 padConfigInit(u8 *arg0, s32 arg1);
s32 padConfigUpdate(SelMenu2P *menu, void *arg1);
s32 fn_80069380(s32 unused0, s32 unused1);
s32 padConfigEnd(s32 unused0, s32 unused1);
s32 padConfigShow(u8 *arg0, s32 unused1);
s32 padConfigHide(S69984Obj *o);
s32 moviePlayerOpen(); /* no parameter list: callers pass different arguments */
s32 moviePlayerIsUnlocked(u32 id);
s32 moviePlayerUpdate(u8 *arg0, void *arg1);
s32 cheatsShow(u8 *arg0, s32 arg1);
s32 cheatsOpen(); /* no parameter list: callers pass different arguments */
s32 cheatsSetColors(u8 *arg0, s32 arg1);
s32 cheatsUpdate(u8 *arg0, void *arg1);

#endif
