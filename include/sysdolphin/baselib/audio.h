#ifndef SYSDOLPHIN_BASELIB_AUDIO_H
#define SYSDOLPHIN_BASELIB_AUDIO_H

#include "common.h"

typedef struct Node161 { struct Node161 *next; s32 id; u16 key; } Node161;

extern s32 hsdAudioHeap;
extern Node161 *audioSounds;
extern Node161 *audioFreeSounds;

void *HSD_AudioMalloc(); /* no parameter list: callers pass different arguments */
void HSD_AudioFree(void *ptr);
void audioInit(u8 voices, u8 music, u8 sfx, u32 aramSize);
void audioInitSub(u8 voices, u8 music, u8 sfx, u32 aramSize);
void audioStopSound(u16 arg0);
void audioSetVolume(s8 arg0, s32 arg1);
void audioApplyVolume(int arg);

extern u8 audioVolume;

#endif
