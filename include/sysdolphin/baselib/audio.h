#ifndef SYSDOLPHIN_BASELIB_AUDIO_H
#define SYSDOLPHIN_BASELIB_AUDIO_H

#include "common.h"

/* a playing sound, or a free entry */
typedef struct AudioSound {
    /* 0x0 */ struct AudioSound *next;
    /* 0x4 */ s32 id; /* MusyX's voice */
    /* 0x8 */ u16 key;
} AudioSound;

extern s32 hsdAudioHeap;
extern AudioSound *audioSounds;
extern AudioSound *audioFreeSounds;

void *HSD_AudioMalloc(); /* no parameter list: callers pass different arguments */
void HSD_AudioFree(void *ptr);
void audioInit(u8 voices, u8 music, u8 sfx, u32 aramSize);
void audioInitSub(u8 voices, u8 music, u8 sfx, u32 aramSize);
void audioStopSound(u16 arg0);
void audioSetVolume(s8 arg0, s32 arg1);
void audioApplyVolume(int arg);

extern u8 audioVolume;

#endif
