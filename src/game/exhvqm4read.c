/* 0x800EB0AC-0x800EBEF4. HVQM4 read thread and its buffers. The assert in hvqmReadThread names this file; the start comes from its own .bss block (hvqmReadOSThread). */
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

/* Read thread, its stack, its message queue and buffer, the buffer list's mutex and the open file's name. */
static char hvqmReadOSThread[0x310];
static char hvqmReadStack[0x1000];
static char hvqmReadDoneQueue[0x20];
static void *hvqmReadDoneMsgs[0x10];
static char hvqmReadMutex[0x18];
static char hvqmReadName[0x40];

void hvqmReadDone(s32 arg0) {
    extern char hvqmReadDoneQueue[];
    void OSSendMessage(char *, s32, s32);
    if (arg0 == -1) {
        OSSendMessage(hvqmReadDoneQueue, 4, 0);
    } else {
        OSSendMessage(hvqmReadDoneQueue, 1, 0);
    }
}

s32 hvqmReadCopy(void *dst, s32 off, s32 size) {
    extern char hvqmReadOSThread[];
    extern u8 *hvqmWork;
    extern u32 hvqmReadBlockCount;
    extern u8 *hvqmReadBlocks;
    void OSLockMutex(void *);
    void OSUnlockMutex(void *);
    void *memcpy(void *, const void *, u32);
    char *b = hvqmReadOSThread;
    u8 *base = hvqmWork;
    u8 *e;
    u32 i;
    OSLockMutex(b + 0x1370);
    e = hvqmReadBlocks;
    for (i = 0; i < hvqmReadBlockCount; i++, e += 0x14) {
        if (*(u16 *)(e + 0x12) == *(u16 *)(base + 0x15A) && *(u16 *)(e + 0x10) == 2
            && *(s32 *)(e + 8) <= off && off < *(s32 *)(e + 0xC)) {
            if (off + size > *(s32 *)(e + 0xC)) {
                size = *(s32 *)(e + 0xC) - off;
            }
            memcpy(dst, (u8 *)*(s32 *)e + off - *(s32 *)(e + 8), size);
            OSUnlockMutex(b + 0x1370);
            return size;
        }
    }
    OSUnlockMutex(b + 0x1370);
    return 0;
}

s32 hvqmReadRelease(s32 arg0) {
    extern char hvqmReadOSThread[];
    extern u8 *hvqmWork;
    extern u32 hvqmReadBlockCount;
    extern u8 *hvqmReadBlocks;
    extern s32 hvqmReadPos;
    void OSLockMutex(void *);
    void OSUnlockMutex(void *);
    void OSSendMessage(void *, s32, s32);
    char *b = hvqmReadOSThread;
    u8 *base = hvqmWork;
    u8 *e;
    u32 i;
    OSLockMutex(b + 0x1370);
    e = hvqmReadBlocks;
    for (i = 0; i < hvqmReadBlockCount; i++, e += 0x14) {
        if (*(u16 *)(e + 0x12) == *(u16 *)(base + 0x15A) && *(u16 *)(e + 0x10) == 2
            && *(s32 *)(e + 8) <= hvqmReadPos && hvqmReadPos < *(s32 *)(e + 0xC)
            && *(s32 *)(e + 0xC) <= hvqmReadPos + arg0) {
            *(u16 *)(e + 0x10) = 0;
            hvqmReadPos += arg0;
            OSUnlockMutex(b + 0x1370);
            OSSendMessage(b + 0x1310, 3, 1);
            return 1;
        }
    }
    OSUnlockMutex(b + 0x1370);
    return 0;
}

void hvqmReadThread(void) {
    extern char hvqmReadOSThread[];
    extern char lbl_8019E298[];
    extern char lbl_8019E2A8[];
    extern u8 *hvqmWork;
    extern s32 hvqmReadBuffer;
    extern u32 hvqmReadBlockSize;
    extern u32 hvqmReadBlockCount;
    extern s32 hvqmReadStatus;
    extern u8 *hvqmReadBlocks;
    extern s32 hvqmReadNext;
    extern s32 hvqmReadLength;
    extern u8 *hvqmReadFile;
    extern void hvqmReadDone();
    void OSPanic(char *, int, char *, ...);
    void OSSendMessage();
    s32 OSReceiveMessage(void *, void *, s32);
    void OSLockMutex(void *);
    void OSUnlockMutex(void *);
    void DVDReadAsyncPrio();
    char *b = hvqmReadOSThread;
    u8 *p = hvqmWork;
    s32 sp;
    s32 pad;
    s32 r28;
    u32 r27;
    s32 r26;
    u32 r25;
    u8 *e;
    u32 i;

    hvqmReadLength = *(s32 *)(hvqmReadFile + 0x34);
    hvqmReadNext = 0;
    *(u16 *)(p + 0x158) = 0;
    OSLockMutex(b + 0x1370);
    e = hvqmReadBlocks;
    for (i = 0; i < hvqmReadBlockCount; i++) {
        *(s32 *)e = hvqmReadBuffer + hvqmReadBlockSize * i;
        *(s32 *)(e + 4) = hvqmReadBlockSize;
        *(u16 *)(e + 0x10) = 0;
        *(u16 *)(e + 0x12) = *(u16 *)(p + 0x158);
        e += 0x14;
    }
    OSUnlockMutex(b + 0x1370);
    r28 = hvqmReadLength;
    r27 = (hvqmReadLength + 0x1F) & ~0x1F;
    OSSendMessage(b + 0x1310, 0, 1);
    r26 = 0;
    for (;;) {
        OSReceiveMessage(b + 0x1310, &sp, 1);
        switch (sp) {
        case 3:
            break;
        case 5:
            r26 = 0;
            *(u16 *)(p + 0x158) = *(u16 *)(p + 0x158) + 1;
            r28 = hvqmReadLength;
            r27 = (hvqmReadLength + 0x1F) & ~0x1F;
            OSSendMessage(b + 0x1310, 0, 1);
            break;
        case 0:
            OSLockMutex(b + 0x1370);
            e = findBuffer(0);
            if (e != 0) {
                r25 = r27 < hvqmReadBlockSize ? r27 : hvqmReadBlockSize;
                DVDReadAsyncPrio(hvqmReadFile, *(s32 *)e, r25, r26, hvqmReadDone, 2);
                *(s32 *)(e + 8) = r26;
                *(u16 *)(e + 0x10) = 1;
                *(u16 *)(e + 0x12) = *(u16 *)(p + 0x158);
            } else {
                OSSendMessage(b + 0x1310, 2, 1);
            }
            OSUnlockMutex(b + 0x1370);
            break;
        case 1:
            OSLockMutex(b + 0x1370);
            e = findBuffer(1);
            *(s32 *)(e + 0xC) = *(s32 *)(e + 8) + r25;
            r26 += r25;
            r27 -= r25;
            r28 -= r25;
            *(u16 *)(e + 0x10) = 2;
            OSUnlockMutex(b + 0x1370);
            if (r28 <= 0) {
                OSSendMessage(b + 0x1310, 5, 1);
            } else {
                OSSendMessage(b + 0x1310, 0, 1);
            }
            break;
        case 2:
            OSReceiveMessage(b + 0x1310, &sp, 1);
            if (sp == 3) sp = 0;
            OSSendMessage(b + 0x1310, sp, 1);
            break;
        case 4:
            hvqmReadStatus = 1;
            while (OSReceiveMessage(b + 0x1310, &sp, 1) != 0) {}
            break;
        default:
            OSPanic(lbl_8019E298, 0x195, lbl_8019E2A8);
            break;
        }
    }
}

s32 hvqmReadGetStatus(void) {
    s32 DVDGetCommandBlockStatus(void *);
    extern u32 hvqmReadStatus;
    extern void *hvqmReadFile;
    if (hvqmReadFile != NULL) {
        if (hvqmReadStatus != 0) {
            return -1;
        }
        return DVDGetCommandBlockStatus(hvqmReadFile);
    }
    return -1;
}

s32 hvqmRead(u8 *arg0, s32 arg1) {
    extern char hvqmReadOSThread[];
    extern u8 *hvqmWork;
    extern u32 hvqmReadBlockCount;
    extern u8 *hvqmReadBlocks;
    extern s32 hvqmReadNext;
    extern s32 hvqmReadPos;
    extern s32 hvqmReadLength;
    void OSSendMessage(void *, s32, s32);
    void OSLockMutex(void *);
    void OSUnlockMutex(void *);
    char *b = hvqmReadOSThread;
    u8 *p = hvqmWork;
    s32 left, n, off;
    u8 *e;
    u32 i;
    if (hvqmReadLength < hvqmReadNext + arg1) {
        hvqmReadNext = 0;
        OSLockMutex(b + 0x1370);
        e = hvqmReadBlocks;
        for (i = 0; i < hvqmReadBlockCount; i++) {
            u16 a = *(u16 *)(e + 0x12);
            u16 c = *(u16 *)(p + 0x15A);
            if (a != c && (u16)(a - c) > 0x8000) {
                *(u16 *)(e + 0x10) = 0;
            }
            e += 0x14;
        }
        OSUnlockMutex(b + 0x1370);
        OSSendMessage(b + 0x1310, 3, 1);
    }
    left = arg1;
    off = hvqmReadNext;
    while (1) {
        n = hvqmReadCopy(arg0, off, left);
        if (n == 0) continue;
        left -= n;
        off += n;
        arg0 += n;
        if (left <= 0) break;
    }
    off = hvqmReadNext;
    hvqmReadPos = off;
    hvqmReadNext = off + arg1;
    hvqmReadRelease(arg1);
    return arg1;
}

s32 hvqmReadStop(void) {
    extern char mainHeap[];
    extern char hvqmReadDoneQueue[];
    extern u32 hvqmWork;
    extern s32 hvqmReadBuffer;
    extern s32 hvqmReadBlocks;
    extern s32 hvqmReadFile;
    void OSCancelThread();
    void DVDClose(s32);
    void heapFree(void *, s32);
    s32 OSReceiveMessage(void *, void *, s32);
    s32 sp, pad;
    if (hvqmWork == 0) {
        return 0;
    }
    OSCancelThread();
    DVDClose(hvqmReadFile);
    heapFree(mainHeap, hvqmReadBuffer);
    hvqmReadBlocks = 0;
    hvqmReadBuffer = 0;
    hvqmReadFile = 0;
    while (OSReceiveMessage(hvqmReadDoneQueue, &sp, 0) != 0) {}
    return 1;
}

void *hvqmReadStart(void *arg0, s32 arg1, s32 arg2, s32 arg3) {
    extern void heapFree(void *, u32);
    extern void *heapAlloc(void *, s32);
    extern void strcpy(void *, s32);
    extern s32 OSReceiveMessage(void *, void *, s32);
    extern s32 OSCreateThread(void *, void *, s32, void *, s32, s32, s32);
    extern void OSResumeThread(void *);
    extern s32 DVDOpen(s32, s32);
    extern void hvqmReadThread(void);
    extern char mainHeap[];
    extern u32 hvqmReadBuffer;
    extern s32 hvqmReadBlockSize;
    extern s32 hvqmReadBlockCount;
    extern s32 hvqmReadStatus;
    extern s32 hvqmReadBlocks;
    extern s32 hvqmReadFile;
    s32 msg;
    s32 size;

    if (hvqmReadBuffer != 0) {
        return 0;
    }
    hvqmReadBlockSize = arg2;
    hvqmReadBlockCount = arg3;
    size = ROUND_UP_32(arg2 * arg3);
    size += ROUND_UP_32(arg3 * 0x14);
    size += 0x40;
    hvqmReadBuffer = (u32)heapAlloc(mainHeap, size);
    if (hvqmReadBuffer == 0) {
        return 0;
    }
    hvqmReadBlocks = hvqmReadBuffer + ROUND_UP_32(arg2 * arg3);
    hvqmReadFile = hvqmReadBlocks + ROUND_UP_32(arg3 * 0x14);
    strcpy(hvqmReadName, arg1);
    if (DVDOpen(arg1, hvqmReadFile) == 0) {
        heapFree(mainHeap, hvqmReadBuffer);
        hvqmReadFile = 0;
        hvqmReadBlocks = 0;
        hvqmReadBuffer = 0;
        return 0;
    }
    while (OSReceiveMessage(hvqmReadDoneQueue, &msg, 0) != 0) {
    }
    *(s16 *)((char *)arg0 + 0x158) = 0;
    hvqmReadStatus = 0;
    if (OSCreateThread(hvqmReadOSThread, hvqmReadThread, arg1, hvqmReadStack + sizeof(hvqmReadStack), sizeof(hvqmReadStack), 8, 1) == 0) {
        heapFree(mainHeap, hvqmReadBuffer);
        hvqmReadFile = 0;
        hvqmReadBlocks = 0;
        hvqmReadBuffer = 0;
        return 0;
    }
    OSResumeThread(hvqmReadOSThread);
    return hvqmReadOSThread;
}

void hvqmReadInit(void) {
    void OSInitMessageQueue(void *, void *, s32);
    void OSInitMutex(void *);
    extern char hvqmReadOSThread[];
    extern s32 hvqmReadBuffer;
    extern s32 hvqmReadBlocks;
    extern s32 hvqmReadFile;
    hvqmReadBuffer = 0;
    hvqmReadBlocks = 0;
    hvqmReadFile = 0;
    OSInitMessageQueue(hvqmReadOSThread + 0x1310, hvqmReadOSThread + 0x1330, 0x10);
    OSInitMutex(hvqmReadOSThread + 0x1370);
}

void hvqmDrawXFB(char *arg0, u8 *arg1, u8 *arg2) {
    u32 *dst;
    u8 *y0;
    u8 *y1;
    u8 *u;
    u8 *v;
    s32 w;
    s32 h;
    s32 hw;
    s32 x, y;
    u32 c;

    w = *(u16 *)(arg0 + 0x150);
    h = *(u16 *)(arg0 + 0x152);
    hw = w / 2;
    y0 = arg1;
    y1 = y0 + w;
    u = y0 + w * h;
    v = u + hw * (h / 2);
    dst = (u32 *)(arg2 + *(u16 *)(arg0 + 0x156) * 0x500 + *(u16 *)(arg0 + 0x154) * 2);

    for (y = 0; y < h; y += 2) {
        for (x = 0; x < w; x += 8) {
            c = (u[0] << 16) | v[0];
            dst[0] = (y0[0] << 24) | (y0[1] << 8) | c;
            dst[0x140] = (y1[0] << 24) | (y1[1] << 8) | c;
            c = (u[1] << 16) | v[1];
            dst[1] = (y0[2] << 24) | (y0[3] << 8) | c;
            dst[0x141] = (y1[2] << 24) | (y1[3] << 8) | c;
            c = (u[2] << 16) | v[2];
            dst[2] = (y0[4] << 24) | (y0[5] << 8) | c;
            dst[0x142] = (y1[4] << 24) | (y1[5] << 8) | c;
            c = (u[3] << 16) | v[3];
            dst[3] = (y0[6] << 24) | (y0[7] << 8) | c;
            dst[0x143] = (y1[6] << 24) | (y1[7] << 8) | c;
            u += 4;
            v += 4;
            y0 += 8;
            y1 += 8;
            dst += 4;
        }
        y0 = y1;
        y1 += w;
        dst += 0x280 - hw;
    }
    DCStoreRange(arg2, 0x96000);
}

void hvqmDrawTexture(char *arg0, u8 *arg1, u8 *arg2) {
    s32 w = *(u16 *)(arg0 + 0x150);
    s32 h = *(u16 *)(arg0 + 0x152);
    s32 q;
    u32 *o;
    s32 x, y;
    s32 wh;
    u32 *y0, *y1, *y2, *y3;
    u32 *u0, *u1, *u2, *u3, *v0, *v1, *v2, *v3;

    q = w / 4;
    y0 = (u32 *)arg1;
    y1 = y0 + q;
    y2 = y1 + q;
    y3 = y2 + q;
    y = h;
    o = (u32 *)arg2;
    for (; y > 0; y -= 4) {
        for (x = w; x > 0; x -= 8) {
            o[0] = y0[0];
            o[1] = y0[1];
            o[2] = y1[0];
            o[3] = y1[1];
            o[4] = y2[0];
            o[5] = y2[1];
            o[6] = y3[0];
            o[7] = y3[1];
            y0 += 2;
            y1 += 2;
            y2 += 2;
            y3 += 2;
            o += 8;
        }
        y0 = y3;
        y1 = y0 + q;
        y2 = y1 + q;
        y3 = y2 + q;
    }
    wh = w * h;
    q = w / 8;
    u0 = (u32 *)(arg1 + wh);
    u1 = u0 + q;
    u2 = u1 + q;
    u3 = u2 + q;
    v0 = u0 + (w / 2) * (h / 2) / 4;
    v1 = v0 + q;
    v2 = v1 + q;
    v3 = v2 + q;
    o = (u32 *)(arg2 + wh);
    for (y = h / 2; y > 0; y -= 4) {
        for (x = w / 2; x > 0; x -= 4) {
            o[0] = (u0[0] & 0xFF000000) | ((v0[0] & 0xFF000000) >> 8) | ((u0[0] & 0xFF0000) >> 8) | ((v0[0] & 0xFF0000) >> 16);
            o[1] = ((u0[0] & 0xFF00) << 16) | ((v0[0] & 0xFF00) << 8) | ((u0[0] & 0xFF) << 8) | (v0[0] & 0xFF);
            u0++;
            v0++;
            o[2] = (u1[0] & 0xFF000000) | ((v1[0] & 0xFF000000) >> 8) | ((u1[0] & 0xFF0000) >> 8) | ((v1[0] & 0xFF0000) >> 16);
            o[3] = ((u1[0] & 0xFF00) << 16) | ((v1[0] & 0xFF00) << 8) | ((u1[0] & 0xFF) << 8) | (v1[0] & 0xFF);
            u1++;
            v1++;
            o[4] = (u2[0] & 0xFF000000) | ((v2[0] & 0xFF000000) >> 8) | ((u2[0] & 0xFF0000) >> 8) | ((v2[0] & 0xFF0000) >> 16);
            o[5] = ((u2[0] & 0xFF00) << 16) | ((v2[0] & 0xFF00) << 8) | ((u2[0] & 0xFF) << 8) | (v2[0] & 0xFF);
            u2++;
            v2++;
            o[6] = (u3[0] & 0xFF000000) | ((v3[0] & 0xFF000000) >> 8) | ((u3[0] & 0xFF0000) >> 8) | ((v3[0] & 0xFF0000) >> 16);
            o[7] = ((u3[0] & 0xFF00) << 16) | ((v3[0] & 0xFF00) << 8) | ((u3[0] & 0xFF) << 8) | (v3[0] & 0xFF);
            u3++;
            v3++;
            o += 8;
        }
        u0 = u3;
        u1 = u0 + q;
        u2 = u1 + q;
        u3 = u2 + q;
        v0 = v3;
        v1 = v0 + q;
        v2 = v1 + q;
        v3 = v2 + q;
    }
    DCStoreRange(arg2, wh + (w / 2) * (h / 2) * 2);
}
