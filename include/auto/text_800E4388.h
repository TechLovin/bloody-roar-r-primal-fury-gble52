#ifndef AUTO_TEXT_800E4388_H
#define AUTO_TEXT_800E4388_H

#include "common.h"

s32 fxBoltTask(u8 *p, u32 flags);
void fxBoltRemoveBranch(void *arg0);
void fxBoltUpdateBranch(void *arg0);
void fxBoltSetupGX(s32 arg0);
void fxBoltGXProc(u8 *arg0, u32 arg1);
void fxBoltFree(void **arg0);
void fxSparkGXProc(u8 *arg0, u32 arg1);
void fxSparkFree(void *a);

#endif
