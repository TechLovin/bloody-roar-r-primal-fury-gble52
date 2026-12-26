#ifndef AUTO_TEXT_801710F0_H
#define AUTO_TEXT_801710F0_H

#include "common.h"

/* Picture format in the movie file's header. */
typedef struct SeqInfo {
    /* 0x0 */ u16 width;
    /* 0x2 */ u16 height;
    /* 0x4 */ u8 hSamp;
    /* 0x5 */ u8 vSamp;
    /* 0x6 */ u8 pad6[2];
} SeqInfo;

/* a bit stream and the tree its symbols are decoded with */
typedef struct BitReader {
    /* 0x00 */ u32 *ptr;
    /* 0x04 */ u32 size; /* 0: the stream is empty */
    /* 0x08 */ u32 cache;
    /* 0x0C */ s32 bits; /* number of the next bit in cache, -1: read a new word */
    /* 0x10 */ struct HuffTree *tree;
} BitReader;

/* a stream that is read by whole bytes */
typedef struct ByteStream {
    /* 0x0 */ u8 *ptr;
    /* 0x4 */ u32 size;
    /* 0x8 */ u8 pad8[4];
    /* 0xC */ s32 bits; /* set like a BitReader's, not used */
} ByteStream;

typedef struct HuffTree {
    /* 0x000 */ s32 count;
    /* 0x004 */ s32 root;
    /* 0x008 */ s32 child[2][512];
} HuffTree; /* size: 0x1008 */

/* a block of 4x4 pixels: its average and how it is coded */
typedef struct BlockData {
    /* 0x0 */ u8 value;
    /* 0x1 */ u8 type;
} BlockData;

/* one of the three planes of a picture (Y, U, V) */
typedef struct PlaneDesc {
    /* 0x00 */ BlockData *border; /* the blocks with a border of one block around them */
    /* 0x04 */ BlockData *blocks; /* the first one inside the border */
    /* 0x08 */ u16 cols;
    /* 0x0A */ u16 rows;
    /* 0x0C */ u16 stride; /* cols and rows with the border */
    /* 0x0E */ u16 lines;
    /* 0x10 */ u16 blockIdx[4]; /* the blocks that cover 8x8 pixels of the picture */
    /* 0x18 */ s32 offsets[4]; /* and where their pixels are */
    /* 0x28 */ u16 width;
    /* 0x2A */ u16 height;
    /* 0x2C */ s32 size;
    /* 0x30 */ u8 shiftX; /* 1: half the picture's width */
    /* 0x31 */ u8 shiftY;
    /* 0x32 */ u8 blocksX; /* blocks that cover 8x8 pixels */
    /* 0x33 */ u8 blocksY;
    /* 0x34 */ u8 blockCount;
} PlaneDesc; /* size: 0x38 */

/* the decoder's work, SeqObj.work */
typedef struct SeqWork {
    /* 0x0000 */ PlaneDesc planes[3];
    /* 0x00A8 */ HuffTree dcTree;
    /* 0x10B0 */ HuffTree runTree; /* for the zeros of the values and of the types */
    /* 0x20B8 */ HuffTree scaleTree;
    /* 0x30C0 */ HuffTree typeTree;
    /* 0x40C8 */ HuffTree vectorTree;
    /* 0x50D0 */ HuffTree procTree;
    /* 0x60D8 */ BitReader dcValues[3];
    /* 0x6114 */ BitReader dcRuns[3];
    /* 0x6150 */ BitReader scales[3];
    /* 0x618C */ BitReader typeReaders[2]; /* Y; U and V */
    /* 0x61B4 */ BitReader runReaders[2];
    /* 0x61DC */ ByteStream fixed[3];
    /* 0x620C */ BitReader vectorX;
    /* 0x6220 */ BitReader vectorY;
    /* 0x6234 */ BitReader procReader; /* how a block of a P or B picture is made */
    /* 0x6248 */ BitReader refReader; /* from which picture */
    /* 0x625C */ u16 nestStride;
    /* 0x625E */ u16 nestHeight;
    /* 0x6260 */ u8 landscape;
    /* 0x6261 */ u8 nest[70 * 38]; /* 4 bits of the averages, the source of the bases */
    /* 0x6CC8 */ s32 dcMax;
    /* 0x6CCC */ s32 dcMin;
    /* 0x6CD0 */ u8 dcShift;
    /* 0x6CD1 */ u8 dcScale;
    /* 0x6CD2 */ u8 mvBitsX[2]; /* past, future */
    /* 0x6CD4 */ u8 mvBitsY[2];
} SeqWork; /* size: 0x6CD8 */

/* the head of a picture in the movie file; the offsets of the streams count from its end */
typedef struct FrameHead {
    /* 0x00 */ u8 dcScale;
    /* 0x01 */ u8 dcShift;
    /* 0x02 */ union {
        u8 mvBits[4]; /* x and y for the past, x and y for the future */
        struct {
            u8 pad2[2];
            u16 nestX;
            u16 nestY;
        } intra;
    } u;
    /* 0x08 */ u32 streams[17]; /* 16 in an I picture */
} FrameHead;

/* The decoder's sequence object. */
typedef struct SeqObj {
    /* 0x0 */ SeqWork *work;
    /* 0x4 */ u16 width;
    /* 0x6 */ u16 height;
    /* 0x8 */ u8 hSamp;
    /* 0x9 */ u8 vSamp;
} SeqObj;

void setHVQPlaneDesc(SeqObj *obj, s32 plane, u8 hSamp, u8 vSamp);
s32 getBit(void *reader);
void BpicPlaneDec(SeqObj *obj, u8 *dst, u8 *past, u8 *future);
void HVQM4InitDecoder(void);
void HVQM4InitSeqObj(SeqObj *obj, SeqInfo *info);
s32 HVQM4BuffSize(SeqObj *obj);
void HVQM4SetBuffer(SeqObj *obj, SeqWork *work);
void HVQM4DecodeIpic(SeqObj *obj, FrameHead *head, u8 *dst);
void HVQM4DecodePpic(SeqObj *obj, FrameHead *head, u8 *dst, u8 *past);
void HVQM4DecodeBpic(SeqObj *obj, FrameHead *head, u8 *dst, u8 *past, u8 *future);

#endif
