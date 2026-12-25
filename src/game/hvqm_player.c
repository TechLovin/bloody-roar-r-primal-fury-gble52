/* 0x800E9068-0x800EB0AC. HVQM4 player: decode thread, sound and output. The file name is a GUESS. */
#include "common.h"

extern void DCStoreRange(void *, s32);
extern void *memcpy(void *, const void *, unsigned long);
extern void *memcpy(void *, const void *, u32);

static inline void cp8003F018(u32 n, void *src, void *dst) {
    memcpy(dst, src, n);
}

#define ROUND_UP_32(x) (((x) + 0x1F) & ~0x1F)

/* First read buffer in the given state. */
static inline u8 *findBuffer(u16 state) {
    extern u32 hvqmReadBlockCount;
    extern u8 *hvqmReadBlocks;
    u8 *e = hvqmReadBlocks;
    u32 i;
    for (i = 0; i < hvqmReadBlockCount; i++, e += 0x14) {
        if (*(u16 *)(e + 0x10) == state) return e;
    }
    return 0;
}

/* Read thread, its stack and its two message queues with their buffers. */
static u8 hvqmDecodeOSThread[0x310];
static u8 hvqmDecodeStack[0x2000];
static char hvqmDecodeQueue[0x20];
static void *hvqmDecodeMsgs[0x10];
static char hvqmDecodeWakeQueue[0x20];
static void *hvqmDecodeWakeMsgs[0x10];
s32 hvqmRead(u8 *arg0, s32 arg1);
void HVQM4DecodeIpic(void *, s32 *, s32);
void HVQM4DecodePpic(void *, s32 *, s32, s32);
void HVQM4DecodeBpic(void *, s32 *, s32, s32, s32);
typedef struct Slot800E9174 { s32 *buf; s32 frameNo; s32 state; u16 loopNo; } Slot800E9174;
typedef struct { u32 a; u32 pos; s32 state; u32 pad; } Ent800EA;
typedef struct {
    u8 pad0[0x1C]; u32 frameCount;
    u8 pad1[0xF0-0x20]; Ent800EA *frames; u8 pad2[0xFC-0xF4]; void (*output)(void *, u32, s32);
    u8 pad3[0x118-0x100]; u32 frameNo;
    u8 pad4[0x12C-0x11C]; u32 frameMax;
    u8 pad5[0x138-0x130]; s64 startTime; s64 time;
    u8 pad6[0x15C-0x148]; u16 loopCount;
    u8 pad7[0x162-0x15E]; u16 flags; u16 state;
} Obj800EA;
typedef struct {
    u8 pad0[0x1C];
    u32 frameCount;
    u8 pad20[4];
    u32 usecPerFrame;
    u8 pad28[0x138 - 0x28];
    s64 startTime;
    s64 time;
    s64 lastTime;
    u8 pad150[0x162 - 0x150];
    u16 flags;
    u16 state;
} Unk800EAA88;
typedef struct FnObj800E9E00 {
    u8 pad0[0x1C]; u32 frameCount;
    u8 pad20[0xF0 - 0x20]; Ent800EA *frames;
    u8 padF4[0x12C - 0xF4]; u32 frameMax;
    u8 pad130[0x138 - 0x130]; s64 startTime; s64 time; s64 lastTime;
    u8 pad150[0x162 - 0x150]; u16 flags; u16 state;
} FnObj800E9E00;
extern s32 hvqmStartDelay;
typedef struct Unk911F8 { struct Unk911F8 *prev; struct Unk911F8 *next; s32 a; u32 flags; s32 (*cb)(void); } Unk911F8;
extern f32 lbl_80201578;
extern f32 lbl_8020157C;
s64 OSGetTime();
int OSDisableInterrupts();
int OSRestoreInterrupts();

static inline void *q_pop(void **head) {
    void **n;
    int en = OSDisableInterrupts();
    n = *head;
    if (n != NULL) {
        *head = *n;
        *n = NULL;
    }
    OSRestoreInterrupts(en);
    return n;
}

static inline void q_push(void **head, void **n) {
    void **p;
    int en = OSDisableInterrupts();
    p = *head;
    if (p != NULL) {
        while (*p != NULL) p = *p;
        *n = NULL;
        *p = n;
    } else {
        *n = NULL;
        *head = n;
    }
    OSRestoreInterrupts(en);
}

typedef struct RingEnt {
    u8 pad0[4];
    u32 unk4;
    u8 pad8[4];
    u32 frameNo;
} RingEnt;
typedef struct RingBuf {
    u8 pad0[0xF8];
    RingEnt *ents;
    u8 padFC[8];
    u32 audioBuf;
    u32 audioWrite;
    u32 audioRead;
    u32 audioEnd;
    u8 pad114[0x1C];
    u32 blockMax;
    u8 pad134[0x2A];
    u16 blockWrite;
    u16 blockRead;
    u16 flags;
    u16 state;
} RingBuf;
typedef struct RingOut {
    u8 pad0[4];
    u32 frameNo;
    s32 bytesLeft;
} RingOut;
extern void strcpy(void *, u32 *);
extern char mainHeap[];
extern int heapAlloc();
void *memset(void *, int, unsigned long);
void heapFree();
int heapAlloc();
extern void DVDClose(void *, s32);
extern void heapFree(void *, s32);
void *memcpy(void *, const void *, unsigned long);
void *memcpy(void *, const void *, unsigned long);
extern void *memset(void *, int, u32);

#define memcpy(d, s, n) cp8003F018(n, s, d)

#undef memcpy

extern void strcpy(void *, u32 *);
extern s32 DTKQueueTrack(s32 arg0, Unk911F8 *arg1, u32 arg2, s32 (*arg3)(void));
extern void OSPanic(char *, int, char *, ...);
extern void *memset(void *, int, unsigned long);
s32 hvqmGetState(void);

#pragma push
#pragma inline_depth(1000)
#pragma opt_strength_reduction on
#pragma auto_inline on
s32 hvqmGetFreeFrame(u8 *a, u8 *b, u32 n) {
    extern int OSDisableInterrupts(void);
    extern void OSRestoreInterrupts(int);
    Slot800E9174 **list = (Slot800E9174 **)b;
    s32 ret;
    u32 i;
    u32 cnt;
    int lvl;
    lvl = OSDisableInterrupts();
    cnt = *(u32 *)(a + 0x12C);
    ret = -1;
    for (i = 2; i < cnt; i++) {
        if (*(u16 *)(a + 0x15C) == list[i]->loopNo) {
            if (n > (u32)list[i]->frameNo) {
                list[i]->loopNo = *(u16 *)(a + 0x15A);
                list[i]->state = 0;
            }
        } else if (list[i]->loopNo - *(u16 *)(a + 0x15C) != 1) {
            list[i]->loopNo = *(u16 *)(a + 0x15A);
            list[i]->state = 0;
        }
    }
    for (i = 2; i < cnt; i++) {
        if ((u32)list[i]->state == 0) {
            ret = i;
            break;
        }
    }
    OSRestoreInterrupts(lvl);
    return ret;
}
#pragma pop

typedef struct R9328Ent { u8 *a; u8 *b; u32 c; u32 d; } R9328Ent;
typedef struct R9328 {
    u8 pad0[0x18];
    u32 m18;
    u8 pad1C[0x3C - 0x1C];
    u8 m3C;
    u8 pad3D[0x6C - 0x3D];
    u32 m6C;
    u8 pad70[0xAC - 0x70];
    struct { u8 *p; u8 pad[0x14]; } ent[1];
    u8 padB4[0xF8 - 0xC4];
    R9328Ent *blocks;
    u8 padFC[4];
    s32 *readBuf;
    u8 *audioBuf;
    u8 *audioWrite;
    u8 *audioRead;
    u8 *audioEnd;
    u32 m114;
    u8 pad118[8];
    u32 m120;
    u8 pad124[4];
    u32 m128;
    u8 pad12C[4];
    u32 blockMax;
    u8 pad134[0x15E - 0x134];
    u16 blockWrite;
    u16 blockRead;
} R9328;

/* Read position: polled while the audio side advances it. */
#define READ_POS(p) (*(u8 *volatile *)&(p)->audioRead)

/* Size of 16-bit stereo samples in bytes. */
static inline s32 samplesToBytes(s32 samples) {
    return samples * 4;
}

/* Is there room for `samples` samples plus one 0x3C0-byte block of silence? */
static inline s32 hvqmAudioHasRoom(R9328 *arg0, s32 samples) {
    u8 *a = arg0->audioWrite;
    if ((a < READ_POS(arg0) && (u32)(READ_POS(arg0) - a) > samplesToBytes(samples) + 0x3C0) ||
        (a > READ_POS(arg0) && (u32)((arg0->audioEnd + (READ_POS(arg0) - arg0->audioBuf)) - a) > samplesToBytes(samples) + 0x3C0)) {
        return 1;
    }
    return 0;
}

void hvqmDecodeVideo(u8 *arg0, u16 arg1, s32 arg2) {
    s32 sp14;
    Slot800E9174 **list;
    Slot800E9174 *s;
    s32 *p;
    s32 *data;
    s32 base;
    s32 idx;

    hvqmRead(*(u8 **)(arg0 + 0x100), arg2);
    p = *(s32 **)(arg0 + 0x100);
    list = *(Slot800E9174 ***)(arg0 + 0xF4);
    base = *p;
    data = p + 1;
    while ((idx = hvqmGetFreeFrame(arg0, (u8 *)list, *(u32 *)(arg0 + 0x118))) < 0) {
        OSReceiveMessage(hvqmDecodeWakeQueue, &sp14, 1);
    }
    switch (arg1) {
    case 0x10:
        s = list[idx];
        list[idx] = list[0];
        list[0] = list[1];
        list[1] = s;
        s->state = 0;
        HVQM4DecodeIpic(arg0 + 0xA0, data, (s32)s->buf);
        s->frameNo = base + *(s32 *)(arg0 + 0x114);
        s->loopNo = *(u16 *)(arg0 + 0x15A);
        s->state = 1;
        break;
    case 0x20:
        s = list[idx];
        list[idx] = list[0];
        list[0] = list[1];
        list[1] = s;
        s->state = 0;
        HVQM4DecodePpic(arg0 + 0xA0, data, (s32)s->buf, (s32)list[0]->buf);
        s->frameNo = base + *(s32 *)(arg0 + 0x114);
        s->loopNo = *(u16 *)(arg0 + 0x15A);
        s->state = 1;
        break;
    case 0x30:
        s = list[idx];
        s->state = 0;
        HVQM4DecodeBpic(arg0 + 0xA0, data, (s32)s->buf, (s32)list[0]->buf, (s32)list[1]->buf);
        s->frameNo = base + *(s32 *)(arg0 + 0x114);
        s->loopNo = *(u16 *)(arg0 + 0x15A);
        s->state = 1;
        break;
    }
    *(s32 *)(arg0 + 0x124) += 1;
}

void hvqmDecodeAudio(R9328 *arg0, u16 arg1, s32 arg2) {
    s32 msg;
    s32 *data;
    s32 samples;
    u8 *cur;
    R9328Ent *e;
    s32 rem;
    s32 i;

    hvqmRead((u8 *)arg0->readBuf, arg2);
    samples = *arg0->readBuf;
    data = arg0->readBuf + 1;
    while (hvqmAudioHasRoom(arg0, samples) == 0) {
        OSReceiveMessage(hvqmDecodeWakeQueue, &msg, 1);
    }
    hvqm4DecodeAudio(data, arg0->audioWrite, arg0->m3C, arg1, samples, (u8 *)arg0 + 0xC0);
    cur = arg0->ent[arg0->m3C].p;
    if (arg0->m128 + 1 == arg0->m6C && arg0->m120 + 1 >= arg0->m18) {
        rem = 0x3C0 - (cur - arg0->audioBuf) % 0x3C0;
        if (rem != 0x3C0) {
            for (i = rem; i > 0; i--) {
                *cur++ = 0;
            }
        }
        cur = cur >= arg0->audioEnd ? arg0->audioBuf : cur;
    }
    e = &arg0->blocks[arg0->blockWrite];
    e->a = arg0->audioWrite - 0x3C0;
    if (e->a < arg0->audioBuf) {
        e->a += arg0->audioEnd - arg0->audioBuf;
    }
    e->b = cur - 0x3C0;
    if (e->b < arg0->audioBuf) {
        e->b += arg0->audioEnd - arg0->audioBuf;
    }
    e->c = samples * 4;
    e->d = arg0->m128 + arg0->m114;
    if (++arg0->blockWrite >= arg0->blockMax) {
        arg0->blockWrite = 0;
    }
    arg0->audioWrite = cur;
    arg0->m128++;
}

void hvqmDecodeThread(void) {
    extern u8 *hvqmWork;
    extern u8 hvqmDecodeOSThread[];
    void OSSendMessage();
    void OSReceiveMessage();
    void hvqmRead();
    void hvqmDecodeVideo();
    void hvqmDecodeAudio();
    u8 *b = hvqmDecodeOSThread;
    u8 *p = hvqmWork;
    s32 sp;
    OSSendMessage(b + 0x2310, 5, 1);
    for (;;) {
        OSReceiveMessage(b + 0x2310, &sp, 1);
        switch (sp) {
        case 4: {
            u16 t = *(u16 *)(p + 0x15A);
            *(u16 *)(p + 0x15A) = t + 1;
            hvqmRead(p, 0x44, t);
            *(s32 *)(p + 0x114) = 0;
            *(u32 *)(p + 0x120) = 0;
            *(u32 *)(p + 0x124) = 0;
            *(u32 *)(p + 0x128) = 0;
        }
        case 5:
            hvqmRead(p + 0x60, 0x14);
        case 6:
            break;
        default:
            continue;
        }
        hvqmRead(p + 0x80, 8);
        switch (*(u16 *)(p + 0x80)) {
        case 1:
            hvqmDecodeVideo(p, *(u16 *)(p + 0x82), *(s32 *)(p + 0x84));
            break;
        case 0:
            hvqmDecodeAudio(p, *(u16 *)(p + 0x82), *(s32 *)(p + 0x84));
            break;
        }
        if (*(u32 *)(p + 0x124) == *(u32 *)(p + 0x68) && *(u32 *)(p + 0x128) == *(u32 *)(p + 0x6C)) {
            *(s32 *)(p + 0x114) += *(u32 *)(p + 0x68);
            *(u32 *)(p + 0x120) += 1;
            *(u32 *)(p + 0x124) = 0;
            *(u32 *)(p + 0x128) = 0;
            if (*(u32 *)(p + 0x120) < *(u32 *)(p + 0x18)) {
                OSSendMessage(b + 0x2310, 5, 1);
            } else {
                OSSendMessage(b + 0x2310, 4, 1);
            }
        } else {
            OSSendMessage(b + 0x2310, 6, 1);
        }
    }
}

void hvqmDecodeWake(void) {
    extern char hvqmDecodeWakeQueue[];
    void OSSendMessage(char *, s32, s32);
    OSSendMessage(hvqmDecodeWakeQueue, 1, 0);
}

s32 hvqmDecodeStop() {
    extern char mainHeap[];
    extern char hvqmDecodeQueue[];
    extern char hvqmDecodeWakeQueue[];
    extern u8 *hvqmWork;
    void OSCancelThread();
    void heapFree(void *, s32);
    s32 OSReceiveMessage(void *, void *, s32);
    s32 sp, pad;
    if (hvqmWork == 0) {
        return 0;
    }
    OSCancelThread();
    heapFree(mainHeap, *(s32 *)(hvqmWork + 0xF0));
    while (OSReceiveMessage(hvqmDecodeQueue, &sp, 0) != 0) {}
    while (OSReceiveMessage(hvqmDecodeWakeQueue, &sp, 0) != 0) {}
    return 1;
}

u8 *hvqmDecodeStart(u8 *p, u32 n) {
    extern char mainHeap[];
    extern void hvqmDecodeThread();
    extern void *heapAlloc(void *, s32);
    extern void hvqmRead(void *, s32);
    extern s32 OSReceiveMessage(void *, void *, s32);
    extern s32 OSCreateThread(void *, void *, s32, void *, s32, s32, s32);
    extern void OSResumeThread(void *);
    extern void HVQM4InitSeqObj(void *, void *);
    extern s32 HVQM4BuffSize(void *);
    extern void HVQM4SetBuffer(void *, s32, s32);
    extern void *memset(void *, int, u32);
    u8 sp10[4];
    u32 c, total, d, size;
    s32 cur;
    u32 i;

    *(u16 *)(p + 0x15A) = 0;
    hvqmRead(p, 0x44);
    HVQM4InitSeqObj(p + 0xA0, p + 0x34);
    switch (*(s32 *)(p + 0x40)) {
    case 0x7D1C:
    case 0:
    case 0xBBAA:
        break;
    default:
        return NULL;
    }
    *(s32 *)(p + 0x114) = 0;
    *(s32 *)(p + 0x118) = 0;
    *(s32 *)(p + 0x11C) = 0;
    *(s32 *)(p + 0x120) = 0;
    *(s32 *)(p + 0x124) = 0;
    *(s32 *)(p + 0x128) = 0;
    *(u32 *)(p + 0x12C) = n;
    *(u16 *)(p + 0x150) = *(u16 *)(p + 0xA4);
    if ((*(u16 *)(p + 0x162) & 0x50) == 0x50) {
        *(u16 *)(p + 0x152) = (*(u16 *)(p + 0xA6) * 2) & 0xFFFE;
    } else {
        *(u16 *)(p + 0x152) = *(u16 *)(p + 0xA6);
    }
    *(u16 *)(p + 0x154) = (0x280 - *(u16 *)(p + 0x150)) / 2;
    *(u16 *)(p + 0x156) = (0x1E0 - *(u16 *)(p + 0x152)) / 2;
    *(u16 *)(p + 0x162) |= 4;
    if (*(u8 *)(p + 0x3C) != 0) {
        *(u16 *)(p + 0x162) |= 8;
    }
    total = ROUND_UP_32(n * 0x10) + ROUND_UP_32(n * 4);
    c = ROUND_UP_32((s32)(*(u16 *)(p + 0x150) * *(u16 *)(p + 0x152)) / 2 * 3);
    total += c * n;
    if (*(u32 *)(p + 0x28) > *(u32 *)(p + 0x30)) {
        d = ROUND_UP_32(*(u32 *)(p + 0x28));
    } else {
        d = ROUND_UP_32(*(u32 *)(p + 0x30));
    }
    size = n * ROUND_UP_32(((*(u32 *)(p + 0x24) * *(u32 *)(p + 0x40) + 0x7A120) / 1000000 + 0xEF) / 240 * 0x3C0) + 0x12C0;
    *(u32 *)(p + 0x130) = size / 960;
    total += d;
    total += size;
    total += ROUND_UP_32(*(u32 *)(p + 0x130) * 0x10);
    total += ROUND_UP_32(HVQM4BuffSize(p + 0xA0));
    *(void **)(p + 0xF0) = heapAlloc(mainHeap, total);
    if (*(u32 *)(p + 0xF0) == 0) {
        return NULL;
    }
    *(u32 *)(p + 0xF4) = *(u32 *)(p + 0xF0) + ROUND_UP_32(n * 0x10);
    cur = *(u32 *)(p + 0xF4) + ROUND_UP_32(n * 4);
    for (i = 0; i < n; i++) {
        *(s32 *)(*(u8 **)(p + 0xF0) + i * 16) = cur;
        cur += c;
        *(s32 *)(*(u8 **)(p + 0xF0) + i * 16 + 4) = 0;
        *(s32 *)(*(u8 **)(p + 0xF0) + i * 16 + 8) = 0;
        *(u16 *)(*(u8 **)(p + 0xF0) + i * 16 + 0xC) = *(u16 *)(p + 0x15A);
        *(u8 **)(*(u8 **)(p + 0xF4) + i * 4) = *(u8 **)(p + 0xF0) + i * 16;
    }
    *(s32 *)(p + 0x100) = cur;
    *(u32 *)(p + 0x104) = *(u32 *)(p + 0x100) + d;
    *(u32 *)(p + 0x110) = *(u32 *)(p + 0x104) + size;
    *(u32 *)(p + 0x108) = *(u32 *)(p + 0x104);
    *(u32 *)(p + 0x10C) = *(u32 *)(p + 0x110) - 0x780;
    memset(*(void **)(p + 0x104), 0, size);
    *(u32 *)(p + 0xD0) = *(u32 *)(p + 0xE8) = *(u32 *)(p + 0x104);
    *(u32 *)(p + 0xD4) = *(u32 *)(p + 0xEC) = *(u32 *)(p + 0x110);
    *(u32 *)(p + 0xF8) = *(u32 *)(p + 0x110);
    *(u16 *)(p + 0x15E) = 0;
    *(u16 *)(p + 0x160) = 0;
    HVQM4SetBuffer(p + 0xA0, *(u32 *)(p + 0xF8) + ROUND_UP_32(*(u32 *)(p + 0x130) * 0x10), *(u32 *)(p + 0xF8));
    while (OSReceiveMessage(hvqmDecodeQueue, sp10, 0) != 0) {
    }
    while (OSReceiveMessage(hvqmDecodeWakeQueue, sp10, 0) != 0) {
    }
    if (OSCreateThread(hvqmDecodeOSThread, hvqmDecodeThread, 0, hvqmDecodeStack + 0x2000, 0x2000, 0x18, 1) == 0) {
        return NULL;
    }
    OSResumeThread(hvqmDecodeOSThread);
    return hvqmDecodeOSThread;
}

void hvqmDecodeInit(void) {
    void OSInitMessageQueue(void *, void *, int);
    OSInitMessageQueue(hvqmDecodeQueue, hvqmDecodeMsgs, 0x10);
    OSInitMessageQueue(hvqmDecodeWakeQueue, hvqmDecodeWakeMsgs, 0x10);
}

s32 hvqmAudioCheck(RingBuf *arg0, u32 arg1) {
    extern u32 hvqmAudioFreeQueue;
    s32 var_r4;
    u16 temp_r6;

    if (arg0->flags & 8) {
        temp_r6 = arg0->state;
        if (!(temp_r6 & 0x3C)) {
            if (arg0->ents[arg0->blockRead].frameNo == 0) {
                arg0->state = temp_r6 | 0x38;
                return 2;
            }
        } else if (temp_r6 & 0x20) {
            return 2;
        }
    }
    if (hvqmAudioFreeQueue != 0) {
        if ((arg0->audioRead < arg0->audioWrite && arg0->audioWrite - arg0->audioRead > arg1) || (arg0->audioRead > arg0->audioWrite && (arg0->audioEnd + (arg0->audioWrite - arg0->audioBuf)) - arg0->audioRead > arg1)) {
            var_r4 = arg0->blockWrite - arg0->blockRead;
            if (var_r4 < 0) {
                var_r4 += arg0->blockMax;
            }
            if (var_r4 > 2) {
                return 1;
            }
        }
        return 2;
    }
    return 0;
}

s32 hvqmCheckFrame(FnObj800E9E00* obj, u32 arg1) {
    u32 count = obj->frameMax;
    u32 i;
    if (!(obj->flags & 8) && !(obj->state & 0x1E) && arg1 >= obj->frameCount) {
        obj->state |= 0x1A;
    }
    if (obj->state & 2) {
        obj->startTime += obj->time - obj->lastTime;
        return 0;
    }
    if (obj->state & 1) {
        for (i = 0; i < count; i++) {
            if ((u32)obj->frames[i].state == 0) {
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
    if (arg1 >= obj->frameCount) {
        arg1 = 0;
    }
    if ((obj->state & 8) && arg1 != 0 && arg1 <= 4) {
        obj->state &= ~8;
    }
    for (i = 0; i < count; i++) {
        u32 t = obj->frames[i].state;
        if ((t == 1 || t == 2) && arg1 == obj->frames[i].pos) {
            return 2;
        }
    }
    return 3;
}

void hvqmAudioGetTime(R9328 *arg0, RingOut *arg1) {
    R9328Ent *e = &arg0->blocks[arg0->blockRead];
    u8 *pos;
    u8 *cur;
    u8 *end;

    arg1->frameNo = e->d;
    cur = arg0->audioRead;
    end = cur + 0x3C0;
    if ((pos = e->b) == arg0->audioBuf) {
        pos = arg0->audioEnd;
    }
    if (end > pos && end - pos < 0x3C0) {
        arg1->bytesLeft = (end - pos) * 2 / 3;
    } else {
        arg1->bytesLeft = -1;
    }
    if (cur < pos && pos <= end) {
        if (++arg0->blockRead >= arg0->blockMax) {
            arg0->blockRead = 0;
        }
    }
}

void hvqmAudioFill(RingBuf *arg0, u32 arg1) {
    extern void **hvqmAudioFreeQueue;
    extern void **hvqmAudioFilledQueue;
    extern u16 hvqmVolumeLeft;
    extern u16 hvqmVolumeRight;
    void **node;
    s16 *src;
    s16 *dst;
    u32 n;
    u32 i;
    s32 v;
    node = q_pop(&hvqmAudioFreeQueue);
    n = arg0->audioEnd - arg0->audioRead;
    if (n > arg1) n = arg1;
    src = (s16 *)arg0->audioRead;
    dst = (s16 *)(node + 3);
    for (i = 0; (s32)i < (s32)n; i += 4) {
        v = (*src++ * hvqmVolumeRight) >> 8;
        if (v > 0x7FFF) v = 0x7FFF; else if (v < -0x8000) v = -0x8000;
        *dst++ = v;
        v = (*src++ * hvqmVolumeLeft) >> 8;
        if (v > 0x7FFF) v = 0x7FFF; else if (v < -0x8000) v = -0x8000;
        *dst++ = v;
    }
    src = (s16 *)arg0->audioBuf;
    for (; i < arg1; i += 4) {
        v = (*src++ * hvqmVolumeRight) >> 8;
        if (v > 0x7FFF) v = 0x7FFF; else if (v < -0x8000) v = -0x8000;
        *dst++ = v;
        v = (*src++ * hvqmVolumeLeft) >> 8;
        if (v > 0x7FFF) v = 0x7FFF; else if (v < -0x8000) v = -0x8000;
        *dst++ = v;
    }
    hvqmAudioGetTime((R9328 *)arg0, (RingOut *)node);
    q_push(&hvqmAudioFilledQueue, node);
    arg0->audioRead += arg1;
    if (arg0->audioRead >= arg0->audioEnd) {
        arg0->audioRead = arg0->audioBuf + (arg0->audioRead - arg0->audioEnd);
    }
}

s32 hvqmShowFrame(Obj800EA *o, s32 arg1, u32 arg2) {
    u32 n;
    s32 i;
    Ent800EA *e;
    o->frameNo = arg2;
    n = o->frameMax;
    if (!(o->flags & 8)) {
        if (o->frameNo >= o->frameCount) {
            o->loopCount++;
            o->startTime = o->time;
            o->frameNo = 0;
        }
    } else if (o->frameNo <= 10 && (o->state & 0x40)) {
        o->loopCount++;
        o->startTime = o->time;
        o->frameNo = 0;
        o->state &= ~0x40;
    } else if (o->frameNo >= o->frameCount - 2) {
        o->state |= 0x40;
    }
    for (i = 0; i < n; i++) {
        e = &o->frames[i];
        if (o->frameNo == e->pos) {
            switch (e->state) {
            case 0:
                break;
            case 1:
                o->output(o, o->frames[i].a, arg1);
                o->frames[i].state = 2;
                return 1;
            case 2:
                return 2;
            }
        }
    }
    return 0;
}

void hvqmAudioCopyLeft(s16 *arg0, u32 arg1) {
    extern void **hvqmAudioFilledQueue;
    extern void **hvqmAudioReadyQueue;
    extern void **hvqmAudioHalfQueue;
    extern u32 hvqmWork;
    s32 intr;
    s16 *dst;
    s32 i;
    u32 j;
    void **node;
    s16 *src;
    intr = OSDisableInterrupts();
    if (hvqmWork != 0) {
        if (hvqmAudioHalfQueue != NULL) {
            dst = arg0;
            for (i = 0; i < 4; i++) {
                if ((node = q_pop(&hvqmAudioHalfQueue)) != NULL) {
                    src = (s16 *)(node + 3);
                    for (j = 0; j < arg1; j += 4) {
                        *dst++ = src[1];
                        src += 2;
                    }
                    q_push(&hvqmAudioReadyQueue, node);
                }
            }
        } else {
            dst = arg0;
            for (i = 0; i < 4; i++) {
                if ((node = q_pop(&hvqmAudioFilledQueue)) != NULL) {
                    src = (s16 *)(node + 3);
                    for (j = 0; j < arg1; j += 4) {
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

void hvqmAudioCopyRight(s16 *arg0, u32 arg1) {
    extern void **hvqmAudioFilledQueue;
    extern void **hvqmAudioReadyQueue;
    extern void **hvqmAudioHalfQueue;
    extern u32 hvqmWork;
    s32 intr;
    s16 *dst;
    s32 i;
    u32 j;
    void **node;
    s16 *src;
    intr = OSDisableInterrupts();
    if (hvqmWork != 0) {
        if (hvqmAudioHalfQueue != NULL) {
            dst = arg0;
            for (i = 0; i < 4; i++) {
                if ((node = q_pop(&hvqmAudioHalfQueue)) != NULL) {
                    src = (s16 *)(node + 3);
                    for (j = 0; j < arg1; j += 4) {
                        *dst++ = *src;
                        src += 2;
                    }
                    q_push(&hvqmAudioReadyQueue, node);
                }
            }
        } else {
            dst = arg0;
            for (i = 0; i < 4; i++) {
                if ((node = q_pop(&hvqmAudioFilledQueue)) != NULL) {
                    src = (s16 *)(node + 3);
                    for (j = 0; j < arg1; j += 4) {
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
    extern void *hvqmAudioPlayingQueue;
    extern void *hvqmAudioReadyQueue;
    extern u32 hvqmWork;
    void **n;
    if (hvqmWork != 0) {
        while ((n = q_pop(&hvqmAudioReadyQueue)) != NULL) {
            q_push(&hvqmAudioPlayingQueue, n);
        }
    }
}

void hvqmAudioFreeBlock(void) {
    extern void *hvqmAudioFreeQueue;
    extern void *hvqmAudioPlayingQueue;
    extern u32 hvqmWork;
    void **n;
    if (hvqmWork != 0) {
        n = q_pop(&hvqmAudioPlayingQueue);
        if (n != NULL) {
            q_push(&hvqmAudioFreeQueue, n);
        }
    }
}

void hvqmRetrace(void) {
    extern u8 *hvqmWork;
    extern u8 *hvqmAudioPlayingQueue;
    u8 *r = hvqmWork;
    if (r != NULL) {
        if (hvqmAudioPlayingQueue != NULL) {
            *(s32 *)(r + 0x11C) = *(s32 *)(hvqmAudioPlayingQueue + 4);
            if (*(s32 *)(hvqmAudioPlayingQueue + 8) >= AIGetDMABytesLeft()) {
                *(s32 *)(r + 0x11C) = *(s32 *)(r + 0x11C) + 1;
            }
        }
        *(u64 *)(r + 0x148) = *(u64 *)(r + 0x140);
        *(s64 *)(r + 0x140) = OSGetTime();
    }
}

s32 hvqmUpdate(s32 arg0) {
    extern u8 *hvqmWork;
    extern u32 VIGetNextField();
    extern void hvqmDecodeWake(void);
    Unk800EAA88 *p;
    s32 r;
    u32 v;
    s32 ret;
    ret = 0;
    p = (Unk800EAA88 *)hvqmWork;
    if (p != NULL) {
        if (!(p->flags & 8)) {
            v = ((p->time - p->startTime) * 8 / (*(u32 *)0x800000F8 / 4 / 125000) + p->usecPerFrame / 2) / p->usecPerFrame;
        } else {
            v = *(u32 *)((u8 *)p + 0x11C);
        }
        if (p->state & 1) {
            v = 0;
        }
        switch (p->flags & 0x70) {
        case 0x50:
            if (!((v ^ VIGetNextField()) & 1)) {
                v += 1;
                if (v >= p->frameCount) v = p->frameCount;
            }
            break;
        case 0x70:
            if ((v ^ VIGetNextField()) & 1) {
                v += 1;
                if (v >= p->frameCount) v = p->frameCount;
            }
            break;
        }
        r = hvqmCheckFrame((FnObj800E9E00 *)p, v);
        if (r != 0) {
            if (p->flags & 8) {
                while (hvqmAudioCheck((RingBuf *)p, 0x3C0) == 1) {
                    hvqmAudioFill((RingBuf *)p, 0x3C0);
                }
            }
            switch (r) {
            case 1:
                break;
            case 2:
                switch (p->flags & 0x70) {
                case 0x10:
                    if (VIGetNextField() == 1) ret = hvqmShowFrame((Obj800EA *)p, arg0, v);
                    else ret = 2;
                    break;
                case 0x30:
                    if (VIGetNextField() == 0) ret = hvqmShowFrame((Obj800EA *)p, arg0, v);
                    else ret = 2;
                    break;
                default:
                    ret = hvqmShowFrame((Obj800EA *)p, arg0, v);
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
    extern u8 *hvqmWork;
    u16 t;
    if (hvqmWork == NULL) {
        return 5;
    }
    t = *(u16 *)(hvqmWork + 0x164);
    if (t & 0x10) {
        return 2;
    }
    if (t & 0x22) {
        return 1;
    }
    return 0;
}

void hvqmResume(void) {
    extern u8 *hvqmWork;
    u8 *p = hvqmWork;
    if (p != NULL) {
        *(u16 *)(p + 0x164) &= ~0x32;
    }
}

void hvqmPause(void) {
    extern u8 *hvqmWork;
    if (hvqmWork != NULL) {
        *(u16 *)(hvqmWork + 0x164) |= 0x22;
    }
}

void fn_800EAD6C(void) {
    extern u8 *hvqmWork;
    u8 *p = hvqmWork;
    if (p != NULL) {
        *(u16 *)(p + 0x164) &= ~4;
    }
}

s32 hvqmGetWidth(void) {
    extern u8 *hvqmWork;
    u8 *p = hvqmWork;
    if (p == NULL) {
        return -1;
    }
    return *(u16 *)(p + 0x150);
}

s32 hvqmGetHeight(void) {
    extern u8 *hvqmWork;
    if (hvqmWork == NULL) {
        return -1;
    }
    return *(u16 *)(hvqmWork + 0x152);
}

#pragma push
#pragma opt_common_subs off
void hvqmSetVolume(f32 farg0, f32 farg1) {
    extern s16 hvqmVolumeLeft;
    extern s16 hvqmVolumeRight;

    if (farg0 < 0.0f) {
        farg0 = 0.0f;
    } else if (farg0 > 2.0f) {
        farg0 = 2.0f;
    }
    if (farg1 < 0.0f) {
        farg1 = 0.0f;
    } else if (farg1 > 2.0f) {
        farg1 = 2.0f;
    }
    hvqmVolumeLeft = (s16)(256.0f * farg0 + 0.5f);
    hvqmVolumeRight = (s16)(256.0f * farg1 + 0.5f);
}
#pragma pop

s32 hvqmClose(void) {
    extern u8 *hvqmWork;
    extern char mainHeap[];
    s32 hvqmReadStop(s32);
    void heapFree(void *, void *);
    extern s32 hvqmDecodeStop(s32);
    if (hvqmWork != NULL && hvqmDecodeStop(*(s32 *)(hvqmWork + 0x168)) != 0 && hvqmReadStop(*(s32 *)(hvqmWork + 0x16C)) != 0) {
        heapFree(mainHeap, hvqmWork);
        hvqmWork = NULL;
        return 1;
    }
    return 0;
}

void *hvqmOpen(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    extern void heapFree(void *, void *);
    extern void *heapAlloc(void *, s32);
    extern u32 hvqmDecodeStart(void *, s32);
    extern void hvqmReadStop(u32);
    extern u32 hvqmReadStart(void *, s32, s32, s32);
    extern void HVQM4InitDecoder();
    extern char mainHeap[];
    extern void **hvqmAudioNodes;
    extern void **hvqmAudioFreeQueue;
    extern s32 hvqmAudioFilledQueue;
    extern s32 hvqmAudioPlayingQueue;
    extern s32 hvqmAudioReadyQueue;
    extern s32 hvqmAudioHalfQueue;
    extern u8 *hvqmWork;
    u8 *p;
    void **node;
    int i;

    HVQM4InitDecoder();
    if (hvqmWork != NULL) {
        return NULL;
    }
    hvqmWork = heapAlloc(mainHeap, 0x1FE0);
    p = hvqmWork;
    if (hvqmWork == NULL) {
        hvqmWork = NULL;
        return NULL;
    }
    hvqmAudioNodes = (void **)(p + 0x180);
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
        node = (void **)((u8 *)node + 0x3CC);
    } while (i < 8);
    *(s32 *)(p + 0xFC) = arg4;
    *(u16 *)(p + 0x162) = arg5;
    *(u16 *)(p + 0x164) = 0x2B;
    *(u32 *)(p + 0x16C) = hvqmReadStart(p, arg0, arg1, arg2);
    if (*(u32 *)(p + 0x16C) == 0) {
        heapFree(mainHeap, p);
        hvqmWork = NULL;
        return NULL;
    }
    *(u32 *)(p + 0x168) = hvqmDecodeStart(p, arg3);
    if (*(u32 *)(p + 0x168) == 0) {
        hvqmReadStop(*(u32 *)(p + 0x16C));
        heapFree(mainHeap, p);
        hvqmWork = NULL;
        return NULL;
    }
    *(s16 *)(p + 0x15C) = 0;
    hvqmSetVolume(1.0f, 1.0f);
    return p;
}

void hvqmInit(void) {
    M2C_UNK hvqmDecodeInit();
    M2C_UNK hvqmReadInit();
    extern s32 hvqmAudioNodes;
    extern s32 hvqmWork;
    hvqmWork = 0;
    hvqmAudioNodes = 0;
    hvqmReadInit();
    hvqmDecodeInit();
}

extern void DCStoreRange(void *, s32);

