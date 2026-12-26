/* 0x800E9068-0x800E9D28. HVQM4 player: the decode thread. The file name is a GUESS. */
#include "common.h"
#include "auto/text_80006680.h"
#include "auto/text_80007778.h"
#include "auto/text_801710F0.h"
#include "auto/text_80178410.h"
#include "game/exhvqm4read.h"
#include "game/hvqm_decode.h"
#include "game/hvqm_player.h"
#include "dolphin/dtk.h"
#include "dolphin/dvd.h"
#include "dolphin/os.h"
#include "dolphin/vi.h"
#include "string.h"

#define ROUND_UP_32(x) (((x) + 0x1F) & ~0x1F)

/* Decode thread, its stack and its two message queues with their buffers. */
static OSThread hvqmDecodeOSThread;
static u8 hvqmDecodeStack[0x2000];
static OSMessageQueue hvqmDecodeQueue;
static OSMessage hvqmDecodeMsgs[0x10];
static OSMessageQueue hvqmDecodeWakeQueue;
static OSMessage hvqmDecodeWakeMsgs[0x10];

s32 hvqmGetFreeFrame(MoviePlayer *a, MovieFrame **list, u32 n) {
    s32 ret;
    u32 i;
    u32 cnt;
    int lvl;
    lvl = OSDisableInterrupts();
    cnt = a->frameMax;
    ret = -1;
    for (i = 2; i < cnt; i++) {
        if (a->loopCount == list[i]->loopNo) {
            if (n > list[i]->frameNo) {
                list[i]->loopNo = a->decodeLoopNo;
                list[i]->state = 0;
            }
        } else if (list[i]->loopNo - a->loopCount != 1) {
            list[i]->loopNo = a->decodeLoopNo;
            list[i]->state = 0;
        }
    }
    for (i = 2; i < cnt; i++) {
        if (list[i]->state == 0) {
            ret = i;
            break;
        }
    }
    OSRestoreInterrupts(lvl);
    return ret;
}

/* Read position: polled while the audio side advances it. */
#define READ_POS(p) (*(u8 *volatile *)&(p)->audioRead)

/* Size of 16-bit stereo samples in bytes. */
static inline s32 samplesToBytes(s32 samples) {
    return samples * 4;
}

/* Is there room for `samples` samples plus one MOVIE_AUDIO_SIZE-byte block of silence? */
static inline s32 hvqmAudioHasRoom(MoviePlayer *movie, s32 samples) {
    u8 *a = movie->audioWrite;
    if ((a < READ_POS(movie) && (u32)(READ_POS(movie) - a) > samplesToBytes(samples) + MOVIE_AUDIO_SIZE) ||
        (a > READ_POS(movie) && (u32)((movie->audioEnd + (READ_POS(movie) - movie->audioBuf)) - a) > samplesToBytes(samples) + MOVIE_AUDIO_SIZE)) {
        return 1;
    }
    return 0;
}

void hvqmDecodeVideo(MoviePlayer *movie, u16 format, s32 size) {
    s32 msg;
    MovieFrame **list;
    MovieFrame *s;
    s32 *p;
    s32 *data;
    s32 base;
    s32 idx;

    hvqmRead(movie->readBuf, size);
    p = movie->readBuf;
    list = movie->frameList;
    base = *p;
    data = p + 1;
    while ((idx = hvqmGetFreeFrame(movie, list, movie->frameNo)) < 0) {
        OSReceiveMessage(&hvqmDecodeWakeQueue, (OSMessage *) &msg, 1);
    }
    switch (format) {
    case 0x10:
        s = list[idx];
        list[idx] = list[0];
        list[0] = list[1];
        list[1] = s;
        s->state = 0;
        HVQM4DecodeIpic(&movie->seqObj, (FrameHead *) data, s->buf);
        s->frameNo = base + movie->blockFrameNo;
        s->loopNo = movie->decodeLoopNo;
        s->state = 1;
        break;
    case 0x20:
        s = list[idx];
        list[idx] = list[0];
        list[0] = list[1];
        list[1] = s;
        s->state = 0;
        HVQM4DecodePpic(&movie->seqObj, (FrameHead *) data, s->buf, list[0]->buf);
        s->frameNo = base + movie->blockFrameNo;
        s->loopNo = movie->decodeLoopNo;
        s->state = 1;
        break;
    case 0x30:
        s = list[idx];
        s->state = 0;
        HVQM4DecodeBpic(&movie->seqObj, (FrameHead *) data, s->buf, list[0]->buf, list[1]->buf);
        s->frameNo = base + movie->blockFrameNo;
        s->loopNo = movie->decodeLoopNo;
        s->state = 1;
        break;
    }
    movie->videoFramesDone += 1;
}

void hvqmDecodeAudio(MoviePlayer *movie, u16 first, s32 size) {
    s32 msg;
    s32 *data;
    s32 samples;
    u8 *cur;
    MovieBlock *e;
    s32 rem;
    s32 i;

    hvqmRead(movie->readBuf, size);
    samples = *movie->readBuf;
    data = movie->readBuf + 1;
    while (hvqmAudioHasRoom(movie, samples) == 0) {
        OSReceiveMessage(&hvqmDecodeWakeQueue, (OSMessage *) &msg, 1);
    }
    hvqm4DecodeAudio((u8 *) data, (s16 *) movie->audioWrite, movie->header.audioChannels, first, samples, movie->adpcm);
    cur = (u8 *)movie->adpcm[movie->header.audioChannels - 1].dst;
    if (movie->audioFramesDone + 1 == movie->blockHeader.audioFrameCount && movie->blocksDone + 1 >= movie->header.blockCount) {
        rem = MOVIE_AUDIO_SIZE - (cur - movie->audioBuf) % MOVIE_AUDIO_SIZE;
        if (rem != MOVIE_AUDIO_SIZE) {
            for (i = rem; i > 0; i--) {
                *cur++ = 0;
            }
        }
        cur = cur >= movie->audioEnd ? movie->audioBuf : cur;
    }
    e = &movie->blocks[movie->blockWrite];
    e->start = movie->audioWrite - MOVIE_AUDIO_SIZE;
    if (e->start < movie->audioBuf) {
        e->start += movie->audioEnd - movie->audioBuf;
    }
    e->end = cur - MOVIE_AUDIO_SIZE;
    if (e->end < movie->audioBuf) {
        e->end += movie->audioEnd - movie->audioBuf;
    }
    e->size = samples * 4;
    e->frameNo = movie->audioFramesDone + movie->blockFrameNo;
    if (++movie->blockWrite >= movie->blockMax) {
        movie->blockWrite = 0;
    }
    movie->audioWrite = cur;
    movie->audioFramesDone++;
}

void hvqmDecodeThread(void) {
    MoviePlayer *p = hvqmWork;
    s32 sp;
    OSSendMessage(&hvqmDecodeQueue, (OSMessage) 5, 1);
    for (;;) {
        OSReceiveMessage(&hvqmDecodeQueue, (OSMessage *) &sp, 1);
        switch (sp) {
        case 4: {
            u16 loopNo = p->decodeLoopNo;
            p->decodeLoopNo = loopNo + 1;
            hvqmRead(&p->header, sizeof(MovieHeader));
            p->blockFrameNo = 0;
            p->blocksDone = 0;
            p->videoFramesDone = 0;
            p->audioFramesDone = 0;
        }
        case 5:
            hvqmRead(&p->blockHeader, sizeof(MovieBlockHeader));
        case 6:
            break;
        default:
            continue;
        }
        hvqmRead(&p->frameHeader, sizeof(MovieFrameHeader));
        switch (p->frameHeader.type) {
        case 1:
            hvqmDecodeVideo(p, p->frameHeader.format, p->frameHeader.size);
            break;
        case 0:
            hvqmDecodeAudio(p, p->frameHeader.format, p->frameHeader.size);
            break;
        }
        if (p->videoFramesDone == p->blockHeader.videoFrameCount && p->audioFramesDone == p->blockHeader.audioFrameCount) {
            p->blockFrameNo += p->blockHeader.videoFrameCount;
            p->blocksDone += 1;
            p->videoFramesDone = 0;
            p->audioFramesDone = 0;
            if (p->blocksDone < p->header.blockCount) {
                OSSendMessage(&hvqmDecodeQueue, (OSMessage) 5, 1);
            } else {
                OSSendMessage(&hvqmDecodeQueue, (OSMessage) 4, 1);
            }
        } else {
            OSSendMessage(&hvqmDecodeQueue, (OSMessage) 6, 1);
        }
    }
}

void hvqmDecodeWake(void) {
    OSSendMessage(&hvqmDecodeWakeQueue, (OSMessage) 1, 0);
}

s32 hvqmDecodeStop(OSThread *thread) {
    s32 sp;
    if (hvqmWork == 0) {
        return 0;
    }
    OSCancelThread(thread);
    heapFree(&mainHeap, hvqmWork->frames);
    while (OSReceiveMessage(&hvqmDecodeQueue, (OSMessage *) &sp, 0) != 0) {}
    while (OSReceiveMessage(&hvqmDecodeWakeQueue, (OSMessage *) &sp, 0) != 0) {}
    return 1;
}

OSThread *hvqmDecodeStart(MoviePlayer *p, u32 n) {
    u8 msg[4];
    u32 c, total, d, size;
    u8 *cur;
    s32 i;

    p->decodeLoopNo = 0;
    hvqmRead(&p->header, sizeof(MovieHeader));
    HVQM4InitSeqObj(&p->seqObj, &p->header.seqInfo);
    switch (p->header.sampleRate) {
    case 0x7D1C:
    case 0:
    case 0xBBAA:
        break;
    default:
        return NULL;
    }
    p->blockFrameNo = 0;
    p->frameNo = 0;
    p->audioFrameNo = 0;
    p->blocksDone = 0;
    p->videoFramesDone = 0;
    p->audioFramesDone = 0;
    p->frameMax = n;
    p->width = p->seqObj.width;
    if ((p->flags & 0x50) == 0x50) {
        p->height = (p->seqObj.height * 2) & 0xFFFE;
    } else {
        p->height = p->seqObj.height;
    }
    p->x = (0x280 - p->width) / 2;
    p->y = (0x1E0 - p->height) / 2;
    p->flags |= 4;
    if (p->header.audioChannels != 0) {
        p->flags |= 8;
    }
    total = ROUND_UP_32(n * sizeof(MovieFrame)) + ROUND_UP_32(n * sizeof(MovieFrame *));
    c = ROUND_UP_32((p->width * p->height) / 2 * 3);
    total += c * n;
    if (p->header.maxVideoFrameSize > p->header.maxAudioFrameSize) {
        d = ROUND_UP_32(p->header.maxVideoFrameSize);
    } else {
        d = ROUND_UP_32(p->header.maxAudioFrameSize);
    }
    size = n * ROUND_UP_32(((p->header.usecPerFrame * p->header.sampleRate + 0x7A120) / 1000000 + 0xEF) / 240 * MOVIE_AUDIO_SIZE) + 5 * MOVIE_AUDIO_SIZE;
    p->blockMax = size / MOVIE_AUDIO_SIZE;
    total += d;
    total += size;
    total += ROUND_UP_32(p->blockMax * sizeof(MovieBlock));
    total += ROUND_UP_32(HVQM4BuffSize(&p->seqObj));
    p->frames = heapAlloc(&mainHeap, total);
    if (p->frames == NULL) {
        return NULL;
    }
    p->frameList = (MovieFrame **) ((u8 *) p->frames + ROUND_UP_32(n * sizeof(MovieFrame)));
    cur = (u8 *) p->frameList + ROUND_UP_32(n * sizeof(MovieFrame *));
    for (i = 0; i < n; i++) {
        p->frames[i].buf = cur;
        cur += c;
        p->frames[i].frameNo = 0;
        p->frames[i].state = 0;
        p->frames[i].loopNo = p->decodeLoopNo;
        p->frameList[i] = &p->frames[i];
    }
    p->readBuf = (s32 *) cur;
    p->audioBuf = (u8 *) p->readBuf + d;
    p->audioEnd = p->audioBuf + size;
    p->audioWrite = p->audioBuf;
    p->audioRead = p->audioEnd - 2 * MOVIE_AUDIO_SIZE;
    memset(p->audioBuf, 0, size);
    p->adpcm[0].buf = p->adpcm[1].buf = (s16 *) p->audioBuf;
    p->adpcm[0].end = p->adpcm[1].end = (s16 *) p->audioEnd;
    p->blocks = (MovieBlock *) p->audioEnd;
    p->blockWrite = 0;
    p->blockRead = 0;
    HVQM4SetBuffer(&p->seqObj, (SeqWork *) ((u8 *) p->blocks + ROUND_UP_32(p->blockMax * sizeof(MovieBlock))));
    while (OSReceiveMessage(&hvqmDecodeQueue, (OSMessage *) msg, 0) != 0) {
    }
    while (OSReceiveMessage(&hvqmDecodeWakeQueue, (OSMessage *) msg, 0) != 0) {
    }
    if (OSCreateThread(&hvqmDecodeOSThread, (void *(*)(void *)) hvqmDecodeThread, 0, hvqmDecodeStack + sizeof(hvqmDecodeStack), sizeof(hvqmDecodeStack), 0x18, 1) == 0) {
        return NULL;
    }
    OSResumeThread(&hvqmDecodeOSThread);
    return &hvqmDecodeOSThread;
}

void hvqmDecodeInit(void) {
    OSInitMessageQueue(&hvqmDecodeQueue, hvqmDecodeMsgs, 0x10);
    OSInitMessageQueue(&hvqmDecodeWakeQueue, hvqmDecodeWakeMsgs, 0x10);
}
