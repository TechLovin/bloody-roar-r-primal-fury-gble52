#ifndef GAME_DISC_ERROR_H
#define GAME_DISC_ERROR_H

#include "common.h"

s32 discErrorCheck(s32 status);
void discErrorDraw(void);
void discErrorBegin(void);
void discErrorPrint(s32 error, s32 noBack);
void discErrorEnd(void);

#endif
