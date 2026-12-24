#ifndef _MUSYX_S3D
#define _MUSYX_S3D

#include "musyx/musyx.h"

#include "musyx/synthdata.h"

void s3dKillAllEmitter();
// 1.5 Patch 2 (note 40): flags carry SND_FLAGS_EMITTERGROUPSUSEMAXVOICES
void s3dInit(); /* extern */
void s3dKillEmitterByFXID(FX_TAB* fxTab, u32 num);
void s3dExit();
void s3dHandle();

#endif
