/* 0x800E9068-0x800EB0AC. HVQM4 player: decode thread, sound and output. The file name is a GUESS. */
#include "common.h"
#include "auto/text_80006680.h"
#include "auto/text_80007778.h"
#include "auto/text_801710F0.h"
#include "auto/text_80178410.h"
#include "game/exhvqm4read.h"
#include "game/hvqm_player.h"
#include "dolphin/dtk.h"
#include "dolphin/dvd.h"
#include "dolphin/os.h"
#include "dolphin/vi.h"
#include "string.h"

#define ROUND_UP_32(x) (((x) + 0x1F) & ~0x1F)

/* Read thread, its stack and its two message queues with their buffers. */
static u8 hvqmDecodeOSThread[0x310];
static u8 hvqmDecodeStack[0x2000];
static char hvqmDecodeQueue[0x20];
static void *hvqmDecodeMsgs[0x10];
static char hvqmDecodeWakeQueue[0x20];
static void *hvqmDecodeWakeMsgs[0x10];

static MovieAudioNode *hvqmAudioNodes;
static MovieAudioNode *hvqmAudioFreeQueue;
static MovieAudioNode *hvqmAudioFilledQueue;
static MovieAudioNode *hvqmAudioPlayingQueue;
static MovieAudioNode *hvqmAudioReadyQueue;
static MovieAudioNode *hvqmAudioHalfQueue;
static u16 hvqmVolumeLeft;
static u16 hvqmVolumeRight;
static s32 hvqmStartDelay;
MoviePlayer *hvqmWork;

static inline MovieAudioNode *q_pop(MovieAudioNode **head) {
    MovieAudioNode *n;
    int en = OSDisableInterrupts();
    n = *head;
    if (n != NULL) {
        *head = n->next;
        n->next = NULL;
    }
    OSRestoreInterrupts(en);
    return n;
}

static inline void q_push(MovieAudioNode **head, MovieAudioNode *n) {
    MovieAudioNode *p;
    int en = OSDisableInterrupts();
    p = *head;
    if (p != NULL) {
        while (p->next != NULL) p = p->next;
        n->next = NULL;
        p->next = n;
    } else {
        n->next = NULL;
        *head = n;
    }
    OSRestoreInterrupts(en);
}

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
        OSReceiveMessage((OSMessageQueue *) hvqmDecodeWakeQueue, (OSMessage *) &msg, 1);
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
        HVQM4DecodePpic(&movie->seqObj, (FrameHead *) data, (s32)s->buf, (s32)list[0]->buf);
        s->frameNo = base + movie->blockFrameNo;
        s->loopNo = movie->decodeLoopNo;
        s->state = 1;
        break;
    case 0x30:
        s = list[idx];
        s->state = 0;
        HVQM4DecodeBpic(&movie->seqObj, (FrameHead *) data, (s32)s->buf, (s32)list[0]->buf, (s32)list[1]->buf);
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

    hvqmRead((u8 *)movie->readBuf, size);
    samples = *movie->readBuf;
    data = movie->readBuf + 1;
    while (hvqmAudioHasRoom(movie, samples) == 0) {
        OSReceiveMessage((OSMessageQueue *) hvqmDecodeWakeQueue, (OSMessage *) &msg, 1);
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
    u8 *b = hvqmDecodeOSThread;
    MoviePlayer *p = hvqmWork;
    s32 sp;
    OSSendMessage((OSMessageQueue *) (b + 0x2310), (OSMessage) 5, 1);
    for (;;) {
        OSReceiveMessage((OSMessageQueue *) (b + 0x2310), (OSMessage *) &sp, 1);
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
                OSSendMessage((OSMessageQueue *) (b + 0x2310), (OSMessage) 5, 1);
            } else {
                OSSendMessage((OSMessageQueue *) (b + 0x2310), (OSMessage) 4, 1);
            }
        } else {
            OSSendMessage((OSMessageQueue *) (b + 0x2310), (OSMessage) 6, 1);
        }
    }
}

void hvqmDecodeWake(void) {
    OSSendMessage((OSMessageQueue *) hvqmDecodeWakeQueue, (OSMessage) 1, 0);
}

s32 hvqmDecodeStop(OSThread *thread) {
    s32 sp;
    if (hvqmWork == 0) {
        return 0;
    }
    OSCancelThread(thread);
    heapFree(&mainHeap, hvqmWork->frames);
    while (OSReceiveMessage((OSMessageQueue *) hvqmDecodeQueue, (OSMessage *) &sp, 0) != 0) {}
    while (OSReceiveMessage((OSMessageQueue *) hvqmDecodeWakeQueue, (OSMessage *) &sp, 0) != 0) {}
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
    c = ROUND_UP_32((s32)(p->width * p->height) / 2 * 3);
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
    p->frames = (MovieFrame *) heapAlloc(&mainHeap, total);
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
    while (OSReceiveMessage((OSMessageQueue *) hvqmDecodeQueue, (OSMessage *) msg, 0) != 0) {
    }
    while (OSReceiveMessage((OSMessageQueue *) hvqmDecodeWakeQueue, (OSMessage *) msg, 0) != 0) {
    }
    if (OSCreateThread((OSThread *) hvqmDecodeOSThread, (void *(*)(void *)) hvqmDecodeThread, 0, hvqmDecodeStack + 0x2000, 0x2000, 0x18, 1) == 0) {
        return NULL;
    }
    OSResumeThread((OSThread *) hvqmDecodeOSThread);
    return (OSThread *) hvqmDecodeOSThread;
}

void hvqmDecodeInit(void) {
    OSInitMessageQueue((OSMessageQueue *) hvqmDecodeQueue, hvqmDecodeMsgs, 0x10);
    OSInitMessageQueue((OSMessageQueue *) hvqmDecodeWakeQueue, hvqmDecodeWakeMsgs, 0x10);
}

s32 hvqmAudioCheck(MoviePlayer *movie, u32 size) {
    s32 blockCount;
    u16 state;

    if (movie->flags & 8) {
        state = movie->state;
        if (!(state & 0x3C)) {
            if (movie->blocks[movie->blockRead].frameNo == 0) {
                movie->state = state | 0x38;
                return 2;
            }
        } else if (state & 0x20) {
            return 2;
        }
    }
    if (hvqmAudioFreeQueue != 0) {
        if ((movie->audioRead < movie->audioWrite && movie->audioWrite - movie->audioRead > size) || (movie->audioRead > movie->audioWrite && (movie->audioEnd + (movie->audioWrite - movie->audioBuf)) - movie->audioRead > size)) {
            blockCount = movie->blockWrite - movie->blockRead;
            if (blockCount < 0) {
                blockCount += movie->blockMax;
            }
            if (blockCount > 2) {
                return 1;
            }
        }
        return 2;
    }
    return 0;
}

s32 hvqmCheckFrame(MoviePlayer* obj, u32 frameNo) {
    u32 count = obj->frameMax;
    u32 i;
    if (!(obj->flags & 8) && !(obj->state & 0x1E) && frameNo >= obj->header.frameCount) {
        obj->state |= 0x1A;
    }
    if (obj->state & 2) {
        obj->startTime += obj->time - obj->lastTime;
        return 0;
    }
    if (obj->state & 1) {
        for (i = 0; i < count; i++) {
            if (obj->frames[i].state == 0) {
                hvqmStartDelay = 0;
                return 0;
            }
        }
        obj->state &= ~1;
        obj->startTime = obj->time;
        hvqmStartDelay++;
    }
    if (hvqmStartDelay < 3) {
        hvqmStartDelay++;
        return 1;
    }
    if (frameNo >= obj->header.frameCount) {
        frameNo = 0;
    }
    if ((obj->state & 8) && frameNo != 0 && frameNo <= 4) {
        obj->state &= ~8;
    }
    for (i = 0; i < count; i++) {
        u32 t = obj->frames[i].state;
        if ((t == 1 || t == 2) && frameNo == obj->frames[i].frameNo) {
            return 2;
        }
    }
    return 3;
}

void hvqmAudioGetTime(MoviePlayer *movie, MovieAudioNode *node) {
    MovieBlock *e = &movie->blocks[movie->blockRead];
    u8 *pos;
    u8 *cur;
    u8 *end;

    node->frameNo = e->frameNo;
    cur = movie->audioRead;
    end = cur + MOVIE_AUDIO_SIZE;
    if ((pos = e->end) == movie->audioBuf) {
        pos = movie->audioEnd;
    }
    if (end > pos && end - pos < MOVIE_AUDIO_SIZE) {
        node->bytesLeft = (end - pos) * 2 / 3;
    } else {
        node->bytesLeft = -1;
    }
    if (cur < pos && pos <= end) {
        if (++movie->blockRead >= movie->blockMax) {
            movie->blockRead = 0;
        }
    }
}

void hvqmAudioFill(MoviePlayer *movie, u32 size) {
    MovieAudioNode *node;
    s16 *src;
    s16 *dst;
    u32 n;
    u32 i;
    s32 v;
    node = q_pop(&hvqmAudioFreeQueue);
    n = movie->audioEnd - movie->audioRead;
    if (n > size) n = size;
    src = (s16 *)movie->audioRead;
    dst = node->samples;
    for (i = 0; (s32)i < (s32)n; i += 4) {
        v = (*src++ * hvqmVolumeRight) >> 8;
        if (v > 0x7FFF) v = 0x7FFF; else if (v < -0x8000) v = -0x8000;
        *dst++ = v;
        v = (*src++ * hvqmVolumeLeft) >> 8;
        if (v > 0x7FFF) v = 0x7FFF; else if (v < -0x8000) v = -0x8000;
        *dst++ = v;
    }
    src = (s16 *)movie->audioBuf;
    for (; i < size; i += 4) {
        v = (*src++ * hvqmVolumeRight) >> 8;
        if (v > 0x7FFF) v = 0x7FFF; else if (v < -0x8000) v = -0x8000;
        *dst++ = v;
        v = (*src++ * hvqmVolumeLeft) >> 8;
        if (v > 0x7FFF) v = 0x7FFF; else if (v < -0x8000) v = -0x8000;
        *dst++ = v;
    }
    hvqmAudioGetTime(movie, node);
    q_push(&hvqmAudioFilledQueue, node);
    movie->audioRead += size;
    if (movie->audioRead >= movie->audioEnd) {
        movie->audioRead = movie->audioBuf + (movie->audioRead - movie->audioEnd);
    }
}

s32 hvqmShowFrame(MoviePlayer *o, u8 *frameBuffer, u32 frameNo) {
    u32 n;
    s32 i;
    MovieFrame *e;
    o->frameNo = frameNo;
    n = o->frameMax;
    if (!(o->flags & 8)) {
        if (o->frameNo >= o->header.frameCount) {
            o->loopCount++;
            o->startTime = o->time;
            o->frameNo = 0;
        }
    } else if (o->frameNo <= 10 && (o->state & 0x40)) {
        o->loopCount++;
        o->startTime = o->time;
        o->frameNo = 0;
        o->state &= ~0x40;
    } else if (o->frameNo >= o->header.frameCount - 2) {
        o->state |= 0x40;
    }
    for (i = 0; i < n; i++) {
        e = &o->frames[i];
        if (o->frameNo == e->frameNo) {
            switch (e->state) {
            case 0:
                break;
            case 1:
                o->output(o, o->frames[i].buf, frameBuffer);
                o->frames[i].state = 2;
                return 1;
            case 2:
                return 2;
            }
        }
    }
    return 0;
}

void hvqmAudioCopyLeft(s16 *out, u32 size) {
    s32 intr;
    s16 *dst;
    s32 i;
    u32 j;
    MovieAudioNode *node;
    s16 *src;
    intr = OSDisableInterrupts();
    if (hvqmWork != 0) {
        if (hvqmAudioHalfQueue != NULL) {
            dst = out;
            for (i = 0; i < 4; i++) {
                if ((node = q_pop(&hvqmAudioHalfQueue)) != NULL) {
                    src = node->samples;
                    for (j = 0; j < size; j += 4) {
                        *dst++ = src[1];
                        src += 2;
                    }
                    q_push(&hvqmAudioReadyQueue, node);
                }
            }
        } else {
            dst = out;
            for (i = 0; i < 4; i++) {
                if ((node = q_pop(&hvqmAudioFilledQueue)) != NULL) {
                    src = node->samples;
                    for (j = 0; j < size; j += 4) {
                        *dst++ = src[1];
                        src += 2;
                    }
                    q_push(&hvqmAudioHalfQueue, node);
                }
            }
        }
    }
    OSRestoreInterrupts(intr);
}

void hvqmAudioCopyRight(s16 *out, u32 size) {
    s32 intr;
    s16 *dst;
    s32 i;
    u32 j;
    MovieAudioNode *node;
    s16 *src;
    intr = OSDisableInterrupts();
    if (hvqmWork != 0) {
        if (hvqmAudioHalfQueue != NULL) {
            dst = out;
            for (i = 0; i < 4; i++) {
                if ((node = q_pop(&hvqmAudioHalfQueue)) != NULL) {
                    src = node->samples;
                    for (j = 0; j < size; j += 4) {
                        *dst++ = *src;
                        src += 2;
                    }
                    q_push(&hvqmAudioReadyQueue, node);
                }
            }
        } else {
            dst = out;
            for (i = 0; i < 4; i++) {
                if ((node = q_pop(&hvqmAudioFilledQueue)) != NULL) {
                    src = node->samples;
                    for (j = 0; j < size; j += 4) {
                        *dst++ = *src;
                        src += 2;
                    }
                    q_push(&hvqmAudioHalfQueue, node);
                }
            }
        }
    }
    OSRestoreInterrupts(intr);
}

void hvqmAudioStartBlocks(void) {
    MovieAudioNode *n;
    if (hvqmWork != 0) {
        while ((n = q_pop(&hvqmAudioReadyQueue)) != NULL) {
            q_push(&hvqmAudioPlayingQueue, n);
        }
    }
}

void hvqmAudioFreeBlock(void) {
    MovieAudioNode *n;
    if (hvqmWork != 0) {
        n = q_pop(&hvqmAudioPlayingQueue);
        if (n != NULL) {
            q_push(&hvqmAudioFreeQueue, n);
        }
    }
}

void hvqmRetrace(void) {
    MoviePlayer *r = hvqmWork;
    if (r != NULL) {
        if (hvqmAudioPlayingQueue != NULL) {
            r->audioFrameNo = hvqmAudioPlayingQueue->frameNo;
            if (hvqmAudioPlayingQueue->bytesLeft >= AIGetDMABytesLeft()) {
                r->audioFrameNo = r->audioFrameNo + 1;
            }
        }
        r->lastTime = r->time;
        r->time = OSGetTime();
    }
}

s32 hvqmUpdate(u8 *frameBuffer) {
    extern void hvqmDecodeWake(void); /* keeps it from being inlined */
    MoviePlayer *p;
    s32 r;
    u32 v;
    s32 ret;
    ret = 0;
    p = hvqmWork;
    if (p != NULL) {
        if (!(p->flags & 8)) {
            v = ((p->time - p->startTime) * 8 / (*(u32 *)0x800000F8 / 4 / 125000) + p->header.usecPerFrame / 2) / p->header.usecPerFrame;
        } else {
            v = p->audioFrameNo;
        }
        if (p->state & 1) {
            v = 0;
        }
        switch (p->flags & 0x70) {
        case 0x50:
            if (!((v ^ VIGetNextField()) & 1)) {
                v += 1;
                if (v >= p->header.frameCount) v = p->header.frameCount;
            }
            break;
        case 0x70:
            if ((v ^ VIGetNextField()) & 1) {
                v += 1;
                if (v >= p->header.frameCount) v = p->header.frameCount;
            }
            break;
        }
        r = hvqmCheckFrame(p, v);
        if (r != 0) {
            if (p->flags & 8) {
                while (hvqmAudioCheck(p, MOVIE_AUDIO_SIZE) == 1) {
                    hvqmAudioFill(p, MOVIE_AUDIO_SIZE);
                }
            }
            switch (r) {
            case 1:
                break;
            case 2:
                switch (p->flags & 0x70) {
                case 0x10:
                    if (VIGetNextField() == 1) ret = hvqmShowFrame(p, frameBuffer, v);
                    else ret = 2;
                    break;
                case 0x30:
                    if (VIGetNextField() == 0) ret = hvqmShowFrame(p, frameBuffer, v);
                    else ret = 2;
                    break;
                default:
                    ret = hvqmShowFrame(p, frameBuffer, v);
                    break;
                }
                break;
            default:
                p->startTime += p->time - p->lastTime;
                break;
            }
        }
        hvqmDecodeWake();
    }
    return ret;
}

s32 hvqmGetState(void) {
    u16 t;
    if (hvqmWork == NULL) {
        return 5;
    }
    t = hvqmWork->state;
    if (t & 0x10) {
        return 2;
    }
    if (t & 0x22) {
        return 1;
    }
    return 0;
}

void hvqmResume(void) {
    MoviePlayer *p = hvqmWork;
    if (p != NULL) {
        p->state &= ~0x32;
    }
}

void hvqmPause(void) {
    if (hvqmWork != NULL) {
        hvqmWork->state |= 0x22;
    }
}

void fn_800EAD6C(void) {
    MoviePlayer *p = hvqmWork;
    if (p != NULL) {
        p->state &= ~4;
    }
}

s32 hvqmGetWidth(void) {
    MoviePlayer *p = hvqmWork;
    if (p == NULL) {
        return -1;
    }
    return p->width;
}

s32 hvqmGetHeight(void) {
    if (hvqmWork == NULL) {
        return -1;
    }
    return hvqmWork->height;
}

void hvqmSetVolume(f32 left, f32 right) {

    if (left < 0.0f) {
        left = 0.0f;
    } else if (left > 2.0f) {
        left = 2.0f;
    }
    if (right < 0.0f) {
        right = 0.0f;
    } else if (right > 2.0f) {
        right = 2.0f;
    }
    hvqmVolumeLeft = (s16)(256.0f * left + 0.5f);
    hvqmVolumeRight = (s16)(256.0f * right + 0.5f);
}

s32 hvqmClose(void) {
    extern s32 hvqmDecodeStop(OSThread *thread); /* keeps it from being inlined */
    if (hvqmWork != NULL && hvqmDecodeStop(hvqmWork->decodeThread) != 0 && hvqmReadStop(hvqmWork->readThread) != 0) {
        heapFree(&mainHeap, hvqmWork);
        hvqmWork = NULL;
        return 1;
    }
    return 0;
}

MoviePlayer *hvqmOpen(char *name, s32 readBlockSize, s32 readBlockCount, u32 frameMax, MovieOutputFunc output, s32 flags) {
    MoviePlayer *p;
    MovieAudioNode *node;
    int i;

    HVQM4InitDecoder();
    if (hvqmWork != NULL) {
        return NULL;
    }
    hvqmWork = (MoviePlayer *) heapAlloc(&mainHeap, sizeof(MoviePlayer));
    p = hvqmWork;
    if (hvqmWork == NULL) {
        hvqmWork = NULL;
        return NULL;
    }
    hvqmAudioNodes = p->audioNodes;
    i = 0;
    hvqmAudioFreeQueue = NULL;
    node = hvqmAudioNodes;
    hvqmAudioFilledQueue = 0;
    hvqmAudioPlayingQueue = 0;
    hvqmAudioReadyQueue = 0;
    hvqmAudioHalfQueue = 0;
    do {
        q_push(&hvqmAudioFreeQueue, node);
        i++;
        node++;
    } while (i < 8);
    p->output = output;
    p->flags = flags;
    p->state = 0x2B;
    p->readThread = hvqmReadStart(p, name, readBlockSize, readBlockCount);
    if (p->readThread == 0) {
        heapFree(&mainHeap, p);
        hvqmWork = NULL;
        return NULL;
    }
    p->decodeThread = hvqmDecodeStart(p, frameMax);
    if (p->decodeThread == 0) {
        hvqmReadStop(p->readThread);
        heapFree(&mainHeap, p);
        hvqmWork = NULL;
        return NULL;
    }
    p->loopCount = 0;
    hvqmSetVolume(1.0f, 1.0f);
    return p;
}

void hvqmInit(void) {
    void hvqmDecodeInit(); /* keeps it from being inlined */
    hvqmWork = 0;
    hvqmAudioNodes = 0;
    hvqmReadInit();
    hvqmDecodeInit();
}

