#ifndef AUTO_TEXT_80026218_H
#define AUTO_TEXT_80026218_H

#include "common.h"
#include "auto/text_8003B800.h"
#include "auto/text_8003CC08.h"
#include "auto/text_8006BEF8.h"

typedef struct FrameCmd {
    /* 0x0 */ u32 cmd;
    /* 0x4 */ u32 range;
} FrameCmd;

s32 editAddKey(u32 arg0);
void editCheckAction(void);
void editWaitFrames(void);
void editPrintText(s32 arg0);
void fn_80026594(void);
void editLeave(s32 arg0);
void editAtkTouch(Script *script, ScrThread *thread, u32 *arg2);
void editAtkTouchOfs(Script *script, ScrThread *thread, u32 *arg2);
void editAtkTime(Script *script, ScrThread *thread, u32 *arg2);
void editAtkPow(Script *script, ScrThread *thread, FrameCmd *cmd);
void editSetCamRot(Script *script, ScrThread *thread, f32 *arg2);
void editSetTarRot(Script *script, ScrThread *thread, f32 *arg2);
void editMoveCam(Script *script, ScrThread *thread, u32 *arg2);
void editMoveTar(Script *script, ScrThread *thread, u32 *arg2);
void editReversal(Script *script, ScrThread *thread, u32 *arg2);
void editBra(Script *script, ScrThread *thread, u32 *arg2);
void editSe(Script *script, ScrThread *thread, u32 *arg2);
void editZan(Script *script, ScrThread *thread, u32 *arg2);
void editAttackFlags(Script *script, ScrThread *thread, u32 *arg2);
void editAttackFlagsPrint(s32 *arg0, u32 mask, u32 op, u32 *arg3);
void fxSendClear(); /* no parameter list: callers pass different arguments */
void fxSendBeastEnd(Chr *arg0, s32 unused1);

extern s32 editFoundIndex;

#endif
