#ifndef AUTO_TEXT_80026218_H
#define AUTO_TEXT_80026218_H

#include "common.h"
#include "auto/text_8003B800.h"

typedef struct FrameCmd {
    u32 cmd;
    u32 range;
} FrameCmd;

s32 editAddKey(u32 arg0);
void editCheckAction(void);
void editWaitFrames(void);
void editPrintText(s32 arg0);
void fn_80026594(void);
void editLeave(s32 arg0);
void editAtkTouch(u8 *arg0, s32 arg1, u32 *arg2);
void editAtkTouchOfs(u8 *arg0, void *arg1, u32 *arg2);
void editAtkTime(u8 *arg0, void *arg1, u32 *arg2);
void editAtkPow(u8 *arg0, void *arg1, FrameCmd *cmd);
void editSetCamRot(u8 *arg0, void *arg1, f32 *arg2);
void editSetTarRot(u8 *arg0, void *arg1, f32 *arg2);
void editMoveCam(u8 *arg0, void *arg1, u32 *arg2);
void editMoveTar(u8 *arg0, void *arg1, u32 *arg2);
void editReversal(u8 *arg0, void *arg1, u32 *arg2);
void editBra(u8 *arg0, void *arg1, u32 *arg2);
void editSe(u8 *arg0, void *arg1, u32 *arg2);
void editZan(u8 *arg0, void *arg1, u32 *arg2);
void editAttackFlags(u8 *arg0, void *arg1, u32 *arg2);
void editAttackFlagsPrint(s32 *arg0, u32 mask, u32 op, u32 *arg3);
void fxSendClear(); /* no parameter list: callers pass different arguments */
void fxSendBeastEnd(Chr *arg0, s32 unused1);

#endif
