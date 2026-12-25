#ifndef AUTO_TEXT_8005A7A4_H
#define AUTO_TEXT_8005A7A4_H

#include "common.h"

typedef struct Fn8005AB14Obj {
    u8 unk0, unk1, unk2, unk3;
    s16 unk4, stereo, unk8, seVolume, bgmVolume, unkE, unk10, unk12, unk14, unk16, unk18, unk1A, unk1C;
    s32 moviesSeen, unlockedChrs, unlocks2, unk2C;
    s16 life, winsNeeded, unk34, roundTime, unk38, unk3A, unk3C, chrFlags0, chrFlags1, chrFlags2, chrFlags3, unk46;
    s16 rumble0, rumble1, rumble2, rumble3, unk50, unk52;
    s32 debugFlags;
    s16 unk58, unk5A;
} Fn8005AB14Obj;

void optionsInit(Fn8005AB14Obj *arg0);
void optionsApply(u8 *arg0);
void saveDataInitHeader(void *arg0);

#endif
