#ifndef SYSDOLPHIN_BASELIB_GOBJPROC_H
#define SYSDOLPHIN_BASELIB_GOBJPROC_H

#include "common.h"

typedef struct Nd161 Nd161;
typedef struct Ty161 Ty161;
struct Ty161 { u8 pad0[2]; u8 idx; u8 pad3[9]; Ty161 *parent; u8 pad10[8]; Nd161 *head; };
struct Nd161 { Nd161 *next0; Nd161 *next; Nd161 *prev; u8 lvl; u8 pad2[3]; Ty161 *type; };

void HSD_GObjProc_QueueProc(Nd161 *n);
void HSD_GObjProc_UnqueueProc(Nd161 *n);
void *HSD_GObj_SetupProc(void *arg0, void *arg1, u8 pri);
void HSD_GObjProc_RemoveProc(Nd161 *n);
void HSD_GObjProc_RemoveAllProcs(Ty161 *t);

#endif
