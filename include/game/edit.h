#ifndef GAME_EDIT_H
#define GAME_EDIT_H

#include "common.h"
#include "game/player.h"
#include "game/chr.h"
#include "game/script.h"

typedef struct FrameCmd {
    /* 0x0 */ u32 cmd;
    /* 0x4 */ u32 range;
} FrameCmd;

s32 editAddKey(u32 key);
void editCheckAction(void);
void editWaitFrames(void);
void editPrintText(s32 clear);
void fn_80026594(void);
void editLeave(s32 reset);
void editAtkTouch(Script *script, ScrThread *unused1, u32 *entry);
void editAtkTouchOfs(Script *script, ScrThread *thread, u32 *entry);
void editAtkTime(Script *script, ScrThread *thread, u32 *entry);
void editAtkPow(Script *script, ScrThread *unused1, FrameCmd *cmd);
void editSetCamRot(Script *script, ScrThread *thread, f32 *entry);
void editSetTarRot(Script *script, ScrThread *thread, f32 *entry);
void editMoveCam(Script *script, ScrThread *thread, u32 *entry);
void editMoveTar(Script *script, ScrThread *thread, u32 *entry);
void editReversal(Script *script, ScrThread *thread, u32 *entry);
void editBra(Script *script, ScrThread *thread, u32 *entry);
void editSe(Script *script, ScrThread *thread, u32 *entry);
void editZan(Script *script, ScrThread *thread, u32 *entry);
void editAttackFlags(Script *script, ScrThread *thread, u32 *entry);
void editAttackFlagsPrint(s32 *src, u32 mask, u32 op, u32 *entry);
void fxSendClear(Chr *unused0);
void fxSendBeastEnd(Chr *chr, s32 unused1);

extern s32 editFoundIndex;

#endif
