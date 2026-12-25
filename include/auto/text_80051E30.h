#ifndef AUTO_TEXT_80051E30_H
#define AUTO_TEXT_80051E30_H

#include "common.h"

char *selectCreate(s32 arg0);
s32 fn_80053D18(s32 unused0, s32 unused1, s32 unused2);
s32 selectOptionShown(void *arg0, s32 idx);
s32 selectUpdate(s32 *a, u8 *b, s32 c);
s32 selectDrawHelp(); /* no parameter list: callers pass different arguments */
void selectCamCreate(void);
void selectCamFree(void);
void selectLightCreate(); /* no parameter list: callers pass different arguments */
void selectLightFree(void);
void selectClearWork(char *a);
void selectInitIcons(u8 *arg0);
s32 selectAnimHidden(); /* no parameter list: callers pass different arguments */
s32 howToLoad(); /* no parameter list: callers pass different arguments */
s32 howToInit(s32 arg0, s32 unused1);
s32 fn_8005A718(s32 unused0, s32 unused1);
s32 fn_8005A720(s32 unused0, s32 unused1);
s32 howToFree(s32 unused0, s32 unused1);
s32 fn_8005A768(void *arg0);

#endif
