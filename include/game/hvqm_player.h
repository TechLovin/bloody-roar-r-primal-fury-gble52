#ifndef GAME_HVQM_PLAYER_H
#define GAME_HVQM_PLAYER_H

#include "common.h"
#include "auto/text_801710F0.h"
#include "auto/text_80178410.h"
#include "dolphin/os.h"

struct MoviePlayer;

/* Copies a decoded picture (Y, U and V planes) into a frame buffer or texture. */
typedef void (*MovieOutputFunc)(struct MoviePlayer *player, u8 *src, u8 *dst);

/* A decoded picture. */
typedef struct MovieFrame {
    /* 0x0 */ u8 *buf;
    /* 0x4 */ u32 frameNo;
    /* 0x8 */ u32 state; /* 0 free, 1 decoded, 2 shown */
    /* 0xC */ u16 loopNo;
} MovieFrame;

/* Decoded sound of one frame of the file. */
typedef struct MovieBlock {
    /* 0x0 */ u8 *start;
    /* 0x4 */ u8 *end;
    /* 0x8 */ u32 size;
    /* 0xC */ u32 frameNo;
} MovieBlock;

#define MOVIE_AUDIO_SIZE 0x3C0

/* A piece of sound on its way to the output; it moves from queue to queue. */
typedef struct MovieAudioNode {
    /* 0x0 */ struct MovieAudioNode *next;
    /* 0x4 */ u32 frameNo;
    /* 0x8 */ s32 bytesLeft; /* until the next picture's sound, -1 if it is not in this piece */
    /* 0xC */ s16 samples[MOVIE_AUDIO_SIZE / 2];
} MovieAudioNode;

/* Start of the movie file. */
typedef struct MovieHeader {
    /* 0x00 */ char magic[0x10];
    /* 0x10 */ u32 headerSize;
    /* 0x14 */ u32 bodySize;
    /* 0x18 */ u32 blockCount;
    /* 0x1C */ u32 frameCount;
    /* 0x20 */ u32 audioFrameCount;
    /* 0x24 */ u32 usecPerFrame;
    /* 0x28 */ u32 maxVideoFrameSize;
    /* 0x2C */ u32 unk2C;
    /* 0x30 */ u32 maxAudioFrameSize;
    /* 0x34 */ SeqInfo seqInfo;
    /* 0x3C */ u8 audioChannels; /* 0: the movie has no sound */
    /* 0x3D */ u8 unk3D[3];
    /* 0x40 */ s32 sampleRate;
} MovieHeader;

/* The file is a list of blocks, each a list of frames of video and sound. */
typedef struct MovieBlockHeader {
    /* 0x00 */ u8 unk0[8];
    /* 0x08 */ u32 videoFrameCount;
    /* 0x0C */ u32 audioFrameCount;
    /* 0x10 */ u8 unk10[4];
} MovieBlockHeader;

typedef struct MovieFrameHeader {
    /* 0x0 */ u16 type; /* 0 sound, 1 video */
    /* 0x2 */ u16 format;
    /* 0x4 */ s32 size;
} MovieFrameHeader;

typedef struct MoviePlayer {
    /* 0x000 */ MovieHeader header;
    /* 0x044 */ u8 pad44[0x60 - 0x44];
    /* 0x060 */ MovieBlockHeader blockHeader;
    /* 0x074 */ u8 pad74[0x80 - 0x74];
    /* 0x080 */ MovieFrameHeader frameHeader;
    /* 0x088 */ u8 pad88[0xA0 - 0x88];
    /* 0x0A0 */ SeqObj seqObj;
    /* 0x0AC */ u8 padAC[0xC0 - 0xAC];
    /* 0x0C0 */ AdpcmState adpcm[2];
    /* 0x0F0 */ MovieFrame *frames;
    /* 0x0F4 */ MovieFrame **frameList; /* the first two are the pictures others refer to */
    /* 0x0F8 */ MovieBlock *blocks;
    /* 0x0FC */ MovieOutputFunc output;
    /* 0x100 */ s32 *readBuf;
    /* 0x104 */ u8 *audioBuf;
    /* 0x108 */ u8 *audioWrite;
    /* 0x10C */ u8 *audioRead;
    /* 0x110 */ u8 *audioEnd;
    /* 0x114 */ u32 blockFrameNo; /* number of the block's first picture */
    /* 0x118 */ u32 frameNo;
    /* 0x11C */ u32 audioFrameNo; /* picture that belongs to the sound playing now */
    /* 0x120 */ u32 blocksDone;
    /* 0x124 */ u32 videoFramesDone; /* in the block */
    /* 0x128 */ u32 audioFramesDone;
    /* 0x12C */ u32 frameMax;
    /* 0x130 */ u32 blockMax;
    /* 0x138 */ s64 startTime;
    /* 0x140 */ s64 time;
    /* 0x148 */ s64 lastTime;
    /* 0x150 */ u16 width;
    /* 0x152 */ u16 height;
    /* 0x154 */ u16 x;
    /* 0x156 */ u16 y;
    /* 0x158 */ u16 readLoopNo;
    /* 0x15A */ u16 decodeLoopNo;
    /* 0x15C */ u16 loopCount;
    /* 0x15E */ u16 blockWrite;
    /* 0x160 */ u16 blockRead;
    /* 0x162 */ u16 flags;
    /* 0x164 */ u16 state;
    /* 0x168 */ OSThread *decodeThread;
    /* 0x16C */ OSThread *readThread;
    /* 0x170 */ u8 pad170[0x180 - 0x170];
    /* 0x180 */ MovieAudioNode audioNodes[8];
} MoviePlayer; /* 0x1FE0 */

extern MoviePlayer *hvqmWork;

void hvqmDecodeVideo(MoviePlayer *movie, u16 format, s32 size);
void hvqmDecodeThread(void);
OSThread *hvqmDecodeStart(MoviePlayer *p, u32 frameMax);
void hvqmAudioCopyLeft(s16 *out, u32 size);
void hvqmAudioCopyRight(s16 *out, u32 size);
void hvqmAudioStartBlocks(void);
void hvqmAudioFreeBlock(void);
void hvqmRetrace(void);
s32 hvqmUpdate(u8 *frameBuffer);
s32 hvqmGetState(void);
void hvqmResume(void);
void hvqmPause(void);
void fn_800EAD6C(void);
s32 hvqmGetWidth(void);
s32 hvqmGetHeight(void);
void hvqmSetVolume(f32 left, f32 right);
s32 hvqmClose(void);
MoviePlayer *hvqmOpen(char *name, s32 readBlockSize, s32 readBlockCount, u32 frameMax, MovieOutputFunc output, s32 flags);
void hvqmInit(void);

#endif
