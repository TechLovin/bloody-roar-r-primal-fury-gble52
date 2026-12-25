#ifndef AUTO_TEXT_8000709C_H
#define AUTO_TEXT_8000709C_H

#include "common.h"

void frameLoopBegin(void);
void frameLoopEnd(void);
s32 frameWait(void);
void frameRender(void);
void framePresent(void);
void frameDraw(void);
void frameInit(); /* no parameter list: callers pass different arguments */
void frameExit(void);
void fn_80007624(void);
void frameDrawScene(s32 arg0);
void frameDrawDebug(s32 arg0);
void *heapRealloc(void *arg0, void *arg1, int arg2);
void heapDrawMap(char *arg0, s32 arg1, s32 arg2);
s32 fn_80007D6C(void *arg0, void *arg1, s32 arg2);
s32 heapGetBlockSize(void *arg0, s32 arg1);
s32 *taskCreateFirst(s32 arg0, void *arg1, s32 arg2);
s32 *taskCreate(s32 arg0, void *arg1, s32 arg2);
s32 taskPoolCreate(s32 arg0, s32 arg1);
void taskInit(void);
void taskRunAll(void);
void taskRunLists(s32 a, s32 b);
void taskRun(); /* no parameter list: callers pass different arguments */
s32 taskReply(void);
s32 taskSendAll(); /* no parameter list: callers pass different arguments */
s32 taskSendAllMax(s32 arg0, s32 arg1);
s32 taskSend(s32 arg0, s32 unused1);
s32 taskSendList(s32 arg0, s32 arg1, s32 arg2);
void taskDelete(); /* no parameter list: callers pass different arguments */
void *taskFind(u32 arg0);
int taskGetCount(void);
void taskReport(void);

#endif
