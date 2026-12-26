/* 0x801616E4-0x80161C7C. File name from an assert. */
#include "common.h"
#include "sysdolphin/baselib/audio.h"
#include "sysdolphin/baselib/debug.h"
#include "dolphin/ai.h"
#include "dolphin/ar.h"
#include "dolphin/os.h"

s32 hsdAudioHeap = -1;
AudioSound *audioSounds;
AudioSound *audioFreeSounds;
static s32 lbl_801FC0E0[128];

void *HSD_AudioMalloc(u32 size) {
    void *p = OSAllocFromHeap(hsdAudioHeap, size);
    if (p == NULL) {
        OSReport("audio heap overflow.\n");
        __assert("audio.c", 0x37, "p");
    }
    return p;
}

void HSD_AudioFree(void *ptr) {
    OSFreeToHeap(hsdAudioHeap, ptr);
}

void audioInit(u8 voices, u8 music, u8 sfx, u32 aramSize) {
    audioInitSub(voices, music, sfx, aramSize);
}

void audioInitSub(u8 voices, u8 music, u8 sfx, u32 aramSize) {
    SND_HOOKS hooks = { HSD_AudioMalloc, HSD_AudioFree };
    AudioSound *list;
    int i;

    sndSetHooks(&hooks);
    ARAlloc(aramSize);
    sndInit(voices, music, sfx, 8, 0, aramSize);
    sndVolume(0x7F, 0, 0xFF);
    list = HSD_AudioMalloc((sfx + 2) * sizeof(AudioSound));
    audioSounds = list;
    list->next = NULL;
    audioFreeSounds = &audioSounds[1];
    for (i = 1; i <= sfx; i++) {
        audioSounds[i].next = &audioSounds[i] + 1;
    }
    audioSounds[i].next = NULL;
    for (i = 0; i < 0x80; i++) {
        lbl_801FC0E0[i] = 0;
    }
    AISetDSPSampleRate(0);
}

void audioStopSound(u32 key) {
    AudioSound *n = audioSounds->next;
    while (n != NULL) {
        AudioSound *next = n->next;
        if (n->key == (u16) key) {
            if (sndFXCheck(n->id) == SND_ID_ERROR) {
                AudioSound **pp = &audioSounds->next;
                while (*pp != NULL) {
                    if (*pp == n) {
                        *pp = n->next;
                        n->next = audioFreeSounds;
                        audioFreeSounds = n;
                        break;
                    }
                    pp = &(*pp)->next;
                }
            } else {
                sndFXKeyOff(n->id);
            }
        }
        n = next;
    }
}

void audioStopAllSounds(void) {
    AudioSound *n = audioSounds->next;
    while (n != NULL) {
        AudioSound *next = n->next;
        if (sndFXCheck(n->id) == SND_ID_ERROR) {
            AudioSound **pp = &audioSounds->next;
            while (*pp != NULL) {
                if (*pp == n) {
                    *pp = n->next;
                    n->next = audioFreeSounds;
                    audioFreeSounds = n;
                    break;
                }
                pp = &(*pp)->next;
            }
        } else {
            sndFXKeyOff(n->id);
        }
        n = next;
    }
}

void audioSetVolume(u8 level, u16 time) {
    audioVolume = level;
    audioApplyVolume(time);
}


static f32 audioVolumeScale = 1.0f;
u8 audioVolume = 127;

void audioApplyVolume(u16 time) {
    sndMasterVolume(audioVolume * audioVolumeScale, time, 0, 1);
}
