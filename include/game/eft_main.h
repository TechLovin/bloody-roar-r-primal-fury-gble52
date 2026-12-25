#ifndef GAME_EFT_MAIN_H
#define GAME_EFT_MAIN_H

#include "common.h"

void fxPoolInit(void);
void fxPoolFree(void);
void fn_800C9E48(void *unused0);
void fxProject(char *a, char *b, f32 *c);
s32 fxMakeProjection(char *p, s32 arg1);
void fxPackProjection(f32 *d, f32 *s, s32 n);
void fxPackViewport(void *arg0, void *arg1);
s32 fxTestDepth(char *p, f32 *c, u32 arg2);

#endif
