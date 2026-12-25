/* 0x801616E4-0x80161C7C. File name from an assert. */
#include "common.h"

extern void OSReport(const char *, ...);
extern void __assert(void *, int, void *);
typedef struct Node161 { struct Node161 *next; s32 id; u16 key; } Node161;
extern Node161 *audioSounds;
extern Node161 *audioFreeSounds;
s32 sndFXKeyOff(s32);
s32 sndFXCheck(s32);
extern s32 hsdAudioHeap;
extern M2C_UNK lbl_801FF3B4;
extern M2C_UNK lbl_801FF3BC;
extern char lbl_801A7C18[];
extern void *OSAllocFromHeap(int heap, u32 size);
extern void OSFreeToHeap(int heap, void *ptr);

void *HSD_AudioMalloc(u32 size) {
    void *p = OSAllocFromHeap(hsdAudioHeap, size);
    if (p == NULL) {
        OSReport(lbl_801A7C18);
        __assert(&lbl_801FF3B4, 0x37, &lbl_801FF3BC);
    }
    return p;
}

void HSD_AudioFree(void *ptr) {
    OSFreeToHeap(hsdAudioHeap, ptr);
}

void audioInitSub(u8 voices, u8 music, u8 sfx, u32 aramSize);
void audioInit(u8 voices, u8 music, u8 sfx, u32 aramSize) {
    audioInitSub(voices, music, sfx, aramSize);
}

/* As in musyx/musyx.h. */
typedef struct SND_HOOKS {
    void *(*malloc)(u32 size);
    void (*free)(void *ptr);
} SND_HOOKS;
extern void sndSetHooks(SND_HOOKS *hooks);
extern u32 ARAlloc(u32 length);
extern s32 sndInit(u8 voices, u8 music, u8 sfx, u8 studios, u32 flags, u32 aramSize);
extern void sndVolume(u8 volume, u16 time, u8 volGroup);
extern void AISetDSPSampleRate(u32 rate);
extern s32 lbl_801FC0E0[0x80];

void audioInitSub(u8 voices, u8 music, u8 sfx, u32 aramSize) {
    SND_HOOKS hooks = { HSD_AudioMalloc, HSD_AudioFree };
    Node161 *list;
    int i;

    sndSetHooks(&hooks);
    ARAlloc(aramSize);
    sndInit(voices, music, sfx, 8, 0, aramSize);
    sndVolume(0x7F, 0, 0xFF);
    list = HSD_AudioMalloc((sfx + 2) * sizeof(Node161));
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

void audioStopSound(u16 arg0) {
    Node161 *n = audioSounds->next;
    while (n != NULL) {
        Node161 *next = n->next;
        if (n->key == arg0) {
            if ((u32)(sndFXCheck(n->id) + 0x10000) == 0xffff) {
                Node161 **pp = &audioSounds->next;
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
    Node161 *n = audioSounds->next;
    while (n != NULL) {
        Node161 *next = n->next;
        if ((u32)(sndFXCheck(n->id) + 0x10000) == 0xffff) {
            Node161 **pp = &audioSounds->next;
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

void audioSetVolume(s8 arg0, s32 arg1) {
    M2C_UNK audioApplyVolume(s32);
    extern s8 audioVolume;
    audioVolume = arg0;
    audioApplyVolume(arg1);
}

extern u8 audioVolume;
extern f32 audioVolumeScale;
extern void sndMasterVolume(int, int, int, int);
void audioApplyVolume(int arg) {
    sndMasterVolume((int)(audioVolume * audioVolumeScale), arg, 0, 1);
}
