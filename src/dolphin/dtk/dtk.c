/* dolphin/dtk/dtk.c: 0x80090D44-0x800915B8. Written for this game from its own code; the names and the small helpers
 * follow the SDK's dtk.c as in github.com/doldecomp/dolsdk2001. The SDK's functions that this game does not use are left out. */
#include <dolphin/ai.h>
#include <dolphin/dtk.h>
#include <dolphin/dvd.h>
#include <dolphin/os.h>

static DTKTrack* __DTKCurrentTrack;
static DTKTrack* __DTKPlayListHead;
static DTKTrack* __DTKPlayListTail;
static volatile u32 __DTKState;
static volatile u32 __DTKRepeatMode;
static volatile u32 __DTKPosition;
static volatile u32 __DTKInterruptFrequency;
static volatile u8 __DTKVolumeL;
static volatile u8 __DTKVolumeR;
static volatile u32 __DTKShutdownFlag;
static volatile u32 __DTKTrackEnded;
static DTKFlushCallback __DTKFlushCallback;

static DVDCommandBlock __block_for_run_callback;
static DVDCommandBlock __block_for_prep_callback;
static DVDCommandBlock __block_for_stream_status;
static DVDCommandBlock __block_for_ais_isr;
static DVDCommandBlock __block_for_flushtracks;
static DVDCommandBlock __block_for_set_state;

static void __DTKStartAi(void) {
    AISetStreamVolLeft(__DTKVolumeL);
    AISetStreamVolRight(__DTKVolumeR);
    AIResetStreamSampleCount();
    AISetStreamTrigger(__DTKInterruptFrequency);
    AISetStreamPlayState(AI_STREAM_START);
}

static void __DTKStopAi(void) {
    AISetStreamVolLeft(0);
    AISetStreamVolRight(0);
    AISetStreamPlayState(AI_STREAM_STOP);
}

static void __DTKCheckUserCallback(DTKTrack* track, u32 event) {
    if (track != NULL && track->callback != NULL && (track->eventMask & event)) {
        track->callback(track->eventMask & event);
    }
}

void __DTKCallbackForStreamStatus(s32 result, DVDCommandBlock* block) {
    if ((result & 0xFF) == 0) {
        __DTKTrackEnded = 1;
        __DTKPosition = 0;
    }
}

void __DTKCallbackForRun(s32 result, DVDFileInfo* fileInfo) {
    __DTKStartAi();
    DVDStopStreamAtEndAsync(&__block_for_run_callback, NULL);
    __DTKState = DTK_STATE_RUN;
    __DTKCheckUserCallback(__DTKCurrentTrack, DTK_EVENT_PLAYBACK_STARTED);
}

void __DTKCallbackForPreparePaused(s32 result, DVDFileInfo* fileInfo) {
    __DTKStopAi();
    DVDStopStreamAtEndAsync(&__block_for_prep_callback, NULL);
    __DTKState = DTK_STATE_PAUSE;
    __DTKCheckUserCallback(__DTKCurrentTrack, DTK_EVENT_TRACK_PREPARED);
}

static void __DTKPrepareCurrentTrack(void) {
    DVDPrepareStreamAsync(&__DTKCurrentTrack->dvdFileInfo, 0, 0, __DTKCallbackForRun);
}

static void __DTKPrepareCurrentTrackPaused(void) {
    DVDPrepareStreamAsync(&__DTKCurrentTrack->dvdFileInfo, 0, 0, __DTKCallbackForPreparePaused);
}

/* The result is the play address; once the track has ended, start the next one. */
void __DTKCallbackForPlaylist(s32 result, DVDCommandBlock* block) {
    __DTKPosition = result;
    if (__DTKTrackEnded) {
        __DTKTrackEnded = 0;
        __DTKCheckUserCallback(__DTKCurrentTrack, DTK_EVENT_TRACK_ENDED);
        __DTKState = DTK_STATE_BUSY;
        switch (__DTKRepeatMode) {
        case DTK_MODE_NOREPEAT:
            if (__DTKCurrentTrack != NULL) {
                if (__DTKCurrentTrack->next != NULL) {
                    __DTKCurrentTrack = __DTKCurrentTrack->next;
                    __DTKStopAi();
                    __DTKPrepareCurrentTrack();
                } else {
                    __DTKCurrentTrack = __DTKPlayListHead;
                    __DTKStopAi();
                    __DTKState = DTK_STATE_STOP;
                }
            }
            break;
        case DTK_MODE_ALLREPEAT:
            if (__DTKCurrentTrack != NULL) {
                if (__DTKCurrentTrack->next != NULL) {
                    __DTKCurrentTrack = __DTKCurrentTrack->next;
                    __DTKStopAi();
                    __DTKPrepareCurrentTrack();
                } else {
                    __DTKCurrentTrack = __DTKPlayListHead;
                    __DTKStopAi();
                    __DTKPrepareCurrentTrack();
                }
            }
            break;
        case DTK_MODE_REPEAT1:
            if (__DTKCurrentTrack != NULL) {
                __DTKStopAi();
                __DTKPrepareCurrentTrack();
            }
            break;
        }
    } else {
        DVDGetStreamErrorStatusAsync(&__block_for_stream_status, __DTKCallbackForStreamStatus);
    }
}

void __DTKCallbackForAIInterrupt(u32 count) {
    AISetStreamTrigger(count + __DTKInterruptFrequency);
    if (__DTKCurrentTrack != NULL) {
        DVDGetStreamPlayAddrAsync(&__block_for_ais_isr, __DTKCallbackForPlaylist);
    }
}

void __DTKCallbackForFlush(s32 result, DVDCommandBlock* block) {
    DTKTrack* track;

    AISetStreamPlayState(AI_STREAM_STOP);
    track = __DTKPlayListHead;
    while (track != NULL) {
        DVDClose(&track->dvdFileInfo);
        track = track->next;
    }
    __DTKPlayListHead = NULL;
    __DTKPlayListTail = NULL;
    __DTKCurrentTrack = NULL;
    __DTKState = DTK_STATE_STOP;
    if (__DTKFlushCallback != NULL) {
        __DTKFlushCallback();
        __DTKFlushCallback = NULL;
    }
    __DTKState = DTK_STATE_STOP;
    __DTKShutdownFlag = 0;
}

void __DTKCallbackForStop(s32 result, DVDCommandBlock* block) {
    OSReport("__DTKCallbackForStop()\n");
    __DTKCheckUserCallback(__DTKCurrentTrack, DTK_EVENT_PLAYBACK_STOPPED);
    __DTKState = DTK_STATE_STOP;
}

void DTKInit(void) {
    __DTKCurrentTrack = NULL;
    __DTKPlayListHead = NULL;
    __DTKPlayListTail = NULL;
    __DTKState = DTK_STATE_STOP;
    __DTKRepeatMode = DTK_MODE_NOREPEAT;
    __DTKPosition = 0;
    __DTKInterruptFrequency = 48000;
    __DTKVolumeL = 255;
    __DTKVolumeR = 255;
    AISetStreamVolLeft(0);
    AISetStreamVolRight(0);
    AIRegisterStreamCallback(__DTKCallbackForAIInterrupt);
    AIResetStreamSampleCount();
    AISetStreamPlayState(AI_STREAM_STOP);
}

/* Adds a track to the end of the list; returns 1 if its file cannot be opened. */
u32 DTKQueueTrack(char* fileName, DTKTrack* track, u32 eventMask, DTKCallback callback) {
    BOOL enabled;
    u32 startTrack = 0;

    if (!DVDOpen(fileName, &track->dvdFileInfo)) {
        return 1;
    }
    enabled = OSDisableInterrupts();
    track->fileName = fileName;
    track->eventMask = eventMask;
    track->callback = callback;
    if (__DTKPlayListHead == NULL) {
        __DTKPlayListHead = track;
        __DTKPlayListTail = track;
        track->prev = NULL;
        track->next = NULL;
        if (__DTKState == DTK_STATE_RUN) {
            startTrack = 1;
        }
    } else {
        __DTKPlayListTail->next = track;
        track->prev = __DTKPlayListTail;
        __DTKPlayListTail = track;
        track->next = NULL;
    }
    if (__DTKCurrentTrack == NULL) {
        __DTKCurrentTrack = track;
    }
    OSRestoreInterrupts(enabled);
    __DTKCheckUserCallback(track, DTK_EVENT_TRACK_QUEUED);
    if (startTrack) {
        __DTKState = DTK_STATE_BUSY;
        __DTKPrepareCurrentTrack();
    }
    return 0;
}

/* Empties the list; the callback runs once the drive has stopped streaming. */
void DTKFlushTracks(DTKFlushCallback callback) {
    u32 state;

    if (__DTKState != DTK_STATE_BUSY) {
        state = __DTKState;
        __DTKState = DTK_STATE_BUSY;
        __DTKFlushCallback = callback;
        if (state == DTK_STATE_RUN) {
            DVDCancelStreamAsync(&__block_for_flushtracks, __DTKCallbackForFlush);
        } else {
            __DTKCallbackForFlush(0, NULL);
        }
    }
}

void DTKSetRepeatMode(u32 repeat) {
    __DTKRepeatMode = repeat;
}

void DTKSetState(u32 state) {
    if (__DTKState == state || __DTKState == DTK_STATE_BUSY) {
        return;
    }
    switch (state) {
    case DTK_STATE_STOP:
        if (__DTKCurrentTrack != NULL) {
            __DTKState = DTK_STATE_BUSY;
            __DTKStopAi();
            DVDCancelStreamAsync(&__block_for_set_state, __DTKCallbackForStop);
        }
        break;
    case DTK_STATE_RUN:
        if (__DTKState == DTK_STATE_PAUSE) {
            __DTKStartAi();
            __DTKState = DTK_STATE_RUN;
            if (__DTKCurrentTrack != NULL) {
                __DTKCheckUserCallback(__DTKCurrentTrack, DTK_EVENT_PLAYBACK_STARTED);
            }
        } else if (__DTKCurrentTrack != NULL) {
            __DTKState = DTK_STATE_BUSY;
            __DTKPrepareCurrentTrack();
        } else {
            __DTKState = DTK_STATE_RUN;
        }
        __DTKTrackEnded = 0;
        break;
    case DTK_STATE_PREPARE:
        if (__DTKState == DTK_STATE_STOP) {
            if (__DTKCurrentTrack != NULL) {
                __DTKState = DTK_STATE_BUSY;
                __DTKPrepareCurrentTrackPaused();
            }
            __DTKTrackEnded = 0;
        }
        break;
    case DTK_STATE_PAUSE:
        AISetStreamPlayState(AI_STREAM_STOP);
        if (__DTKState == DTK_STATE_RUN) {
            __DTKState = DTK_STATE_PAUSE;
        }
        __DTKCheckUserCallback(__DTKCurrentTrack, DTK_EVENT_PLAYBACK_PAUSED);
        break;
    }
}

u32 DTKGetState(void) {
    return __DTKState;
}

DTKTrack* DTKGetCurrentTrack(void) {
    return __DTKCurrentTrack;
}

void DTKSetVolume(u8 left, u8 right) {
    __DTKVolumeL = left;
    __DTKVolumeR = right;
    if (__DTKState == DTK_STATE_RUN) {
        AISetStreamVolLeft(left);
        AISetStreamVolRight(right);
    }
}
