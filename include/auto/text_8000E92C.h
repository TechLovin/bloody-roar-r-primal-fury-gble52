#ifndef AUTO_TEXT_8000E92C_H
#define AUTO_TEXT_8000E92C_H

#include "common.h"

s32 discErrorCheck(s32 status);
void discErrorDraw(void);
void discErrorBegin(void);
void discErrorPrint(s32 error, s32 noBack);
void discErrorEnd(void);

#endif
