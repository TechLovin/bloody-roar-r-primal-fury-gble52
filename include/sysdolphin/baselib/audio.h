#ifndef SYSDOLPHIN_BASELIB_AUDIO_H
#define SYSDOLPHIN_BASELIB_AUDIO_H

#include "common.h"
#include "musyx/musyx.h"

/* a playing sound, or a free entry */
typedef struct AudioSound {
    /* 0x0 */ struct AudioSound *next;
    /* 0x4 */ SND_VOICEID id; /* MusyX's voice */
    /* 0x8 */ u16 key;
} AudioSound;

extern s32 hsdAudioHeap;
extern AudioSound *audioSounds;
extern AudioSound *audioFreeSounds;

void *HSD_AudioMalloc(u32 size);
void HSD_AudioFree(void *ptr);
void audioInit(u8 voices, u8 music, u8 sfx, u32 aramSize);
void audioInitSub(u8 voices, u8 music, u8 sfx, u32 aramSize);
void audioStopSound(u32 key);
void audioSetVolume(u8 level, u16 time);
void audioApplyVolume(u16 time);

extern u8 audioVolume;

#endif
