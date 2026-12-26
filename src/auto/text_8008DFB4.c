/* 0x8008DFB4-0x8008FAB4. Original file name unknown; boundaries from constant pools. */
#include "common.h"
#include "auto/text_80006680.h"
#include "auto/text_80007778.h"
#include "auto/text_8000A300.h"
#include "auto/text_8000B850.h"
#include "auto/text_8000C85C.h"
#include "auto/text_80036D40.h"
#include "auto/text_8008DFB4.h"
#include "sysdolphin/baselib/audio.h"
#include "sysdolphin/baselib/jobj.h"
#include "dolphin/ai.h"
#include "dolphin/ar.h"
#include "dolphin/arq.h"
#include "dolphin/dtk.h"
#include "dolphin/os.h"
#include "musyx/musyx.h"
#include "stdio.h"

/* The files of a sound group, kept until sndBankUnload. */
typedef struct SndGroup {
    /* 0x00 */ struct SndGroup *next;
    /* 0x04 */ s32 pool;
    /* 0x08 */ s32 project;
    /* 0x0C */ s32 sampleDir;
} SndGroup; /* size: 0x10 */

/* A command that waits for sndRequestRun. */
typedef struct SndRequest {
    /* 0x00 */ s16 op; /* 0: free, 0x200: music, 0x300: sound effect */
    /* 0x02 */ s16 arg;
    /* 0x04 */ s16 unk4;
    /* 0x06 */ s16 delay; /* frames */
    /* 0x08 */ s16 unk8;
    /* 0x0A */ s16 unkA;
    /* 0x0C */ s32 unkC;
} SndRequest; /* size: 0x10 */

static SndRequest sndRequests[64];
static u32 lbl_801ACD08[6];
static u32 seGroupBase[6]; /* first effect id of each bank slot */
static s32 sndBankNo[6]; /* the bank in each slot, -1 for none */
static u8 sndGroupLoaded[256];
static u32 sndAramBlocks[8];
static SND_AUX_REVERBHI sndReverb;
/* GUESS: nothing uses these two, but their sizes add up exactly to the gap between the others. */
static SND_AUX_REVERBSTD sndReverbStd;
static SND_AUX_CHORUS sndChorus;
static SND_AUX_DELAY sndDelay;
static DTKTrack bgmTrackInfo;
static s32 sndRequestCount;
static s32 sndFlags;
static s32 lbl_801FF618;
static s32 lbl_801FF61C;
static s32 bgmTrack;
static s32 bgmRepeat;
static s32 lbl_801FF628;
static s32 lbl_801FF62C;
static s32 sndBankCount;
static s32 sndReverbLevel;
static s32 sndChorusLevel;
static SndGroup *sndGroupList;
static s32 sndGroupCount;
static s32 lbl_801FF644;
static s32 sndBankGroup;

s32 sndLoadGroup(s32 path, u16 gid) {
    s32 a, b, c, d;
    SndGroup *node;
    s32 r27;
    char fileName[200];
    char pad[16]; /* needs 16 more bytes of frame here; cause unknown */

    sndGroupCount += 1;
    lbl_801FF644 += 1;
    sprintf(fileName, "%s.poo", path);
    a = fileLoadAudioAlloc((s32) fileName);
    if (a == 0) {
        return 0;
    }
    sprintf(fileName, "%s.pro", path);
    b = fileLoadAudioAlloc((s32) fileName);
    if (b == 0) {
        return 0;
    }
    sprintf(fileName, "%s.sdi", path);
    c = fileLoadAudioAlloc((s32) fileName);
    if (c == 0) {
        return 0;
    }
    sprintf(fileName, "%s.sam", path);
    d = fileLoadAlloc((s32)fileName);
    if (d == 0) {
        return 0;
    }
    r27 = sndPushGroup((void *) b, gid, (void *) d, (void *) c, (void *) a);
    heapFree(&mainHeap, (void *) d);
    node = HSD_AudioMalloc(sizeof(SndGroup));
    node->pool = a;
    node->project = b;
    node->sampleDir = c;
    node->next = sndGroupList;
    sndGroupList = node;
    return r27;
}

void seFreeFinished(void) {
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
                pp = (AudioSound **)*pp;
            }
        }
        n = next;
    }
}

void sePlayFromModel(s32 soundId) {
    s32 r = sndFXStartPara(soundId + 0x80, 0xFF, 0x40, 0, 2, 0x5B, sndReverbLevel, 0x5D, 0);
    if (audioFreeSounds != NULL || (seFreeFinished(), audioFreeSounds != NULL)) {
        AudioSound *t = audioFreeSounds;
        audioFreeSounds = t->next;
        t->id = r;
        t->key = soundId;
        t->next = audioSounds->next;
        audioSounds->next = t;
    }
}

void seSetModelSounds(s32 on) {
    if (on < 0) {
        jobjSetSoundCallback(NULL);
        return;
    }
    jobjSetSoundCallback(sePlayFromModel);
}

s32 sndSystemInit(s32 unused0, s32 bgmVolume, s32 seVolume, s32 skipAram) {
    u32 i;

    if (skipAram == 0) {
        ARInit(sndAramBlocks, 8);
        ARQInit();
        AIInit(0);
        ARAlloc(0x500000);
        {
            s32 base = ARAlloc(0x100000);
            aramFileSetArea(base, 0x1000000 - base);
        }
    }
    audioInit(0x20, 0, 0x20, 0x500000);
    DTKInit();
    lbl_801FF618 = 0;
    lbl_801FF61C = 0;
    bgmTrack = -1;
    lbl_801FF628 = 0;
    lbl_801FF62C = 0x2000;
    sndBankCount = 0;
    sndFlags = 0;
    bgmSetVolume(bgmVolume);
    seSetVolume(seVolume);
    sndBankReset();
    sndRequestClear();
    jobjSetSoundCallback(sePlayFromModel);
    for (i = 0; i < 0x100; i++) {
        sndGroupLoaded[i] = 0;
    }
    return 0;
}

s32 sndLoadCommonBanks(s32 unused0, s32 unused1) {
    sndBankReset();
    sndBankLoad(0, 0, 0);
    sndBankLoad(0, 1, 0);
    sndBankLoad(0, 5, 0);
    sndReverbInit();
    return 0;
}

void sndReverbInit(void) {
    sndReverbLevel = 0;
    sndChorusLevel = 0;
    sndReverb.tempDisableFX = 0;
    sndReverb.time = 5.0f;
    sndReverb.preDelay = 0.1f;
    sndReverb.damping = 0.6f;
    sndReverb.coloration = 0.9f;
    sndReverb.crosstalk = 0.0f;
    sndReverb.mix = 0.5f;
    sndDelay.delay[0] = 0xFA;
    sndDelay.delay[1] = 0xFA;
    sndDelay.delay[2] = 0xA;
    sndDelay.feedback[0] = 0x2D;
    sndDelay.feedback[1] = 0x2D;
    sndDelay.feedback[2] = 0;
    sndDelay.output[0] = 0x1E;
    sndDelay.output[1] = 0x1E;
    sndDelay.output[2] = 0;
    sndAuxCallbackPrepareReverbHI(&sndReverb);
    sndAuxCallbackPrepareDelay(&sndDelay);
    sndSetAuxProcessingCallbacks(0, sndAuxCallbackReverbHI, &sndReverb, 0xFF, 0, sndAuxCallbackDelay, &sndDelay, 0xFF, 0);
}

void sndReverbOff(void) {
    sndReverbLevel = 0;
    sndChorusLevel = 0;
}

void sndReverbSetMode(s32 mode, s32 reverbLevel, s32 chorusLevel) {
    f32 t;
    switch (mode) {
    case 0:
    default:
        sndReverbLevel = 0;
        sndChorusLevel = 0;
        return;
    case 1:
        sndReverb.time = 0.2f;
        sndReverb.preDelay = 0.01f;
        sndReverb.damping = 0.75f;
        sndReverb.coloration = 0.4f;
        sndReverb.crosstalk = 0.45f;
        sndReverb.mix = 1.0f;
        break;
    case 2:
        t = 0.5f;
        sndReverb.time = t;
        sndReverb.preDelay = 0.01f;
        sndReverb.damping = t;
        t = 1.0f;
        sndReverb.coloration = t;
        sndReverb.crosstalk = 0.55f;
        sndReverb.mix = t;
        break;
    case 3:
        t = 1.0f;
        sndReverb.time = t;
        sndReverb.preDelay = 0.025f;
        sndReverb.damping = t;
        sndReverb.coloration = t;
        sndReverb.crosstalk = 0.0f;
        sndReverb.mix = 0.7f;
        break;
    case 4:
        t = 1.0f;
        sndReverb.time = t;
        sndReverb.preDelay = 0.01f;
        sndReverb.damping = 0.5f;
        sndReverb.coloration = 0.4f;
        sndReverb.crosstalk = 0.45f;
        sndReverb.mix = t;
        break;
    }
    sndDelay.delay[0] = 0xAA;
    sndDelay.delay[1] = 0xB9;
    sndDelay.delay[2] = 0xBE;
    sndDelay.feedback[0] = 0x41;
    sndDelay.feedback[1] = 0x3C;
    sndDelay.feedback[2] = 0x3C;
    sndDelay.output[0] = 0x46;
    sndDelay.output[1] = 0x46;
    sndDelay.output[2] = 0x28;
    sndAuxCallbackUpdateSettingsReverbHI(&sndReverb);
    sndReverbLevel = reverbLevel;
    sndChorusLevel = chorusLevel;
}

int bgmSetVolume(int v) {
    if (v < 0) {
        v = optionData.bgmVolume;
    }
    v = (((v * 0x64) / 100) * 0x78) / 100;
    DTKSetVolume((u8)v, (u8)v);
}

int seSetVolume(int v) {
    if (v < 0) {
        v = optionData.seVolume;
    }
    v = (((v * 0x64) / 100) * 0x7A) / 100;
    audioSetVolume((u8)v, 0);
}

void sndSetStereo(s32 stereo) {
    switch (stereo) {                                 /* irregular */
    case 0:
        sndOutputMode(0);
        OSSetSoundMode(0);
        return;
    case 1:
        sndOutputMode(1);
        OSSetSoundMode(1);
        return;
    }
}

s32 sndBankReset(void) {
    sndBankNo[0] = -1;
    sndBankNo[1] = -1;
    sndBankNo[2] = -1;
    sndBankNo[3] = -1;
    sndBankNo[4] = -1;
    sndBankNo[5] = -1;
    seGroupBase[0] = 0;
    seGroupBase[1] = 0;
    seGroupBase[2] = 0;
    seGroupBase[3] = 0;
    seGroupBase[4] = 0;
    seGroupBase[5] = 0;
    return 0;
}

s32 sndBankGetName(void *name, s32 bankNo, s32 kind) {
    s32 off = 0;
    sndBankGroup = -1;
    sndBankNo[kind] = bankNo;
    switch (kind) {
    case 0:
        switch (bankNo) {
        case 0:
            sndBankGroup = 0;
            off = 0;
            assetMakePath(name, 0, 0, 0x1e, 0, "");
            break;
        }
        break;
    case 5:
        sndBankGroup = 1;
        off = 0x10;
        assetMakePath(name, 4, 0, 0x1e, 1, "");
        break;
    case 1:
        switch (bankNo) {
        case 0:
            sndBankGroup = 2;
            off = 0xc0;
            assetMakePath(name, 4, 0, 0x1e, 0, "");
            break;
        }
        break;
    case 4: {
        s32 x;
        switch (bankNo) {
        case 1: sndBankGroup = 0x14; off = 0x980; x = 1; break;
        case 2: sndBankGroup = 0x15; off = 0x9a0; x = 2; break;
        case 3: sndBankGroup = 0x16; off = 0x9c0; x = 3; break;
        case 4: sndBankGroup = 0x17; off = 0x9e0; x = 4; break;
        case 5: sndBankGroup = 0x18; off = 0xa00; x = 5; break;
        case 6: sndBankGroup = 0x19; off = 0xa20; x = 6; break;
        case 7: sndBankGroup = 0x1a; off = 0xa40; x = 7; break;
        case 8: sndBankGroup = 0x1b; off = 0xa60; x = 8; break;
        case 9: sndBankGroup = 0x1c; off = 0xa80; x = 9; break;
        case 10: sndBankGroup = 0x1c; off = 0xa80; x = 10; break;
        case 0:
        default: sndBankGroup = 0x1c; off = 0xa80; x = 9; break;
        }
        assetMakePath(name, 2, x, 0x1e, 0, "");
        break;
    }
    case 2:
    case 3: {
        s32 x;
        switch (bankNo) {
        case 11: sndBankGroup = 3; off = 0x100; x = 0xb; break;
        case 16: sndBankGroup = 4; off = 0x180; x = 0x10; break;
        case 17: sndBankGroup = 5; off = 0x200; x = 0x11; break;
        case 13: sndBankGroup = 6; off = 0x280; x = 0xd; break;
        case 8: sndBankGroup = 7; off = 0x300; x = 8; break;
        case 14: sndBankGroup = 8; off = 0x380; x = 0xe; break;
        case 10: sndBankGroup = 9; off = 0x400; x = 0xa; break;
        case 12: sndBankGroup = 10; off = 0x480; x = 0xc; break;
        case 3: sndBankGroup = 11; off = 0x500; x = 3; break;
        case 1: sndBankGroup = 12; off = 0x580; x = 1; break;
        case 2: sndBankGroup = 13; off = 0x600; x = 2; break;
        case 6: sndBankGroup = 14; off = 0x680; x = 6; break;
        case 7: sndBankGroup = 15; off = 0x700; x = 7; break;
        case 4: sndBankGroup = 16; off = 0x780; x = 4; break;
        case 9: sndBankGroup = 17; off = 0x800; x = 9; break;
        case 15: sndBankGroup = 18; off = 0x880; x = 0xf; break;
        case 5: sndBankGroup = 19; off = 0x900; x = 5; break;
        case 0:
        default: sndBankGroup = 7; off = 0x300; x = 0x11; break;
        }
        assetMakePath(name, 1, x, 0x1e, 0, "");
        break;
    }
    }
    if (kind == 3) {
        off += 0x40;
    }
    seGroupBase[kind] = off;
    sndGroupLoaded[sndBankGroup] = 1;
    return 1;
}

s32 sndBankLoad(s32 bankNo, s32 kind, s32 unused2) {
    s32 sndBankGetName(void *, s32, s32, s32);
    char name[0x100];
    s32 result;

    result = sndBankGetName(&name, bankNo, kind, unused2);
    if (result < 0) {
        return kind;
    }
    if (result == 0) {
        return -1;
    }
    if (sndLoadGroup((s32) &name, (u16) sndBankGroup) == 0) {
        return 0;
    }
    sndBankCount += 1;
    return kind;
}

/* GUESS: the counterpart of sndLoadGroup */
static inline s32 sndUnloadGroup(void) {
    s32 r;
    SndGroup *p;
    sndGroupCount--;
    r = sndPopGroup();
    p = sndGroupList;
    HSD_AudioFree((void *) p->pool);
    HSD_AudioFree((void *) p->project);
    HSD_AudioFree((void *) p->sampleDir);
    sndGroupList = p->next;
    HSD_AudioFree(p);
    return r;
}

s32 sndBankUnload(void) {
    s32 r;
    if (sndBankCount <= 1) {
        return 1;
    }
    r = sndUnloadGroup();
    sndBankCount = sndBankCount - 1;
    return r;
}

s32 bgmPlay(u32 track) {
    char buf[0xFC];
    char pad[4]; /* needs 4 more bytes of frame here; cause unknown */
    char *name = NULL;

    if ((u32)DTKGetState() == 3U) {
        return 0;
    }
    if ((u32)DTKGetState() != 0U) {
        DTKFlushTracks(0);
        return 0;
    }
    bgmTrack = track;
    bgmRepeat = 0;
    lbl_801FF618 = 0;
    lbl_801FF61C = 0;
    switch (track) {
    case 0: bgmRepeat = 0; name = "m01"; break;
    case 1: bgmRepeat = 1; name = "m02"; break;
    case 2: bgmRepeat = 1; name = "m03"; break;
    case 3: bgmRepeat = 1; name = "m04"; break;
    case 4: bgmRepeat = 1; name = "m05"; break;
    case 5: bgmRepeat = 1; name = "m06"; break;
    case 6: bgmRepeat = 1; name = "m07"; break;
    case 7: bgmRepeat = 1; name = "m08"; break;
    case 8: bgmRepeat = 1; name = "m09"; break;
    case 9: bgmRepeat = 1; name = "m10"; break;
    case 10: bgmRepeat = 1; name = "m11"; break;
    case 11: bgmRepeat = 1; name = "m12"; break;
    case 12: bgmRepeat = 0; name = "m13"; break;
    case 13: bgmRepeat = 0; name = "m14"; break;
    case 14: bgmRepeat = 1; name = "m15"; break;
    case 15: bgmRepeat = 0; name = "m16"; break;
    case 16: bgmRepeat = 0; name = "m17"; break;
    case 17: bgmRepeat = 0; name = "m18"; break;
    case 18: bgmRepeat = 0; name = "m19"; break;
    case 19: bgmRepeat = 0; name = "m20"; break;
    case 20: bgmRepeat = 0; name = "m21"; break;
    case 21: bgmRepeat = 1; name = "m22"; break;
    case 22: bgmRepeat = 0; name = "m23"; break;
    case 23: name = "m24"; bgmRepeat = 0; break;
    }
    if (name != NULL) {
        sprintf(buf, "audio/bgm/%s.trk", name);
        DTKQueueTrack((char *) ((s32)buf), &bgmTrackInfo, 0, 0);
        if (bgmRepeat == 0) {
            DTKSetRepeatMode(0);
        } else {
            DTKSetRepeatMode(2);
        }
        DTKSetState(1);
    }
    return 1;
}

int bgmStop(void) {
    if (DTKGetState() == 0U) {
        return 1;
    }
    if (DTKGetState() == 3U) {
        return 0;
    }
    DTKFlushTracks(0);
    return 0;
}

s32 bgmPause(void) {
    DTKSetState(0);
    return 1;
}

s32 bgmResume(void) {
    DTKSetState(1);
    return 1;
}

s32 bgmFadeOut(void) {
    return 1;
}

s32 sePlay(s32 se, s32 effect) {
    u32 base = seGroupBase[se >> 8];
    u32 key = se & 0xFF;
    s32 id;
    AudioSound *t;
    key += base;
    switch (effect) {
    case 0:
        id = sndFXStartPara((u16)key, 0xFF, 0x40, 0, 2, 0x5B, sndReverbLevel, 0x5D, 0);
        if (audioFreeSounds != NULL || (seFreeFinished(), audioFreeSounds != NULL)) {
            t = audioFreeSounds;
            audioFreeSounds = t->next;
            t->id = id;
            t->key = key;
            t->next = audioSounds->next;
            audioSounds->next = t;
        }
        break;
    case 1:
        id = sndFXStartPara((u16)key, 0xFF, 0x40, 0, 2, 0x5B, sndReverbLevel, 0x5D, sndChorusLevel);
        if (audioFreeSounds != NULL || (seFreeFinished(), audioFreeSounds != NULL)) {
            t = audioFreeSounds;
            audioFreeSounds = t->next;
            t->id = id;
            t->key = key;
            t->next = audioSounds->next;
            audioSounds->next = t;
        }
        break;
    case 2:
        id = sndFXStartPara((u16)key, 0xFF, 0x40, 0, 2, 0x5B, sndReverbLevel, 0x5D, 0);
        if (audioFreeSounds != NULL || (seFreeFinished(), audioFreeSounds != NULL)) {
            t = audioFreeSounds;
            audioFreeSounds = t->next;
            t->id = id;
            t->key = key;
            t->next = audioSounds->next;
            audioSounds->next = t;
        }
        break;
    case 3:
        id = sndFXStartPara((u16)key, 0xFF, 0x40, 0, 2, 0x5B, 0, 0x5D, sndChorusLevel);
        if (audioFreeSounds != NULL || (seFreeFinished(), audioFreeSounds != NULL)) {
            t = audioFreeSounds;
            audioFreeSounds = t->next;
            t->id = id;
            t->key = key;
            t->next = audioSounds->next;
            audioSounds->next = t;
        }
        break;
    }
    return 1;
}

s32 seCommand(u32 op, s32 arg, s32 a, s32 b) {
    extern void audioStopSound(s32);
    s32 hi;
    switch (op) {
    case 0:
        if (sndFlags & 4) return 1;
        hi = arg / 256;
        if (hi != 0 && !(sndFlags & 2)) return 1;
        if (hi == 0 && !(sndFlags & 1)) return 1;
        sePlay(arg, 0);
        break;
    case 3:
        if (arg < 0) {
            audioStopAllSounds();
        } else {
            audioStopSound((u16)((arg & 0xFF) + seGroupBase[arg >> 8]));
        }
        break;
    case 8:
        if (sndFlags & 4) return 1;
        hi = arg / 256;
        if (hi != 0 && !(sndFlags & 2)) return 1;
        if (hi == 0 && !(sndFlags & 1)) return 1;
        sePlay(arg, 1);
        break;
    case 9:
        if (sndFlags & 4) return 1;
        hi = arg / 256;
        if (hi != 0 && !(sndFlags & 2)) return 1;
        if (hi == 0 && !(sndFlags & 1)) return 1;
        sePlay(arg, 2);
        break;
    case 10:
        if (sndFlags & 4) return 1;
        hi = arg / 256;
        if (hi != 0 && !(sndFlags & 2)) return 1;
        if (hi == 0 && !(sndFlags & 1)) return 1;
        sePlay(arg, 3);
        break;
    }
    return 1;
}

s32 bgmRequestStage(u32 stage) {
    s32 v;
    switch (stage) {
    case 1: v = 6; break;
    case 2: v = 2; break;
    case 3: v = 7; break;
    case 4: v = 3; break;
    case 5: v = 4; break;
    case 6: v = 5; break;
    case 7: v = 1; break;
    case 8: v = 8; break;
    case 9: v = 9; break;
    case 10: v = 0x15; break;
    case 0:
    default: v = 9; break;
    }
    sndRequest(0x203, v, 0, 0);
    sndRequest(0x200, v, 0, 0);
    return 1;
}

s32 sndFlagsSet(s32 flags) {
    sndFlags = flags;
    return *(volatile s32 *) &sndFlags; /* needs volatile: the original reads it again */
}

s32 sndFlagsOr(s32 flags) {
    sndFlags |= flags;
    return sndFlags;
}

s32 sndFlagsClear(s32 mask) {
    sndFlags &= (u32)~mask;
    return *(volatile s32 *) &sndFlags; /* needs volatile: the original reads it again */
}

s32 sndRequest(s32 op, s32 arg, s32 arg2, s32 delay) {
    s32 key;
    s32 i;
    SndRequest *p;
    if ((op & 0xFF) == 0 && arg < 0) {
        return 0;
    }
    if (op == 0) {
        sndRequestClear();
    } else if (op & 0x1000) {
        key = op & 0xFFF;
        p = sndRequests;
        for (i = 0; i < 64; i++, p++) {
            if ((p->op & 0xFFF) == key && p->arg == arg) {
                p->op = 0;
                sndRequestCount--;
            }
        }
    } else if (sndRequestCount < 0x40) {
        p = sndRequests;
        for (i = 0; i < 64; i++, p++) {
            if (p->op == 0) break;
        }
        p->op = op;
        p->arg = arg;
        p->delay = delay;
        p->unk8 = arg2;
        sndRequestCount++;
    }
    return 1;
}

void sndRequestClear(void) {
    SndRequest *p = sndRequests;
    sndRequestCount = 0;
    p[0].op = 0; p[1].op = 0; p[2].op = 0; p[3].op = 0;
    p[4].op = 0; p[5].op = 0; p[6].op = 0; p[7].op = 0;
    p[8].op = 0; p[9].op = 0; p[10].op = 0; p[11].op = 0;
    p[12].op = 0; p[13].op = 0; p[14].op = 0; p[15].op = 0;
    p[16].op = 0; p[17].op = 0; p[18].op = 0; p[19].op = 0;
    p[20].op = 0; p[21].op = 0; p[22].op = 0; p[23].op = 0;
    p[24].op = 0; p[25].op = 0; p[26].op = 0; p[27].op = 0;
    p[28].op = 0; p[29].op = 0; p[30].op = 0; p[31].op = 0;
    p[32].op = 0; p[33].op = 0; p[34].op = 0; p[35].op = 0;
    p[36].op = 0; p[37].op = 0; p[38].op = 0; p[39].op = 0;
    p[40].op = 0; p[41].op = 0; p[42].op = 0; p[43].op = 0;
    p[44].op = 0; p[45].op = 0; p[46].op = 0; p[47].op = 0;
    p[48].op = 0; p[49].op = 0; p[50].op = 0; p[51].op = 0;
    p[52].op = 0; p[53].op = 0; p[54].op = 0; p[55].op = 0;
    p[56].op = 0; p[57].op = 0; p[58].op = 0; p[59].op = 0;
    p[60].op = 0; p[61].op = 0; p[62].op = 0; p[63].op = 0;
}

static inline s32 execStreamCommand(s32 op, s32 arg) {
    switch (op) {
    case 0:
        if (sndFlags & 0x20) {
            return 1;
        }
        if (!(sndFlags & 0x10)) {
            return 1;
        }
        return bgmPlay(arg);
    case 1:
        return bgmPause();
    case 2:
        return bgmResume();
    case 3:
        return bgmStop();
    case 4:
        return bgmFadeOut();
    case 5:
    case 6:
    case 7:
        break;
    }
    return 1;
}

void sndRequestRun(void) {
    s32 i;
    s32 done = 0;
    SndRequest *e = sndRequests;
    s32 r;

    for (i = 0; i < 0x40; i++, e++) {
        if (e->op == 0) {
            continue;
        }
        if (e->delay != 0) {
            e->delay--;
            continue;
        }
        switch (e->op & 0xF00) {
        case 0x200:
            if (done != 0) {
                continue;
            }
            done++;
            r = execStreamCommand(e->op & 0xFF, e->arg);
            break;
        case 0x300:
            if (done != 0) {
                continue;
            }
            done++;
            r = seCommand(e->op & 0xFF, e->arg, 0, 0);
            break;
        }
        if (r != 0) {
            e->op = 0;
            sndRequestCount--;
        }
    }
}
