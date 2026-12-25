#ifndef SYSDOLPHIN_BASELIB_TEXP_H
#define SYSDOLPHIN_BASELIB_TEXP_H

#include "common.h"

typedef struct ClrNode { s32 type; struct ClrNode *next; void *data; u8 kind; u8 fmt; u8 idx; u8 chan; } ClrNode;
typedef struct N15B { s32 type; struct N15B *next; u32 key; u8 a; u8 b; u8 c; u8 d; u8 e; u8 f; } N15B;

s32 HSD_TExpGetType(); /* no parameter list: callers pass different arguments */
void HSD_TExpRef(s32 *arg0, u8 arg1);
void HSD_TExpUnref(s32 *arg0, u8 arg1);
void *HSD_TExpFreeList(void *head, int type, int flag);
s32 *HSD_TExpTev(s32 *arg0);
N15B *HSD_TExpCnst(u32 key, s32 a, s32 b, N15B **head);
void HSD_TExpColorOp(s32 *arg0, u32 arg1, s8 arg2, s8 arg3, u8 arg4);
void HSD_TExpAlphaOp(s32 *arg0, u32 arg1, s8 arg2, s8 arg3, u8 arg4);
void HSD_TExpColorIn(s32 *arg0, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7, s32 a8);
void HSD_TExpAlphaIn(s32 *arg0, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7, s32 a8);
void HSD_TExpOrder(s32 *arg0, s32 arg1, s32 arg2);
void TExp2TevDesc(void *src, void *dst, s32 *a2, s32 *a3);
void HSD_TExpSetupTev(void *arg0, ClrNode *arg1);
s32 HSD_TExpCompile(void *arg0, void *arg1, void *arg2);
void HSD_TExpFreeTevDesc(void *p);

#endif
