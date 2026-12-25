#ifndef _DOLPHIN_DTK_H_
#define _DOLPHIN_DTK_H_

#include <dolphin/dvd.h>
#include <dolphin/types.h>

#ifdef __cplusplus
extern "C" {
#endif

/* States of DTKSetState and DTKGetState */
#define DTK_STATE_STOP 0
#define DTK_STATE_RUN 1
#define DTK_STATE_PAUSE 2
#define DTK_STATE_BUSY 3
#define DTK_STATE_PREPARE 4

/* Modes of DTKSetRepeatMode */
#define DTK_MODE_NOREPEAT 0
#define DTK_MODE_ALLREPEAT 1
#define DTK_MODE_REPEAT1 2

/* Events for a track's callback; the names are a GUESS. */
#define DTK_EVENT_PLAYBACK_STARTED 0x01
#define DTK_EVENT_PLAYBACK_STOPPED 0x02
#define DTK_EVENT_PLAYBACK_PAUSED 0x04
#define DTK_EVENT_TRACK_QUEUED 0x08
#define DTK_EVENT_TRACK_ENDED 0x10
#define DTK_EVENT_TRACK_PREPARED 0x20

typedef void (*DTKCallback)(u32 event);
typedef void (*DTKFlushCallback)(void);

typedef struct DTKTrack {
    /* 0x00 */ struct DTKTrack* prev;
    /* 0x04 */ struct DTKTrack* next;
    /* 0x08 */ char* fileName;
    /* 0x0C */ u32 eventMask;
    /* 0x10 */ DTKCallback callback;
    /* 0x14 */ DVDFileInfo dvdFileInfo;
} DTKTrack; // size 0x50

void DTKInit(void);
u32 DTKQueueTrack(char* fileName, DTKTrack* track, u32 eventMask, DTKCallback callback);
void DTKFlushTracks(DTKFlushCallback callback);
void DTKSetRepeatMode(u32 repeat);
void DTKSetState(u32 state);
u32 DTKGetState(void);
DTKTrack* DTKGetCurrentTrack(void);
void DTKSetVolume(u8 left, u8 right);

#ifdef __cplusplus
}
#endif

#endif
