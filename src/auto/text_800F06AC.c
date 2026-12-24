/* Functions from 0x800F06AC to 0x8011EB90, found by decomp-toolkit. */
#include "common.h"

typedef struct Blk8010 { u32 pad0[2]; u32 f8; u32 fC; u32 f10; u32 f14; u32 f18; u32 pad1c; u32 f20; u32 pad24; u32 f28; } Blk8010;

#define SRF(reg, size, shift, val) ((reg) = (((u32)(reg) & ~(((1 << (size)) - 1) << (shift))) | ((u32)(val) << (shift))))

static inline u32 bswap32_80116200(u32 v) {
    s16 hi = v >> 16;
    s16 lo = v;
    u32 shi = (u16)((hi << 8) | ((hi >> 8) & 0xFF));
    u32 slo = (u16)((lo << 8) | ((lo >> 8) & 0xFF));
    return (slo << 16) | shi;
}

static void fn_8010F6F8_sum(u16 *f, s32 length, u16 *psum, u16 *pinv) {
    u16 sum = 0, inv = 0;
    length /= 2;
    for (; length > 0; length--) {
        sum += *f;
        inv += (u16)~*f;
        f++;
    }
    *psum = sum;
    *pinv = inv;
}

typedef struct { s32 used; u8 pad0[0xC]; u16 count; u8 pad1[0x76]; u16 *tbl; u8 pad2[0x84]; } fn_8010ECD8_Ent;

typedef struct { s32 f0; u8 pad4[8]; s32 fC; u8 pad10[0x70]; char *f80; char *f84; u8 pad88[0x50]; s32 fD8; u8 padDC[0x34]; } Ent110;

#define GXW(o) (*(u32 *)((u8 *)gx + (o)))
typedef struct GXS8011 { u8 pad[0xF8]; u32 s0; u32 s1; } GXS8011;
#define GXTOP(o, v) (GXW(o) = (GXW(o) & 0xFFFFFF) | ((u32)(v) << 24))
#define WG8(v) (*(volatile u8 *)0xCC008000 = (v))
#define WG32(v) (*(volatile u32 *)0xCC008000 = (v))

typedef struct B800F { s32 pad0[2]; s32 size; u32 count; u8 data[0x880]; } B800F;
typedef struct { u16 line; u8 count; u8 pad; } SIXYEntry;
extern SIXYEntry XYNTSC_801A08B0[];

extern void *__piReg;
extern void *__memReg;
extern u8 gxData_801D3340[];

extern float lbl_8017AB7C[];
extern float lbl_8017ADC8[];
extern float lbl_80201750[];
extern float lbl_80201758, lbl_8020175C, lbl_80201760, lbl_80201764, lbl_80201768, lbl_8020176C, lbl_80201770, lbl_80201774, lbl_80201778, lbl_8020177C;

#pragma always_inline on
static inline float p_log2(float x) {
    union { float f; unsigned u; int s; } a, b, c;
    float t[2];
    int e, i;
    float d;
    a.f = x;
    t[0] = lbl_80201758;
    t[1] = lbl_8020175C;
    e = (a.u >> 23) - 0x80;
    i = (a.u >> 16) & 0x7F;
    if ((unsigned short)a.u != 0) {
        b.u = (a.u & 0x7F0000) | 0x3F800000;
        c.u = (a.u & 0x7FFFFF) | 0x3F800000;
        if (a.u & 0x8000) {
            i += 1;
            b.u += 0x10000;
        }
        d = (c.f - b.f) * lbl_8017AB7C[i];
        return lbl_8020176C + (float)e + (lbl_8017ADC8[i] + (d + (lbl_80201750[0] * d + (lbl_80201750[1] * d + (d * d * (d * t[1] + t[0]))))));
    }
    return lbl_8020176C + (float)e + lbl_8017ADC8[i];
}

static inline float p_exp2(float x) {
    union { float f; int s; } u;
    int n = (int)x;
    float f = x - (float)n;
    float p;
    if (n > 0x80) return lbl_80201760;
    if (n < -0x7F) return lbl_80201768;
    u.s = (n + 0x7F) << 23;
    p = f * lbl_8017ADC8[0x224/4] + lbl_8017ADC8[0x220/4];
    p = f * p + lbl_8017ADC8[0x21C/4];
    p = f * p + lbl_8017ADC8[0x218/4];
    p = f * p + lbl_8017ADC8[0x214/4];
    p = f * p + lbl_8017ADC8[0x210/4];
    p = f * p + lbl_8017ADC8[0x20C/4];
    p = f * p + lbl_8017ADC8[0x208/4];
    p = f * p + lbl_8017ADC8[0x204/4];
    return u.f * (lbl_80201770 + (lbl_80201774 + f * p));
}

static inline int p_class(float x) {
    union { float f; int s; } u;
    u.f = x;
    switch (u.s & 0x7F800000) {
    case 0x7F800000: return (u.s & 0x7FFFFF) ? 1 : 2;
    case 0: return (u.s & 0x7FFFFF) ? 5 : 3;
    default: return 4;
    }
}
#pragma always_inline reset

typedef struct { u8 hi : 4; u8 lo : 4; } Nib;
typedef struct QN { int pad0; int pad1; struct QN* a8; struct QN* aC; struct QN* prev; struct QN* next; } QN;

typedef struct VIHV {
    s16 DispPosX;
    u16 DispPosY;
    u16 DispSizeX;
    u16 DispSizeY;
    u16 AdjDispPosX;
    u16 AdjDispPosY;
    u16 AdjDispSizeY;
    u16 AdjPanPosY;
    u16 AdjPanSizeY;
    u16 FBSizeX;
    u16 FBSizeY;
    u16 PanPosX;
    u16 PanPosY;
    u16 PanSizeX;
    u16 PanSizeY;
    u16 pad1E;
    s32 FBMode;
    s32 nonInter;
    s32 tv;
    u8 wpar[3];
    u8 pad2F[0x0D];
    u8 f3C;
    u8 pad3D[3];
    s32 f40;
    s32 f44;
    u8 pad48[0xC];
    u8 *timing;
} VIHV;

#define VI_MAX(a, b) ((a) > (b) ? (a) : (b))
#define VI_MIN(a, b) ((a) < (b) ? (a) : (b))

typedef struct Blk8010B974 {
    s32 state;
    u8 pad4[4];
    u32 flags;
    u8 pad0C[0x1C];
    void (*cb28)(void);
    void (*cb2C)(void);
    void (*cb30)(struct Blk8010B974 *);
    void (*cb34)(struct Blk8010B974 *);
    struct Blk8010B974 *next;
    struct Blk8010B974 *arg;
} Blk8010B974;

typedef struct PadCmdOut {
    s16 a;
    s8 s2, s3, s4, s5;
    u8 u6, u7, u8_, u9;
} PadCmdOut;

#define CLAMP_S8(F, I) \
    { \
        u8 a = tbl[I]; \
        u8 b = d->F; \
        if ((s8)a > 0) { \
            t = (s8)a - 0x80; \
            if ((s8)b < t) b = t; \
        } else if ((s8)a < 0) { \
            t = (s8)a + 0x7F; \
            if (t < (s8)b) b = t; \
        } \
        d->F = b - a; \
    }

#define CLAMP2(F, I) \
    b = d->F; \
    a = tbl[I]; \
    if ((s8)a > 0) { \
        t = (s8)a - 0x80; \
        if ((s8)b < t) b = t; \
    } else if ((s8)a < 0) { \
        t = (s8)a + 0x7F; \
        if (t < (s8)b) b = t; \
    } \
    b -= a; \
    d->F = b;

#define CLAMP3(F, I) \
    { \
        s8 a = tbl[I]; \
        s8 b = d->F; \
        if (a > 0) { \
            s8 t = a - 0x80; \
            if (b < t) b = t; \
        } else if (a < 0) { \
            s8 t = a + 0x7F; \
            if (t < b) b = t; \
        } \
        d->F = b - a; \
    }

typedef struct DumpCtx {
    u32 gpr[32];
    u32 cr;
    u32 lr;
    u32 ctr;
    u32 xer;
    f64 fpr[32];
    u32 pad0;
    u32 pad1;
    u32 srr0;
    u32 srr1;
    u16 mode;
    u16 state;
    u32 gqr[8];
    u32 psf_pad;
    f64 psf[32];
} DumpCtx;

typedef struct FnBuf {
    u8 pad0[8];
    u32 unk8;
    u32 unkC;
    u8 data[1];
} FnBuf;

s32 fn_800F3678(void *arg0, s32 *arg1, s32 arg2, s32 arg3, s32 arg4);
s32 fn_800F6188(void *buf, s32 len, u32 type);
void fn_801067D0(void);
extern s64 OSGetTime(void);

static inline s32 fn_800FDD2C_leaps(s32 year) {
    if (year < 1) {
        return 0;
    }
    return (year - 1) / 400 + ((year + 3) / 4 - (year - 1) / 100);
}

static inline s32 fn_800FDD2C_isleap(s32 year) {
    s32 r = 1;
    s32 d4 = 0;
    if ((year % 4) == 0 && (year % 100) != 0) {
        d4 = 1;
    }
    if (d4 == 0 && (year % 400) != 0) {
        r = 0;
    }
    return r;
}

typedef struct { s32 w[5]; } Fn4DECBuf;
typedef struct { char *head; char *tail; } ThreadQ800;
typedef struct {
    u32 mode0;
    u32 mode1;
    u32 image0;
    u32 image3;
    u32 userData;
    u32 fmt;
    u32 tlutName;
    u16 loadCnt;
    u8 loadFmt;
    u8 flags;
} TexObjX;
typedef struct { u16 button; s8 stickX; s8 stickY; s8 substickX; s8 substickY; u8 triggerL; u8 triggerR; u8 analogA; u8 analogB; } PadStatusX;

#define PK(r, s, v) ((r) = ((u32)(v) << (s)) | ((r) & ((1u << (s)) - 1)))
#define NB(v, s, p) ((((u32)(v) << (s)) & ~((1u << (s)) - 1)) | ((p) & ((1u << (s)) - 1)))
#define REG6(sp, o, hi) (((NB((sp)[(o)+5], 20, NB((sp)[(o)+4], 16, NB((sp)[(o)+3], 12, NB((sp)[(o)+2], 8, NB((sp)[(o)+1], 4, (sp)[(o)])))))) & 0xFFFFFF) | (hi))
#define SETF(r, n, s, v) ((r) = ((r) & ~(((1 << (n)) - 1) << (s))) | ((u32)(v) << (s)))
s32 fn_800F3B8C(s32, s32, u32 *, s32, s32);
#define DSPR16(o) (((volatile u16 *)0xCC005000)[(o) / 2])
#define DSPR32(o) (*(volatile u32 *)((volatile u16 *)0xCC005000 + (o) / 2))
void __GXFlushTextureState(void);
s32 OSGetArenaHi(void);
s32 OSGetArenaLo(void);
u32 OSGetResetCode(void);
extern void *memset(void *, int, u32);
extern void fn_801139C0(s32);
extern s32 fn_80113B80(s32, s32, s32);
extern void fn_80106A18(s32 *);
extern volatile u32 __DIRegs[] : 0xCC006000;
extern volatile u32 __PIRegsCb[] : 0xCC003000;
extern volatile u32 __PIRegsCb0 : 0xCC003000;
extern volatile u32 __EXIRegs68[] : 0xCC006800;
#define DI_ACK() (__DIRegs[1] = __DIRegs[1])
extern void fn_80106CD8(u32);
extern s32 fn_80112DE0(s32, void *, s32);
extern void DCFlushRange(void *, u32);
extern s32 fn_800FE4B0(s32, s32, s32, s32);
extern s32 EXIDeselect(s32);
extern s32 EXILock(s32, u32, u32);
extern s32 EXIUnlock(s32);

extern s32 fn_8010CD08(s32, void (*)(s32, s32));
extern s32 fn_8010CE3C(s32, void (*)(s32, s32));

typedef struct Ent12 { s32 a; s32 b; s32 c; } Ent12;

typedef struct { u32 start; u32 end; s32 flagA; s32 flagB; } MemRange;
extern MemRange lbl_8017B030[];

typedef struct Slot {
    char pad0[4];
    s32 unk4;
    char pad8[0x84];
    char q[0x54];
    char t[0x2C];
    u32 unk10C;
} Slot;

typedef struct DvdSlot {
    s32 unk0;
    u8 pad4[0xAC - 4];
    s32 unkAC;
    s32 unkB0;
    s32 unkB4;
    s32 unkB8;
    u8 padBC[0xD0 - 0xBC];
    u32 unkD0;
    void (*unkD4)(s32, s32);
    u8 padD8[0x110 - 0xD8];
} DvdSlot;

typedef struct S80111DB4Info { u8 pad[0x10]; u16 unk10; } S80111DB4Info;
typedef struct S80111DB4 {
    u8 pad0[0xC];
    s32 unkC;
    u8 pad10[0xB4 - 0x10];
    s32 unkB4;
    u8 padB8[0xC0 - 0xB8];
    S80111DB4Info *unkC0;
    u8 padC4[0xD0 - 0xC4];
    void (*unkD0)(s32, s32);
    u8 padD4[0x110 - 0xD4];
} S80111DB4;

typedef struct QEnt {
    struct QEnt *next;
    int pad4;
    u32 unk8;
    int padC;
    int unk10;
    int unk14;
    u32 unk18;
    void *unk1C;
} QEnt;
typedef struct VIRegs { char pad[0x2C]; u16 line; u16 count; } VIRegs;
typedef struct VIInfo { char pad[0x18]; u16 unk18; u16 unk1A; } VIInfo;

typedef struct GXTexRegion_ {
    u32 image1;
    u32 image2;
    u32 unk_0x8;
    u8 is32bit;
    u8 isCached;
} GXTexRegion_;

typedef struct OSResetFn {
    void *func;
    u32 priority;
    struct OSResetFn *next;
    struct OSResetFn *prev;
} OSResetFn;

typedef struct OSResetQueue {
    OSResetFn *head;
    OSResetFn *tail;
} OSResetQueue;

extern OSResetQueue ResetFunctionQueue_801FF9A8;

typedef struct GXFifoObjTmp {
    u8 *base;
    u8 *end;
    u32 size;
    u32 unk_0xC[4];
    s32 dist;
} GXFifoObjTmp;
void GXInitFifoBase(GXFifoObjTmp *fifo, void *base, u32 size);
void GXSetGPFifo(GXFifoObjTmp *fifo);
void GXSetCPUFifo(GXFifoObjTmp *fifo);
void __GXFifoInit(void);
void __GXPEInit(void);
void GXInitTlutRegion(s32 *arg0, s32 arg1, s32 arg2);
void GXInitTexCacheRegion(GXTexRegion_* region, u8 is32bit, u32 tmemEven, s32 sizeEven, u32 tmemOdd, s32 sizeOdd);
void __GXSetTmemConfig(s32 arg0);

typedef struct FreeCell {
    struct FreeCell *prev;
    struct FreeCell *next;
    long size;
} FreeCell;

typedef struct FHeap {
    long size;
    FreeCell *free;
    FreeCell *allocated;
} FHeap;

typedef struct FMutex FMutex;
typedef struct FThread FThread;
struct FMutex {
    void *q_head;
    void *q_tail;
    FThread *thread;
    s32 count;
    FMutex *next;
    FMutex *prev;
};
typedef struct FT2 {
    u8 pad[0x2d0];
    s32 prio;
    s32 base;
    u8 pad2[0x1c];
    FMutex *mhead;
    FMutex *mtail;
} FT2;
struct FThread {
    u8 pad[0x2d0];
    s32 prio;
    u8 pad2[0x1c];
    FMutex *mutex;
    FMutex *mhead;
    FMutex *mtail;
};

extern u32 __OSMaskInterrupts(u32);
long long __OSGetSystemTime(void);
extern s32 lbl_801FF9B4;
extern s32 lbl_801FF9B8;
extern void (*lbl_801FF9B0)(void);
extern s64 lbl_801FF9C8;
extern void Reset(u32);
extern u32 __OSUnmaskInterrupts(u32);

typedef struct { f32 x, y, z; } Vec3_;

typedef struct RQThread {
    char pad[0x2D0];
    s32 priority;
    char pad2[0x8];
    struct RQQueue *queue;
    struct RQThread *next;
    struct RQThread *prev;
} RQThread;
typedef struct RQQueue { RQThread *head; RQThread *tail; } RQQueue;
extern u32 RunQueueBits_801FF9D0;

typedef struct WThreadQ { struct WThread *head; struct WThread *tail; } WThreadQ;
typedef struct WThread {
    char pad0[0x2c8];
    u16 state;
    char pad1[6];
    s32 priority;
    char pad2[8];
    WThreadQ *queue;
    struct WThread *next;
    struct WThread *prev;
} WThread;
typedef struct RT_800FD3B8 {
    char pad0[0x2c8];
    u16 state;
    char pad1[2];
    s32 count;
    s32 priority;
    char pad2[8];
    WThreadQ *queue;
    struct RT_800FD3B8 *next;
    struct RT_800FD3B8 *prev;
} RT_800FD3B8;
typedef struct RQ_800FD3B8 { RT_800FD3B8 *head; RT_800FD3B8 *tail; } RQ_800FD3B8;
extern RQ_800FD3B8 RunQueue_801CFE58[];
extern s32 Reschedule_801FF9D8;
extern s32 RunQueueHint_801FF9D4;
extern void (*_ctors[])(void);
typedef struct OSTInit {
    char pad0[0x2c8];
    u16 state;
    u16 attr;
    s32 suspend;
    s32 priority;
    s32 base;
    s32 val;
    char pad1[0xc];
    u8 joinQueue[8];
    void *mutex;
    u32 mq0;
    u32 mq1;
    struct OSTInit *activeNext;
    struct OSTInit *activePrev;
    void *stackBase;
    u32 *stackEnd;
} OSTInit;
typedef struct OSTBase {
    char pad0[0x6d8];
    u16 state;
    u16 attr;
    s32 suspend;
    s32 priority;
    s32 base;
    s32 val;
    char pad1[0x14];
    void *mutex;
    u32 mq0;
    u32 mq1;
    char pad2[0x8];
    u8 *stackBase;
    u32 *stackEnd;
} OSTBase;
typedef struct OSLow {
    char pad[0xd8];
    void *curCtx;
    OSTInit *activeHead;
    OSTInit *activeTail;
    void *curThread;
} OSLow;
typedef struct OSTQ { OSTInit *head; OSTInit *tail; } OSTQ;
extern u8 _stack_addr[];
typedef struct OSInitBootInfo {
    u8 pad0[0x28];
    u32 memSize;
    u32 consoleType;
    u32 arenaLo;
    u32 arenaHi;
} OSInitBootInfo;
extern u8 _stack_end[];

typedef struct MQ {
    u32 q0[2];
    u32 q1[2];
    void *msgArray;
    s32 msgCount;
    s32 firstIndex;
    s32 usedCount;
} MQ;

typedef struct N800FAF {
    char pad0[8];
    struct N800FAF *unk8;
    char padC[4];
    struct N800FAF *unk10;
    char pad14[0x2F0 - 0x14];
    struct N800FAF *unk2F0;
    struct N800FAF *unk2F4;
} N800FAF;

typedef struct TH_800FD4BC TH_800FD4BC;
typedef struct TQ_800FD4BC { TH_800FD4BC *head; TH_800FD4BC *tail; } TQ_800FD4BC;
struct TH_800FD4BC { char pad[0x2E0]; TH_800FD4BC *next; TH_800FD4BC *prev; };

typedef struct T_800FAE68 T_800FAE68;
struct T_800FAE68 {
    char pad0[0x2C8];
    u16 unk2C8;
    char pad2CA[6];
    s32 unk2D0;
    char pad2D4[0xC];
    T_800FAE68 *unk2E0;
    T_800FAE68 *unk2E4;
};
typedef struct Q_800FAE68 {
    T_800FAE68 *head;
    T_800FAE68 *tail;
    s32 unk8;
    s32 unkC;
} Q_800FAE68;

extern s32 fn_800FAE68(void *);
extern s32 fn_8010CB54();

typedef struct S_8010CF58 {
    char pad0[0x94];
    u8 cmd[3];
    char pad97[9];
    s32 len;
    s32 unkA4;
    s32 unkA8;
    char padAC[0x20];
    s32 unkCC;
} S_8010CF58;

typedef struct S_8010CE3C {
    char pad0[0x94];
    u8 cmd[5];
    char pad99[7];
    s32 len;
    s32 unkA4;
    s32 unkA8;
    char padAC[4];
    u32 unkB0;
    u32 unkB4;
    char padB8[0x14];
    s32 unkCC;
} S_8010CE3C;

typedef struct TN_800FC894 { char pad[0x2cc]; s32 a; s32 b; } TN_800FC894;
typedef struct TT_800FC698 TT_800FC698;
typedef struct TL_800FC698 { TT_800FC698 *thr; char pad[0xC]; struct TL_800FC698 *next; } TL_800FC698;
struct TT_800FC698 { char pad[0x2d0]; s32 prio; s32 base; char pad2[0x1c]; TL_800FC698 *list; };
extern TN_800FC894 *fn_800FC6D4();

extern s32 lbl_801CDE20[];
extern s32 DBQueryData();
extern void DBInitComm(), DBInitInterrupts();
extern s32 DBWrite(s32, s32);
s32 fn_800F5F24(s32 arg0, s32 *arg1, s32 arg2);
extern s32 DBRead(s32, s32);
void DBOpen(void);
void DBClose(void);
void EXI2_Init(void);
void EXI2_EnableInterrupts(void);
s32 EXI2_Poll(void);
s32 EXI2_ReadN(void);
s32 EXI2_WriteN(void);
void EXI2_Reserve(void);
void EXI2_Unreserve(void);
extern void *gDBCommTable[7];
s32 AMC_IsStub(void);
s32 Hu_IsStub(void);
void fn_800F1798(s32);
void fn_800F1FE4(s32);
void fn_800F1800(void *, u8);
typedef struct TRKEvQ {
    s32 pad0;
    s32 count;
    s32 first;
    struct { s32 a; s32 b; s32 c; } ev[2];
    u32 next;
} TRKEvQ;
typedef struct { s32 a, b, c, d; } TRKExcStatus_t;
extern TRKExcStatus_t gTRKExceptionStatus_8019E69C;
extern u32 gTRKCPUState[];
typedef struct TRKDbgState {
    s32 active;
    u8 mode;
    u32 count;
    u32 lo;
    u32 hi;
} TRKDbgState;
extern TRKDbgState lbl_8019E6AC;
void fn_800F4C8C(s32);
typedef struct { u32 w[5]; } TRKInsn5;
typedef struct { void *head; void *tail; } AlarmQueue_t;
typedef struct AlarmT { void *handler; u32 tag; s64 fire; struct AlarmT *a; struct AlarmT *b; } AlarmT;
u32 PPCMfhid2(void);
void PPCMthid2(u32);
s32 ICFlashInvalidate(void);
typedef struct OSCtx { u32 gpr[32]; u32 cr, lr, ctr, xer; double fpr[32]; u32 fpscr_pad, fpscr; u32 srr0, srr1; u16 mode, state; u32 gqr[8]; } OSCtx;

typedef struct { OSCtx c; u8 pad[0x2c8 - sizeof(OSCtx)]; } FullCtx;
typedef struct Buf { u8 pad0[8]; s32 cnt; u32 pos; u8 data[0x880]; } Buf;
typedef struct SIPacketX {
    s32 chan;
    u32 output;
    u32 outputBytes;
    u32 input;
    u32 inputBytes;
    u32 callback;
    u32 pad[2];
} SIPacketX;

typedef struct SIStateX {
    SIPacketX packet[4];
    u8 alarm[4][0x28];
    u8 pad[0x90];
    s32 inputValid[4];
    u32 input[4][2];
} SIStateX;

extern SIStateX Packet_801D0900;
extern u8 lbl_801D0980[];
extern u32 lbl_801FF9F8;
extern u32 Type_801A07F4[];
#define PKT ((u8 *)&Packet_801D0900)
extern char lbl_801D0ED8[];
static inline void ChkSum_8010F234(u16 *ptr, s32 length, u16 *sum, u16 *inv) {
    s32 i;
    length /= 2;
    *sum = 0;
    *inv = 0;
    for (i = 0; i < length; i++) {
        *sum += ptr[i];
        *inv += ~ptr[i];
    }
    if (*sum == 0xFFFF) *sum = 0;
    if (*inv == 0xFFFF) *inv = 0;
}
extern s32 fn_8010ED74(s32, char *, s32);
extern void fn_8010F084(void *, s32, void *, void *);
extern void fn_800F7D94(void *, s32);
extern s32 fn_8010CF58(s32, s32, void *);
extern s32 fn_8010E9B8(s32, s32, s32, s32, void *);
void fn_8010EA24(s32 arg0, s32 arg1);
s32 fn_8010D1C4(s32 *arg0, s32 arg1);
void fn_8010EAF8(s32 arg0, s32 arg1);
void fn_800F7034(void *);
void fn_801078E0(void);
s32 OSDisableInterrupts(void);
void OSRestoreInterrupts(s32);
typedef struct Fifo8011 {
    u32 base;
    u32 end;
    u32 size;
    u32 pad0c[2];
    u32 rdPtr;
    u32 wrPtr;
    u32 cnt;
    u32 pad20;
    u8 saved[0x4F8];
} Fifo8011;
typedef struct QNode { struct QNode *next; struct QNode *prev; } QNode;
typedef struct TNode {
    int state;
    unsigned prio;
    int unk_8;
    char pad[0x2C];
    struct TNode *next;
    struct TNode *prev;
} TNode;
extern QNode lbl_801D0DF8[4];
typedef struct SramView { char pad[8]; u16 a[1]; } SramView;
typedef struct MsgQ { char pad[8]; char queue[8]; void **msgArray; s32 msgCount; s32 firstIndex; s32 usedCount; } MsgQ;
extern void fn_800FD2CC(void *);
extern void fn_800FD3B8(void *);
typedef struct SIRegsX { u32 pad; u32 poll; u32 pad2[10]; } SIRegsX;
extern SIRegsX Si_801A07E0;
#define __SIRegs ((volatile u32 *)0xCC006400)
extern volatile u32 __SIRegs64[] : 0xCC006400;
extern volatile u16 __DSPRegs[];
#define DSPREG(off) __DSPRegs[(off) / 2]
extern volatile u16 __HWBase[] : 0xCC000000;
extern volatile u16 __DSPRegs50[] : 0xCC005000;
#define SIREG6C00 (*(volatile u32 *)0xCC006C00)
typedef struct SortNode { u32 pad; u32 key; u8 pad2[0x30]; struct SortNode *next; struct SortNode *prev; } SortNode;
extern u32 lbl_801FFB3C;
extern void fn_80109DD8(u32, void *);
s32 fn_801003A8(void *);
s32 fn_80100474(void *);
extern u32 lbl_801D0AA0[4];
extern void *__peReg;
typedef struct { u8 pad0[2]; u16 dirty; u8 pad1[0x1AC]; u32 ks[8]; } GXK;
extern void *gx;
typedef struct GXD {
    u8 pad0[2];
    u16 f2;
    u8 pad4[0x120 - 4];
    u32 f120;
    u32 f124;
    u8 pad128[0x204 - 0x128];
    u32 f204;
} GXD;
extern void *__cpReg;
extern s32 lbl_801FFC60, lbl_801FFC64;
extern u8 lbl_801FFC6C;
void fn_80118210(void);
void fn_80118238(void);
void fn_8011825C(u8 arg0);
void fn_801182A0(u8 arg0, u8 arg1);
void fn_801182EC(u8 arg0, u8 arg1);
#define CPR(o) (*(u16 *)((u8 *)__cpReg + (o)))
#define FIFO(o) (*(u32 *)((u8 *)fifo + (o)))
typedef struct { u8 pad[0x88]; u32 a[4]; u32 b[4]; } GXTmp80118DA4;
typedef struct LN { struct LN *next; struct LN *prev; u32 pad8; s32 key; u8 type; u8 idx; } LN;
typedef struct LE { char pad[0x30]; u8 b30; char pad31[7]; } LE;
typedef struct LH { char pad[0xE64]; LN *head[3]; char pad2[0x14E8 - 0xE70]; LE tbl[1]; } LH;
extern LH *lbl_801FFCA0;
extern LN *lbl_801FFCA4;
typedef union { u8 u8; u16 u16; u32 u32; f32 f32; } GXWGPipe;
extern volatile GXWGPipe GXWGFifo : 0xCC008000;
void fn_8011DBD4(void *, void *);
void fn_8011E094();
void fn_8011DC3C(void *, void *);
s32 fn_8010060C();
typedef struct SIHwX {
    u32 r[0x80 / 4];
    u32 buf[32];
} SIHwX;
#define SIHW ((SIHwX *)0xCC006400)
typedef struct SIComCSRX {
    u32 tcint : 1;
    u32 tcintmsk : 1;
    u32 comerr : 1;
    u32 rdstint : 1;
    u32 rdstintmsk : 1;
    u32 pad0 : 3;
    u32 pad1 : 1;
    u32 outlngth : 7;
    u32 pad2 : 1;
    u32 inlngth : 7;
    u32 pad3 : 5;
    u32 channel : 2;
    u32 tstart : 1;
} SIComCSRX;
s32 fn_80100818(s32);
typedef struct Slot801D1120 {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 pad3;
    s32 pad4;
    s32 pad8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
} Slot801D1120;
extern Slot801D1120 lbl_801D1120[];
extern s32 fn_80114C8C();
extern s32 fn_80114A70(s32, s32, void *);
void fn_801132A4(s32, u32);
extern u8 lbl_801FFC08;
extern s32 lbl_801FFC0C;
extern u16 lbl_801FFC18;
static inline s32 fn_80114C8C_chk(s32 arg0) {
    if (arg0 <= 0 || arg0 >= 0x10) {
        lbl_801FFC08 = 0xE;
        return 0;
    }
    if (lbl_801D1120[arg0].unk2 & 2) {
        return 1;
    }
    return 0;
}
void fn_801195DC(void);
void fn_8011B930(void);
void fn_8011C2CC(void);
void fn_80119970(void);
void fn_801187F8(void);
void fn_80118D08(void);
void fn_8011BCEC(u32, u32, u32, u32, u32, u32, u32, u32, u8, u32);
static inline s32 chk801145CC(s32 n) {
    if (n <= 0 || n >= 0x10) {
        lbl_801FFC08 = 0xE;
        return 0;
    }
    if (lbl_801D1120[n].unk2 & 2) {
        return 1;
    }
    return 0;
}
static inline s32 chk145CC(s32 n) {
    if (n <= 0 || n >= 0x10) {
        lbl_801FFC08 = 0xE;
        return 0;
    }
    if (*(u8 *)((u8 *)lbl_801D1120 + n * 0x18 + 2) & 2) {
        return 1;
    }
    return 0;
}
s32 fn_801137A0(void *);
s32 fn_801138BC(u32 *);
u8 fn_80113A80(s32, s8 *);
s32 fn_80113B80(s32, s32, s32);
static inline s32 slot80114A70(s32 idx, u8 id, s32 raw, void *cbarg) {
    Slot801D1120 *base = lbl_801D1120;
    s8 sp34;
    void (*cb)(s32, s32, s32);

    if (idx <= 0 || idx >= 0x10) {
        lbl_801FFC08 = 0xE;
    } else if (fn_801137A0(base) == 0) {
        lbl_801FFC08 = 0xB;
    } else if (base[idx].unk2 == 0) {
        if (id > fn_80113A80(1, &sp34)) {
            lbl_801FFC08 = 0xC;
        } else {
            base[idx].unk0 = sp34;
            base[idx].unk1 = raw;
            base[idx].unk2 = 2;
            base[idx].pad3 = 0;
            base[idx].pad8 = 0;
            base[idx].pad4 = (s32)cbarg;
            base[idx].unkC = 0;
            if (fn_801138BC((u32 *)base) == 0) {
                lbl_801FFC08 = 0xA;
            } else {
                lbl_801FFC08 = 0;
                return 1;
            }
        }
    } else if (base[idx].unk2 & 2) {
        lbl_801FFC08 = 0x11;
    } else if (id != base[idx].unk1) {
        lbl_801FFC08 = 0xD;
    } else {
        base[idx].unk2 = 3;
        base[idx].pad4 = (s32)cbarg;
        if (fn_801138BC((u32 *)base) == 0) {
            lbl_801FFC08 = 0xA;
        } else {
            if (!(base[idx].pad8 & 1)) {
                fn_80113B80(idx, 1, 0xA);
                cb = (void (*)(s32, s32, s32))base[idx].pad4;
                if (cb != 0) {
                    cb(idx, 1, 0);
                }
            }
            lbl_801FFC08 = 0;
            return 1;
        }
    }
    return 0;
}
typedef struct Node { struct Node *next; int unk4; int unk8; } Node;
typedef struct VIFbInfo {
    u8 pad0[0xA];
    u16 unkA;
    u8 padC[2];
    u16 unkE;
    u8 pad10[6];
    u16 unk16;
    u8 pad18[8];
    s32 unk20;
    u8 pad24[8];
    u8 unk2C;
    u8 pad2D[3];
    s32 unk30;
    u8 pad34[8];
    u8 unk3C;
    u8 pad3D[7];
    s32 unk44;
    s32 unk48;
} VIFbInfo;
typedef struct DvdCtx { u8 pad0[0x30]; s32 unk30; u32 unk34; void (*unk38)(void); } DvdCtx;
typedef struct DvdCtx2 { u8 pad0[0xC]; s32 unkC; u8 pad10[0x10]; s32 unk20; u8 pad24[0xC]; s32 unk30; u32 unk34; } DvdCtx2;
typedef struct DvdEnt { u32 flags; s32 unk4; s32 unk8; } DvdEnt;
extern DvdEnt *lbl_801FFAAC;
extern s32 lbl_801FFAB8;
extern u8 lbl_801FEF58;
extern u8 lbl_801A0D28[];
extern u8 lbl_801A0DB4[];
void fn_800F8BAC(void *, int, void *, ...);
void PPCHalt(void);
s32 fn_801072AC(void *, s32, s32, s32, void *, s32);
void fn_80108288(u32);
typedef struct Req72AC {
    u32 pad0[2];
    u32 state;
    s32 status;
    s32 f10;
    s32 f14;
    s32 f18;
    u32 pad1c;
    s32 f20;
    u32 pad24;
    void *f28;
} Req72AC;
s32 fn_80104B8C();
s32 fn_80105140(s32, void *, s32);
u32 fn_80104FE0(s32, s32, u32);
void OSReport(const char *, ...);
void DBPrintf(const char *fmt, ...);
typedef struct {
    char gpr;
    char fpr;
    char reserved[2];
    char *input_arg_area;
    char *reg_save_area;
} VaList_[1];
s32 vprintf(const char *fmt, void *args);
void fn_80105418(void *a, DvdCtx *b);
void fn_801057DC(void *a, DvdCtx *b);
s32 fn_8010752C(u32 *arg0, s32 arg1, s32 arg2, s32 arg3);
static inline int DvdEntValid(DvdEnt *e) {
    if (!(e->flags & 0xFF000000)) {
        return 0;
    }
    return 1;
}


extern unsigned char *gTRKInputPendingPtr[];
extern int fn_800F4B50(void);
extern int fn_800F4C7C(void);
extern s32 fn_800F593C(void);
extern void *fn_800F176C(s32);
extern s32 fn_800F2078();
extern int TRKGetNextEvent(unsigned char *);
extern s32 TRKTargetInterrupt(unsigned char *);
extern void TRKDestructEvent(unsigned char *);
extern void TRKGetInput(void);
#pragma dont_inline on
#pragma peephole off
extern f32 lbl_8017A8B4[];
extern f32 lbl_8017ADC8[];
extern f32 lbl_80201760;
extern f32 lbl_80201768;
extern f32 lbl_80201788;
extern f32 lbl_8020178C;
extern f32 lbl_80201790;
extern f32 lbl_80201794;
#pragma peephole reset
void TRKHandleSupportEvent(void *event) {
    fn_800F4B50();
}
#pragma scheduling off
void TRKIdle(void) {
    s32 fn_800F4C7C();
    M2C_UNK fn_800F593C();
    if (fn_800F4C7C() == 0) {
        fn_800F593C();
    }
}
#pragma scheduling reset
extern f32 lbl_8019E5B8[4];
extern f32 lbl_8019E5BC[4];
extern f64 lbl_80201738;
extern f64 lbl_80201740;
extern f64 lbl_80201748;
extern f32 lbl_8019E5B8[];
extern f32 lbl_8019E5BC[];
#pragma peephole reset
f64 fn_800F06AC(f64 x) {
    f64 g;
    f64 zero = lbl_80201738;
    if (x > zero) {
        g = __frsqrte(x);
        g = lbl_80201740 * g * (lbl_80201748 - x * (g * g));
        g = lbl_80201740 * g * (lbl_80201748 - x * (g * g));
        g = lbl_80201740 * g * (lbl_80201748 - x * (g * g));
        g = lbl_80201740 * g * (lbl_80201748 - x * (g * g));
        return x * g;
    }
    if (zero == x) {
        return zero;
    }
    if (x != zero) {
        return lbl_8019E5B8[0];
    }
    return lbl_8019E5BC[0];
}

#pragma auto_inline on
#pragma inline_depth(8)
float fn_800F073C(float x, float y) {
    int c;
    if (x > lbl_80201768) {
        return p_exp2(y * p_log2(x));
    }
    if (x < lbl_80201768) {
        if (y - (float)(int)y != lbl_80201768) return lbl_80201764;
        if (((int)y % 2) != 0) {
            return -p_exp2(y * p_log2(-x));
        }
        return p_exp2(y * p_log2(-x));
    }
    if (p_class(x) == 1) return x;
    c = p_class(y);
    if (c != 3) {
        if (c < 3) {
            if (c < 1) return lbl_80201768;
            return lbl_80201764;
        }
        if (c < 6) {
            if (y < lbl_80201768) {
                if (lbl_8020177C == x) return -lbl_80201760;
                return lbl_80201760;
            }
        }
        return lbl_80201768;
    }
    return lbl_80201778;
}
f32 fn_800F0E7C(f32 x) {
    s32 pad;
    union { s32 i; f32 f; } u;
    f32 *c = lbl_8017ADC8;
    s32 i, k;
    f32 t, r;
    if (x > lbl_80201788) {
        return lbl_80201760;
    } else if (x < lbl_8020178C) {
        return lbl_80201768;
    } else {
        i = (s32)x;
        k = i + 0x58;
        u.i = (k + 0x27) << 23;
        t = x - (f32)i;
        r = t * (t * (t * (t * (t * (t * (t * (t * c[0x244 / 4] + c[0x240 / 4]) + c[0x23C / 4]) + c[0x238 / 4]) + c[0x234 / 4]) + c[0x230 / 4]) + c[0x22C / 4]) + c[0x228 / 4]);
        return lbl_8017A8B4[k] * (u.f * (lbl_80201790 + (lbl_80201794 + r)));
    }
}
#pragma scheduling reset
extern f32 lbl_80201798, lbl_8020179C, lbl_802017A0, lbl_802017A4, lbl_802017A8;
extern f32 lbl_8017A6B0[], lbl_8017AB7C[];
extern f32 lbl_802017A0, lbl_802017A4, lbl_802017A8;
f32 fn_800F0F64(f32 x) {
    union FBits { f32 f; s32 i; u32 u; };
    struct C2 { f32 a, b; };
    union FBits lo, hi;
    struct C2 c;
    union FBits v;
    s32 e, idx;
    f32 r;
    v.f = x;
    switch (v.i & 0x7F800000) {
    default:
        c = *(struct C2 *)&lbl_80201798;
        e = (v.u >> 23) - 0x7F;
        idx = (v.u >> 16) & 0x7F;
        if ((v.u & 0xFFFF) != 0) {
            hi.i = (v.i & 0x7FFFFF) | 0x3F800000;
            lo.i = (v.i & 0x7F0000) | 0x3F800000;
            if (v.i & 0x8000) {
                idx += 1;
                lo.i += 0x10000;
            }
            r = (hi.f - lo.f) * lbl_8017AB7C[idx];
            return lbl_802017A8 * (f32)e + lbl_8017A6B0[idx] + (r + r * r * (r * c.b + c.a));
        }
        return lbl_802017A8 * (f32)e + lbl_8017A6B0[idx];
    case 0x7F800000:
        if (v.i & 0x7FFFFF) return v.f;
        if (v.i & 0x80000000) return lbl_802017A0;
        return lbl_802017A4;
    case 0:
        return -lbl_802017A4;
    }
}

#pragma scheduling off
void TRKHandleRequestEvent(unsigned char *event) {
    fn_800F176C(*(int *)(event + 8));
    fn_800F2078();
}
#pragma scheduling reset

#pragma scheduling off
void TRKNubMainLoop(void) {
    unsigned char event[8];
    int done = 0;
    int polled = 0;
    while (done == 0) {
        if (TRKGetNextEvent(event) != 0) {
            polled = 0;
            switch (event[0]) {
            case 2:
                TRKHandleRequestEvent(event);
                break;
            case 1:
                done = 1;
                break;
            case 0:
                break;
            case 3:
            case 4:
                TRKTargetInterrupt(event);
                break;
            case 5:
                TRKHandleSupportEvent(event);
                break;
            }
            TRKDestructEvent(event);
        } else if (polled == 0 || *gTRKInputPendingPtr[0] != 0) {
            polled = 1;
            TRKGetInput();
        } else {
            TRKIdle();
            polled = 0;
        }
    }
}
#pragma scheduling reset
extern s32 fn_800F381C(void *);
extern s32 fn_800F3824(void *);
extern s32 fn_800F382C(void *);
extern void *fn_80003244(void *, void *, s32);
extern s32 fn_800F21E4(s32, s32, s32);
extern s32 fn_800F429C(u8 *);
extern s32 fn_800F2194(s32);
extern u8 gTRKInterruptVectorTable[];

typedef struct {
    u32 pad0, pad4;
    u32 size;
    u32 pos;
    u8 data[0x880];
} Buf800F;
extern s32 lbl_801CDDF8[];
typedef struct EvQ8 { s32 a; s32 b; s32 c; } EvQ8;
typedef struct EvQ { s32 lock; s32 count; s32 head; EvQ8 ev[2]; s32 next; } EvQ;
#pragma peephole reset
s32 TRKInitializeEventQueue(void) {
    fn_800F381C(lbl_801CDDF8);
    fn_800F3824(lbl_801CDDF8);
    lbl_801CDDF8[1] = 0;
    lbl_801CDDF8[2] = 0;
    lbl_801CDDF8[9] = 0x100;
    fn_800F382C(lbl_801CDDF8);
    return 0;
}
#pragma peephole reset
void fn_800F1294(void *dst, void *src) {
    fn_80003244(dst, src, 0xC);
}
int TRKGetNextEvent(unsigned char *ev) {
    s32 r = 0;
    s32 *cnt;
    s32 *idx;
    fn_800F3824(lbl_801CDDF8);
    cnt = &lbl_801CDDF8[1];
    if (*cnt > 0) {
        idx = &lbl_801CDDF8[2];
        fn_800F1294(ev, (u8 *)lbl_801CDDF8 + *idx * 0xC + 0xC);
        (*cnt)--;
        (*idx)++;
        if (*idx == 2) {
            *idx = 0;
        }
        r = 1;
    }
    fn_800F382C(lbl_801CDDF8);
    return r;
}
#pragma peephole off
s32 fn_800F1378(void *arg) {
    s32 ret = 0;
    fn_800F3824(lbl_801CDDF8);
    if (lbl_801CDDF8[1] == 2) {
        ret = 0x100;
    } else {
        s32 *ev = &lbl_801CDDF8[3 + ((lbl_801CDDF8[2] + lbl_801CDDF8[1]) % 2) * 3];
        fn_800F1294(ev, arg);
        ev[1] = lbl_801CDDF8[9];
        lbl_801CDDF8[9]++;
        if ((u32)lbl_801CDDF8[9] < 0x100) {
            lbl_801CDDF8[9] = 0x100;
        }
        lbl_801CDDF8[1]++;
    }
    fn_800F382C(lbl_801CDDF8);
    return ret;
}

#pragma scheduling reset
#pragma dont_inline reset
#pragma dont_inline on
void fn_800F1458(void *arg0, s8 arg1) {
    M2C_FIELD(arg0, s8 *, 0) = arg1;
    M2C_FIELD(arg0, s32 *, 4) = 0;
    M2C_FIELD(arg0, s32 *, 8) = -1;
}

#pragma scheduling off
void TRKDestructEvent(unsigned char *event) {
    M2C_UNK fn_800F1798(s32);
    fn_800F1798(*(s32 *)(event + 8));
}
#pragma scheduling reset
extern s32 TRKInitializeEndian(void);
extern s32 TRKInitializeEventQueue(void);
extern s32 TRKInitializeMessageBuffers(void);
extern s32 TRKInitializeDispatcher(void);
extern s32 TRKInitializeIntDrivenUART(s32, s32, s32, unsigned char **);
extern void TRKTargetSetInputPendingPtr(unsigned char *);
extern s32 TRKInitializeSerialHandler(void);
extern s32 TRKInitializeTarget(void);
void usr_put_initialize(void);
s32 fn_800F2058(void);
#pragma peephole on
#pragma scheduling off
s32 TRKInitializeNub(void) {
    s32 err;
    s32 uartErr;

    err = TRKInitializeEndian();
    if (err == 0) {
        usr_put_initialize();
    }
    if (err == 0) {
        err = TRKInitializeEventQueue();
    }
    if (err == 0) {
        err = TRKInitializeMessageBuffers();
    }
    if (err == 0) {
        err = TRKInitializeDispatcher();
    }
    if (err == 0) {
        uartErr = TRKInitializeIntDrivenUART(0xE100, 1, 0, gTRKInputPendingPtr);
        TRKTargetSetInputPendingPtr(gTRKInputPendingPtr[0]);
        if (uartErr != 0) {
            err = uartErr;
        }
    }
    if (err == 0) {
        err = TRKInitializeSerialHandler();
    }
    if (err == 0) {
        err = TRKInitializeTarget();
    }
    return err;
}
#pragma scheduling reset
#pragma peephole reset
s32 TRKTerminateNub(void) {
    fn_800F2058();
    return 0;
}
#pragma peephole reset
extern void TRK_board_display(char *);
extern char gTRKWelcome[];
#pragma scheduling off
void TRKNubWelcome(void) {
    TRK_board_display("MetroTRK for Dolphin v0.2");
}
#pragma scheduling reset
s32 TRKInitializeEndian(void) {
    s32 ret = 0;
    union { u8 b[4]; u32 w; } u;
    lbl_801CDE20[0] = 1;
    u.b[0] = 0x12; u.b[1] = 0x34; u.b[2] = 0x56; u.b[3] = 0x78;
    if (u.w == 0x12345678) {
        lbl_801CDE20[0] = 1;
    } else if (u.w == 0x78563412) {
        lbl_801CDE20[0] = 0;
    } else {
        ret = 1;
    }
    return ret;
}

#pragma peephole reset
#pragma scheduling reset

extern s32 fn_800F5874(void *, s32);
#pragma scheduling off
s32 fn_800F1628(s32 *arg0) {
    s32 v = arg0[2];
    return fn_800F5874(arg0 + 4, v);
}
#pragma scheduling reset
void fn_800F1650(void *arg0, s32 arg1) {
    M2C_FIELD(arg0, s32 *, 4) = arg1;
}

extern char lbl_801CDE28[];
#pragma opt_propagation off
s32 TRKInitializeMessageBuffers(void) {
    char *p;
    int i = 0;
    p = lbl_801CDE28 + i * 0x890;
    do {
        fn_800F381C(p);
        fn_800F3824(p);
        fn_800F1650(p, 0);
        fn_800F382C(p);
        p += 0x890;
        i++;
    } while (i < 3);
    return 0;
}
#pragma opt_propagation reset
s32 fn_800F16D0(s32 *arg0, void **arg1) {
    s32 ret = 0x300;
    s32 i;
    *arg1 = NULL;
    for (i = 0; i < 3; i++) {
        s32 *p = fn_800F176C(i);
        fn_800F3824(p);
        if (p[1] == 0) {
            fn_800F1800(p, 1);
            fn_800F1650(p, 1);
            *arg1 = p;
            ret = 0;
            *arg0 = i;
            i = 3;
        }
        fn_800F382C(p);
    }
    return ret;
}
#pragma peephole off
void *fn_800F176C(s32 arg0) {
    void *r = NULL;
    if (arg0 >= 0 && arg0 < 3) {
        r = lbl_801CDE28 + arg0 * 0x890;
    }
    return r;
}

#pragma peephole reset
void fn_800F1798(s32 arg0) {
    if (arg0 != -1 && arg0 >= 0 && arg0 < 3) {
        void *p = lbl_801CDE28 + arg0 * 0x890;
        fn_800F3824(p);
        fn_800F1650(p, 0);
        fn_800F382C(p);
    }
}
#pragma peephole off
void fn_80003268(void *, int, int);
#pragma peephole reset
void fn_800F1800(void *arg0, u8 arg1) {
    *(s32 *)((char *)arg0 + 8) = 0;
    *(s32 *)((char *)arg0 + 0xC) = 0;
    if (arg1 == 0) {
        fn_80003268((char *)arg0 + 0x10, 0, 0x880);
    }
}
#pragma peephole off
s32 fn_800F1840(u32 *arg0, u32 arg1) {
    s32 ret = 0;
    if (arg1 > 0x880) {
        ret = 0x301;
    } else {
        arg0[3] = arg1;
        if (arg1 > arg0[2]) {
            arg0[2] = arg1;
        }
    }
    return ret;
}

#pragma peephole reset
s32 fn_800F1870(Buf800F *arg0, u8 *arg1, u32 arg2) {
    s32 ret = 0;
    u32 room;
    if (arg2 == 0) {
        return 0;
    }
    room = 0x880 - arg0->pos;
    if (room < arg2) {
        ret = 0x301;
        arg2 = room;
    }
    if (arg2 == 1) {
        arg0->data[arg0->pos] = *arg1;
    } else {
        fn_80003244(arg0->data + arg0->pos, arg1, arg2);
    }
    arg0->pos += arg2;
    arg0->size = arg0->pos;
    return ret;
}
#pragma peephole off
static inline s32 put8_800F(Buf800F *b, u8 *p) {
    u32 pos = b->pos;
    s32 r;
    if (pos >= 0x880) {
        r = 0x301;
    } else {
        b->pos = pos + 1;
        r = 0;
        b->data[pos] = *p;
        b->size += 1;
    }
    return r;
}

static inline s32 putv8_800F(Buf800F *b, u8 v) {
    u32 pos = b->pos;
    s32 r;
    if (pos >= 0x880) {
        r = 0x301;
    } else {
        b->pos = pos + 1;
        r = 0;
        b->data[pos] = v;
        b->size += 1;
    }
    return r;
}

typedef struct Buf800F2 {
    u8 pad[8];
    u32 size;
    u32 pos;
    u8 data[1];
} Buf800F2;

#pragma scheduling off
s32 fn_800F1914(Buf800F2 *arg0, void *arg1, u32 arg2) {
    s32 ret = 0;
    u32 rem;
    if (arg2 == 0) {
        return 0;
    }
    rem = arg0->size - arg0->pos;
    if (arg2 > rem) {
        ret = 0x302;
        arg2 = rem;
    }
    fn_80003244(arg1, arg0->data + arg0->pos, arg2);
    arg0->pos += arg2;
    return ret;
}
#pragma scheduling reset
s32 fn_800F19A0(Buf800F *arg0, s16 v) {
    u8 buf[2];
    s16 tmp = v;
    u8 *src;
    if (lbl_801CDE20[0] != 0) {
        src = (u8 *)&tmp;
    } else {
        buf[0] = ((u8 *)&tmp)[1];
        buf[1] = ((u8 *)&tmp)[0];
        src = buf;
    }
    return fn_800F1870(arg0, src, 2);
}
#pragma peephole reset
s32 fn_800F19F4(Buf800F *arg0, s32 v) {
    u8 buf[4];
    s32 tmp = v;
    u8 *src;
    if (lbl_801CDE20[0] != 0) {
        src = (u8 *)&tmp;
    } else {
        buf[0] = ((u8 *)&tmp)[3];
        buf[1] = ((u8 *)&tmp)[2];
        buf[2] = ((u8 *)&tmp)[1];
        buf[3] = ((u8 *)&tmp)[0];
        src = buf;
    }
    return fn_800F1870(arg0, src, 4);
}
#pragma peephole reset
#pragma scheduling off
s32 fn_800F1A58(Buf800F *arg0, u64 v) {
    u8 buf[8];
    u8 *src;
    if (lbl_801CDE20[0] != 0) {
        src = (u8 *)&v;
    } else {
        buf[0] = ((u8 *)&v)[7];
        buf[1] = ((u8 *)&v)[6];
        buf[2] = ((u8 *)&v)[5];
        buf[3] = ((u8 *)&v)[4];
        buf[4] = ((u8 *)&v)[3];
        buf[5] = ((u8 *)&v)[2];
        buf[6] = ((u8 *)&v)[1];
        buf[7] = ((u8 *)&v)[0];
        src = buf;
    }
    return fn_800F1870(arg0, src, 8);
}
#pragma scheduling reset
#pragma peephole off
s32 fn_800F1AE0(Buf800F *arg0, u8 *arg1, s32 arg2) {
    s32 i = 0;
    s32 ret = 0;
    while (ret == 0 && i < arg2) {
        u32 pos = arg0->pos;
        u8 c = *arg1;
        s32 r;
        if (pos >= 0x880) {
            r = 0x301;
        } else {
            arg0->pos = pos + 1;
            r = 0;
            arg0->data[pos] = c;
            arg0->size += 1;
        }
        ret = r;
        i++;
        arg1++;
    }
    return ret;
}

#pragma peephole reset
s32 fn_800F1B48(Buf800F *arg0, u32 *arg1, s32 n) {
    s32 r = 0;
    s32 i = 0;
    while (r == 0 && i < n) {
        r = fn_800F19F4(arg0, arg1[i]);
        i++;
    }
    return r;
}
#pragma peephole off
s32 fn_800F1BC4(struct Buf800F2 *a, void *b) {
    return fn_800F1914(a, b, 1);
}
#pragma peephole reset
s32 fn_800F1BE8(Buf800F2 *arg0, u8 *arg1) {
    u8 sp8[2];
    u8 *p;
    s32 r;
    p = (lbl_801CDE20[0] != 0) ? arg1 : sp8;
    r = fn_800F1914(arg0, p, 2);
    if (lbl_801CDE20[0] == 0 && r == 0) {
        arg1[0] = p[1];
        arg1[1] = p[0];
    }
    return r;
}
#pragma push
#pragma peephole reset
#pragma scheduling off
s32 fn_800F1C68(Buf800F2 *arg0, u8 *arg1) {
    u8 buf[4];
    u8 *p = buf;
    s32 r;
    if (lbl_801CDE20[0] != 0) {
        p = arg1;
    }
    r = fn_800F1914(arg0, p, 4);
    if (lbl_801CDE20[0] == 0 && r == 0) {
        arg1[0] = p[3];
        arg1[1] = p[2];
        arg1[2] = p[1];
        arg1[3] = p[0];
    }
    return r;
}
#pragma pop
void fn_800F1CF8(Buf800F2 *arg0, u8 *arg1) {
    u8 *p;
    s32 r;
    u8 sp8[8];
    if (lbl_801CDE20[0] != 0) {
        p = arg1;
    } else {
        p = sp8;
    }
    r = fn_800F1914(arg0, p, 8);
    if (lbl_801CDE20[0] == 0 && r == 0) {
        arg1[0] = p[7];
        arg1[1] = p[6];
        arg1[2] = p[5];
        arg1[3] = p[4];
        arg1[4] = p[3];
        arg1[5] = p[2];
        arg1[6] = p[1];
        arg1[7] = p[0];
    }
}

#pragma peephole off
#pragma scheduling on
s32 fn_800F1DA8(Buf800F2 *arg0, u8 *arg1, s32 arg2) {
    s32 ret = 0;
    s32 i;
    for (i = 0; ret == 0 && i < arg2; ) {
        ret = fn_800F1BC4(arg0, arg1 + i);
        i++;
    }
    return ret;
}
#pragma peephole reset
#pragma scheduling reset
s32 fn_800F1E1C(Buf800F2 *arg0, u32 *arg1, s32 n) {
    s32 r = 0;
    s32 i = 0;
    while (r == 0 && i < n) {
        r = fn_800F1C68(arg0, (u8 *)&arg1[i]);
        i++;
    }
    return r;
}
#pragma peephole reset
s32 fn_800F1E98(void) {
    extern s32 fn_800F5800(void);
    extern s32 fn_800F5830(void *, s32);
    extern void fn_800F16D0(s32 *, void **);
    extern void fn_800F1798(s32);
    extern void fn_800F21E4(void *, s32, s32);
    void *spC;
    s32 sp8;
    s32 n;
    s32 len;

    len = fn_800F5800();
    if (len > 0) {
        fn_800F16D0(&sp8, &spC);
        if (len > 0x880) {
            while (len > 0) {
                if (len > 0x880) {
                    n = 0x880;
                } else {
                    n = len;
                }
                fn_800F5830((char *)spC + 0x10, n);
                len -= n;
            }
            fn_800F21E4(spC, 0xFF, 6);
        } else if (fn_800F5830((char *)spC + 0x10, len) == 0) {
            *(s32 *)((char *)spC + 8) = len;
            return sp8;
        }
    }
    if (sp8 != -1) {
        fn_800F1798(sp8);
    }
    return -1;
}
#pragma peephole off
void TRKGetInput(void) {
    s32 fn_800F176C(s32);
    M2C_UNK fn_800F1798(s32);
    M2C_UNK fn_800F1840(M2C_UNK);
    M2C_UNK fn_800F1BC4(s32, u8 *);
    s32 fn_800F1E98();
    M2C_UNK fn_800F1FE4(s32);
    u8 sp8;
    s32 temp_r31;
    s32 temp_r3;

    temp_r3 = fn_800F1E98();
    if (temp_r3 != -1) {
        temp_r31 = fn_800F176C(temp_r3);
        fn_800F1840(0);
        fn_800F1BC4(temp_r31, &sp8);
        if (sp8 < 0x80U) {
            fn_800F1FE4(temp_r3);
            return;
        }
        fn_800F1798(temp_r3);
    }
}
#pragma peephole reset
void fn_800F1FE4(s32 arg0) {
    extern s32 lbl_801CF7D8[];
    s32 sp10;
    s32 sp8[2];
    fn_800F1458(sp8, 2);
    sp10 = arg0;
    lbl_801CF7D8[0] = -1;
    fn_800F1378(sp8);
}

s32 TRKInitializeSerialHandler(void) {
    extern s32 lbl_801CF7D8[];
    lbl_801CF7D8[0] = -1;
    ((u8 *)lbl_801CF7D8)[8] = 0;
    lbl_801CF7D8[3] = 0;
    return 0;
}

#pragma scheduling reset
s32 fn_800F2058(void) {
    return 0;
}

void usr_put_initialize(void) {

}

s32 TRKInitializeDispatcher(void) {
    extern s32 lbl_801CF7F0[];
    lbl_801CF7F0[0] = 0x20;
    return 0;
}

#pragma scheduling off
s32 fn_800F2078(s32 arg0) {
    extern s32 fn_800F1840(s32, s32);
    extern s32 fn_800F1BC4(s32, u8 *);
    extern u32 lbl_801CF7F0[];
    extern s32 (*lbl_8019E5D0[])(s32);
    u8 sp8;
    s32 ret = 0x500;
    fn_800F1840(arg0, 0);
    fn_800F1BC4(arg0, &sp8);
    if (sp8 < lbl_801CF7F0[0]) {
        ret = lbl_8019E5D0[sp8](arg0);
    }
    return ret;
}
#pragma scheduling reset
void fn_800F20FC(s32 a0, s32 a1, s32 a2) {
    B800F *b = (B800F *)a0;
    u32 n;
    fn_800F1800((void *)a0, 1);
    n = b->count;
    if (n < 0x880U) {
        b->count = n + 1;
        b->data[n] = a1;
        b->size++;
    }
    n = b->count;
    if (n < 0x880U) {
        b->count = n + 1;
        b->data[n] = a2;
        b->size++;
    }
}
#pragma peephole reset
s32 fn_800F2194(s32 arg0) {
    s32 n = 3;
    s32 r;
    do {
        r = fn_800F1628((s32*)arg0);
        n--;
    } while (r != 0 && n > 0);
    return r;
}
#pragma dont_inline on
s32 fn_800F21E4(s32 arg0, s32 arg1, s32 arg2) {
    fn_800F20FC(arg0, arg1, arg2);
    return fn_800F2194(arg0);
}
#pragma peephole on
s32 fn_800F2218(s32 arg0) {
    return fn_800F21E4(arg0, 0x80, 0x10);
}
#pragma peephole off
s32 fn_800F21E4(s32, s32, s32);
#pragma peephole off
#pragma scheduling on
s32 fn_800F2240(s32 arg0) {
    return fn_800F21E4(arg0, 0x80, 0);
}
#pragma peephole reset
#pragma scheduling reset
s32 fn_800F2268(s32 arg0) {
    s32 sp8;
    s32 r = fn_800F21E4(arg0, 0x80, 0);
    if (r == 0) {
        fn_800F1458(&sp8, 1);
        fn_800F1378(&sp8);
    }
    return r;
}
#pragma push
#pragma scheduling on
#pragma peephole on
s32 fn_800F22B8(s32 arg0) {
    extern void fn_800051CC(void);
    fn_800F21E4(arg0, 0x80, 0);
    fn_800051CC();
    return 0;
}
#pragma pop
extern s32 fn_800F4274(void *arg0);
static inline s32 push800F(Buf800F *b, u8 v) {
    u32 n = b->pos;
    if (n >= 0x880) {
        return 0x301;
    }
    b->pos = n + 1;
    b->data[n] = v;
    b->size += 1;
    return 0;
}
#pragma peephole off
void fn_800F22E8(Buf800F *arg0) {
    u8 sp8[4];
    s32 r;
    u32 n;
    u8 v;

    if (arg0->size != 1) {
        fn_800F21E4((s32)arg0, 0x80, 2);
        return;
    }
    fn_800F20FC((s32)arg0, 0x80, 0);
    r = fn_800F4274(sp8);
    if (r == 0) {
        n = arg0->pos; v = sp8[0];
        if (n >= 0x880) {
            r = 0x301;
        } else {
            arg0->pos = n + 1;
            r = 0;
            arg0->data[n] = v;
            arg0->size += 1;
        }
    }
    if (r == 0) {
        n = arg0->pos; v = sp8[1];
        if (n >= 0x880) {
            r = 0x301;
        } else {
            arg0->pos = n + 1;
            r = 0;
            arg0->data[n] = v;
            arg0->size += 1;
        }
    }
    if (r == 0) {
        n = arg0->pos; v = sp8[2];
        if (n >= 0x880) {
            r = 0x301;
        } else {
            arg0->pos = n + 1;
            r = 0;
            arg0->data[n] = v;
            arg0->size += 1;
        }
    }
    if (r == 0) {
        n = arg0->pos; v = sp8[3];
        if (n >= 0x880) {
            r = 0x301;
        } else {
            arg0->pos = n + 1;
            r = 0;
            arg0->data[n] = v;
            arg0->size += 1;
        }
    }
    if (r != 0) {
        fn_800F21E4((s32)arg0, 0x80, 3);
        return;
    }
    fn_800F2194((s32)arg0);
}
void fn_800F246C(Buf800F *arg0) {
    s32 r;
    u8 sp8[32];

    if (arg0->size != 1) {
        fn_800F21E4((s32)arg0, 0x80, 2);
        return;
    }
    fn_800F20FC((s32)arg0, 0x80, 0);
    r = fn_800F429C(sp8);
    if (r == 0) {
        r = fn_800F1870(arg0, sp8, 0x20);
    }
    if (r == 0) {
        u32 n = arg0->pos;
        if (n >= 0x880) {
            r = 0x301;
        } else {
            u8 *p = &arg0->data[n];
            arg0->pos = n + 1;
            *p = 2;
            r = 0;
            arg0->size += 1;
        }
    }
    if (r != 0) {
        fn_800F21E4((s32)arg0, 0x80, 3);
        return;
    }
    fn_800F2194((s32)arg0);
}
#pragma peephole reset
extern s32 fn_800F4340(u8 *arg0);
#pragma push
#pragma scheduling off
void fn_800F2548(Buf800F *arg0) {
    u8 sp8[8];
    s32 r;
    u32 n;
    u8 v;

    if (arg0->size != 1) {
        fn_800F21E4((s32)arg0, 0x80, 2);
        return;
    }
    fn_800F20FC((s32)arg0, 0x80, 0);
    r = fn_800F4340(sp8);
    if (r == 0) {
        n = arg0->pos; v = sp8[0];
        if (n >= 0x880) {
            r = 0x301;
        } else {
            arg0->pos = n + 1;
            r = 0;
            arg0->data[n] = v;
            arg0->size += 1;
        }
    }
    if (r == 0) {
        n = arg0->pos; v = sp8[1];
        if (n >= 0x880) {
            r = 0x301;
        } else {
            arg0->pos = n + 1;
            r = 0;
            arg0->data[n] = v;
            arg0->size += 1;
        }
    }
    if (r == 0) {
        n = arg0->pos; v = sp8[2];
        if (n >= 0x880) {
            r = 0x301;
        } else {
            arg0->pos = n + 1;
            r = 0;
            arg0->data[n] = v;
            arg0->size += 1;
        }
    }
    if (r == 0) {
        n = arg0->pos; v = sp8[3];
        if (n >= 0x880) {
            r = 0x301;
        } else {
            arg0->pos = n + 1;
            r = 0;
            arg0->data[n] = v;
            arg0->size += 1;
        }
    }
    if (r == 0) {
        n = arg0->pos; v = sp8[4];
        if (n >= 0x880) {
            r = 0x301;
        } else {
            arg0->pos = n + 1;
            r = 0;
            arg0->data[n] = v;
            arg0->size += 1;
        }
    }
    if (r == 0) {
        n = arg0->pos; v = sp8[5];
        if (n >= 0x880) {
            r = 0x301;
        } else {
            arg0->pos = n + 1;
            r = 0;
            arg0->data[n] = v;
            arg0->size += 1;
        }
    }
    if (r == 0) {
        n = arg0->pos; v = sp8[6];
        if (n >= 0x880) {
            r = 0x301;
        } else {
            arg0->pos = n + 1;
            r = 0;
            arg0->data[n] = v;
            arg0->size += 1;
        }
    }
    if (r != 0) {
        fn_800F21E4((s32)arg0, 0x80, 3);
        return;
    }
    fn_800F2194((s32)arg0);
}
#pragma pop
void fn_800F278C(s32 arg0) {
    u8 sp14[0x800];
    u32 sp10;
    u32 spC;
    u16 spA;
    u8 sp9;
    u8 sp8;
    s32 r;
    s32 r5;

    if (*(u32 *)(arg0 + 8) != 8) {
        fn_800F21E4(arg0, 0x80, 2);
        return;
    }
    fn_800F1840((u32 *)arg0, 0);
    r = fn_800F1BC4((void *)arg0, &sp8);
    if (r == 0) {
        r = fn_800F1BC4((void *)arg0, &sp9);
    }
    if (r == 0) {
        r = fn_800F1BE8((void *)arg0, (u8 *)&spA);
    }
    if (r == 0) {
        r = fn_800F1C68((void *)arg0, (u8 *)&spC);
    }
    if (sp9 & 2) {
        fn_800F21E4(arg0, 0x80, 0x12);
        return;
    }
    if (spA > 0x800) {
        fn_800F21E4(arg0, 0x80, 0x11);
        return;
    }
    fn_800F20FC(arg0, 0x80, 0);
    if (r == 0) {
        sp10 = spA;
        r = fn_800F3B8C((s32)sp14, spC, &sp10, (sp9 & 8) ? 0 : 1, 1);
        spA = sp10;
        if (r == 0) {
            r = fn_800F19A0((void *)arg0, spA);
        }
        if (r == 0) {
            r = fn_800F1870((void *)arg0, sp14, sp10);
        }
    }
    if (r != 0) {
        switch (r) {
        case 0x700: r5 = 0x13; break;
        case 0x702: r5 = 0x15; break;
        case 0x704: r5 = 0x21; break;
        case 0x705: r5 = 0x22; break;
        case 0x706: r5 = 0x20; break;
        default: r5 = 3; break;
        }
        fn_800F21E4(arg0, 0x80, r5);
    } else {
        fn_800F2194(arg0);
    }
}
#pragma peephole off
void fn_800F2974(s32 arg0) {
    u8 sp14[0x7fc];
    u32 sp10;
    u32 spC;
    u16 spA;
    u8 sp9;
    u8 sp8;
    s32 r;
    s32 r5;

    if (*(u32 *)(arg0 + 8) <= 8) {
        fn_800F21E4(arg0, 0x80, 2);
        return;
    }
    fn_800F1840((u32 *)arg0, 0);
    r = fn_800F1BC4((void *)arg0, &sp8);
    if (r == 0) {
        r = fn_800F1BC4((void *)arg0, &sp9);
    }
    if (r == 0) {
        r = fn_800F1BE8((void *)arg0, (u8 *)&spA);
    }
    if (r == 0) {
        r = fn_800F1C68((void *)arg0, (u8 *)&spC);
    }
    if (sp9 & 2) {
        fn_800F21E4(arg0, 0x80, 0x12);
        return;
    }
    if (*(u32 *)(arg0 + 8) != spA + 8 || spA > 0x800) {
        fn_800F21E4(arg0, 0x80, 0x11);
        return;
    }
    if (r == 0) {
        sp10 = spA;
        r = fn_800F1914((Buf800F2 *)arg0, sp14, sp10);
        if (r == 0) {
            r = fn_800F3B8C((s32)sp14, spC, &sp10, (sp9 & 8) ? 0 : 1, 0);
        }
        spA = sp10;
    }
    if (r == 0) {
        fn_800F20FC(arg0, 0x80, 0);
    }
    if (r == 0) {
        r = fn_800F19A0((void *)arg0, spA);
    }
    if (r != 0) {
        switch (r) {
        case 0x700: r5 = 0x13; break;
        case 0x702: r5 = 0x15; break;
        case 0x704: r5 = 0x21; break;
        case 0x705: r5 = 0x22; break;
        case 0x706: r5 = 0x20; break;
        default: r5 = 3; break;
        }
        fn_800F21E4(arg0, 0x80, r5);
    } else {
        fn_800F2194(arg0);
    }
}
#pragma peephole reset
extern s32 fn_800F3D3C(s32 first, u32 last, void *buf, s32 *size, s32 write);
extern s32 fn_800F3E38(u32 first, u32 last, Buf800F *buf, s32 *size, s32 write);
extern s32 fn_800F3F80(u32 first, u32 last, void *buf, s32 *size, s32 write);
extern s32 fn_800F40F8(u32 first, u32 last, Buf800F *buf, s32 *size, s32 write);
#pragma peephole off
void fn_800F2B70(s32 arg0) {
    u32 sp10;
    u16 spC;
    u16 spA;
    u8 sp9;
    u8 sp8;
    s32 r;
    s32 r5;

    if (*(u32 *)(arg0 + 8) != 6) {
        fn_800F21E4(arg0, 0x80, 2);
        return;
    }
    fn_800F1840((u32 *)arg0, 0);
    r = fn_800F1BC4((void *)arg0, &sp8);
    if (r == 0) {
        r = fn_800F1BC4((void *)arg0, &sp9);
    }
    if (r == 0) {
        r = fn_800F1BE8((void *)arg0, (u8 *)&spA);
    }
    if (r == 0) {
        r = fn_800F1BE8((void *)arg0, (u8 *)&spC);
    }
    if (spA > spC) {
        fn_800F21E4(arg0, 0x80, 0x14);
        return;
    }
    if (r == 0) {
        fn_800F20FC(arg0, 0x80, 0);
    }
    switch (sp9 & 7) {
    case 0: r = fn_800F3D3C(spA, spC, (void *)arg0, (s32 *)&sp10, 1); break;
    case 1: r = fn_800F3E38(spA, spC, (Buf800F *)arg0, (s32 *)&sp10, 1); break;
    case 2: r = fn_800F3F80(spA, spC, (void *)arg0, (s32 *)&sp10, 1); break;
    case 3: r = fn_800F40F8(spA, spC, (Buf800F *)arg0, (s32 *)&sp10, 1); break;
    default: r = 0x703; break;
    }
    if (r != 0) {
        switch (r) {
        case 0x701: r5 = 0x14; break;
        case 0x702: r5 = 0x15; break;
        case 0x703: r5 = 0x12; break;
        case 0x704: r5 = 0x21; break;
        case 0x705: r5 = 0x22; break;
        case 0x706: r5 = 0x20; break;
        default: r5 = 3; break;
        }
        fn_800F21E4(arg0, 0x80, r5);
    } else {
        fn_800F2194(arg0);
    }
}
#pragma peephole off
void fn_800F2D74(s32 arg0) {
    s32 sp10;
    u16 spC;
    u16 spA;
    u8 sp9;
    u8 sp8;
    s32 r;
    s32 r2;

    if (*(u32 *)(arg0 + 8) <= 6) {
        fn_800F21E4(arg0, 0x80, 2);
        return;
    }
    fn_800F1840((u32 *)arg0, 0);
    r = fn_800F1BC4((void *)arg0, &sp8);
    if (r == 0) {
        r = fn_800F1BC4((void *)arg0, &sp9);
    }
    if (r == 0) {
        r = fn_800F1BE8((void *)arg0, (u8 *)&spA);
    }
    if (r == 0) {
        r = fn_800F1BE8((void *)arg0, (u8 *)&spC);
    }
    if (spA > spC) {
        fn_800F21E4(arg0, 0x80, 0x14);
        return;
    }
    switch (sp9) {
    case 0: r2 = fn_800F3D3C(spA, spC, (void *)arg0, &sp10, 0); break;
    case 1: r2 = fn_800F3E38(spA, spC, (Buf800F *)arg0, &sp10, 0); break;
    case 2: r2 = fn_800F3F80(spA, spC, (void *)arg0, &sp10, 0); break;
    case 3: r2 = fn_800F40F8(spA, spC, (Buf800F *)arg0, &sp10, 0); break;
    default: r2 = 0x703; break;
    }
    if (r2 == 0) {
        fn_800F20FC(arg0, 0x80, 0);
    }
    if (r2 != 0) {
        s32 r5;
        switch (r2) {
        case 0x701: r5 = 0x14; break;
        case 0x702: r5 = 0x15; break;
        case 0x703: r5 = 0x12; break;
        case 0x704: r5 = 0x21; break;
        case 0x705: r5 = 0x22; break;
        case 0x706: r5 = 0x20; break;
        case 0x302: r5 = 2; break;
        default: r5 = 3; break;
        }
        fn_800F21E4(arg0, 0x80, r5);
    } else {
        fn_800F2194(arg0);
    }
}
#pragma peephole reset
extern s32 fn_800F4C40();
#pragma peephole reset
void fn_800F2F7C(s32 arg0) {
    struct { u8 a; u8 b; u32 c; u32 d; } s;
    s32 r;
    s32 r5;

    if (*(u32 *)(arg0 + 8) != 0xA) {
        fn_800F21E4(arg0, 0x80, 2);
        return;
    }
    fn_800F1840((u32 *)arg0, 0);
    r = fn_800F1BC4((void *)arg0, &s.a);
    if (r == 0) {
        r = fn_800F1BC4((void *)arg0, &s.b);
    }
    if (r == 0) {
        r = fn_800F1C68((void *)arg0, (u8 *)&s.c);
    }
    if (r == 0) {
        r = fn_800F1C68((void *)arg0, (u8 *)&s.d);
    }
    if (s.c > s.d) {
        fn_800F21E4(arg0, 0x80, 0x13);
        return;
    }
    if (r == 0) {
        r = fn_800F4C40(s.b);
    }
    if (r == 0) {
        fn_800F20FC(arg0, 0x80, 0);
    }
    if (r != 0) {
        if (r == 0x703) {
            r5 = 0x12;
        } else {
            r5 = 3;
        }
        fn_800F21E4(arg0, 0x80, r5);
    } else {
        fn_800F2194(arg0);
    }
}
#pragma peephole off
extern s32 fn_800F5594(void);
#pragma peephole reset
void fn_800F30B4(s32 arg0) {
    s32 fn_800F21E4(s32, s32, s32);
    s32 fn_800F4C7C();
    void fn_800F593C();
    if (fn_800F4C7C() == 0) {
        fn_800F21E4(arg0, 0x80, 0x16);
        return;
    }
    if (fn_800F21E4(arg0, 0x80, 0) == 0) {
        fn_800F593C();
    }
}
#pragma peephole off
extern s32 fn_800F4AB4(s32, s32);
extern s32 fn_800F4AF8(u32, u32, s32);
extern u32 fn_800F4B40(void);
#pragma push
#pragma peephole on
void fn_800F3118(s32 arg0) {
    s32 r;
    u8 b[3];
    u32 w[2];
    u32 t;

    if (*(u32 *)(arg0 + 8) < 3) {
        fn_800F21E4(arg0, 0x80, 2);
        return;
    }
    fn_800F1840((u32 *)arg0, 0);
    r = fn_800F1BC4((void *)arg0, &b[0]);
    if (r == 0) {
        r = fn_800F1BC4((void *)arg0, &b[1]);
    }
    switch (b[1]) {
    case 0:
    case 0x10:
        if (r == 0) {
            fn_800F1BC4((void *)arg0, &b[2]);
        }
        if (b[2] < 1) {
            fn_800F21E4(arg0, 0x80, 0x11);
            return;
        }
        break;
    case 1:
    case 0x11:
        if (*(u32 *)(arg0 + 8) != 0xA) {
            fn_800F21E4(arg0, 0x80, 2);
            return;
        }
        if (r == 0) {
            r = fn_800F1C68((void *)arg0, (u8 *)&w[0]);
        }
        if (r == 0) {
            fn_800F1C68((void *)arg0, (u8 *)&w[1]);
        }
        t = fn_800F4B40();
        if (t < w[0] || t > w[1]) {
            fn_800F21E4(arg0, 0x80, 0x11);
            return;
        }
        break;
    default:
        fn_800F21E4(arg0, 0x80, 0x12);
        return;
    }
    if (fn_800F4C7C() == 0) {
        fn_800F21E4(arg0, 0x80, 0x16);
        return;
    }
    if (fn_800F21E4(arg0, 0x80, 0) != 0) {
        return;
    }
    switch (b[1]) {
    case 0:
    case 0x10:
        fn_800F4AB4(b[2], b[1] == 0x10);
        break;
    case 1:
    case 0x11:
        fn_800F4AF8(w[0], w[1], b[1] == 0x11);
        break;
    }
}
#pragma pop
void fn_800F331C(s32 arg0) {
    s32 r5;
    switch (fn_800F4C9C()) {
    case 0: r5 = 0; break;
    case 0x704: r5 = 0x21; break;
    case 0x705: r5 = 0x22; break;
    case 0x706: r5 = 0x20; break;
    default: r5 = 1; break;
    }
    fn_800F21E4(arg0, 0x80, r5);
}
#pragma scheduling reset
s32 fn_800F33A0(u32 arg0, s32 arg1, u32 *arg2, u8 *arg3, s32 arg4, s32 arg5) {
    u8 sp8;
    u16 spA;
    s32 spC;
    FnBuf *sp10;
    s32 sp14;
    s32 err;
    s32 done;
    s32 off;
    FnBuf *p;
    s32 flag;
    u32 len;

    if (arg1 == 0 || *arg2 == 0) {
        return 2;
    }
    *arg3 = 0;
    done = 0;
    off = 0;
    err = 0;
    while (done == 0 && off < *arg2 && err == 0 && *arg3 == 0) {
        u32 rem = *arg2 - off;
        if (rem > 0x800) {
            len = 0x800;
        } else {
            len = rem;
        }
        err = fn_800F16D0(&spC, (void **)&sp10);
        if (err == 0) {
            s32 r;
            if (sp10->unkC >= 0x880) {
                r = 0x301;
            } else {
                u8 c = arg5 ? 0xD1 : 0xD0;
                r = 0;
                sp10->data[sp10->unkC++] = c;
                sp10->unk8++;
            }
            err = r;
        }
        if (err == 0) {
            err = fn_800F19F4((void *)sp10, arg0);
        }
        if (err == 0) {
            err = fn_800F19A0((void *)sp10, len);
        }
        if (arg5 == 0 && err == 0) {
            err = fn_800F1AE0((void *)sp10, (u8 *)arg1 + off, len);
        }
        if (err == 0) {
            if (arg4 != 0) {
                flag = 0;
                spA = 0;
                sp8 = 0;
                if (arg5 != 0 && arg0 == 0) {
                    flag = 1;
                }
                err = fn_800F3678(sp10, &sp14, 5, 3, flag == 0);
                if (err == 0) {
                    p = fn_800F176C(sp14);
                    fn_800F1840((u32 *)p, 2);
                }
                if (err == 0) {
                    err = fn_800F1BC4((void *)p, &sp8);
                }
                if (err == 0) {
                    err = fn_800F1BE8((void *)p, (u8 *)&spA);
                }
                if (arg5 != 0 && err == 0) {
                    if (p->unk8 != (u32)(spA + 5)) {
                        spA = p->unk8 - 5;
                        if (sp8 == 0) {
                            sp8 = 1;
                        }
                    }
                    if (spA <= len) {
                        err = fn_800F1DA8((void *)p, (u8 *)arg1 + off, spA);
                    }
                }
                if (spA != len) {
                    if ((arg5 == 0 || spA >= len) && sp8 == 0) {
                        sp8 = 1;
                    }
                    len = spA;
                    done = 1;
                }
                *arg3 = sp8;
                fn_800F1798(sp14);
            } else {
                err = fn_800F1628((s32 *)sp10);
            }
        }
        fn_800F1798(spC);
        off += len;
    }
    *arg2 = off;
    return err;
}

#pragma peephole reset
s32 fn_800F3678(void *arg0, s32 *arg1, s32 arg2, s32 arg3, s32 arg4) {
    s32 r30;
    Buf800F2 *p;
    u32 i;
    s32 cnt;
    s32 r26;
    s32 temp;
    u8 sp8;
    u8 sp9;

    cnt = arg3 + 1;
    r30 = 0;
    r26 = 1;
    *arg1 = -1;
    while (cnt != 0 && *arg1 == -1 && r30 == 0) {
        r30 = fn_800F1628(arg0);
        if (r30 == 0) {
            if (arg4 != 0) {
                i = 0;
            }
            do {
                *arg1 = fn_800F1E98();
                temp = *arg1;
                if (temp == -1) {
                    if (arg4 == 0) continue;
                    i++;
                    if (i < 0x4C4B3EC) continue;
                }
                if (temp != -1) {
                    r26 = 0;
                    p = fn_800F176C(temp);
                    fn_800F1840((u32 *)p, 0);
                    r30 = fn_800F1BC4(p, &sp8);
                    if (r30 == 0 && sp8 < 0x80) {
                        fn_800F1FE4(*arg1);
                        *arg1 = -1;
                        continue;
                    }
                }
                break;
            } while (1);
            if (*arg1 != -1) {
                if (p->size < (u32)arg2) {
                    r26 = 1;
                }
                if (r30 == 0 && r26 == 0) {
                    r30 = fn_800F1BC4(p, &sp9);
                }
                if (r30 == 0 && r26 == 0 && (sp8 != 0x80 || sp9 != 0)) {
                    r26 = 1;
                }
                if (r30 != 0 || r26 != 0) {
                    fn_800F1798(*arg1);
                    *arg1 = -1;
                }
            }
        }
        cnt--;
    }
    if (*arg1 == -1) {
        r30 = 0x800;
    }
    return r30;
}
#pragma peephole off
s32 fn_800F381C(void *a) {
    return 0;
}

s32 fn_800F3824(void *a) {
    return 0;
}

s32 fn_800F382C(void *a) {
    return 0;
}

s32 fn_800F16D0(s32 *, void **);
void fn_800F1798(s32);
s32 fn_800F3678(void *, s32 *, s32, s32, s32);
void fn_800F4804(void *);
void fn_800F4894(void *);
s32 fn_800F3B8C(s32, s32, u32 *, s32, s32);
s32 fn_800F3B8C();
#pragma scheduling on
s32 fn_800F3834(u8 arg0) {
    s32 r;
    s32 err;
    u32 p;
    Buf *b;
    s32 sp10;
    Buf *spC;
    s32 sp8;

    r = fn_800F16D0(&sp8, &spC);
    if (r == 0) {
        b = spC;
        p = b->pos;
        if (p >= 0x880) {
            err = 0x301;
        } else {
            b->pos = p + 1;
            err = 0;
            b->data[p] = arg0;
            b->cnt++;
        }
        if (err == 0) {
            if (arg0 == 0x90) {
                fn_800F4804(spC);
            } else {
                fn_800F4894(spC);
            }
        }
        r = fn_800F3678(spC, &sp10, 2, 3, 1);
        if (r == 0) {
            fn_800F1798(sp10);
        }
        fn_800F1798(sp8);
    }
    return r;
}
#pragma scheduling reset
void fn_800F390C(u32 addr, s32 len) {
    u32 p = addr & 0xFFFFFFF1;
    s32 n = len + (addr - p);
    do {
        __dcbst((void *)p, 0);
        __dcbf((void *)p, 0);
        __sync();
        __icbi((void *)p, 0);
        p += 8;
        n -= 8;
    } while (n >= 0);
    __isync();
}

#pragma peephole reset
void fn_800F3944(void *dst, int val, unsigned long n) {
    unsigned char *cp = (unsigned char *)dst - 1;
    unsigned long v = (unsigned char)val;
    unsigned long i;
    unsigned long *lp;

    if (n >= 32) {
        i = (~(unsigned long)cp) & 3;
        if (i) {
            n -= i;
            do {
                *++cp = v;
            } while (--i);
        }
        if (v) {
            v |= v << 24 | v << 16 | v << 8;
        }
        lp = (unsigned long *)(cp - 3);
        i = n >> 5;
        if (i) {
            do {
                *++lp = v;
                *++lp = v;
                *++lp = v;
                *++lp = v;
                *++lp = v;
                *++lp = v;
                *++lp = v;
                *++lp = v;
            } while (--i);
        }
        i = (n & 31) >> 2;
        if (i) {
            do {
                *++lp = v;
            } while (--i);
        }
        cp = (unsigned char *)lp + 3;
        n &= 3;
    }
    if (n) {
        do {
            *++cp = v;
        } while (--n);
    }
}
#pragma peephole off
s32 fn_800F3A08(void) {
    return M2C_ERROR(/* unknown instruction: mfmsr $r3 */);
}

#pragma peephole reset
s32 fn_800F3A18(u32 addr, u32 size, u8 type) {
    u32 last = size + addr;
    s32 i;
    s32 ret;
    last--;
    ret = 0x700;
    if (last < addr) {
        return 0x700;
    }
    for (i = 0; i < 1; i++) {
        if (addr <= lbl_8017B030[i].end && last >= lbl_8017B030[i].start) {
            if ((type == 0 && lbl_8017B030[i].flagA == 0) || (type == 1 && lbl_8017B030[i].flagB == 0)) {
                ret = 0x700;
                break;
            }
            ret = 0;
            if (addr < lbl_8017B030[i].start) {
                ret = fn_800F3A18(addr, lbl_8017B030[i].start - addr, type);
            }
            if (ret == 0 && last > lbl_8017B030[i].end) {
                ret = fn_800F3A18(lbl_8017B030[i].end, last - lbl_8017B030[i].end, type);
            }
            break;
        }
    }
    return ret;
}
#pragma peephole off
void fn_800F3B50(u8 *dst, u8 *src, s32 n, s32 a, s32 b) {
    s32 i;
    for (i = 0; i != n; i++) {
        dst[i] = src[i];
    }
}

#pragma peephole off
s32 fn_800F3B8C(s32 arg0, s32 arg1, u32 *arg2, s32 arg3, s32 arg4) {
    extern u32 fn_800F5098();
    extern s32 fn_800F3A18(u32, u32, s32);
    extern void fn_800F3B50();
    extern void fn_800F390C();
    TRKExcStatus_t saved;
    u32 tmp;
    s32 err;
    s32 flags;
    s32 mask;
    u8 *flag;

    saved = gTRKExceptionStatus_8019E69C;
    flag = &((u8 *)&gTRKExceptionStatus_8019E69C)[0xD];
    err = 0;
    *flag = err;
    tmp = fn_800F5098(arg1);
    if (arg4 == 0) {
        err = 1;
    }
    err = fn_800F3A18(tmp, *arg2, err);
    if (err != 0) {
        *arg2 = 0;
    } else {
        flags = fn_800F3A08();
        mask = flags | (gTRKCPUState[0x1F8 / 4] & 0x10);
        if (arg4 != 0) {
            fn_800F3B50(arg0, tmp, *arg2, flags);
        } else {
            fn_800F3B50(tmp, arg0, *arg2, mask, flags);
            fn_800F390C(tmp, *arg2);
            if (arg1 != tmp) {
                fn_800F390C(arg1, *arg2);
            }
        }
    }
    if (*flag != 0) {
        *arg2 = 0;
        err = 0x702;
    }
    gTRKExceptionStatus_8019E69C = saved;
    return err;
}

#pragma peephole reset
s32 fn_800F3B8C(s32, s32, u32 *, s32, s32);
s32 fn_800F3B8C(s32 a, s32 b, u32 *p, s32 c, s32 d);
#pragma peephole reset
s32 fn_800F3CF0(s32 a, s32 b) {
    u32 sp8 = 4;
    s32 r = fn_800F3B8C(a, b, &sp8, 0, 1);
    if (r == 0 && sp8 != 4) {
        return 0x700;
    }
    return r;
}
#pragma peephole off

#pragma peephole reset
s32 fn_800F3D3C(s32 first, u32 last, void *buf, s32 *size, s32 write) {
    s32 err;
    u8 *flag;
    if (last > 0x24) {
        return 0x701;
    }
    {
        TRKExcStatus_t saved = gTRKExceptionStatus_8019E69C;
        s32 count = last - first + 1;
        u32 *regs = &gTRKCPUState[first];
        flag = &((u8 *)&gTRKExceptionStatus_8019E69C)[0xD];
        *flag = 0;
        *size = count * 4;
        if (write != 0) {
            err = fn_800F1B48(buf, regs, count);
        } else {
            err = fn_800F1E1C(buf, regs, count);
        }
        if (*flag != 0) {
            *size = 0;
            err = 0x702;
        }
        gTRKExceptionStatus_8019E69C = saved;
    }
    return err;
}
#pragma peephole off
s32 fn_800F4DEC(void *, u32, s32);
#pragma optimization_level 1
s32 fn_800F3E38(u32 first, u32 last, Buf800F *buf, s32 *size, s32 write) {
    TRKExcStatus_t saved;
    u64 val;
    s32 err;
    u32 i;
    u8 *flag;

    if (last > 0x21) {
        return 0x701;
    }
    saved = gTRKExceptionStatus_8019E69C;
    flag = &((u8 *)&gTRKExceptionStatus_8019E69C)[0xD];
    *flag = 0;
    fn_800F3A10(fn_800F3A08() | 0x2000);
    *size = 0;
    err = 0;
    for (i = first; i <= last && err == 0; i++) {
        if (write != 0) {
            fn_800F4DEC(&val, i, write);
            err = fn_800F1A58(buf, val);
        } else {
            fn_800F1CF8((Buf800F2 *)buf, (u8 *)&val);
            err = fn_800F4DEC(&val, i, write);
        }
        *size += 8;
    }
    if (*flag != 0) {
        *size = 0;
        err = 0x702;
    }
    gTRKExceptionStatus_8019E69C = saved;
    return err;
}
#pragma optimization_level reset
extern u8 lbl_8019E690[];
s32 fn_800F3F80(u32 first, u32 last, void *buf, s32 *size, s32 write) {
    TRKExcStatus_t saved;
    s32 count;
    s32 err;
    u8 *regs;
    u8 *flag;

    if (last > 0x60) {
        return 0x701;
    }
    saved = gTRKExceptionStatus_8019E69C;
    flag = &((u8 *)&gTRKExceptionStatus_8019E69C)[0xD];
    *flag = 0;
    *size = 0;
    if (first <= last) {
        count = last - first + 1;
        *size += count * 4;
        regs = (u8 *)gTRKCPUState + first * 4 + 0x1A8;
        if (write != 0) {
            err = fn_800F1B48(buf, (u32 *)regs, count);
        } else {
            if (regs <= (u8 *)gTRKCPUState + 0x1EC && regs + (count * 4 - 4) >= (u8 *)gTRKCPUState + 0x1E8) {
                lbl_8019E690[0] = 1;
            }
            if (regs <= (u8 *)gTRKCPUState + 0x278 && regs + (count * 4 - 4) >= (u8 *)gTRKCPUState + 0x278) {
                lbl_8019E690[1] = 1;
            }
            err = fn_800F1E1C(buf, (u32 *)regs, count);
        }
    }
    if (*flag != 0) {
        *size = 0;
        err = 0x702;
    }
    gTRKExceptionStatus_8019E69C = saved;
    return err;
}

void fn_800F4CC4(s32 arg0, u32 arg1, s32 arg2);
s32 fn_800F4D74(s32 arg0, u32 arg1, s32 arg2);
#pragma optimization_level 1
s32 fn_800F40F8(u32 first, u32 last, Buf800F *buf, s32 *size, s32 write) {
    s32 sp8;
    TRKExcStatus_t saved;
    s32 val[2];
    u8 *flag;
    u32 i;
    s32 err;

    if (last > 0x1F) {
        return 0x701;
    }
    saved = gTRKExceptionStatus_8019E69C;
    flag = &((u8 *)&gTRKExceptionStatus_8019E69C)[0xD];
    *flag = 0;
    fn_800F4CC4((s32)&sp8, 0x398, 1);
    sp8 |= 0xA0000000;
    fn_800F4CC4((s32)&sp8, 0x398, 0);
    sp8 = 0;
    fn_800F4CC4((s32)&sp8, 0x390, 0);
    *size = 0;
    i = first;
    err = 0;
    while (i <= last && err == 0) {
        if (write != 0) {
            fn_800F4D74((s32)val, i, write);
            err = fn_800F1A58(buf, *(u64 *)val);
        } else {
            fn_800F1CF8((Buf800F2 *)buf, (u8 *)val);
            err = fn_800F4D74((s32)val, i, write);
        }
        i++;
        *size += 8;
    }
    if (*flag != 0) {
        *size = 0;
        err = 0x702;
    }
    gTRKExceptionStatus_8019E69C = saved;
    return err;
}
#pragma optimization_level reset
s32 fn_800F4274(void *arg0) {
    M2C_FIELD(arg0, s8 *, 0) = 0;
    M2C_FIELD(arg0, s8 *, 1) = 8;
    M2C_FIELD(arg0, s8 *, 2) = 1;
    M2C_FIELD(arg0, s8 *, 3) = 0xA;
    return 0;
}

s32 fn_800F429C(u8 *p) {
    p[0] = 0x7A;
    p[1] = 0;
    p[2] = 0x4F;
    p[3] = 7;
    p[4] = 0;
    p[5] = 0;
    p[6] = 0;
    p[7] = 0;
    p[8] = 0;
    p[9] = 0;
    p[0xA] = 0;
    p[0xB] = 0;
    p[0xC] = 0;
    p[0xD] = 0;
    p[0xE] = 0;
    p[0xF] = 0;
    p[0x10] = 1;
    p[0x11] = 0;
    p[0x12] = 3;
    p[0x13] = 0;
    p[0x14] = 0;
    p[0x15] = 0;
    p[0x16] = 0;
    p[0x17] = 0;
    p[0x18] = 0;
    p[0x19] = 0;
    p[0x1A] = 3;
    p[0x1B] = 0;
    p[0x1C] = 0;
    p[0x1D] = 0;
    p[0x1E] = 0;
    p[0x1F] = 0x80;
    return 0;
}

#pragma optimization_level 1
s32 fn_800F4340(u8 *arg0) {
    arg0[0] = 0;
    arg0[1] = fn_800F5594();
    arg0[2] = lbl_801CDE20[0];
    arg0[3] = 4;
    arg0[4] = 8;
    arg0[5] = 4;
    arg0[6] = 8;
    return 0;
}

void TRKInterruptHandler(void) {
}

#pragma optimization_level reset
extern u32 gTRKState[];
s32 fn_800F1378(void *);
s32 fn_800F3CF0();
#pragma peephole reset
void TRKPostInterruptEvent(void) {
    u8 evt[12];
    s32 sp8;
    s8 type;
    s32 *p = (s32 *)&gTRKState[0x9c / 4];

    if (*p != 0) {
        *p = 0;
        return;
    }
    switch ((u16)gTRKCPUState[0x2f8 / 4]) {
    case 0x700:
    case 0xd00:
        fn_800F3CF0(&sp8, gTRKCPUState[0x80 / 4]);
        if (sp8 == 0x0fe00000) {
            type = 5;
        } else {
            type = 3;
        }
        break;
    default:
        type = 4;
        break;
    }
    fn_800F1458(evt, type);
    fn_800F1378(evt);
}
#pragma scheduling off
s32 TRKTargetInterrupt(u8 *arg0) {
    extern s32 fn_800F4A4C(void);
    s32 ret = 0;
    switch (*arg0) {
    case 3:
    case 4:
        if (fn_800F4A4C() == 0) {
            fn_800F4C8C(1);
            ret = fn_800F3834(0x90);
        }
        break;
    }
    return ret;
}
#pragma scheduling reset
s32 fn_800F19F4();
void fn_800F390C();
extern u8 lbl_801CF890[];
#pragma peephole reset
void fn_800F4804(void *arg0) {
    s32 sp8;
    s32 r;

    r = fn_800F19F4(arg0, gTRKCPUState[0x80 / 4]);
    if (r == 0) {
        r = fn_800F3CF0(&sp8, gTRKCPUState[0x80 / 4]);
    }
    if (r == 0) {
        r = fn_800F19F4(arg0, sp8);
    }
    if (r == 0) {
        fn_800F19A0(arg0, (u16)gTRKCPUState[0x2F8 / 4]);
    }
}
#pragma peephole off
void fn_800F4894(void *arg0) {
    s32 sp8;
    s32 r;

    r = fn_800F19F4(arg0, gTRKExceptionStatus_8019E69C.a);
    if (r == 0) {
        r = fn_800F3CF0(&sp8, gTRKExceptionStatus_8019E69C.a);
    }
    if (r == 0) {
        r = fn_800F19F4(arg0, sp8);
    }
    if (r == 0) {
        fn_800F19A0(arg0, *(u16 *)((u8 *)&gTRKExceptionStatus_8019E69C + 8));
    }
}
#pragma peephole off
#pragma scheduling reset

s32 fn_800F491C(s32 arg0) {
    if (arg0 != 0) {
        gTRKCPUState[0x1F8 / 4] |= 0x400;
    } else {
        gTRKCPUState[0x1F8 / 4] &= ~0x400;
    }
    return 0;
}

s32 fn_800F4958(void) {
    s32 ret = 1;
    if (lbl_8019E6AC.active != 0 && (u16)gTRKCPUState[0x2f8 / 4] == 0xD00) {
        switch (lbl_8019E6AC.mode) {
        case 0:
            if (lbl_8019E6AC.count != 0) {
                ret = 0;
            }
            break;
        case 1:
            if (gTRKCPUState[0x80 / 4] >= lbl_8019E6AC.lo && gTRKCPUState[0x80 / 4] <= lbl_8019E6AC.hi) {
                ret = 0;
            }
            break;
        }
    }
    return ret;
}

#pragma peephole reset
s32 fn_800F49DC(void) {
    lbl_8019E6AC.active = 1;
    fn_800F491C(1);
    if (lbl_8019E6AC.mode == 0 || lbl_8019E6AC.mode == 0x10) {
        lbl_8019E6AC.count--;
    }
    fn_800F4C8C(0);
    return 0;
}
#pragma scheduling off
s32 fn_800F4A4C(void) {
    if (lbl_8019E6AC.active != 0) {
        fn_800F491C(0);
        if (fn_800F4958() != 0) {
            lbl_8019E6AC.active = 0;
        } else {
            fn_800F49DC();
        }
    }
    return lbl_8019E6AC.active;
}
#pragma scheduling reset
s32 fn_800F4AB4(s32 arg0, s32 arg1) {
    s32 fn_800F49DC();
    if (arg1 != 0) {
        return 0x703;
    }
    lbl_8019E6AC.mode = 0;
    lbl_8019E6AC.count = arg0;
    return fn_800F49DC();
}
#pragma scheduling reset
s32 fn_800F4AF8(u32 arg0, u32 arg1, s32 arg2) {
    if (arg2 != 0) {
        return 0x703;
    }
    lbl_8019E6AC.mode = 1;
    lbl_8019E6AC.lo = arg0;
    lbl_8019E6AC.hi = arg1;
    return fn_800F49DC();
}
#pragma scheduling reset
u32 fn_800F4B40(void) {
    return gTRKCPUState[0x80 / 4];
}

#pragma scheduling off
int fn_800F4B50(void) {
    u8 spC[8];
    u8 sp8;
    s32 r29;
    u32 *p28;
    u8 cmd = gTRKCPUState[3];

    if (cmd != 0xD1 && cmd != 0xD0) {
        fn_800F1458(spC, 4);
        fn_800F1378(spC);
        return 0;
    }
    p28 = (u32 *)gTRKCPUState[5];
    r29 = fn_800F33A0((u8)gTRKCPUState[4], gTRKCPUState[6], p28, &sp8, 1, cmd == 0xD1);
    if (sp8 == 0 && r29 != 0) {
        sp8 = 1;
    }
    gTRKCPUState[3] = sp8;
    if (cmd == 0xD1) {
        fn_800F390C(gTRKCPUState[6], *p28);
    }
    gTRKCPUState[0x80 / 4] += 4;
    return r29;
}
#pragma scheduling reset
int fn_800F4B50_tmp(void) {
    u8 sp8;
    u8 spC[4];
    u32 *p28;
    s32 r29;
    u8 cmd = gTRKCPUState[3];

    if (cmd != 0xD1 && cmd != 0xD0) {
        fn_800F1458(spC, 4);
        fn_800F1378(spC);
        return;
    }
    p28 = (u32 *)gTRKCPUState[5];
    r29 = fn_800F33A0((u8)gTRKCPUState[4], gTRKCPUState[6], p28, &sp8, 1, cmd == 0xD1);
    if (sp8 == 0 && r29 != 0) {
        sp8 = 1;
    }
    gTRKCPUState[3] = sp8;
    if (cmd == 0xD1) {
        fn_800F390C(gTRKCPUState[6], *p28);
    }
    gTRKCPUState[0x80 / 4] += 4;
}

#pragma peephole reset
s32 fn_800F4C40(u32 arg0, u32 arg1, u32 arg2) {
    void fn_800F390C(u32, u32);
    if (arg1 < arg2) {
        fn_800F390C(arg1, arg2 - arg1);
        return 0;
    }
    return 0x700;
}
#pragma peephole off
int fn_800F4C7C(void) {
    return *(int *)((char *)gTRKState + 0x98);
}

void fn_800F4C8C(s32 arg0) {
    *(s32 *)((char *)gTRKState + 0x98) = arg0;
}

#pragma peephole reset
int fn_800F4C9C() {
    fn_800F4C8C(1);
    return 0;
}
#pragma peephole off
extern TRKInsn5 lbl_8017B040;
int fn_800F4F6C();
#pragma peephole reset
void fn_800F4CC4(s32 arg0, u32 arg1, s32 arg2) {
    TRKInsn5 buf = lbl_8017B040;
    if (arg2 != 0) {
        buf.w[0] = ((arg1 & 0xFE0) << 6) | 0x7C800000 | ((arg1 & 0x1F) << 16) | 0x2A6;
        buf.w[1] = 0x90830000;
    } else {
        buf.w[0] = 0x80830000;
        buf.w[1] = ((arg1 & 0xFE0) << 6) | 0x7C800000 | ((arg1 & 0x1F) << 16) | 0x3A6;
    }
    fn_800F4F6C(arg0, buf.w);
}
#pragma peephole off
extern TRKInsn5 lbl_8017B054;
#pragma peephole off
s32 fn_800F4D74(s32 arg0, u32 arg1, s32 arg2) {
    TRKInsn5 buf = lbl_8017B054;
    buf.w[0] = (arg1 << 21) | (arg2 != 0 ? 0xF0030000 : 0xE0030000);
    return fn_800F4F6C(arg0, &buf, arg2);
}
#pragma peephole reset
extern s32 lbl_8017B068[5];
extern TRKInsn5 lbl_8017B068x;
int fn_800F4F6C(void *arg0, u32 *arg1, s32 arg2);
s32 fn_800F4DEC(void *p, u32 arg1, s32 arg2) {
    u32 *arg0 = p;
    TRKInsn5 sp = *(TRKInsn5 *)lbl_8017B068;
    s32 r;
    if (arg1 < 0x20U) {
        if (arg2 != 0) {
            sp.w[0] = (arg1 << 0x15) | 0xD8030000;
        } else {
            sp.w[0] = (arg1 << 0x15) | 0xC8030000;
        }
        return fn_800F4F6C(p, sp.w, arg2);
    }
    if (arg1 == 0x20) {
        if (arg2 != 0) {
            sp.w[0] = 0xD8240000;
            sp.w[1] = 0xFC20048E;
            sp.w[2] = 0xD8230000;
            sp.w[3] = 0xC8240000;
        } else {
            sp.w[0] = 0xD8240000;
            sp.w[1] = 0xC8230000;
            sp.w[2] = 0xFDFE0D8E;
            sp.w[3] = 0xC8240000;
        }
        r = fn_800F4F6C(p, sp.w, arg2);
        *(u64 *)arg0 &= 0xFFFFFFFF;
        return r;
    }
    if (arg1 == 0x21) {
        if (arg2 == 0) {
            arg0[0] = arg0[1];
        }
        fn_800F4CC4((s32)arg0, 0x3FE, arg2);
        if (arg2 != 0) {
            arg0[1] = arg0[0] & ~0;
            arg0[0] = 0 & 0;
        }
    }
    return 0;
}

#pragma peephole off
#pragma scheduling on
int fn_800F4F6C(void *arg0, u32 *arg1, s32 arg2) {
    arg1[4] = 0x4E800020;
    fn_800F390C(arg1, 0x14);
    ((void (*)(void *, void *))arg1)(arg0, lbl_801CF890);
    return 0;
}
#pragma scheduling reset
#pragma peephole reset
void TRKTargetSetInputPendingPtr(unsigned char *arg0) {
    *(unsigned char **)((char *)gTRKState + 0xA0) = arg0;
}

#pragma optimization_level 1
void EnableMetroTRKInterrupts(void) {
    extern void fn_800F57D0(void);
    fn_800F57D0();
}
#pragma optimization_level reset
u32 fn_800F5098(u32 arg0) {
    extern u32 lbl_801CFD78[];
    u32 base = lbl_801CFD78[0];
    if (arg0 >= base && arg0 < base + 0x4000 && (gTRKCPUState[0x238 / 4] & 3) != 0) {
        return arg0;
    }
    return (arg0 & 0x3FFFFFFF) | 0x80000000;
}

#pragma optimization_level 0
void fn_800F50E0(u32 arg0) {
    extern u8 gTRKInterruptVectorTable[];
    void fn_800F390C(u32, u32);
    void *t = (void *)fn_800F5098(arg0);
    fn_80003244(t, gTRKInterruptVectorTable + arg0, 0x100);
    fn_800F390C((u32)t, 0x100);
}
#pragma optimization_level reset
void fn_800F5140(void) {
    extern u32 lbl_8019E6C0[];
    s32 i;
    u32 mask = *(u32 *)fn_800F5098(0x44);
    for (i = 0; i <= 14; i++) {
        if (mask & (1 << i)) {
            fn_800F50E0(lbl_8019E6C0[i]);
        }
    }
}

#pragma scheduling off
s32 TRKInitializeTarget(void) {
    extern u32 gTRKState[];
    extern u32 lbl_801CFD78[];
    gTRKState[0x98 / 4] = 1;
    gTRKState[0x8C / 4] = fn_800F3A08();
    lbl_801CFD78[0] = 0xE0000000;
    return 0;
}
#pragma scheduling reset
void TRKSaveExtended1Block(void) {
}

void fn_800F53DC(void) {
    u8 temp_r3;

    temp_r3 = M2C_FIELD(&lbl_8019E690, u8 *, 0);
    M2C_FIELD(&lbl_8019E690, u8 *, 0) = 0U;
    M2C_FIELD(&lbl_8019E690, u8 *, 1) = 0U;
    if ((s32) temp_r3 != 0) {
        M2C_ERROR(/* unknown instruction: mttbl $r24 */);
        M2C_ERROR(/* unknown instruction: mttbu $r25 */);
    }
    M2C_ERROR(/* unknown instruction: mtspr GQR0, $r20 */);
    M2C_ERROR(/* unknown instruction: mtspr GQR1, $r21 */);
    M2C_ERROR(/* unknown instruction: mtspr GQR2, $r22 */);
    M2C_ERROR(/* unknown instruction: mtspr GQR3, $r23 */);
    M2C_ERROR(/* unknown instruction: mtspr GQR4, $r24 */);
    M2C_ERROR(/* unknown instruction: mtspr GQR5, $r25 */);
    M2C_ERROR(/* unknown instruction: mtspr GQR6, $r26 */);
    M2C_ERROR(/* unknown instruction: mtspr GQR7, $r27 */);
    M2C_ERROR(/* unknown instruction: mtspr HID2, $r28 */);
    M2C_ERROR(/* unknown instruction: mtspr DMA_U, $r30 */);
    M2C_ERROR(/* unknown instruction: mtspr DMA_L, $r31 */);
    M2C_ERROR(/* unknown instruction: mtspr DABR, $r19 */);
    M2C_ERROR(/* unknown instruction: mtspr PMC1, $r20 */);
    M2C_ERROR(/* unknown instruction: mtspr PMC2, $r21 */);
    M2C_ERROR(/* unknown instruction: mtspr PMC3, $r22 */);
    M2C_ERROR(/* unknown instruction: mtspr PMC4, $r23 */);
    M2C_ERROR(/* unknown instruction: mtspr SIA, $r24 */);
    M2C_ERROR(/* unknown instruction: mtspr MMCR0, $r25 */);
    M2C_ERROR(/* unknown instruction: mtspr MMCR1, $r26 */);
    M2C_ERROR(/* unknown instruction: mtspr THRM1, $r27 */);
    M2C_ERROR(/* unknown instruction: mtspr THRM2, $r28 */);
    M2C_ERROR(/* unknown instruction: mtspr THRM3, $r29 */);
    M2C_ERROR(/* unknown instruction: mtspr ICTC, $r30 */);
    M2C_ERROR(/* unknown instruction: mtspr L2CR, $r31 */);
    M2C_ERROR(/* unknown instruction: mtsr 0x0, $r16 */);
    M2C_ERROR(/* unknown instruction: mtsr 0x1, $r17 */);
    M2C_ERROR(/* unknown instruction: mtsr 0x2, $r18 */);
    M2C_ERROR(/* unknown instruction: mtsr 0x3, $r19 */);
    M2C_ERROR(/* unknown instruction: mtsr 0x4, $r20 */);
    M2C_ERROR(/* unknown instruction: mtsr 0x5, $r21 */);
    M2C_ERROR(/* unknown instruction: mtsr 0x6, $r22 */);
    M2C_ERROR(/* unknown instruction: mtsr 0x7, $r23 */);
    M2C_ERROR(/* unknown instruction: mtsr 0x8, $r24 */);
    M2C_ERROR(/* unknown instruction: mtsr 0x9, $r25 */);
    M2C_ERROR(/* unknown instruction: mtsr 0xa, $r26 */);
    M2C_ERROR(/* unknown instruction: mtsr 0xb, $r27 */);
    M2C_ERROR(/* unknown instruction: mtsr 0xc, $r28 */);
    M2C_ERROR(/* unknown instruction: mtsr 0xd, $r29 */);
    M2C_ERROR(/* unknown instruction: mtsr 0xe, $r30 */);
    M2C_ERROR(/* unknown instruction: mtsr 0xf, $r31 */);
    M2C_ERROR(/* unknown instruction: mtspr HID0, $r12 */);
    M2C_ERROR(/* unknown instruction: mtspr HID1, $r13 */);
    M2C_ERROR(/* unknown instruction: mtsrr1 $r14 */);
    M2C_ERROR(/* unknown instruction: mtspr PVR, $r15 */);
    M2C_ERROR(/* unknown instruction: mtibatu 0x0, $r16 */);
    M2C_ERROR(/* unknown instruction: mtibatl 0x0, $r17 */);
    M2C_ERROR(/* unknown instruction: mtibatu 0x1, $r18 */);
    M2C_ERROR(/* unknown instruction: mtibatl 0x1, $r19 */);
    M2C_ERROR(/* unknown instruction: mtibatu 0x2, $r20 */);
    M2C_ERROR(/* unknown instruction: mtibatl 0x2, $r21 */);
    M2C_ERROR(/* unknown instruction: mtibatu 0x3, $r22 */);
    M2C_ERROR(/* unknown instruction: mtibatl 0x3, $r23 */);
    M2C_ERROR(/* unknown instruction: mtdbatu 0x0, $r24 */);
    M2C_ERROR(/* unknown instruction: mtdbatl 0x0, $r25 */);
    M2C_ERROR(/* unknown instruction: mtdbatu 0x1, $r26 */);
    M2C_ERROR(/* unknown instruction: mtdbatl 0x1, $r27 */);
    M2C_ERROR(/* unknown instruction: mtdbatu 0x2, $r28 */);
    M2C_ERROR(/* unknown instruction: mtdbatl 0x2, $r29 */);
    M2C_ERROR(/* unknown instruction: mtdbatu 0x3, $r30 */);
    M2C_ERROR(/* unknown instruction: mtdbatl 0x3, $r31 */);
    M2C_ERROR(/* unknown instruction: mtsdr1 $r22 */);
    M2C_ERROR(/* unknown instruction: mtdar $r23 */);
    M2C_ERROR(/* unknown instruction: mtdsisr $r24 */);
    M2C_ERROR(/* unknown instruction: mtsprg 0x0, $r25 */);
    M2C_ERROR(/* unknown instruction: mtsprg 0x1, $r26 */);
    M2C_ERROR(/* unknown instruction: mtsprg 0x2, $r27 */);
    M2C_ERROR(/* unknown instruction: mtsprg 0x3, $r28 */);
    M2C_ERROR(/* unknown instruction: mtspr IABR, $r30 */);
    M2C_ERROR(/* unknown instruction: mtear $r31 */);
}

#pragma peephole reset
s32 fn_800F5594(void) {
    return 0x54;
}

#pragma peephole reset
void TRK_main(void) {
    extern s32 TRK_mainError_801CFD80[];
    extern void TRKNubWelcome(void);
    extern void TRKNubMainLoop(void);
    TRK_mainError_801CFD80[0] = TRKInitializeNub();
    if (TRK_mainError_801CFD80[0] == 0) {
        TRKNubWelcome();
        TRKNubMainLoop();
    }
    TRK_mainError_801CFD80[0] = TRKTerminateNub();
}
#pragma peephole off
s32 TRKInitializeNub(void);
void TRKNubWelcome(void);
void TRKNubMainLoop(void);
s32 TRKTerminateNub(void);
extern s32 TRK_mainError_801CFD80;
s32 OSEnableScheduler(void);
void TRKLoadContext(void *, s32);
extern s32 TRKInitializeNub(void);
extern void TRKNubWelcome(void);
extern void TRKNubMainLoop(void);
extern s32 TRKTerminateNub(void);
extern s32 OSEnableScheduler(void);
extern void TRKLoadContext(void *, s32);
#pragma peephole reset
void TRKEXICallBack(s32 arg0, s32 arg1) {
    OSEnableScheduler();
    TRKLoadContext((void *)arg1, 0x500);
}
#pragma peephole off
#pragma scheduling off
void InitMetroTRKCommTable(s32 arg0) {
    if (arg0 == 1) {
        Hu_IsStub();
        gDBCommTable[0] = DBInitComm;
        gDBCommTable[1] = DBInitInterrupts;
        gDBCommTable[2] = DBQueryData;
        gDBCommTable[3] = DBRead;
        gDBCommTable[4] = DBWrite;
        gDBCommTable[5] = DBOpen;
        gDBCommTable[6] = DBClose;
    } else {
        AMC_IsStub();
        gDBCommTable[0] = EXI2_Init;
        gDBCommTable[1] = EXI2_EnableInterrupts;
        gDBCommTable[2] = EXI2_Poll;
        gDBCommTable[3] = EXI2_ReadN;
        gDBCommTable[4] = EXI2_WriteN;
        gDBCommTable[5] = EXI2_Reserve;
        gDBCommTable[6] = EXI2_Unreserve;
    }
}
#pragma scheduling reset
#pragma peephole reset
void TRKUARTInterruptHandler(void) {

}

#pragma peephole reset
s32 TRKInitializeIntDrivenUART(s32 a, s32 b, s32 c, unsigned char **d) {
    (*(void (**)(unsigned char **, void (*)(s32, s32)))gDBCommTable)(d, TRKEXICallBack);
    return 0;
}
#pragma peephole off
void fn_800F57D0(void) {
    ((void (*)(void *))gDBCommTable[1])(gDBCommTable);
}
#pragma scheduling off
void fn_800F5800(void) {
    ((void (*)(void *))gDBCommTable[2])(gDBCommTable);
}
#pragma peephole off
s32 fn_800F5830(void *a, s32 b) {
    if (((s32 (*)(void *, s32))gDBCommTable[3])(a, b) == 0) {
        return 0;
    }
    return -1;
}
#pragma peephole reset
s32 fn_800F5874(void *a, s32 b) {
    s32 r = ((s32 (*)(void *, s32))gDBCommTable[4])(a, b);
    if (r == 0) {
        return 0;
    }
    return -1;
}
#pragma peephole reset
#pragma scheduling reset
void fn_800F58B8(void) {
    ((void (*)(void *))gDBCommTable[5])(gDBCommTable);
}
#pragma scheduling off
void fn_800F58E8(void) {
    ((void (*)(void))gDBCommTable[6])();
}
#pragma scheduling reset
extern s32 fn_800F6000(s32, s32 *, s32);
extern void fn_800F58E8(void);
extern void fn_800F4688(void);
extern void fn_800F58B8(void);
extern s32 lbl_801FF920;
extern s32 lbl_801FF924;
#pragma scheduling off
void TRK_board_display(char *msg) {
    OSReport(msg);
}
#pragma scheduling reset
s32 fn_800F593C(void) {
    fn_800F4C8C(0);
    fn_800F58E8();
    fn_800F4688();
    fn_800F58B8();
    return 0;
}

#pragma scheduling reset

void EXI2_Init(void) {

}

void EXI2_EnableInterrupts(void) {

}

s32 EXI2_Poll(void) {
    return 0;
}

s32 EXI2_ReadN(void) {
    return 0;
}

s32 EXI2_WriteN(void) {
    return 0;
}

void EXI2_Reserve(void) {

}

void EXI2_Unreserve(void) {

}

s32 AMC_IsStub(void) {
    return 1;
}

void DBClose(void) {

}

void DBOpen(void) {

}

s32 DBWrite(s32 arg0, s32 arg1) {
    extern u8 lbl_801FEF18;
    volatile u32 *base = (volatile u32 *)0xCC000000;
    volatile u32 *cr;
    volatile u32 *st;
    u32 sp54;
    u32 sp50;
    u32 sp4C;
    u32 sp44;
    u32 sp3C;
    u32 pad[13];
    u32 err;
    u32 v;
    s32 en = OSDisableInterrupts();
    cr = base + 0x6800 / 4;
    do {
        *(cr += 0x28 / 4) = (base[0x6828 / 4] & 0x405) | 0xC0;
        sp50 = 0x40000000;
        err = !fn_800F6188(&sp50, 2, 1);
        st = base + 0x6800 / 4;
        while (*(st += 0x34 / 4) & 1) {}
        fn_800F6188(&sp54, 4, 0);
        while (*st & 1) {}
        *cr = *cr & 0x405;
    } while (sp54 & 2);
    lbl_801FEF18 += 1;
    v = (lbl_801FEF18 & 1) ? 0x1000 : 0;
    while (!fn_800F5F24(v | 0x1C000, (s32 *)arg0, (arg1 + 3) & ~3)) {}
    do {
        *cr = (*cr & 0x405) | 0xC0;
        sp4C = 0x40000000;
        err = !fn_800F6188(&sp4C, 2, 1);
        while (*st & 1) {}
        fn_800F6188(&sp54, 4, 0);
        while (*st & 1) {}
        *cr = *cr & 0x405;
    } while (sp54 & 2);
    sp44 = (((lbl_801FEF18 << 16) | 0x1F000000 | arg1) & 0x1FFFFFFF) | 0xC0000000;
    do {
        *cr = (*cr & 0x405) | 0xC0;
        err = !fn_800F6188(&sp44, 4, 1);
        while (*st & 1) {}
        *cr = *cr & 0x405;
    } while (err);
    do {
        do {
            *cr = (*cr & 0x405) | 0xC0;
            sp3C = 0x40000000;
            err = !fn_800F6188(&sp3C, 2, 1);
            while (*st & 1) {}
            err |= !fn_800F6188(&sp54, 4, 0);
            while (*st & 1) {}
            *cr = *cr & 0x405;
        } while (err);
    } while (sp54 & 2);
    OSRestoreInterrupts(en);
    return 0;
}

#pragma peephole off
s32 DBRead(s32 arg0, s32 arg1) {
    extern s8 lbl_801FF92C;
    s32 intr = OSDisableInterrupts();
    s32 base = (lbl_801FF920 & 0x10000) ? 0x1000 : 0;
    fn_800F6000(base + 0x1E000, (s32 *)arg0, (arg1 + 3) & ~3);
    lbl_801FF924 = 0;
    lbl_801FF92C = 0;
    OSRestoreInterrupts(intr);
    return 0;
}
#pragma peephole reset
extern s32 fn_800F5E78(s32);
extern s32 fn_800F60DC(s32);
extern void fn_800F5E3C(void);
#pragma scheduling on
s32 DBQueryData(void) {
    extern s8 lbl_801FF92C;
    u32 sp8;
    s32 en;
    lbl_801FF92C = 0;
    if (lbl_801FF924 == 0) {
        en = OSDisableInterrupts();
        fn_800F5E78((s32)&sp8);
        if (sp8 & 1) {
            fn_800F60DC((s32)&sp8);
            sp8 &= 0x1FFFFFFF;
            if ((sp8 & 0x1F000000) == 0x1F000000) {
                lbl_801FF920 = sp8;
                lbl_801FF924 = sp8 & 0x7FFF;
                lbl_801FF92C = 1;
            }
        }
        OSRestoreInterrupts(en);
    }
    return lbl_801FF924;
}
#pragma scheduling reset
void DBInitInterrupts(void) {
    extern u32 __OSMaskInterrupts(u32);
    extern u32 __OSUnmaskInterrupts(u32);
    extern void *__OSSetInterruptHandler(s16, void *);
    extern void fn_800F5DFC(s16, s32);
    extern void fn_800F5E3C(void);
    extern void *lbl_801FF91C;
    __OSMaskInterrupts(0x18000);
    __OSMaskInterrupts(0x40);
    lbl_801FF91C = &fn_800F5E3C;
    __OSSetInterruptHandler(0x19, &fn_800F5DFC);
    __OSUnmaskInterrupts(0x40);
}
#pragma scheduling reset
extern volatile u32 __HWRegsDB[] : 0xCC000000;
extern volatile u32 __HWRegsDB2[] : 0xCC000000;
#pragma peephole off
#pragma scheduling off
void DBInitComm(s8 **arg0, s32 arg1) {
    extern s8 *lbl_801FF928;
    extern s8 lbl_801FF92C;
    extern s32 lbl_801FF918;
    s32 en = OSDisableInterrupts();
    lbl_801FF928 = &lbl_801FF92C;
    *arg0 = lbl_801FF928;
    lbl_801FF918 = arg1;
    __OSMaskInterrupts(0x18000);
    __HWRegsDB[0x6828 / 4] = 0;
    OSRestoreInterrupts(en);
}
#pragma scheduling reset
#pragma peephole reset
void fn_800F5DFC(s32 arg0, s32 arg1, s32 arg2) {
    extern M2C_UNK (*lbl_801FF91C)(s16);
    __PIRegsCb[0] = 0x1000;
    if (lbl_801FF91C != NULL) {
        lbl_801FF91C((s16)arg0);
    }
}

void fn_800F5E3C(void) {
    extern M2C_UNK (*lbl_801FF918)(M2C_UNK);
    extern s8 lbl_801FF92C;
    lbl_801FF92C = 1;
    if (((M2C_UNK (*)(M2C_UNK)) lbl_801FF918) != NULL) {
        lbl_801FF918(0);
    }
}

s32 fn_800F5E78(s32 arg0) {
    volatile u32 *base = (volatile u32 *)0xCC000000;
    volatile u32 *cr = base + 0x6800 / 4;
    volatile u32 *st;
    u32 sp18;
    u32 err;
    cr[0x28 / 4] = (base[0x6828 / 4] & 0x405) | 0xC0;
    sp18 = 0x40000000;
    err = !fn_800F6188(&sp18, 2, 1);
    st = base + 0x6800 / 4;
    while (st[0x34 / 4] & 1) {}
    err |= !fn_800F6188((void *)arg0, 4, 0);
    while (st[0x34 / 4] & 1) {}
    cr[0x28 / 4] = cr[0x28 / 4] & 0x405;
    return !err;
}

s32 fn_800F5F24(s32 arg0, s32 *arg1, s32 arg2) {
    volatile u32 *base = (volatile u32 *)0xCC000000;
    volatile u32 *cr;
    volatile u32 *st;
    u32 pad[2];
    u32 sp24;
    u32 sp20;
    u32 err;
    cr = base + 0x6800 / 4;
    *(cr += 0x28 / 4) = (base[0x6828 / 4] & 0x405) | 0xC0;
    sp24 = ((arg0 << 8) & 0x01FFFC00) | 0xA0000000;
    err = !fn_800F6188(&sp24, 4, 1);
    st = base + 0x6800 / 4;
    while (*(st += 0x34 / 4) & 1) {}
    while (arg2 != 0) {
        sp20 = *arg1++;
        err |= !fn_800F6188(&sp20, 4, 1);
        while (*st & 1) {}
        arg2 -= 4;
        if (arg2 < 0) arg2 = 0;
    }
    *cr = *cr & 0x405;
    return !err;
}

extern volatile u32 __RdA[] : 0xCC006800;
extern volatile u32 __RdB[] : 0xCC006800;
extern volatile u32 __RdC[] : 0xCC000000;
s32 fn_800F6000(s32 arg0, s32 *arg1, s32 arg2) {
    u32 sp24;
    u32 sp20;
    u32 pad[2];
    u32 err;
    u32 cmd = ((arg0 << 8) & 0x01FFFC00) | 0x20000000;
    __RdA[0x28 / 4] = (__RdC[0x6828 / 4] & 0x405) | 0xC0;
    sp24 = cmd;
    err = !fn_800F6188(&sp24, 4, 1);
    while (__RdB[0x34 / 4] & 1) {}
    while (arg2 != 0) {
        err |= !fn_800F6188(&sp20, 4, 0);
        while (__RdB[0x34 / 4] & 1) {}
        arg2 -= 4;
        *arg1++ = sp20;
        if (arg2 < 0) arg2 = 0;
    }
    __RdA[0x28 / 4] = __RdA[0x28 / 4] & 0x405;
    return !err;
}

extern volatile u32 __EXIRegsA[] : 0xCC006800;
extern volatile u32 __EXIRegsB[] : 0xCC006800;
extern volatile u32 __EXIRegsC[] : 0xCC000000;
s32 fn_800F60DC(s32 arg0) {
    u32 sp18;
    u32 pad[2];
    u32 err;
    u32 cr;
    u32 tmp;
    tmp = __EXIRegsA[0x28 / 4];
    __EXIRegsA[0x28 / 4] = (tmp & 0x405) | 0xC0;
    sp18 = 0x60000000;
    err = !fn_800F6188(&sp18, 2, 1);
    while (__EXIRegsB[0x34 / 4] & 1) {}
    err |= !fn_800F6188((void *)arg0, 4, 0);
    while (__EXIRegsB[0x34 / 4] & 1) {}
    __EXIRegsA[0x28 / 4] = __EXIRegsA[0x28 / 4] & 0x405;
    return !err;
}

s32 fn_800F6188(void *p, s32 len, u32 type) {
    u8 *buf = p;
    s32 i;
    u32 data;

    if (type != 0) {
        data = 0;
        for (i = 0; i < len; i++) {
            data |= buf[i] << ((3 - i) * 8);
        }
        __EXIRegs68[0x38 / 4] = data;
    }
    __EXIRegs68[0x34 / 4] = (type * 4) | 1 | ((len - 1) * 16);
    while (__EXIRegs68[0x34 / 4] & 1) {
    }
    if (type == 0) {
        data = __EXIRegs68[0x38 / 4];
        for (i = 0; i < len; i++) {
            *buf++ = data >> ((3 - i) * 8);
        }
    }
    return 1;
}

s32 Hu_IsStub(void) {
    return 0;
}

void PPCMtdec(u32 v)
{
}

extern void __nop(void);
void PPCHalt(void) {
    M2C_SYNC();
loop_1:
    goto loop_1;
}

extern u8 *BootInfo_801FF930;
#pragma peephole off
u32 OSGetConsoleType(void) {
    if (BootInfo_801FF930 == NULL || *(u32 *)(BootInfo_801FF930 + 0x2C) == 0) {
        return 0x10000002;
    }
    return *(u32 *)(BootInfo_801FF930 + 0x2C);
}
#pragma peephole reset
void ClearArena(void) {
    u32 end;
    u32 start;

    if ((OSGetResetCode() + 0x80000000) != 0) {
        end = OSGetArenaHi() - OSGetArenaLo();
        memset((void*)OSGetArenaLo(), 0, end);
        return;
    }
    end = *(u32*)0x812FDFF0;
    start = *(u32*)0x812FDFEC;
    if (end == 0) {
        end = OSGetArenaHi() - OSGetArenaLo();
        memset((void*)OSGetArenaLo(), 0, end);
        return;
    }
    if ((u32)OSGetArenaLo() < end) {
        if ((u32)OSGetArenaHi() <= end) {
            end = OSGetArenaHi() - OSGetArenaLo();
            memset((void*)OSGetArenaLo(), 0, end);
            return;
        }
        end = end - OSGetArenaLo();
        memset((void*)OSGetArenaLo(), 0, end);
        if ((u32)OSGetArenaHi() > start) {
            memset((void*)start, 0, OSGetArenaHi() - start);
        }
    }
}

extern volatile u32 __PIRegsOSInit[] : 0xCC003000;

#pragma scheduling off
void OSInit(void) {
    extern int AreWeInitialized_801FF93C;
    extern u32 BI2DebugFlagHolder_801FF938;
    extern u32 *BI2DebugFlag_801FF934;
    extern u8 *BootInfo_801FF930;
    extern u8 __ArenaHi[];
    extern u8 __ArenaLo[];
    extern s32 __DVDLongFileNameFlag;
    extern s32 __OSInIPL;
    extern s64 __OSStartTime;
    extern u32 __PADSpec;
    extern void OSEnableInterrupts(void);
    extern void EnableMetroTRKInterrupts(void);
    extern void OSSetArenaLo(s32);
    extern void OSSetArenaHi(s32);
    extern void OSExceptionInit(void);
    extern void OSInitAlarm(void);
    extern void __OSInitSystemCall(void);
    extern void __OSModuleInit(void);
    extern void __OSInterruptInit(void);
    extern void* __OSSetInterruptHandler(s16, void*);
    extern void __OSContextInit(void);
    extern void __OSCacheInit(void);
    extern void EXIInit(void);
    extern void SIInit(void);
    extern void __OSInitSram(void);
    extern void __OSThreadInit(void);
    extern void __OSInitAudioSystem(void);
    extern void __OSInitMemoryProtection(void);
    extern void __OSResetSWInterruptHandler(void);
    extern void ClearArena(void);
#define BI ((OSInitBootInfo *)BootInfo_801FF930)
    u32 type;
    u32 *p;
    if (AreWeInitialized_801FF93C == 0) {
        AreWeInitialized_801FF93C = 1;
        __OSStartTime = __OSGetSystemTime();
        OSDisableInterrupts();
        BI2DebugFlag_801FF934 = 0;
        BootInfo_801FF930 = (u8 *)0x80000000;
        __DVDLongFileNameFlag = 0;
        p = *(u32 **)0x800000F4;
        if (p != 0) {
            BI2DebugFlag_801FF934 = p + 3;
            __PADSpec = p[9];
            *(u8 *)0x800030E8 = *BI2DebugFlag_801FF934;
            *(u8 *)0x800030E9 = __PADSpec;
        } else if (*(u32 *)0x80000034 != 0) {
            BI2DebugFlagHolder_801FF938 = *(u8 *)0x800030E8;
            BI2DebugFlag_801FF934 = &BI2DebugFlagHolder_801FF938;
            __PADSpec = *(u8 *)0x800030E9;
        }
        __DVDLongFileNameFlag = 1;
        OSSetArenaLo(BI->arenaLo == 0 ? (s32)__ArenaLo : BI->arenaLo);
        if (BI->arenaLo == 0 && BI2DebugFlag_801FF934 != 0 && *BI2DebugFlag_801FF934 < 2) {
            OSSetArenaLo(((u32)_stack_addr + 0x1F) & ~0x1F);
        }
        OSSetArenaHi(BI->arenaHi == 0 ? (s32)__ArenaHi : BI->arenaHi);
        OSExceptionInit();
        __OSInitSystemCall();
        OSInitAlarm();
        __OSModuleInit();
        __OSInterruptInit();
        __OSSetInterruptHandler(0x16, (void *)__OSResetSWInterruptHandler);
        __OSContextInit();
        __OSCacheInit();
        EXIInit();
        SIInit();
        __OSInitSram();
        __OSThreadInit();
        __OSInitAudioSystem();
        PPCMthid2(PPCMfhid2() & 0xBFFFFFFF);
        p = &BI->consoleType;
        if (*p & 0x10000000) {
            *p = 0x10000004;
        } else {
            *p = 1;
        }
        BI->consoleType += (__PIRegsOSInit[0x2C / 4] >> 28);
        if (__OSInIPL == 0) {
            __OSInitMemoryProtection();
        }
        OSReport("\nDolphin OS $Revision: 54 $.\n");
        OSReport("Kernel built : %s %s\n", "Jul 18 2002", "10:44:23");
        OSReport("Console Type : ");
        if (BootInfo_801FF930 == 0 || (type = BI->consoleType) == 0) {
            type = 0x10000002;
        }
        if ((type & 0x10000000) == 0) {
            OSReport("Retail %d\n", type);
        } else {
            switch (type) {
            case 0x10000000: OSReport("Mac Emulator\n"); break;
            case 0x10000001: OSReport("PC Emulator\n"); break;
            case 0x10000002: OSReport("EPPC Arthur\n"); break;
            case 0x10000003: OSReport("EPPC Minnow\n"); break;
            default: OSReport("Development HW%d\n", type - 0x10000003); break;
            }
        }
        OSReport("Memory %d MB\n", BI->memSize >> 20);
        OSReport("Arena : 0x%x - 0x%x\n", OSGetArenaLo(), OSGetArenaHi());
        if (BI2DebugFlag_801FF934 != 0 && *BI2DebugFlag_801FF934 >= 2) {
            EnableMetroTRKInterrupts();
        }
        ClearArena();
        OSEnableInterrupts();
    }
#undef BI
}
#pragma scheduling reset
extern char lbl_8019E720[];
extern u32 __OSEVSetNumber[];
#define __OSEVSetNumber (*__OSEVSetNumber)
extern char __OSEVStart[], __OSEVEnd[], __OSDBINTSTART[], __OSDBINTEND[], __OSDBJUMPEND[];
extern u32 __DBVECTOR[];
extern u32 *BI2DebugFlag_801FF934;
extern s32 __DBIsExceptionMarked(u8);
extern u32 __OSSetExceptionHandler(u8, u32);
extern void OSDefaultExceptionHandler(void);
void DCFlushRangeNoSync(u8 *addr, u32 nBytes);
void ICInvalidateRange(u32 addr, u32 len);
void OSExceptionInit(void) {
    extern u32 *OSExceptionTable_801FF940;
    u8 exc;
    u8 *destAddr;
    u32 oldNumber = __OSEVSetNumber;
    void *start = __OSEVStart;
    u32 size = (u32)__OSEVEnd - (u32)__OSEVStart;
    u32 *dbg = (u32 *)0x80000060;
    u32 dbSize;
    u32 jmpSize;
    u32 *tbl;
    u32 *nop;
    u32 n;
    if (*dbg == 0) {
        DBPrintf(lbl_8019E720 + 0x124);
        dbSize = (u32)__OSDBINTEND - (u32)__OSDBINTSTART;
        memcpy(dbg, __OSDBINTSTART, dbSize);
        DCFlushRangeNoSync((u8 *)dbg, dbSize);
        __sync();
        ICInvalidateRange((u32)dbg, dbSize);
    }
    tbl = (u32 *)(lbl_8019E720 + 0xE8);
    jmpSize = (u32)__OSDBJUMPEND - (u32)__OSDBINTEND;
    for (exc = 0; exc < 15; exc++) {
        if (BI2DebugFlag_801FF934 != 0 && *BI2DebugFlag_801FF934 >= 2 && __DBIsExceptionMarked(exc)) {
            DBPrintf(lbl_8019E720 + 0x140, exc);
        } else {
            __OSEVSetNumber = oldNumber | exc;
            if (__DBIsExceptionMarked(exc)) {
                DBPrintf(lbl_8019E720 + 0x170, exc);
                memcpy(__DBVECTOR, __OSDBINTEND, jmpSize);
            } else {
                nop = __DBVECTOR;
                for (n = 0; n < (jmpSize + 3) >> 2; n++) {
                    *nop++ = 0x60000000;
                }
            }
            destAddr = (u8 *)(*tbl + 0x80000000);
            memcpy(destAddr, start, size);
            DCFlushRangeNoSync(destAddr, size);
            __sync();
            ICInvalidateRange((u32)destAddr, size);
        }
        tbl++;
    }
    OSExceptionTable_801FF940 = (u32 *)0x80003000;
    for (exc = 0; exc < 15; exc++) {
        __OSSetExceptionHandler(exc, (u32)OSDefaultExceptionHandler);
    }
    __OSEVSetNumber = oldNumber;
    DBPrintf(lbl_8019E720 + 0x1A0);
}

#pragma scheduling reset
extern u32 *OSExceptionTable_801FF940;
u32 __OSSetExceptionHandler(u8 type, u32 handler) {
    u32 *p;
    u32 old;
    u32 i = type;
    p = &OSExceptionTable_801FF940[i];
    old = *p;
    *p = handler;
    return old;
}

#pragma peephole off
u32 __OSGetExceptionHandler(u8 type) {
    return OSExceptionTable_801FF940[type];
}

void OSExceptionVector(void) {
}

#pragma peephole reset
extern void __sync(void);
void __OSPSInit(void) {
    PPCMthid2(PPCMfhid2() | 0xA0000000);
    ICFlashInvalidate();
    __sync();
    __mtspr(912, 0);
}

extern volatile u32 __DIRegs60[] : 0xCC006000;
#pragma optimization_level 1
extern volatile u32 __HW6000[] : 0xCC006000;
extern volatile u32 __DIRegs6000[] : 0xCC006000;
u32 fn_800F6D10(void) {
    volatile u32 *p = __DIRegs6000;
    u32 v = *(volatile u32 *)((u8 *)p + 0x24);
    return v & 0xFF;
}
#pragma optimization_level reset
extern void DecrementerExceptionHandler(void);
extern AlarmQueue_t AlarmQueue_801FF950;
void OSInitAlarm(void) {
    if ((void *)__OSGetExceptionHandler(8) != (void *)DecrementerExceptionHandler) {
        AlarmQueue_801FF950.tail = 0;
        AlarmQueue_801FF950.head = 0;
        __OSSetExceptionHandler(8, (u32)DecrementerExceptionHandler);
    }
}

extern void PPCMtdec(u32);
typedef struct DAlarm {
    void (*handler)(struct DAlarm *, void *);
    u32 tag;
    s64 fire;
    struct DAlarm *prev;
    struct DAlarm *next;
    s64 period;
    s64 start;
} DAlarm;

extern void InsertAlarm(DAlarm *, s64, void *);

void fn_800F6D70(s32 *arg0) {
    *arg0 = 0;
}

void InsertAlarm(DAlarm *alarm, s64 fire, void *handler) {
    extern long long fn_800EC1E8(long long, long long);
    DAlarm *next;
    DAlarm *prev;
    s64 delta;

    if (0 < alarm->period) {
        s64 time = __OSGetSystemTime();
        s64 period;
        fire = alarm->start;
        if (alarm->start < time) {
            period = alarm->period;
            fire += period * (fn_800EC1E8(time - alarm->start, period) + 1);
        }
    }
    alarm->handler = handler;
    alarm->fire = fire;
    for (next = (DAlarm *)AlarmQueue_801FF950.head; next != 0; next = next->next) {
        if (next->fire <= fire) {
            continue;
        }
        alarm->prev = next->prev;
        next->prev = alarm;
        alarm->next = next;
        prev = alarm->prev;
        if (prev != 0) {
            prev->next = alarm;
        } else {
            AlarmQueue_801FF950.head = alarm;
            delta = alarm->fire - __OSGetSystemTime();
            if (delta < 0) {
                PPCMtdec(0);
            } else if (delta < 0x80000000LL) {
                PPCMtdec((u32)delta);
            } else {
                PPCMtdec(0x7FFFFFFF);
            }
        }
        return;
    }
    alarm->next = 0;
    prev = (DAlarm *)AlarmQueue_801FF950.tail;
    AlarmQueue_801FF950.tail = alarm;
    alarm->prev = prev;
    if (prev != 0) {
        prev->next = alarm;
    } else {
        AlarmQueue_801FF950.tail = alarm;
        AlarmQueue_801FF950.head = alarm;
        delta = alarm->fire - __OSGetSystemTime();
        if (delta < 0) {
            PPCMtdec(0);
        } else if (delta < 0x80000000LL) {
            PPCMtdec((u32)delta);
        } else {
            PPCMtdec(0x7FFFFFFF);
        }
    }
}

void fn_800F6FCC(void *alarm, int unused, long long tick, int handler) {
    long en = OSDisableInterrupts();
    *(int *)((char *)alarm + 0x1C) = 0;
    *(int *)((char *)alarm + 0x18) = 0;
    InsertAlarm(alarm, __OSGetSystemTime() + tick, (void *)handler);
    OSRestoreInterrupts(en);
}

extern void OSLoadContext(void *);
extern void OSClearContext(OSCtx *);
extern void OSSetCurrentContext(void *);
extern s32 OSDisableScheduler(void);
extern s32 OSEnableScheduler(void);
extern void __OSReschedule(void);

#define DSetTimer2(a, delta) do { \
    delta = (a)->fire - __OSGetSystemTime(); \
    if (delta < 0) { \
        PPCMtdec(0); \
    } else if (delta < 0x80000000LL) { \
        PPCMtdec((u32)delta); \
    } else { \
        PPCMtdec(0x7FFFFFFF); \
    } \
} while (0)
#define DSetTimer(a) do { \
    s64 delta = (a)->fire - __OSGetSystemTime(); \
    if (delta < 0) { \
        PPCMtdec(0); \
    } else if (delta < 0x80000000LL) { \
        PPCMtdec((u32)delta); \
    } else { \
        PPCMtdec(0x7FFFFFFF); \
    } \
} while (0)

void fn_800F7034(void *arg0) {
    DAlarm *alarm;
    DAlarm *next;
    s32 en;
    en = OSDisableInterrupts();
    alarm = arg0;
    if (alarm->handler == 0) {
        OSRestoreInterrupts(en);
        return;
    }
    next = alarm->next;
    if (next == 0) {
        AlarmQueue_801FF950.tail = alarm->prev;
    } else {
        next->prev = alarm->prev;
    }
    if (alarm->prev != 0) {
        alarm->prev->next = next;
    } else {
        AlarmQueue_801FF950.head = next;
        if (next != 0) {
            DSetTimer(next);
        }
    }
    alarm->handler = 0;
    OSRestoreInterrupts(en);
}

#pragma scheduling on
void DecrementerExceptionCallback(u32 exception, void *context) {
    DAlarm *alarm;
    DAlarm *next;
    DAlarm *head;
    void (*handler)(DAlarm *, void *);
    s64 time;
    u8 ctx[0x2c8];
    s64 pad;

    time = __OSGetSystemTime();
    alarm = (DAlarm *)AlarmQueue_801FF950.head;
    if (alarm == 0) {
        OSLoadContext(context);
    }
    if (time < alarm->fire) {
        DSetTimer(alarm);
        OSLoadContext(context);
    }
    next = alarm->next;
    AlarmQueue_801FF950.head = next;
    if (next == 0) {
        AlarmQueue_801FF950.tail = 0;
    } else {
        next->prev = 0;
    }
    handler = alarm->handler;
    alarm->handler = 0;
    if (alarm->period > 0) {
        InsertAlarm(alarm, 0, handler);
    }
    head = (DAlarm *)AlarmQueue_801FF950.head;
    if (head != 0) {
        DSetTimer(head);
    }
    OSDisableScheduler();
    OSClearContext((OSCtx *)ctx);
    OSSetCurrentContext(ctx);
    handler(alarm, context);
    OSClearContext((OSCtx *)ctx);
    OSSetCurrentContext(context);
    OSEnableScheduler();
    __OSReschedule();
    OSLoadContext(context);
}
#pragma scheduling reset
FreeCell *fn_800F73CC(FreeCell *list, FreeCell *cell) {
    FreeCell *prev = 0;
    FreeCell *next = list;

    while (next != 0) {
        if (cell <= next) {
            break;
        }
        prev = next;
        next = next->next;
    }
    cell->next = next;
    cell->prev = prev;
    if (next != 0) {
        next->prev = cell;
        if ((char *)cell + cell->size == (char *)next) {
            cell->size += next->size;
            next = next->next;
            cell->next = next;
            if (next != 0) {
                next->prev = cell;
            }
        }
    }
    if (prev != 0) {
        prev->next = cell;
        if ((char *)prev + prev->size == (char *)cell) {
            prev->size += cell->size;
            prev->next = next;
            if (next != 0) {
                next->prev = prev;
            }
        }
        return list;
    }
    return cell;
}

extern FHeap *lbl_801FF958;
void *fn_800F7478(int heap, long size) {
    FreeCell *newCell;
    FreeCell *a;
    long leftover;
    FreeCell *cell;
    long sz;
    FHeap *hd;

    hd = &lbl_801FF958[heap];
    sz = (size + 0x3F) & ~0x1F;
    cell = hd->free;

    for (; cell != 0; cell = cell->next) {
        if (sz <= cell->size) break;
    }
    if (cell == 0) return 0;

    leftover = cell->size - sz;
    if ((unsigned long)leftover < 0x40) {
        FreeCell *f = hd->free;
        if (cell->next != 0) cell->next->prev = cell->prev;
        if (cell->prev == 0) f = cell->next;
        else cell->prev->next = cell->next;
        hd->free = f;
    } else {
        cell->size = sz;
        newCell = (FreeCell *)((char *)cell + sz);
        newCell->size = leftover;
        newCell->prev = cell->prev;
        newCell->next = cell->next;
        if (newCell->next != 0) newCell->next->prev = newCell;
        if (newCell->prev != 0) newCell->prev->next = newCell;
        else hd->free = newCell;
    }
    a = hd->allocated;
    cell->next = a;
    cell->prev = 0;
    if (a != 0) a->prev = cell;
    hd->allocated = cell;
    return (char *)cell + 0x20;
}

void fn_800F7574(int heap, void *ptr) {
    FHeap *hd = &lbl_801FF958[heap];
    FreeCell *cell = (FreeCell *)((char *)ptr - 0x20);
    FreeCell *a = hd->allocated;
    if (cell->next != 0) {
        cell->next->prev = cell->prev;
    }
    if (cell->prev == 0) {
        a = cell->next;
    } else {
        cell->prev->next = cell->next;
    }
    hd->allocated = a;
    hd->free = fn_800F73CC(hd->free, cell);
}

s32 fn_800F75F0(s32 arg0) {
    extern s32 lbl_801FEF20;
    s32 temp_r0;

    temp_r0 = lbl_801FEF20;
    lbl_801FEF20 = arg0;
    return temp_r0;
}

void fn_800F7600(FHeap *arg0, u32 arg1, s32 arg2) {
    extern s32 lbl_801FEF20;
    extern s32 lbl_801FF95C;
    extern u32 lbl_801FF960;
    extern u32 lbl_801FF964;
    s32 off;
    s32 i;
    s32 size = arg2 * sizeof(FHeap);
    lbl_801FF958 = arg0;
    lbl_801FF95C = arg2;
    off = 0;
    for (i = 0; i < lbl_801FF95C; i++) {
        FHeap *p = (FHeap *)((u8 *)lbl_801FF958 + off);
        p->size = -1;
        off += sizeof(FHeap);
        p->allocated = 0;
        p->free = 0;
    }
    lbl_801FF964 = arg1 & ~0x1F;
    lbl_801FEF20 = -1;
    lbl_801FF960 = (((u32)lbl_801FF958 + size) + 0x1F) & ~0x1F;
}

s32 fn_800F7670(u32 arg0, u32 arg1) {
    extern s32 lbl_801FF95C;
    s32 i;
    FreeCell *cell = (FreeCell *)((arg0 + 0x1F) & ~0x1F);
    arg1 &= ~0x1F;
    for (i = 0; i < lbl_801FF95C; i++) {
        FHeap *hd = &lbl_801FF958[i];
        if (hd->size < 0) {
            hd->size = arg1 - (u32)cell;
            cell->prev = 0;
            cell->next = 0;
            cell->size = hd->size;
            hd->free = cell;
            hd->allocated = 0;
            return i;
        }
    }
    return -1;
}

s32 fn_800F76DC(s32 heap) {
    extern char lbl_8019E8E0[];
    extern s32 lbl_801FF95C;
    extern u32 lbl_801FF960;
    extern u32 lbl_801FF964;
    FHeap *hd;
    FreeCell *cell;
    s32 free = 0;
    s32 total = 0;
    char *s = lbl_8019E8E0;

    if (lbl_801FF958 == 0) {
        OSReport(s, 0x37D);
        return -1;
    }
    if (heap < 0 || heap >= lbl_801FF95C) {
        OSReport(s + 0x24, 0x37E);
        return -1;
    }
    hd = &lbl_801FF958[heap];
    if (hd->size < 0) {
        OSReport(s + 0x5C, 0x381);
        return -1;
    }
    if (hd->allocated != 0 && hd->allocated->prev != 0) {
        OSReport(s + 0x84, 0x383);
        return -1;
    }
    for (cell = hd->allocated; cell != 0; cell = cell->next) {
        if (!(lbl_801FF960 <= (u32)cell && (u32)cell < lbl_801FF964)) {
            OSReport(s + 0xD4, 0x386);
            return -1;
        }
        if ((u32)cell & 0x1F) {
            OSReport(s + 0x114, 0x387);
            return -1;
        }
        if (cell->next != 0 && cell->next->prev != cell) {
            OSReport(s + 0x14C, 0x388);
            return -1;
        }
        if ((u32)cell->size < 0x40) {
            OSReport(s + 0x198, 0x389);
            return -1;
        }
        if (cell->size & 0x1F) {
            OSReport(s + 0x1CC, 0x38A);
            return -1;
        }
        total += cell->size;
        if (total <= 0 || total > hd->size) {
            OSReport(s + 0x20C, 0x38D);
            return -1;
        }
    }
    if (hd->free != 0 && hd->free->prev != 0) {
        OSReport(s + 0x248, 0x395);
        return -1;
    }
    for (cell = hd->free; cell != 0; cell = cell->next) {
        if (!(lbl_801FF960 <= (u32)cell && (u32)cell < lbl_801FF964)) {
            OSReport(s + 0xD4, 0x398);
            return -1;
        }
        if ((u32)cell & 0x1F) {
            OSReport(s + 0x114, 0x399);
            return -1;
        }
        if (cell->next != 0 && cell->next->prev != cell) {
            OSReport(s + 0x14C, 0x39A);
            return -1;
        }
        if ((u32)cell->size < 0x40) {
            OSReport(s + 0x198, 0x39B);
            return -1;
        }
        if (cell->size & 0x1F) {
            OSReport(s + 0x1CC, 0x39C);
            return -1;
        }
        if (cell->next != 0 && (FreeCell *)((char *)cell + cell->size) >= cell->next) {
            OSReport(s + 0x290, 0x39D);
            return -1;
        }
        total += cell->size;
        free += cell->size - 0x20;
        if (total <= 0 || total > hd->size) {
            OSReport(s + 0x20C, 0x3A1);
            return -1;
        }
    }
    if (total != hd->size) {
        OSReport(s + 0x2F0, 0x3A8);
        return -1;
    }
    return free;
}

s32 OSGetArenaHi(void) {
    extern s32 __OSArenaHi_801FF968;
    return __OSArenaHi_801FF968;
}

s32 OSGetArenaLo(void) {
    extern s32 __OSArenaLo_801FEF28;
    return __OSArenaLo_801FEF28;
}

void OSSetArenaHi(s32 arg0) {
    extern s32 __OSArenaHi_801FF968;
    __OSArenaHi_801FF968 = arg0;
}

void OSSetArenaLo(s32 arg0) {
    extern s32 __OSArenaLo_801FEF28;
    __OSArenaLo_801FEF28 = arg0;
}

s32 fn_800F7A5C(s32 arg0, s32 arg1) {
    extern s32 __OSArenaLo_801FEF28;
    s32 m = arg1 - 1;
    s32 mask = ~m;
    s32 r = (__OSArenaLo_801FEF28 + m) & mask;
    s32 e = r + arg0;
    e = e + m;
    __OSArenaLo_801FEF28 = mask & e;
    return r;
}

void __OSInitAudioSystem(void) {
    extern u8 DSPInitCode_8019EC78[];
    extern void *memcpy(void *, const void *, u32);
    extern u32 OSGetTick(void);
    extern volatile u16 __DSPRegs50[];
    u32 tick;
    u16 v;
    u32 w, x;
    memcpy((void *)(OSGetArenaHi() - 0x80), (void *)0x81000000, 0x80);
    memcpy((void *)0x81000000, DSPInitCode_8019EC78, 0x80);
    DCFlushRange((void *)0x81000000, 0x80);

    __DSPRegs50[9] = 0x43;
    __DSPRegs50[5] = 0x8AC;
    __DSPRegs50[5] |= 1;
    while (__DSPRegs50[5] & 1) {}

    __DSPRegs50[0] = 0;
    while ((((u32)__DSPRegs50[2] << 16) | __DSPRegs50[3]) & 0x80000000) {}

    *(volatile u32 *)&__DSPRegs50[16] = 0x01000000;
    *(volatile u32 *)&__DSPRegs50[18] = 0;
    *(volatile u32 *)&__DSPRegs50[20] = 0x20;
    v = __DSPRegs50[5];
    while (!(v & 0x20)) v = __DSPRegs50[5];
    __DSPRegs50[5] = v;

    tick = OSGetTick();
    while ((s32)(OSGetTick() - tick) < 0x892) {}

    *(volatile u32 *)&__DSPRegs50[16] = 0x01000000;
    *(volatile u32 *)&__DSPRegs50[18] = 0;
    *(volatile u32 *)&__DSPRegs50[20] = 0x20;
    v = __DSPRegs50[5];
    while (!(v & 0x20)) v = __DSPRegs50[5];
    __DSPRegs50[5] = v;

    __DSPRegs50[5] &= ~0x800;
    while (__DSPRegs50[5] & 0x400) {}
    __DSPRegs50[5] &= ~4;
    x = __DSPRegs50[2];
    while (!(x & 0x8000)) x = __DSPRegs50[2];
    w = (u16)x;
    x = __DSPRegs50[3];
    w = (w << 16) | x;

    __DSPRegs50[5] |= 4;
    __DSPRegs50[5] = 0x8AC;
    __DSPRegs50[5] |= 1;
    while (__DSPRegs50[5] & 1) {}

    memcpy((void *)0x81000000, (void *)(OSGetArenaHi() - 0x80), 0x80);
}

extern u32 OSGetTick(void);
extern void __dcbf(void *, int);
extern void __dcbst(void *, int);
#pragma scheduling off
void __OSStopAudioSystem(void) {
    u32 t;
    u16 v;
    __DSPRegs50[5] = 0x804;
    __DSPRegs50[27] &= ~0x8000;
    v = __DSPRegs50[5];
    while (v & 0x400) v = __DSPRegs50[5];
    v = __DSPRegs50[5];
    while (v & 0x200) v = __DSPRegs50[5];
    __DSPRegs50[5] = 0x8AC;
    __DSPRegs50[0] = 0;
    while ((((u32)__DSPRegs50[2] << 16) | __DSPRegs50[3]) & 0x80000000) {}
    t = OSGetTick();
    while ((s32)(OSGetTick() - t) < 0x2C) {}
    __DSPRegs50[5] |= 1;
    v = __DSPRegs50[5];
    while (v & 1) v = __DSPRegs50[5];
}
#pragma scheduling reset
void DCEnable(void) {
    __sync();
    __mtspr(1008, __mfspr(1008) | 0x4000);
}

void DCInvalidateRange(void *addr, u32 nBytes) {
    u32 i;
    u8 *p = (u8 *)addr;
    if (nBytes > 0) {
        if ((u32)p & 0x1F) nBytes += 0x20;
        i = (nBytes + 0x1F) >> 5;
        do {
            __dcbi(p, 0);
            p += 0x20;
        } while (--i != 0);
    }
}

void DCFlushRangeNoSync(u8 *addr, u32 nBytes) {
    u32 i;
    if (nBytes > 0) {
        if ((u32)addr & 0x1F) nBytes += 0x20;
        i = (nBytes + 0x1F) >> 5;
        do {
            __dcbf(addr, 0);
            addr += 0x20;
        } while (--i != 0);
    }
}

void fn_800F7DF8(u8 *addr, u32 nBytes) {
    u32 i;
    if (nBytes > 0) {
        if ((u32)addr & 0x1F) nBytes += 0x20;
        i = (nBytes + 0x1F) >> 5;
        do {
            __dcbst(addr, 0);
            addr += 0x20;
        } while (--i != 0);
    }
}

void ICInvalidateRange(u32 addr, u32 len) {
    u32 n;
    if (len > 0) {
        n = len;
        if (addr & 0x1F) n += 0x20;
        n = (n + 0x1F) >> 5;
        while (n--) {
            __icbi(0, addr);
            addr += 0x20;
        }
        __sync();
        __isync();
    }
}

s32 ICFlashInvalidate(void) {
    u32 v = __mfspr(1008);
    v |= 0x800;
    __mtspr(1008, v);
    return v;
}

u32 ICEnable(void) {
    u32 v;
    __isync();
    v = __mfspr(1008);
    v |= 0x8000;
    __mtspr(1008, v);
    return v;
}

void LCDisable(void) {
    u32 addr = 0xE0000000;
    u32 i;
    for (i = 0; i < 0x200; i++) {
        __dcbi(0, addr);
        addr += 0x20;
    }
    __mtspr(920, __mfspr(920) & 0x9FFFFFFF);
}

extern u32 PPCMfl2cr(void);
extern void PPCMtl2cr(u32);
extern void DBPrintf(const char *, ...);
extern char lbl_8019ECF8[];
#pragma push
#pragma optimization_level 0
#pragma peephole off
void L2GlobalInvalidate(void) {
    const char *msg;
    __sync();
    PPCMtl2cr(PPCMfl2cr() & 0x7FFFFFFF);
    __sync();
    PPCMtl2cr(PPCMfl2cr() | 0x200000);
    while ((PPCMfl2cr() & 1) != 0) {
    }
    PPCMtl2cr(PPCMfl2cr() & 0xFFDFFFFF);
    msg = lbl_8019ECF8;
    while ((PPCMfl2cr() & 1) != 0) {
        DBPrintf(msg);
    }
}
extern u32 PPCMfhid2(void);
extern void PPCMthid2(u32);
extern void PPCHalt(void);
extern void OSDumpContext(void *);
#pragma peephole off
void DMAErrorHandler(s16 error, u8 *context, ...)
{
    u32 hid2 = PPCMfhid2();
    OSReport("Machine check received\n");
    OSReport("HID2 = 0x%x   SRR1 = 0x%x\n", hid2, *(u32 *)(context + 0x19c));
    if (!(hid2 & 0xF00000) || !(*(u32 *)(context + 0x19c) & 0x200000)) {
        OSReport("Machine check was not DMA/locked cache related\n");
        OSDumpContext(context);
        PPCHalt();
    }
    OSReport("DMAErrorHandler(): An error occurred while processing DMA.\n");
    OSReport("The following errors have been detected and cleared :\n");
    if (hid2 & 0x800000) {
        OSReport("\t- Requested a locked cache tag that was already in the cache\n");
    }
    if (hid2 & 0x400000) {
        OSReport("\t- DMA attempted to access normal cache\n");
    }
    if (hid2 & 0x200000) {
        OSReport("\t- DMA missed in data cache\n");
    }
    if (hid2 & 0x100000) {
        OSReport("\t- DMA queue overflowed\n");
    }
    PPCMthid2(hid2);
}
#pragma peephole reset
extern u32 PPCMfhid0(void);
extern u32 PPCMfmsr(void);
extern void PPCMtmsr(u32);
extern void DCEnable(void);
extern void DMAErrorHandler(s16, u8 *, ...);
extern u32 OSSetErrorHandler();
#pragma scheduling off
typedef void (*OSErrorHandler)(s16, u8 *, ...);
#pragma peephole reset
void __OSCacheInit(void) {
    u32 msr;
    char *s = lbl_8019ECF8;
    if ((PPCMfhid0() & 0x8000) == 0) {
        ICEnable();
        DBPrintf(s + 0x1AC);
    }
    if ((PPCMfhid0() & 0x4000) == 0) {
        DCEnable();
        DBPrintf(s + 0x1C8);
    }
    if ((PPCMfl2cr() & 0x80000000) == 0) {
        msr = PPCMfmsr();
        __sync();
        PPCMtmsr(0x30);
        __sync();
        __sync();
        PPCMtl2cr(PPCMfl2cr() & 0x7FFFFFFF);
        __sync();
        L2GlobalInvalidate();
        PPCMtmsr(msr);
        PPCMtl2cr((PPCMfl2cr() | 0x80000000) & 0xFFDFFFFF);
        DBPrintf(s + 0x1E4);
    }
    OSSetErrorHandler(1, (u32)DMAErrorHandler);
    DBPrintf(s + 0x1FC);
}
#pragma peephole off

extern u32 __mfmsr(void);
extern void __mtmsr(u32);
void OSSetCurrentContext(void *ctx) {
    u8 *context = ctx;
    *(u8 **)0x800000D4 = context;
    *(u32 *)0x800000C0 = (u32)context & 0x3FFFFFFF;
    if (*(u8 **)0x800000D8 == context) {
        *(u32 *)(context + 0x19C) |= 0x2000;
        __mtmsr(__mfmsr() | 2);
    } else {
        *(u32 *)(context + 0x19C) &= ~0x2000;
        __mtmsr((__mfmsr() & ~0x2000) | 2);
        __isync();
    }
}

#pragma pop
s32 fn_800F8440(void) {
    return *(s32 *)0x800000D4;
}

Node *fn_800F85A4(void) {
    return 0;
}

#pragma peephole off
void OSClearContext(OSCtx *ctx) {
    ctx->mode = 0;
    ctx->state = 0;
    if (ctx == *(OSCtx **)0x800000D8) {
        *(OSCtx **)0x800000D8 = 0;
    }
}

#pragma peephole reset
void fn_800F85D0(void *p, void *pc, int sp, int unused0, void *unused1) {
    extern int _SDA_BASE_, _SDA2_BASE_;
    OSCtx *c = p;
    c->srr0 = (u32)pc;
    c->gpr[1] = sp;
    c->srr1 = 0x9032;
    c->cr = 0;
    c->xer = 0;
    c->gpr[2] = (u32)&_SDA2_BASE_;
    c->gpr[13] = (u32)&_SDA_BASE_;
    c->gpr[3] = 0; c->gpr[4] = 0; c->gpr[5] = 0; c->gpr[6] = 0; c->gpr[7] = 0; c->gpr[8] = 0;
    c->gpr[9] = 0; c->gpr[10] = 0; c->gpr[11] = 0; c->gpr[12] = 0;
    c->gpr[14] = 0; c->gpr[15] = 0; c->gpr[16] = 0; c->gpr[17] = 0; c->gpr[18] = 0; c->gpr[19] = 0;
    c->gpr[20] = 0; c->gpr[21] = 0; c->gpr[22] = 0; c->gpr[23] = 0; c->gpr[24] = 0; c->gpr[25] = 0;
    c->gpr[26] = 0; c->gpr[27] = 0; c->gpr[28] = 0; c->gpr[29] = 0; c->gpr[30] = 0; c->gpr[31] = 0;
    c->gqr[0] = 0; c->gqr[1] = 0; c->gqr[2] = 0; c->gqr[3] = 0;
    c->gqr[4] = 0; c->gqr[5] = 0; c->gqr[6] = 0; c->gqr[7] = 0;
    OSClearContext(c);
}
#pragma peephole off
void OSDumpContext(void *ctx) {
    extern u32 fn_800EC0A0(f64);
    u32 *p;
    u32 i;
    OSReport("------------------------- Context 0x%08x -------------------------\n", ctx);
#define context ((DumpCtx *)ctx)
    for (i = 0; i < 16; i++) {
        OSReport("r%-2d  = 0x%08x (%14d)  r%-2d  = 0x%08x (%14d)\n", i, context->gpr[i], context->gpr[i], i + 16, context->gpr[i + 16], context->gpr[i + 16]);
    }
    OSReport("LR   = 0x%08x                   CR   = 0x%08x\n", context->lr, context->cr);
    OSReport("SRR0 = 0x%08x                   SRR1 = 0x%08x\n", context->srr0, context->srr1);
    OSReport("\nGQRs----------\n");
    for (i = 0; i < 4; i++) {
        OSReport("gqr%d = 0x%08x \t gqr%d = 0x%08x\n", i, context->gqr[i], i + 4, context->gqr[i + 4]);
    }
    if ((u32)(context->state & 1) != 0) {
        DumpCtx fpuContext;
        DumpCtx *currentContext;
        s32 enabled;
        enabled = OSDisableInterrupts();
        currentContext = *(DumpCtx **)0x800000D4;
        fpuContext.mode = 0;
        fpuContext.state = 0;
        if (&fpuContext == *(DumpCtx **)0x800000D8) *(DumpCtx **)0x800000D8 = 0;
        OSSetCurrentContext(&fpuContext);
        OSReport("\n\nFPRs----------\n");
        for (i = 0; i < 32; i += 2) {
            OSReport("fr%d \t= %d \t fr%d \t= %d\n", i, fn_800EC0A0(context->fpr[i]), i + 1, fn_800EC0A0(context->fpr[i + 1]));
        }
        OSReport("\n\nPSFs----------\n");
        for (i = 0; i < 32; i += 2) {
            OSReport("ps%d \t= 0x%x \t ps%d \t= 0x%x\n", i, fn_800EC0A0(context->psf[i]), i + 1, fn_800EC0A0(context->psf[i + 1]));
        }
        fpuContext.mode = 0;
        fpuContext.state = 0;
        if (&fpuContext == *(DumpCtx **)0x800000D8) *(DumpCtx **)0x800000D8 = 0;
        OSSetCurrentContext(currentContext);
        OSRestoreInterrupts(enabled);
    }
    OSReport("\nAddress:      Back Chain    LR Save\n");
    for (i = 0, p = (u32 *)context->gpr[1]; p && (u32)p != 0xffffffff && i++ < 16; p = (u32 *)*p) {
        OSReport("0x%08x:   0x%08x    0x%08x\n", p, p[0], p[1]);
    }
#undef context
}
#pragma scheduling reset
void __OSContextInit(void) {
    extern void OSSwitchFPUContext(void);
    __OSSetExceptionHandler(7, (u32)OSSwitchFPUContext);
    *(u32 *)0x800000D8 = 0;
    DBPrintf("FPU-unavailable handler installed\n");
}

void fn_800F8A00(void *ctx) {
}

#pragma peephole off
void OSReport(const char *msg, ...) {
    VaList_ ap;
    __builtin_va_info(&ap);
    vprintf(msg, ap);
}
#pragma peephole on
Node *fn_800F85A4(void);
#pragma peephole off
void fn_800F8BAC(void *file, int line, void *msg, ...) {
    VaList_ args;
    u32 i;
    Node *n;
    OSDisableInterrupts();
    __builtin_va_info(&args);
    vprintf(msg, args);
    OSReport(" in \"%s\" on line %d.\n", file, line);
    OSReport("\nAddress:      Back Chain    LR Save\n");
    i = 0;
    n = fn_800F85A4();
    while (n != 0 && (u32)n != 0xFFFFFFFF && i++ < 0x10) {
        OSReport("0x%08x:   0x%08x    0x%08x\n", n, n->next, n->unk4);
        n = n->next;
    }
    PPCHalt();
}
#pragma peephole reset
extern u32 __OSErrorTable[];
u32 OSSetErrorHandler(u32 error, OSErrorHandler handler) {
    u32 old = __OSErrorTable[(u16)error];
    __OSErrorTable[(u16)error] = (u32)handler;
    return old;
}

extern s16 __OSLastInterrupt;
extern u32 __OSLastInterruptSrr0;
extern s64 __OSLastInterruptTime;
extern s32 OSDisableScheduler(void);
extern void __OSReschedule(void);
void __OSUnhandledException(u8 exception, u32 *context, u32 dsisr, u32 dar)
{
    if (!(context[0x19c / 4] & 2)) {
        OSReport("Non-recoverable Exception %d", exception);
    } else {
        u32 e = exception;
        void (**p)(u8, void *, u32, u32, ...) = (void (**)(u8, void *, u32, u32, ...))&__OSErrorTable[e];
        if (*p) {
            OSDisableScheduler();
            (*p)(e, context, dsisr, dar);
            OSEnableScheduler();
            __OSReschedule();
            OSLoadContext(context);
        }
        if (exception == 8) {
            OSLoadContext(context);
        }
        OSReport("Unhandled Exception %d", exception);
    }
    OSReport("\n");
    OSDumpContext(context);
    OSReport("\nDSISR = 0x%08x                   DAR  = 0x%08x\n", dsisr, dar);
    OSReport("TB = 0x%016llx\n", OSGetTime());
    switch (exception) {
    case 2:
        OSReport("\nInstruction at 0x%x (read from SRR0) attempted to access invalid address 0x%x (read from DAR)\n", context[0x198 / 4], dar);
        break;
    case 3:
        OSReport("\nAttempted to fetch instruction from invalid address 0x%x (read from SRR0)\n", context[0x198 / 4]);
        break;
    case 5:
        OSReport("\nInstruction at 0x%x (read from SRR0) attempted to access unaligned address 0x%x (read from DAR)\n", context[0x198 / 4], dar);
        break;
    case 6:
        OSReport("\nProgram exception : Possible illegal instruction/operation at or around 0x%x (read from SRR0)\n", context[0x198 / 4], dar);
        break;
    case 15:
        OSReport("\n");
        OSReport("AI DMA Address =   0x%04x%04x\n", *(u16 *)0xCC005030, *(u16 *)0xCC005032);
        OSReport("ARAM DMA Address = 0x%04x%04x\n", *(u16 *)0xCC005020, *(u16 *)0xCC005022);
        OSReport("DI DMA Address =   0x%08x\n", *(u32 *)0xCC006014);
        break;
    default:
        break;
    }
    OSReport("\nLast interrupt (%d): SRR0 = 0x%08x  TB = 0x%016llx\n", __OSLastInterrupt, __OSLastInterruptSrr0, __OSLastInterruptTime);
    PPCHalt();
}

extern u16 lbl_8019F420[];
extern u16 lbl_8019F5A0[];
u16 fn_800F919C(void);
s32 fn_800F8EF4(u16 c) {
    s32 row, lo;
    if (fn_800F919C() == 1) {
        if (c >= 0x20 && c <= 0xDF) {
            return lbl_8019F420[c - 0x20];
        }
        if (c > 0x889E && c <= 0x9872) {
            lo = c & 0xFF;
            row = c >> 8;
            lo -= 0x40;
            row -= 0x88;
            row *= 0xBC;
            if (lo >= 0x40) lo--;
            if (lo >= 0xBC) return 0;
            return row + lo + 0x2BE;
        }
        if (c >= 0x8140 && c < 0x879E) {
            lo = c & 0xFF;
            row = c >> 8;
            lo -= 0x40;
            row -= 0x81;
            row *= 0xBC;
            if (lo >= 0x40) lo--;
            if (lo >= 0xBC) return 0;
            return lbl_8019F5A0[row + lo];
        }
    } else if (c > 0x20 && c <= 0xFF) {
        return c - 0x20;
    }
    return 0;
}

void fn_800F9028(u8 *src, u8 *dst) {
    u32 *flags = (u32 *)(src + 0x10);
    s32 out = 0;
    u32 bits = 0;
    s32 end = *(s32 *)(src + 4);
    s32 lp = *(s32 *)(src + 8);
    s32 dp = *(s32 *)(src + 0xC);
    u32 cur;
    do {
        if (bits == 0) {
            cur = *flags++;
            bits = 32;
        }
        if (cur & 0x80000000) {
            dst[out++] = src[dp++];
        } else {
            s32 v = (src[lp] << 8) | src[lp + 1];
            s32 len = v >> 12;
            s32 from = out - (v & 0xFFF);
            lp += 2;
            if (len == 0) {
                len = src[dp++] + 0x12;
            } else {
                len += 2;
            }
            if (len > 0) {
                s32 n = len;
                u8 *d = dst + out;
                for (; n > 0; n--) {
                    *d++ = dst[from - 1];
                    from++;
                    out++;
                }
            }
        }
        cur <<= 1;
        bits--;
    } while (out < end);
}

#pragma peephole on
u16 fn_800F919C(void) {
    extern u16 lbl_801FEF38;
    s32 temp_r0;
    u16 var_r0;

    if ((u16) lbl_801FEF38 > 1U) {
        temp_r0 = *(s32 *)0x800000CC;
        if (temp_r0 != 0) {
            if (temp_r0 >= 0) {

            }
            lbl_801FEF38 = 0;
        } else {
            if (*(u16 *)0xCC00206E & 2) {
                var_r0 = 1;
            } else {
                var_r0 = 0;
            }
            lbl_801FEF38 = var_r0;
        }
        return lbl_801FEF38;
    }
    return lbl_801FEF38;
}
#pragma peephole off
#define GXWGP_U8(x) (*(volatile u8 *)0xCC008000 = (x))
#define GXWGP_U32(x) (*(volatile u32 *)0xCC008000 = (x))
#define GX_BP(v) do { GXWGP_U8(0x61); GXWGP_U32(v); } while (0)
typedef struct FontHdr2 {
    u8 pad0[0x10];
    u16 w10;
    u16 h12;
    u32 w14;
    u16 w18;
    u16 w1A;
    u16 w1C;
    u16 w1E;
    u8 pad20[2];
    u16 w22;
    u32 w24;
} FontHdr2;
s32 fn_800FC070(s32, s32, s32);
#pragma peephole off
void fn_800F91F4(s32 arg0, s32 arg1, s32 arg2) {
    s32 n;
    while (arg1 > 0) {
        if (arg1 <= 0x100) {
            n = arg1;
        } else {
            n = 0x100;
        }
        arg1 -= n;
        while (fn_800FC070(arg0, n, arg2) == 0) {
        }
        arg2 += n;
        arg0 += n;
    }
}
static inline u16 *fn_tile(s32 page, s32 cx, s32 cy, s32 i) {
    extern FontHdr2 *lbl_801FF970;
    FontHdr2 *h = lbl_801FF970;
    u8 *base = (u8 *)h + h->w24 + ((u32)(page * h->w14) >> 1);
    s32 py = cy * h->h12 + i;
    s32 px = cx * h->w10;
    return (u16 *)(base + (((lbl_801FF970->w1E / 8 * 32) / 2) * (py / 8)) + (px / 8) * 16 + (py % 8) * 2 + (px % 8) / 4);
}

u32 fn_800F9280(u8 *arg0, u8 *arg1) {
    extern u16 lbl_801FEF38;
    extern FontHdr2 *lbl_801FF970;
    extern s32 lbl_801FF974;
    extern u8 *lbl_801FF978;
    extern s32 lbl_801FF97C;
    extern u16 lbl_802017B8[4];
    u16 buf[4];
    u32 ret;
    s32 i;
    lbl_801FF974 = 0;
    if ((u16)fn_800F919C() == 1) {
        fn_800F91F4((s32)arg1, 0x4D000, 0x1AFF00);
    } else {
        fn_800F91F4((s32)arg1, 0x3000, 0x1FCF00);
    }
    if (arg1[0] == 0x59 && arg1[1] == 0x61 && arg1[2] == 0x79) {
        ret = *(u32 *)(arg1 + 4);
    } else {
        ret = 0;
    }
    if (ret != 0) {
        fn_800F9028(arg1, arg0);
        lbl_801FF970 = (FontHdr2 *)arg0;
        lbl_801FF978 = arg0 + ((FontHdr2 *)arg0)->w22;
        lbl_801FF97C = ((FontHdr2 *)arg0)->w1A * ((FontHdr2 *)arg0)->w1C;
        if (lbl_801FEF38 > 1) {
            if (*(s32 *)0x800000CC == 0) {
                lbl_801FEF38 = (*(u16 *)0xCC00206E & 2) ? 1 : 0;
            } else {
                lbl_801FEF38 = 0;
            }
        }
        if (lbl_801FEF38 == 1) {
            s32 idx, page, m, cy, cx;
            *(u32 *)&buf[0] = *(u32 *)&lbl_802017B8[0];
            *(u32 *)&buf[2] = *(u32 *)&lbl_802017B8[2];
            idx = fn_800F8EF4(0x54);
            page = idx / lbl_801FF97C;
            m = idx - page * lbl_801FF97C;
            cy = m / lbl_801FF970->w1A;
            cx = m - cy * lbl_801FF970->w1A;
            for (i = 4; i < 8; i++) {
                u16 *p = fn_tile(page, cx, cy, i);
                *p = buf[i - 4];
                fn_800F7D94(p, 2);
            }
        }
    }
    return ret;
}

#pragma optimization_level 1
u8 *fn_800F94C0(u8 *s, u8 *image, s32 pos, s32 stride, u32 *out) {
    extern u16 lbl_801FEF38;
    extern FontHdr2 *lbl_801FF970;
    extern u8 *lbl_801FF978;
    extern s32 lbl_801FF97C;
    u16 c = *s;
    u8 *pal;
    u8 *base;
    s32 idx, page, m, cy, cx;
    s32 oy, ox, y, x;
    s32 temp_r0;
    u16 var_r0;
    if (*s == 0) {
        return s;
    }
    s++;
    if (lbl_801FEF38 > 1U) {
        temp_r0 = *(s32 *)0x800000CC;
        if (temp_r0 != 0) {
            if (temp_r0 >= 0) {
            }
            lbl_801FEF38 = 0;
        } else {
            if (*(u16 *)0xCC00206E & 2) {
                var_r0 = 1;
            } else {
                var_r0 = 0;
            }
            lbl_801FEF38 = var_r0;
        }
    }
    if (lbl_801FEF38 == 1) {
        if ((c >= 0x80 && c <= 0x9F) || (c >= 0xE0 && c <= 0xFF)) {
            u8 d = *s;
            if ((s8)d != 0) {
                c = (c << 8) | d;
                s++;
            }
        }
    }
    pal = (u8 *)lbl_801FF970 + 0x2C;
    idx = fn_800F8EF4(c);
    page = idx / lbl_801FF97C;
    m = idx - page * lbl_801FF97C;
    cy = m / lbl_801FF970->w1A;
    cx = m - cy * lbl_801FF970->w1A;
    oy = cy * lbl_801FF970->h12;
    ox = cx * lbl_801FF970->w10;
    base = (u8 *)lbl_801FF970 + lbl_801FF970->w24 + ((u32)(page * lbl_801FF970->w14) >> 1);
    for (y = 0; y < lbl_801FF970->h12; y++) {
        for (x = 0; x < lbl_801FF970->w10; x++) {
            s32 tx = ox + x;
            s32 ty = oy + y;
            s32 px = pos + x;
            u8 *d = image + (y / 8) * ((stride * 4 / 8) << 5) + ((px / 8) << 5) + (y % 8) * 4 + (px % 8) / 2;
            u8 *src = base + (((lbl_801FF970->w1E / 8) << 5) / 2) * (ty / 8) + (tx / 8) * 16 + (ty % 8) * 2 + (tx % 8) / 4;
            u8 mask = (px % 2) ? 0x0F : 0xF0;
            *d = *d | (pal[(*src >> (6 - (tx % 4) * 2)) & 3] & mask);
        }
    }
    if (out != 0) {
        *out = lbl_801FF978[idx];
    }
    return s;
}
#pragma optimization_level reset
void fn_800F9794(u8 *src, u8 *dst) {
    extern u8 *lbl_801FF970;
    extern void fn_800F7D94(void *, s32);
    u8 *pal = lbl_801FF970 + 0x2C;
    u16 mode = *(u16 *)(lbl_801FF970 + 0x18);
    u8 *o;
    s32 i;
    if (mode == 0) {
        i = *(s32 *)(lbl_801FF970 + 0x28) / 2 - 1;
        o = dst + i * 2;
        for (; i >= 0; i--) {
            o[0] = (pal[(src[i] >> 6) & 3] & 0xF0) | (pal[(src[i] >> 4) & 3] & 0xF);
            o[1] = (pal[(src[i] >> 2) & 3] & 0xF0) | (pal[src[i] & 3] & 0xF);
            o -= 2;
        }
    } else if (mode == 2) {
        i = *(s32 *)(lbl_801FF970 + 0x28) / 4 - 1;
        o = dst + i * 4;
        for (; i >= 0; i--) {
            o[0] = pal[(src[i] >> 6) & 3];
            o[1] = pal[(src[i] >> 4) & 3];
            o[2] = pal[(src[i] >> 2) & 3];
            o[3] = pal[src[i] & 3];
            o -= 4;
        }
    }
    fn_800F7D94(dst, *(s32 *)(lbl_801FF970 + 0x28));
}

typedef struct FontHdr {
    u8 pad0[0x10];
    u16 cellW;
    u16 cellH;
    u32 sheetSize;
    u8 pad18[2];
    u16 colCount;
} FontHdr;
extern s32 fn_800F8EF4(u16);
s32 fn_800F9B44(s32 arg0) {
    extern u16 lbl_801FEF38;
    extern u8 *lbl_801FF970;
    extern u8 *lbl_801FF974;
    extern u32 fn_800F9280(u32);
    extern void fn_800F9794(u8 *, u8 *);
    u32 a;
    u8 *p;
    if (lbl_801FEF38 <= 1) {
    } else if (*(s32 *)0x800000CC <= 0 && *(s32 *)0x800000CC >= 0) {
        lbl_801FEF38 = (*(u16 *)0xCC00206E & 2) ? 1 : 0;
    } else {
        lbl_801FEF38 = 0;
    }
    if ((u16)lbl_801FEF38 == 1) {
        a = arg0 + 0xD3F00;
    } else {
        a = arg0 + 0x1D120;
    }
    if (fn_800F9280(a & ~31) == 0) {
        return 0;
    }
    p = lbl_801FF970;
    lbl_801FF974 = p + *(u32 *)(p + 0x24);
    lbl_801FF974 = (u8 *)(((u32)lbl_801FF974 + 0x1F) & ~31);
    fn_800F9794(p + *(u32 *)(p + 0x24), lbl_801FF974);
    return 1;
}

#pragma peephole reset
u8 *fn_800F9C24(u8 *s, s32 *x, s32 *y, s32 *z, u32 *out) {
    extern u16 lbl_801FEF38;
    extern FontHdr *lbl_801FF970;
    extern s32 lbl_801FF974;
    extern u8 *lbl_801FF978;
    extern s32 lbl_801FF97C;
    u16 c = *s;
    s32 idx;
    s32 r;
    s32 m;
    s32 q;
    if (c == 0) {
        *x = 0;
        return s;
    }
    s++;
    if (lbl_801FEF38 > 1) {
        switch (*(s32 *)0x800000CC) {
        case 0:
            lbl_801FEF38 = (*(u16 *)0xCC00206E & 2) ? 1 : 0;
            break;
        default:
            lbl_801FEF38 = 0;
            break;
        }
    }
    if ((u16)lbl_801FEF38 == 1) {
        if ((c >= 0x80 && c <= 0x9F) || (c >= 0xE0 && c <= 0xFF)) {
            s8 d = *s;
            if (d != 0) {
                c = (c << 8) | (u8)d;
                s++;
            }
        }
    }
    idx = fn_800F8EF4(c);
    r = idx / lbl_801FF97C;
    *x = lbl_801FF974 + lbl_801FF970->sheetSize * r;
    m = idx - r * lbl_801FF97C;
    q = m / lbl_801FF970->colCount;
    *y = (m - q * lbl_801FF970->colCount) * lbl_801FF970->cellW;
    *z = q * lbl_801FF970->cellH;
    if (out != 0) {
        *out = lbl_801FF978[idx];
    }
    return s;
}
#pragma peephole off
extern s32 fn_800F8EF4(u16);
#pragma peephole reset
#pragma scheduling on
u8 *fn_800F9D9C(u8 *s, u32 *out) {
    extern u16 lbl_801FEF38;
    extern u8 *lbl_801FF978;
    u16 c = *s;
    s32 temp_r0;
    u16 var_r0;
    u16 enc;
    u8 d;
    if (c == 0) {
        return s;
    }
    s++;
    if (lbl_801FEF38 > 1U) {
        temp_r0 = *(s32 *)0x800000CC;
        if (temp_r0 == 0) {
            if (*(u16 *)0xCC00206E & 2) {
                var_r0 = 1;
            } else {
                var_r0 = 0;
            }
            lbl_801FEF38 = var_r0;
        } else {
            if (temp_r0 >= 0) {
            }
            lbl_801FEF38 = 0;
        }
        enc = lbl_801FEF38;
    } else {
        enc = lbl_801FEF38;
    }
    if (enc == 1) {
        if ((c >= 0x80 && c <= 0x9F) || (c >= 0xE0 && c <= 0xFF)) {
            d = *s;
            if ((s8)d != 0) {
                c = (c << 8) | d;
                s++;
            }
        }
    }
    if (out != 0) {
        *out = lbl_801FF978[fn_800F8EF4(c)];
    }
    return s;
}
#pragma scheduling reset
#pragma peephole off
extern void** InterruptHandlerTable_801FF980;
void* __OSSetInterruptHandler(s16 type, void* handler) {
    void** p = InterruptHandlerTable_801FF980 + type;
    void* old = *p;
    *p = handler;
    return old;
}

extern u32 fn_800F9F9C(u32, u32);
u32 fn_800F9F14(s32 type) {
    return (u32)InterruptHandlerTable_801FF980[(s16)type];
}

#pragma scheduling off
extern volatile u32 __PIRegsInit[] : 0xCC003000;
extern volatile u32 PIRegs_OSII[] : 0xCC003000;
extern volatile u32 LoMem_OSII[] : 0x80000000;
#pragma scheduling off
void __OSInterruptInit(void) {
    extern void *memset(void *, int, u32);
    extern void __OSMaskInterrupts(u32);
    extern void ExternalInterruptHandler(void);
    InterruptHandlerTable_801FF980 = (void **)0x80003040;
    memset(InterruptHandlerTable_801FF980, 0, 0x80);
    *(u32 *)0x800000C4 = 0;
    *(u32 *)0x800000C8 = 0;
    *(u32 *)0xCC003004 = 0xF0;
    __OSMaskInterrupts(0xFFFFFFE0);
    __OSSetExceptionHandler(4, (u32)ExternalInterruptHandler);
}
#pragma scheduling reset
extern volatile u16 __MaskMEM[] : 0xCC004000;
extern volatile u16 __MaskDSP[] : 0xCC005000;
extern volatile u32 __MaskSI[] : 0xCC006C00;
extern volatile u32 __MaskEXI[] : 0xCC006800;
extern volatile u32 __MaskPI[] : 0xCC003000;
#pragma peephole off
#pragma scheduling on
u32 fn_800F9F9C(u32 mask, u32 cur) {
    u32 reg;
    switch (__cntlzw(mask)) {
    case 0: case 1: case 2: case 3: case 4:
        reg = 0;
        if (!(cur & 0x80000000)) reg |= 1;
        if (!(cur & 0x40000000)) reg |= 2;
        if (!(cur & 0x20000000)) reg |= 4;
        if (!(cur & 0x10000000)) reg |= 8;
        if (!(cur & 0x08000000)) reg |= 0x10;
        __MaskMEM[0xE] = reg;
        mask &= 0x07FFFFFF;
        break;
    case 5: case 6: case 7:
        reg = __MaskDSP[5];
        reg &= ~0x1F8;
        if (!(cur & 0x04000000)) reg |= 0x10;
        if (!(cur & 0x02000000)) reg |= 0x40;
        if (!(cur & 0x01000000)) reg |= 0x100;
        __MaskDSP[5] = reg;
        mask &= 0xF8FFFFFF;
        break;
    case 8:
        reg = __MaskSI[0];
        reg &= ~0x2C;
        if (!(cur & 0x00800000)) reg |= 4;
        __MaskSI[0] = reg;
        mask &= 0xFF7FFFFF;
        break;
    case 9: case 10: case 11:
        reg = __MaskEXI[0];
        reg &= ~0x2C0F;
        if (!(cur & 0x00400000)) reg |= 1;
        if (!(cur & 0x00200000)) reg |= 4;
        if (!(cur & 0x00100000)) reg |= 0x400;
        __MaskEXI[0] = reg;
        mask &= 0xFF8FFFFF;
        break;
    case 12: case 13: case 14:
        reg = __MaskEXI[5];
        reg &= ~0xC0F;
        if (!(cur & 0x00080000)) reg |= 1;
        if (!(cur & 0x00040000)) reg |= 4;
        if (!(cur & 0x00020000)) reg |= 0x400;
        __MaskEXI[5] = reg;
        mask &= 0xFFF1FFFF;
        break;
    case 15: case 16:
        reg = __MaskEXI[10];
        reg &= ~0xF;
        if (!(cur & 0x00010000)) reg |= 1;
        if (!(cur & 0x00008000)) reg |= 4;
        __MaskEXI[10] = reg;
        mask &= 0xFFFE7FFF;
        break;
    case 17: case 18: case 19: case 20: case 21: case 22: case 23: case 24: case 25: case 26:
        reg = 0xF0;
        if (!(cur & 0x4000)) reg |= 0x800;
        if (!(cur & 0x800)) reg |= 8;
        if (!(cur & 0x400)) reg |= 4;
        if (!(cur & 0x200)) reg |= 2;
        if (!(cur & 0x100)) reg |= 1;
        if (!(cur & 0x80)) reg |= 0x100;
        if (!(cur & 0x40)) reg |= 0x1000;
        if (!(cur & 0x2000)) reg |= 0x200;
        if (!(cur & 0x1000)) reg |= 0x400;
        if (!(cur & 0x20)) reg |= 0x2000;
        __MaskPI[1] = reg;
        mask &= 0xFFFF801F;
        break;
    }
    return mask;
}
#pragma peephole reset
#pragma scheduling reset
u32 __OSMaskInterrupts(u32 mask) {
    u32 prev;
    u32 cur;
    u32 m;
    s32 en;
    en = OSDisableInterrupts();
    prev = *(u32*)0x800000C4;
    m = mask;
    cur = *(u32*)0x800000C8;
    m &= ~(prev | cur);
    mask |= prev;
    *(u32*)0x800000C4 = mask;
    mask |= cur;
    while (m = fn_800F9F9C(m, mask)) {
    }
    OSRestoreInterrupts(en);
    return prev;
}

#pragma peephole off
#pragma scheduling on
u32 __OSUnmaskInterrupts(u32 mask) {
    u32 prev;
    s32 en;
    u32 cur;
    u32 m;
    en = OSDisableInterrupts();
    prev = *(u32*)0x800000C4;
    cur = *(u32*)0x800000C8;
    m = mask & (prev | cur);
    mask = prev & ~mask;
    *(u32*)0x800000C4 = mask;
    mask |= cur;
    while (m = fn_800F9F9C(m, mask)) {
    }
    OSRestoreInterrupts(en);
    return prev;
}
#pragma peephole reset
#pragma scheduling reset
extern s32 lbl_8019FF30[];
typedef volatile u32 vu32_t;
typedef volatile u16 vu16_t;
extern volatile u32 __PIRegs3000[] : 0xCC003000;
extern volatile u16 __MEMRegs4000[] : 0xCC004000;
extern volatile u16 __DSPRegs5000[] : 0xCC005000;
extern volatile u32 __SIRegs6C00[] : 0xCC006C00;
extern volatile u32 __EXIRegs6800[] : 0xCC006800;
#pragma peephole reset
void fn_800FA384(s16 interrupt, void *context) {
    u32 intsr;
    u32 reg;
    u32 cause;
    u32 unmasked;
    s32 *prio;
    void (*handler)(s16, void *);
    u32 pad[2];

    intsr = __PIRegs3000[0];
    intsr &= ~0x00010000;
    if (intsr == 0 || (intsr & __PIRegs3000[1]) == 0) {
        OSLoadContext(context);
    }
    cause = 0;
    if (intsr & 0x80) {
        reg = __MEMRegs4000[15];
        if (reg & 1) cause |= 0x80000000;
        if (reg & 2) cause |= 0x40000000;
        if (reg & 4) cause |= 0x20000000;
        if (reg & 8) cause |= 0x10000000;
        if (reg & 0x10) cause |= 0x08000000;
    }
    if (intsr & 0x40) {
        reg = __DSPRegs5000[5];
        if (reg & 8) cause |= 0x04000000;
        if (reg & 0x20) cause |= 0x02000000;
        if (reg & 0x80) cause |= 0x01000000;
    }
    if (intsr & 0x20) {
        reg = __SIRegs6C00[0];
        if (reg & 8) cause |= 0x00800000;
    }
    if (intsr & 0x10) {
        reg = __EXIRegs6800[0];
        if (reg & 2) cause |= 0x00400000;
        if (reg & 8) cause |= 0x00200000;
        if (reg & 0x800) cause |= 0x00100000;
        reg = __EXIRegs6800[5];
        if (reg & 2) cause |= 0x00080000;
        if (reg & 8) cause |= 0x00040000;
        if (reg & 0x800) cause |= 0x00020000;
        reg = __EXIRegs6800[10];
        if (reg & 2) cause |= 0x00010000;
        if (reg & 8) cause |= 0x00008000;
    }
    if (intsr & 0x2000) cause |= 0x20;
    if (intsr & 0x1000) cause |= 0x40;
    if (intsr & 0x400) cause |= 0x1000;
    if (intsr & 0x200) cause |= 0x2000;
    if (intsr & 0x100) cause |= 0x80;
    if (intsr & 8) cause |= 0x800;
    if (intsr & 4) cause |= 0x400;
    if (intsr & 2) cause |= 0x200;
    if (intsr & 0x800) cause |= 0x4000;
    if (intsr & 1) cause |= 0x100;

    unmasked = cause & ~(*(vu32_t *)0x800000C4 | *(vu32_t *)0x800000C8);
    if (unmasked != 0) {
        for (prio = lbl_8019FF30;; prio++) {
            reg = *prio;
            if (unmasked & reg) {
                interrupt = __cntlzw(unmasked & reg);
                break;
            }
        }
        if ((handler = (void (*)(s16, void *))InterruptHandlerTable_801FF980[interrupt]) != 0) {
            if (interrupt > 4) {
                __OSLastInterrupt = interrupt;
                __OSLastInterruptTime = OSGetTime();
                __OSLastInterruptSrr0 = *(u32 *)((u8 *)context + 0x198);
            }
            OSDisableScheduler();
            handler(interrupt, context);
            OSEnableScheduler();
            __OSReschedule();
            OSLoadContext(context);
        }
    }
    OSLoadContext(context);
}
#pragma peephole off
extern volatile u32 __OSLow[] : 0x80000000;
extern volatile u32 __OSModTail : 0x800030CC;
extern volatile u32 __OSModHead : 0x800030C8;
extern volatile u32 __OSModStr : 0x800030D0;
extern u32 __OSModTab[] : 0x80000000;
#pragma scheduling off
extern void *__OSModTail_ : 0x800030CC;
extern void *__OSModHead_ : 0x800030C8;
extern void *__OSStringTable_ : 0x800030D0;
void __OSModuleInit(void) {
    __OSLow[0x30CC/4] = 0;
    __OSLow[0x30C8/4] = 0;
    __OSLow[0x30D0/4] = 0;
}
#pragma scheduling reset
void OSInitThreadQueue(void *arg0);
#pragma peephole off
void fn_800FA72C(MQ *mq, void *msgArray, s32 msgCount) {
    OSInitThreadQueue(&mq->q0);
    OSInitThreadQueue(&mq->q1);
    mq->msgArray = msgArray;
    mq->firstIndex = 0;
    mq->msgCount = msgCount;
    mq->usedCount = 0;
}
#pragma peephole reset
#pragma peephole off
s32 fn_800FA78C(MsgQ *mq, void *msg, s32 flags) {
    s32 en = OSDisableInterrupts();
    while (mq->msgCount <= mq->usedCount) {
        if (!(flags & 1)) {
            OSRestoreInterrupts(en);
            return 0;
        }
        fn_800FD2CC(mq);
    }
    mq->msgArray[(mq->firstIndex + mq->usedCount) % mq->msgCount] = msg;
    mq->usedCount++;
    fn_800FD3B8(mq->queue);
    OSRestoreInterrupts(en);
    return 1;
}
#pragma peephole reset
#pragma scheduling reset
s32 fn_800FA854(MsgQ *mq, void **msg, s32 flags) {
    s32 block;
    s32 en;
    en = OSDisableInterrupts();
    block = flags & 1;
    while (mq->usedCount == 0) {
        if (block == 0) {
            OSRestoreInterrupts(en);
            return 0;
        }
        fn_800FD2CC(mq->queue);
    }
    if (msg != 0) {
        *msg = mq->msgArray[mq->firstIndex];
    }
    mq->firstIndex = (mq->firstIndex + 1) % mq->msgCount;
    mq->usedCount--;
    fn_800FD3B8(mq);
    OSRestoreInterrupts(en);
    return 1;
}

#pragma peephole on
s32 fn_800FA930(void) {
    return *(s32 *)0x80000028;
}

extern volatile u16 __DSPRegs4000[] : 0xCC004000;
extern volatile u16 __DSPRegs4010[] : 0xCC004010;
#pragma scheduling on
s32 fn_800FA93C(s32 arg0) {
    if (arg0 != 0) {
        __DSPRegs[8] = 0xFF;
        __OSMaskInterrupts(0xF0000000);
    }
    return 1;
}
#pragma scheduling reset
extern void __OSUnhandledException(u8, u32 *, u32, u32);
extern volatile u16 __CCRegs[] : 0xCC000000;
extern volatile u16 __MEMRegs[] : 0xCC004000;
#pragma scheduling off
extern volatile u16 __MEMRegsA[] : 0xCC004000;
extern volatile u16 __MEMRegsB[] : 0xCC000000;
void MEMIntrruptHandler(s32 interrupt, void *context) {
    u32 addr;
    u32 cause;
    cause = __MEMRegsA[0xF];
    addr = (((u32)__MEMRegsB[0x2012] & 0x3FF) << 16) | __MEMRegsA[0x11];
    __MEMRegsA[0x10] = 0;
    if (__OSErrorTable[15]) {
        ((void (*)(s32, void *, ...))__OSErrorTable[15])(15, context, cause, addr);
        return;
    }
    __OSUnhandledException(15, context, cause, addr);
}
#pragma scheduling reset
extern u8 Config24MB[];
extern u8 Config48MB[];
extern OSResetFn ResetFunctionInfo_8019FF60;
extern void RealMode(void*);
void OSRegisterResetFunction(OSResetFn *fn);
void __OSInitMemoryProtection(void) {
    u32 padding[12];
    u32 simulatedSize = *(u32*)0x800000F0;
    s32 enabled = OSDisableInterrupts();
    if (simulatedSize <= 0x01800000) {
        RealMode(Config24MB);
    } else if (simulatedSize <= 0x03000000) {
        RealMode(Config48MB);
    }
    __MEMRegs[0x10] = 0;
    __MEMRegs[0x8] = 0xFF;
    __OSMaskInterrupts(0xF0000000);
    __OSSetInterruptHandler(0, MEMIntrruptHandler);
    __OSSetInterruptHandler(1, MEMIntrruptHandler);
    __OSSetInterruptHandler(2, MEMIntrruptHandler);
    __OSSetInterruptHandler(3, MEMIntrruptHandler);
    __OSSetInterruptHandler(4, MEMIntrruptHandler);
    OSRegisterResetFunction(&ResetFunctionInfo_8019FF60);
    if (*(u32*)0x800000F0 < *(u32*)0x80000028 && *(u32*)0x800000F0 == 0x01800000) {
        __MEMRegs[0x14] = 2;
    }
    __OSUnmaskInterrupts(0x08000000);
    OSRestoreInterrupts(enabled);
}

#pragma scheduling reset
void OSInitThreadQueue();
void fn_800FAC1C(s32 *arg0) {
    OSInitThreadQueue();
    arg0[2] = 0;
    arg0[3] = 0;
}

extern s32 fn_800FC5A4(void);
extern void fn_800FC894(TN_800FC894 *, s32);
#pragma scheduling off
void fn_800FAC54(FMutex *m) {
    s32 en = OSDisableInterrupts();
    FThread *cur = (FThread *)fn_800FC5A4();
    FThread *owner;
    FMutex *tail;
    while (1) {
        owner = m->thread;
        if (owner == 0) {
            m->thread = cur;
            m->count++;
            tail = cur->mtail;
            if (tail == 0) {
                cur->mhead = m;
            } else {
                tail->next = m;
            }
            m->prev = tail;
            m->next = 0;
            cur->mtail = m;
            break;
        } else if (owner == cur) {
            m->count++;
            break;
        } else {
            cur->mutex = m;
            fn_800FC894((TN_800FC894 *)m->thread, cur->prio);
            fn_800FD2CC(m);
            cur->mutex = 0;
        }
    }
    OSRestoreInterrupts(en);
}

extern s32 fn_800FC698(TT_800FC698 *);
#pragma scheduling on
void fn_800FAD30(FMutex *m) {
    s32 en = OSDisableInterrupts();
    FT2 *cur = (FT2 *)fn_800FC5A4();
    FMutex *next;
    FMutex *prev;
    if (m->thread == (FThread *)cur) {
        if (--m->count == 0) {
            next = m->next;
            prev = m->prev;
            if (next == 0) {
                cur->mtail = prev;
            } else {
                next->prev = prev;
            }
            if (prev == 0) {
                cur->mhead = next;
            } else {
                prev->next = next;
            }
            m->thread = 0;
            if (cur->prio < cur->base) {
                cur->prio = fn_800FC698((TT_800FC698 *)cur);
            }
            fn_800FD3B8(m);
        }
    }
    OSRestoreInterrupts(en);
}
#pragma scheduling reset
void fn_800FADF8(void* qv) {
    char* q = qv;
    char* p;
    while ((p = *(char**)(q + 0x2F4)) != 0) {
        char* next = *(char**)(p + 0x10);
        if (next == 0) {
            *(char**)(q + 0x2F8) = 0;
        } else {
            *(char**)(next + 0x14) = 0;
        }
        *(char**)(q + 0x2F4) = next;
        *(char**)(p + 0xC) = 0;
        *(char**)(p + 8) = 0;
        fn_800FD3B8(p);
    }
}

s32 fn_800FAE68(void *arg0) {
    Q_800FAE68 *q = arg0;
    T_800FAE68 *h = q->head;
    T_800FAE68 *t;
    s32 prev = 0;
    if (h != 0 && h->unk2E4 != 0) return 0;
    if (q->tail != 0 && q->tail->unk2E0 != 0) return 0;
    for (t = h; t != 0; t = t->unk2E0) {
        if (t->unk2E0 != 0 && t != t->unk2E0->unk2E4) return 0;
        if (t->unk2E4 != 0 && t != t->unk2E4->unk2E0) return 0;
        if (t->unk2C8 != 4) return 0;
        if (t->unk2D0 < prev) return 0;
        prev = t->unk2D0;
    }
    if ((u32)q->unk8 != 0) {
        if (q->unkC <= 0) return 0;
    } else {
        if (q->unkC != 0) return 0;
    }
    return 1;
}

#pragma scheduling reset
s32 fn_800FAF68(N800FAF *arg0) {
    N800FAF *p = arg0->unk2F0;
    while (p != NULL && (p = p->unk8) != NULL) {
        if (p == arg0) {
            return 1;
        }
        p = p->unk2F0;
    }
    return 0;
}

#pragma scheduling off
s32 fn_800FAFA0(N800FAF *arg0) {
    N800FAF *p = arg0->unk2F4;
    while (p != NULL) {
        if (p->unk8 != arg0) {
            return 0;
        }
        if (fn_800FAE68(p) == 0) {
            return 0;
        }
        p = p->unk10;
    }
    return 1;
}
#pragma scheduling reset
void fn_800FB014(s32 arg0) {
    OSDisableInterrupts();
    ICFlashInvalidate();
}

void fn_800FB054(void) {
    extern s32 lbl_801FF9A0;
    lbl_801FF9A0 = 1;
}

void __OSReboot(s32 arg0) {
    extern s32 lbl_801CFDE0[];
    extern s32 lbl_801FF998;
    extern s32 lbl_801FF99C;
    extern s32 lbl_801FF9A0;
    extern void OSEnableInterrupts(void);
    extern void fn_800FB014(u32);
    extern void fn_800FB054(void);
    extern void fn_800FB320(s32);
    extern void ICInvalidateRange(u32, u32);
    extern void OSClearContext(void *);
    extern void OSSetCurrentContext(void *);
    extern void fn_8010580C(void);
    extern s32 fn_80107A1C(s32);
    extern s32 fn_80107D74(void);
    extern void fn_80107E58(void (*)(s32, s32));
    extern s32 fn_80107388(s32, void *, s32, s32, void *);
    extern s32 OSDisableInterrupts(void);
    extern u32 __OSMaskInterrupts(u32);
    extern u32 __OSUnmaskInterrupts(u32);
    f64 ctx[0x59];
    f64 blk1[6];
    f64 blk2[6];
    s32 st;
    u32 len;
    s32 off;

    OSDisableInterrupts();
    *(s32 *)0x817FFFFC = arg0;
    *(s32 *)0x817FFFF8 = 0;
    *(u8 *)0x800030E2 = 1;
    *(s32 *)0x812FDFF0 = lbl_801FF998;
    *(s32 *)0x812FDFEC = lbl_801FF99C;
    OSClearContext((void *)ctx);
    OSSetCurrentContext((void *)ctx);
    fn_8010580C();
    fn_80107A1C(1);
    fn_80107E58((void (*)(s32, s32))fn_800FB054);
    if (fn_80107D74() == 0) {
        fn_800FB320(*(s32 *)0x817FFFFC);
    }
    __OSMaskInterrupts(-0x20);
    __OSUnmaskInterrupts(0x400);
    OSEnableInterrupts();
    while (lbl_801FF9A0 == 0) {
    }
    fn_80107388((s32) blk1, lbl_801CFDE0, 0x20, 0x2440, 0);
    for (;;) {
        st = ((s32 *)blk1)[3];
        switch (st) {
        case 0:
            goto done1;
        case -1:
        case 2: case 3: case 4: case 5: case 6: case 7: case 8: case 9: case 10: case 11:
            fn_800FB320(*(s32 *)0x817FFFFC);
            break;
        }
    }
done1:
    len = (lbl_801CFDE0[6] + 0x1F) & ~0x1F;
    off = lbl_801CFDE0[5] + 0x20;
    while (lbl_801FF9A0 == 0) {
    }
    fn_80107388((s32) blk2, (void *)0x81300000, len, off + 0x2440, 0);
    for (;;) {
        st = ((s32 *)blk2)[3];
        switch (st) {
        case 0:
            goto done2;
        case -1:
        case 2: case 3: case 4: case 5: case 6: case 7: case 8: case 9: case 10: case 11:
            fn_800FB320(*(s32 *)0x817FFFFC);
            break;
        }
    }
done2:
    ICInvalidateRange(0x81300000, len);
    fn_800FB014(0x81300000);
}

void OSRegisterResetFunction(OSResetFn *fn) {
    OSResetFn *tmp;
    OSResetFn *cur;
    for (cur = ResetFunctionQueue_801FF9A8.head; cur != NULL && cur->priority <= fn->priority; cur = cur->next) {
    }
    if (cur == NULL) {
        tmp = ResetFunctionQueue_801FF9A8.tail;
        if (tmp == NULL) {
            ResetFunctionQueue_801FF9A8.head = fn;
        } else {
            tmp->next = fn;
        }
        fn->prev = tmp;
        fn->next = NULL;
        ResetFunctionQueue_801FF9A8.tail = fn;
        return;
    }
    fn->next = cur;
    tmp = cur->prev;
    cur->prev = fn;
    fn->prev = tmp;
    if (tmp == NULL) {
        ResetFunctionQueue_801FF9A8.head = fn;
        return;
    }
    tmp->next = fn;
}

void Reset(u32 arg0) {
    *(volatile s32 *)0xCC003024 = 3;
    *(volatile s32 *)0xCC003024 = arg0;
    while (1) { }
}

extern s32 lbl_801FF9B4;
extern s32 lbl_801FF9B8;
extern void (*lbl_801FF9B0)(void);
extern s64 lbl_801FF9C8;
extern void Reset(u32);
extern volatile u16 __VIRegs2000b[] : 0xCC002000;
#pragma scheduling off
extern volatile u32 __VIRegs2000w[] : 0xCC002000;
extern volatile u16 viRegB800FB320[] : 0xCC002000;
void fn_800FB320(s32 arg0) {
    void ICFlashInvalidate(void);
    OSDisableInterrupts();
    __VIRegs2000b[1] = 0;
    ICFlashInvalidate();
    Reset(arg0 * 8);
}
#pragma scheduling reset
typedef s32 (*ResetCb)(s32);
typedef struct RT { ResetCb f; u32 pri; struct RT *next; } RT;
extern s32 __OSSyncSram(void);
static inline s32 CallResetFunctions(s32 final) {
    RT *info;
    s32 err = 0;
    for (info = (RT *)ResetFunctionQueue_801FF9A8.head; info != NULL; info = info->next) {
        err |= !info->f(final);
    }
    err |= !__OSSyncSram();
    return err == 0;
}

#pragma auto_inline on
#pragma inline_depth(2)
void OSResetSystem(s32 reset, u32 resetCode, s32 forceMenu) {
    extern void OSCancelThread(char *);
    extern void __OSReboot(s32);
    extern void __OSStopAudioSystem(void);
    extern s32 __PADDisableRecalibration(s32);
    extern s32 __OSSyncSram(void);
    extern s32 *__OSLockSram(void);
    extern void __OSUnlockSram(s32);
    extern void OSDisableInterrupts(void);
    extern void OSEnableScheduler(void);
    extern void LCDisable(void);
    extern void *memset(void *, int, u32);
    typedef s32 (*ResetCb)(s32);
    typedef struct RT { ResetCb f; u32 pri; struct RT *next; } RT;
    RT *info;
    s32 rc;
    s32 prev;
    char *thread;
    s32 done;
    u16 *dsp;
    OSDisableScheduler();
    __OSStopAudioSystem();
    if (reset == 2) {
        prev = __PADDisableRecalibration(1);
    }
    do {
        info = (RT *)ResetFunctionQueue_801FF9A8.head;
        rc = 0;
        for (; info != NULL; info = info->next) {
            rc |= !info->f(0);
        }
        rc |= !__OSSyncSram();
        done = (rc != 0) ? 0 : 1;
    } while (!done);
    if (reset == 1 && forceMenu) {
        s8 *sram = (s8 *)__OSLockSram();
        sram[0x13] |= 0x40;
        __OSUnlockSram(1);
        while (!__OSSyncSram()) {
        }
    }
    OSDisableInterrupts();
    info = (RT *)ResetFunctionQueue_801FF9A8.head;
    rc = 0;
    for (; info != NULL; info = info->next) {
        rc |= !info->f(1);
    }
    __OSSyncSram();
    LCDisable();
    if (reset == 1) {
        OSDisableInterrupts();
        dsp = (u16 *)(0xCC000000 + 0x2000);
        dsp[1] = 0;
        ICFlashInvalidate();
        Reset(resetCode * 8);
    } else if (reset == 0) {
        for (thread = *(char **)0x800000DC; thread != NULL; thread = *(char **)(thread + 0x2FC)) {
            u16 st = *(u16 *)(thread + 0x2C8);
            if (st == 1 || st == 4) OSCancelThread(thread);
        }
        OSEnableScheduler();
        ((void (*)(s32, s32))__OSReboot)(resetCode, forceMenu);
    }
    for (thread = *(char **)0x800000DC; thread != NULL; thread = *(char **)(thread + 0x2FC)) {
        u16 st = *(u16 *)(thread + 0x2C8);
        if (st == 1 || st == 4) OSCancelThread(thread);
    }
    memset((void *)0x80000040, 0, 0x8C);
    memset((void *)0x800000D4, 0, 0x14);
    memset((void *)0x800000F4, 0, 4);
    memset((void *)0x80003000, 0, 0xC0);
    memset((void *)0x800030C8, 0, 0xC);
    __PADDisableRecalibration(prev);
}
#pragma peephole off
u32 OSGetResetCode(void) {
    u32 v;
    if (*(u8 *)0x800030E2 != 0) {
        return 0x80000000;
    }
    v = __PIRegs3000[9];
    v = v & 0xFFFFFFF8;
    return v >> 3;
}
#pragma peephole reset
extern u32 lbl_801FF9CC;
void __OSResetSWInterruptHandler(void) {
    s32 pad[2];
    u32 wait;
    s64 t;
    s64 s = __OSGetSystemTime();
    lbl_801FF9C8 = s;
    wait = ((*(u32 *)0x800000F8 >> 2) / 125000) * 100 / 8;
    for (;;) {
        t = __OSGetSystemTime() - lbl_801FF9C8;
        if (!(t < (s64)wait)) {
            break;
        }
        if (*(u32 *)0xCC003000 & 0x10000) {
            break;
        }
    }
    if (!(*(u32 *)0xCC003000 & 0x10000)) {
        lbl_801FF9B4 = 1;
        lbl_801FF9B8 = 1;
        __OSMaskInterrupts(0x200);
        if (lbl_801FF9B0 != 0) {
            void (*cb)(void) = lbl_801FF9B0;
            lbl_801FF9B0 = 0;
            cb();
        }
    }
    *(u32 *)0xCC003000 = 2;
}

extern s64 lbl_801FF9C0;
extern s64 __OSStartTime;
#pragma scheduling off
s32 fn_800FB6F4(void) {
    extern long long fn_800EC1E8(long long, long long);
    s32 enabled;
    s32 state;
    s64 now;
    u32 reg;

    enabled = OSDisableInterrupts();
    now = __OSGetSystemTime();
    reg = *(u32 *)0xCC003000;
    if (!(reg & 0x10000)) {
        if (lbl_801FF9B4 == 0) {
            lbl_801FF9B4 = 1;
            state = (lbl_801FF9C0 != 0) ? 1 : 0;
            lbl_801FF9C8 = now;
        } else {
            state = (lbl_801FF9C0 != 0 || (s64)((((*(u32 *)0x800000F8 >> 2) / 125000) * 100) / 8) < now - lbl_801FF9C8) ? 1 : 0;
        }
    } else if (lbl_801FF9B4 != 0) {
        lbl_801FF9B4 = 0;
        state = lbl_801FF9B8;
        if (state) {
            lbl_801FF9C0 = now;
        } else {
            lbl_801FF9C0 = 0;
        }
    } else if (lbl_801FF9C0 != 0 && now - lbl_801FF9C0 < (s64)(((*(u32 *)0x800000F8 >> 2) / 1000) * 40)) {
        state = 1;
    } else {
        state = 0;
        lbl_801FF9C0 = 0;
    }
    lbl_801FF9B8 = state;
    if (*(u8 *)0x800030E3 & 0x3F) {
        s64 fire = (*(u8 *)0x800030E3 & 0x3F) * 60;
        fire = __OSStartTime + fire * (*(u32 *)0x800000F8 >> 2);
        if (fire < now) {
            now -= fire;
            now = fn_800EC1E8(now, *(u32 *)0x800000F8 >> 2);
            now = fn_800EC1E8(now, 2);
            if ((now & 1) == 0) {
                state = 1;
            } else {
                state = 0;
            }
        }
    }
    OSRestoreInterrupts(enabled);
    return state;
}
#pragma scheduling reset
void fn_800FB98C(void) {
    M2C_UNK fn_800FB6F4();
    fn_800FB6F4();
}

#pragma peephole off
void fn_800FB9AC(void) {
    extern char Scb_801CFE00[];
    extern s32 fn_800FBA0C(void *, s32, s32);
    char *sram = Scb_801CFE00;
    s32 *flush = (s32 *)(sram + 0x40);
    s32 pad;
    pad = 0;
    *(s32 *)(sram + 0x4C) = fn_800FBA0C(sram + *flush, *flush, 0x40 - *flush);
    if (*(s32 *)(sram + 0x4C) != 0) {
        *flush = 0x40;
    }
}
#pragma peephole reset
s32 fn_800FBA0C(s32 arg0, s32 arg1, s32 arg2) {
    extern s32 EXISelect(s32, s32, s32);
    extern s32 EXIImm(s32, s32 *, s32, s32, s32);
    extern s32 EXISync(s32);
    s32 cmd;
    s32 err;

    if (EXILock(0, 1, (u32)fn_800FB9AC) == 0) {
        return 0;
    }
    if (EXISelect(0, 1, 3) == 0) {
        EXIUnlock(0);
        return 0;
    }
    arg1 <<= 6;
    cmd = (arg1 + 0x100) | 0xA0000000;
    err = !EXIImm(0, &cmd, 4, 1, 0);
    err |= !EXISync(0);
    err |= !fn_800FE4B0(0, arg0, arg2, 1);
    err |= !EXIDeselect(0);
    EXIUnlock(0);
    return !err;
}
#pragma scheduling reset
static inline s32 ReadSram(void *buffer) {
    extern void DCInvalidateRange(void *, u32);
    extern s32 EXIDma(s32, void *, s32, s32, u32);
    extern s32 EXISelect(s32, s32, s32);
    extern s32 EXIImm(s32, u32 *, s32, s32, s32);
    extern s32 EXISync(s32);
    s32 err = 0;
    u32 cmd;
    DCInvalidateRange(buffer, 0x40);
    if (EXILock(0, 1, 0)) {
        if (!EXISelect(0, 1, 3)) {
            EXIUnlock(0);
        } else {
            cmd = 0x20000100;
            err = !EXIImm(0, &cmd, 4, 1, 0);
            err |= !EXISync(0);
            err |= !EXIDma(0, buffer, 0x40, 0, 0);
            err |= !EXISync(0);
            err |= !EXIDeselect(0);
            EXIUnlock(0);
            err = !err;
        }
    }
    return err;
}

void __OSInitSram(void) {
    extern char Scb_801CFE00[];
    extern void DCInvalidateRange(void *, u32);
    extern s32 EXIDma(s32, u32, s32, s32, u32);
    extern s32 EXISelect(s32, s32, s32);
    extern s32 EXIImm(s32, s32, s32, s32, s32);
    extern s32 EXISync(s32);
    u32 cmd;
    char *sram = Scb_801CFE00;
    s32 err = 0;
    *(s32 *)(sram + 0x44) = err;
    *(s32 *)(sram + 0x48) = err;
    DCInvalidateRange(sram, 0x40);
    if (EXILock(0, 1, 0)) {
        if (!EXISelect(0, 1, 3)) {
            EXIUnlock(0);
        } else {
            cmd = 0x20000100;
            err = !EXIImm(0, (s32)&cmd, 4, 1, 0);
            err |= !EXISync(0);
            err |= !EXIDma(0, (u32)sram, 0x40, 0, 0);
            err |= !EXISync(0);
            err |= !EXIDeselect(0);
            EXIUnlock(0);
            err = !err;
        }
    }
    *(s32 *)(sram + 0x4C) = err;
    *(s32 *)(sram + 0x40) = 0x40;
}

#pragma scheduling on
s32 *__OSLockSram(void) {
    extern s32 Scb_801CFE00[];
    s32 *sram = Scb_801CFE00;
    s32 enabled = OSDisableInterrupts();
    s32 *lock = &sram[0x12];
    if (*lock != 0) {
        OSRestoreInterrupts(enabled);
        sram = 0;
    } else {
        sram[0x11] = enabled;
        *lock = 1;
    }
    return sram;
}
#pragma scheduling reset
s32 *fn_800FBCB4(void) {
    extern s32 Scb_801CFE00[];
    s32 *sram = Scb_801CFE00;
    s32 enabled = OSDisableInterrupts();
    s32 *lock = &sram[0x12];
    if (*lock != 0) {
        OSRestoreInterrupts(enabled);
        return 0;
    }
    sram[0x11] = enabled;
    *lock = 1;
    return sram + 5;
}

#pragma scheduling reset
s32 fn_800FBD10(s32 commit, u32 offset) {
    extern char Scb_801CFE00[];
    extern s32 EXISelect(s32, s32, s32);
    extern s32 EXIImm(s32, u32 *, s32, s32, s32);
    extern s32 EXISync(s32);
    extern void OSRestoreInterrupts(s32);
    char *sram = Scb_801CFE00;
    if (commit) {
        u32 *flush;
        if (offset == 0) {
            u16 *p;
            u16 *end;
            if ((u32)((u8)sram[0x13] & 3) > 2) {
                sram[0x13] &= ~3;
            }
            *(u16 *)(sram + 2) = 0;
            end = (u16 *)(sram + 0x14);
            *(u16 *)sram = 0;
            for (p = (u16 *)(sram + 0xC); p < end; p++) {
                *(u16 *)sram += *p;
                *(u16 *)(sram + 2) += ~*p;
            }
        }
        {
            u32 err;
            char *buf;
            s32 len;
            s32 r;
            u32 cur = *(u32 *)(sram + 0x40);
            flush = (u32 *)(sram + 0x40);
            if (offset < cur) {
                *flush = offset;
            }
            err = *flush;
            len = 0x40 - err;
            buf = sram + err;
            if (!EXILock(0, 1, (u32)fn_800FB9AC)) {
                r = 0;
            } else if (!EXISelect(0, 1, 3)) {
                EXIUnlock(0);
                r = 0;
            } else {
                u32 cmd = ((err << 6) + 0x100) | 0xA0000000;
                err = !EXIImm(0, &cmd, 4, 1, 0);
                err |= !EXISync(0);
                err |= !fn_800FE4B0(0, (s32)buf, len, 1);
                err |= !EXIDeselect(0);
                EXIUnlock(0);
                r = !err;
            }
            *(s32 *)(sram + 0x4C) = r;
            if (*(s32 *)(sram + 0x4C) != 0) {
                *flush = 0x40;
            }
        }
    }
    *(s32 *)(sram + 0x48) = 0;
    OSRestoreInterrupts(*(s32 *)(sram + 0x44));
    return *(s32 *)(sram + 0x4C);
}
void __OSUnlockSram(s32 commit) {
    extern void fn_800FBD10(s32, s32);
    fn_800FBD10(commit, 0);
}

void fn_800FC03C(s32 commit) {
    extern void fn_800FBD10(s32, s32);
    fn_800FBD10(commit, 0x14);
}

s32 __OSSyncSram(void) {
    extern char Scb_801CFE00[];
    return *(s32 *)(Scb_801CFE00 + 0x4C);
}

#pragma scheduling off
s32 fn_800FC070(s32 arg0, s32 arg1, s32 arg2) {
    extern void DCInvalidateRange(void *, u32);
    extern s32 EXIDma(s32, u32, s32, s32, u32);
    extern s32 EXISelect(s32, s32, s32);
    extern s32 EXIImm(s32, s32, s32, s32, s32);
    extern s32 EXISync(s32);
    u32 cmd;
    s32 err;
    DCInvalidateRange((void *)arg0, arg1);
    if (!EXILock(0, 1, 0)) {
        return 0;
    }
    if (!EXISelect(0, 1, 3)) {
        EXIUnlock(0);
        return 0;
    }
    cmd = arg2 << 6;
    err = !EXIImm(0, (s32)&cmd, 4, 1, 0);
    err |= !EXISync(0);
    err |= !EXIDma(0, arg0, arg1, 0, 0);
    err |= !EXISync(0);
    err |= !EXIDeselect(0);
    EXIUnlock(0);
    return !err;
}
#pragma scheduling reset
s32 fn_800FC194(void) {
    extern s32 Scb_801CFE00[];
    extern s32 OSDisableInterrupts(void);
    extern void OSRestoreInterrupts(s32);
    extern void fn_800FBD10(s32, s32);
    s32 pad[4];
    s32 *sram = Scb_801CFE00;
    s32 enabled = OSDisableInterrupts();
    s32 *lock = &sram[0x12];
    s32 locked;
    if (*lock != 0) {
        OSRestoreInterrupts(enabled);
        sram = 0;
    } else {
        sram[0x11] = enabled;
        *lock = 1;
    }
    if (*((u8 *)sram + 0x13) & 4) {
        locked = 1;
    } else {
        locked = 0;
    }
    fn_800FBD10(0, 0);
    return locked;
}
#pragma peephole off
void fn_800FC214(s32 arg0) {
    typedef struct { s32 pad[0x11]; s32 en; s32 lock; } SB;
    extern s32 Scb_801CFE00[];
    extern void fn_800FBD10(s32, s32);
    s32 pad[2];
    u8 *base = (u8 *)Scb_801CFE00;
    s32 *sram = Scb_801CFE00;
    u32 flag = (arg0 << 2) & 4;
    s32 enabled = OSDisableInterrupts();
    s32 *lock = &sram[0x12];
    if (*lock != 0) {
        OSRestoreInterrupts(enabled);
        base = 0;
    } else {
        sram[0x11] = enabled;
        *lock = 1;
    }
    if (flag == (base[0x13] & 4)) {
        fn_800FBD10(0, 0);
        return;
    }
    base[0x13] = base[0x13] & ~4;
    base[0x13] = base[0x13] | flag;
    fn_800FBD10(1, 0);
}
#pragma scheduling on
u16 fn_800FC2B8(s32 idx) {
    extern s32 Scb_801CFE00[];
    extern void fn_800FBD10(s32, s32);
    s32 *sram = Scb_801CFE00;
    s32 enabled = OSDisableInterrupts();
    s32 *lock = &sram[0x12];
    SramView *v;
    u16 val;
    s32 pad[2];
    if (*lock != 0) {
        OSRestoreInterrupts(enabled);
        v = 0;
    } else {
        sram[0x11] = enabled;
        *lock = 1;
        v = (SramView *)(Scb_801CFE00 + 5);
    }
    val = v->a[idx + 10];
    fn_800FBD10(0, 0x14);
    return val;
}
#pragma peephole reset
void fn_800FC33C(s32 idx, u16 val) {
    extern s32 Scb_801CFE00[];
    extern void fn_800FBD10(s32, s32);
    s32 *sram = Scb_801CFE00;
    s32 enabled = OSDisableInterrupts();
    s32 *lock = &sram[0x12];
    SramView *v;
    s32 pad[2];
    if (*lock != 0) {
        OSRestoreInterrupts(enabled);
        v = 0;
    } else {
        sram[0x11] = enabled;
        *lock = 1;
        v = (SramView *)(Scb_801CFE00 + 5);
    }
    if (v->a[idx + 10] != val) {
        v->a[idx + 10] = val;
        fn_800FBD10(1, 0x14);
    } else {
        fn_800FBD10(0, 0x14);
    }
}
#pragma peephole off
void __OSInitSystemCall(void) {
    extern char __OSSystemCallVectorStart[];
    extern char __OSSystemCallVectorEnd[];
    extern void *memcpy(void *, const void *, u32);
    extern void DCFlushRangeNoSync(void *, u32);
    extern void ICInvalidateRange(void *, u32);
    void *addr = (void *)0x80000C00;
    memcpy(addr, __OSSystemCallVectorStart, __OSSystemCallVectorEnd - __OSSystemCallVectorStart);
    DCFlushRangeNoSync(addr, 0x100);
    __sync();
    ICInvalidateRange(addr, 0x100);
}
#pragma peephole reset
void __OSThreadInit(void) {
    OSTBase *b = (OSTBase *)RunQueue_801CFE58;
    OSTInit *t = (OSTInit *)((u8 *)b + 0x410);
    s32 i;
    OSTInit *prev;
    OSTInit **q;
    b->state = 2;
    b->attr = 1;
    b->base = 16;
    b->priority = 16;
    b->suspend = 0;
    b->val = -1;
    b->mutex = 0;
    OSInitThreadQueue(t->joinQueue);
    b->mq1 = 0;
    b->mq0 = 0;
    ((OSLow *)0x80000000)->curCtx = t;
    OSClearContext((void *)t);
    OSSetCurrentContext((void *)t);
    b->stackBase = _stack_addr;
    b->stackEnd = (u32 *)_stack_end;
    *((u32 **)((u8 *)b + 0x718))[0] = 0xDEADBABE;
    RunQueueBits_801FF9D0 = 0;
    ((OSLow *)0x80000000)->curThread = t;
    RunQueueHint_801FF9D4 = 0;
    for (i = 0; i <= 31; i++) {
        OSInitThreadQueue(&RunQueue_801CFE58[i]);
    }
    OSInitThreadQueue((OSTQ *)0x800000DC);
    q = (OSTInit **)0x800000DC;
    prev = *++q;
    if (prev == 0) {
        *(OSTInit **)0x800000DC = t;
    } else {
        prev->activeNext = t;
    }
    t->activePrev = prev;
    t->activeNext = 0;
    *q = t;
    OSClearContext((void *)((u8 *)b + 0x720));
    Reschedule_801FF9D8 = 0;
}
#pragma peephole off
void OSInitThreadQueue(void *arg0) {
    M2C_FIELD(arg0, s32 *, 4) = 0;
    M2C_FIELD(arg0, s32 *, 0) = 0;
}

s32 fn_800FC5A4(void) {
    return *(s32 *)0x800000E4;
}

#pragma peephole off
s32 OSDisableScheduler(void) {
    s32 enabled = OSDisableInterrupts();
    s32 count = Reschedule_801FF9D8++;
    OSRestoreInterrupts(enabled);
    return count;
}
#pragma peephole on
s32 OSEnableScheduler(void) {
    s32 old = OSDisableInterrupts();
    s32 r = Reschedule_801FF9D8;
    Reschedule_801FF9D8 = r - 1;
    OSRestoreInterrupts(old);
    return r;
}

void fn_800FC630(RQThread *thread) {
    RQQueue *queue = thread->queue;
    RQThread *next = thread->next;
    RQThread *prev = thread->prev;
    if (next == 0) {
        queue->tail = prev;
    } else {
        next->prev = prev;
    }
    if (prev == 0) {
        queue->head = next;
    } else {
        prev->next = next;
    }
    if (queue->head == 0) {
        RunQueueBits_801FF9D0 &= ~(1u << (31 - thread->priority));
    }
    thread->queue = 0;
}

typedef struct OT_800FCED4 OT_800FCED4;
typedef struct OQ_800FCED4 { OT_800FCED4 *head; OT_800FCED4 *tail; } OQ_800FCED4;
typedef struct OM_800FCED4 { OQ_800FCED4 queue; OT_800FCED4 *thread; s32 count; struct OM_800FCED4 *link; } OM_800FCED4;
struct OT_800FCED4 {
    char pad0[0x2c8];
    u16 state;
    u16 detached;
    s32 suspend;
    s32 priority;
    s32 base;
    s32 val;
    OQ_800FCED4 *queue;
    OT_800FCED4 *next;
    OT_800FCED4 *prev;
    OQ_800FCED4 *queueJoin[2];
    OM_800FCED4 *mutex;
    OM_800FCED4 *mutexHead;
    OM_800FCED4 *mutexTail;
};

static inline s32 EffPrio_800FCED4(OT_800FCED4 *thread) {
    s32 prio = thread->base;
    OM_800FCED4 *m;
    for (m = thread->mutexHead; m; m = m->link) {
        OT_800FCED4 *h = m->queue.head;
        if (h && h->priority < prio) {
            prio = h->priority;
        }
    }
    return prio;
}

static inline s32 EffPrio(char *thread) {
    char *m;
    s32 best = *(s32 *)(thread + 0x2d4);
    for (m = *(char **)(thread + 0x2f4); m != 0; m = *(char **)(m + 0x10)) {
        char *h = *(char **)m;
        if (h != 0) {
            s32 pr = *(s32 *)(h + 0x2d0);
            if (pr < best) {
                best = pr;
            }
        }
    }
    return best;
}

s32 fn_800FC698(TT_800FC698 *t) {
    s32 best = t->base;
    TL_800FC698 *l;
    for (l = t->list; l != NULL; l = l->next) {
        TT_800FC698 *o = l->thr;
        if (o != NULL && o->prio < best) {
            best = o->prio;
        }
    }
    return best;
}

#pragma scheduling off
TN_800FC894 *fn_800FC6D4(TN_800FC894 *arg0, s32 arg1) {
    RT_800FD3B8 *t = (RT_800FD3B8 *)arg0;
    RT_800FD3B8 *p;
    RT_800FD3B8 *n;
    WThreadQ *q;

    switch (t->state) {
    case 1:
        fn_800FC630((RQThread *)t);
        t->priority = arg1;
        t->queue = (WThreadQ *)&RunQueue_801CFE58[t->priority];
        n = (RT_800FD3B8 *)t->queue->tail;
        if (n == NULL) {
            t->queue->head = (struct WThread *)t;
        } else {
            n->next = t;
        }
        t->prev = n;
        t->next = NULL;
        t->queue->tail = (struct WThread *)t;
        RunQueueBits_801FF9D0 |= 1 << (31 - t->priority);
        RunQueueHint_801FF9D4 = 1;
        break;
    case 4: {
        RT_800FD3B8 *nx = t->next;
        RT_800FD3B8 *pv = t->prev;
        if (nx == NULL) {
            t->queue->tail = (struct WThread *)pv;
        } else {
            nx->prev = pv;
        }
        if (pv == NULL) {
            t->queue->head = (struct WThread *)nx;
        } else {
            pv->next = nx;
        }
        t->priority = arg1;
        q = t->queue;
        p = (RT_800FD3B8 *)q->head;
        while (p != NULL && p->priority <= t->priority) {
            p = p->next;
        }
        if (p == NULL) {
            n = (RT_800FD3B8 *)q->tail;
            if (n == NULL) {
                q->head = (struct WThread *)t;
            } else {
                n->next = t;
            }
            t->prev = n;
            t->next = NULL;
            t->queue->tail = (struct WThread *)t;
        } else {
            t->next = p;
            n = p->prev;
            p->prev = t;
            t->prev = n;
            if (n == NULL) {
                t->queue->head = (struct WThread *)t;
            } else {
                n->next = t;
            }
        }
        {
            u8 *w = *(u8 **)((u8 *)t + 0x2f0);
            if (w != NULL) {
                return *(TN_800FC894 **)(w + 8);
            }
        }
        break;
    }
    case 2:
        RunQueueHint_801FF9D4 = 1;
        t->priority = arg1;
        break;
    }
    return NULL;
}
#pragma scheduling reset
void fn_800FC894(TN_800FC894 *p, s32 prio) {
    do {
        if (p->a > 0 || p->b <= prio) break;
        p = fn_800FC6D4(p, prio);
    } while (p != NULL);
}

RT_800FD3B8 *SelectThread(s32 force) {
    extern u32 fn_800F844C(void *);
    extern void OSLoadContext(void *);
    extern void OSEnableInterrupts(void);
    extern void OSSetCurrentContext(void *);
    RQ_800FD3B8 *rq = RunQueue_801CFE58;
    RT_800FD3B8 *cur;
    RT_800FD3B8 *next;
    RT_800FD3B8 *n;
    RQ_800FD3B8 *q;
    s32 i;
    u32 r;

    if (Reschedule_801FF9D8 > 0) {
        return NULL;
    }
    r = fn_800F8440();
    cur = *(RT_800FD3B8 **)0x800000E4;
    if (r != (u32)cur) {
        return NULL;
    }
    if (cur != NULL) {
        if (cur->state == 2) {
            if (force == 0 && cur->priority <= __cntlzw(RunQueueBits_801FF9D0)) {
                return NULL;
            }
            cur->state = 1;
            cur->queue = (WThreadQ *)&rq[cur->priority];
            n = (RT_800FD3B8 *)cur->queue->tail;
            if (n == NULL) {
                cur->queue->head = (struct WThread *)cur;
            } else {
                n->next = cur;
            }
            cur->prev = n;
            cur->next = NULL;
            cur->queue->tail = (struct WThread *)cur;
            RunQueueBits_801FF9D0 |= 1 << (31 - cur->priority);
            RunQueueHint_801FF9D4 = 1;
        }
        if (!(*(u16 *)((u8 *)cur + 0x1a2) & 2) && fn_800F844C(cur) != 0) {
            return NULL;
        }
    }
    *(RT_800FD3B8 **)0x800000E4 = NULL;
    if (RunQueueBits_801FF9D0 == 0) {
        OSSetCurrentContext((u8 *)rq + 0x720);
        do {
            OSEnableInterrupts();
            while (RunQueueBits_801FF9D0 == 0) {
            }
            OSDisableInterrupts();
        } while (RunQueueBits_801FF9D0 == 0);
        OSClearContext((void *)((u8 *)rq + 0x720));
    }
    RunQueueHint_801FF9D4 = 0;
    i = __cntlzw(RunQueueBits_801FF9D0);
    q = &rq[i];
    next = q->head;
    n = next->next;
    if (n == NULL) {
        q->tail = NULL;
    } else {
        n->prev = NULL;
    }
    q->head = n;
    if (q->head == NULL) {
        RunQueueBits_801FF9D0 &= ~(1 << (31 - i));
    }
    next->queue = NULL;
    next->state = 2;
    *(RT_800FD3B8 **)0x800000E4 = next;
    OSSetCurrentContext(next);
    OSLoadContext(next);
    return next;
}

void __OSReschedule(void) {
    M2C_UNK SelectThread(M2C_UNK);
    extern s32 RunQueueHint_801FF9D4;
    if ((s32) RunQueueHint_801FF9D4 != 0) {
        SelectThread(0);
    }
}

extern void fn_800F85D0(void *, void *, int, int, void *);
extern void fn_800FCC34(s32);
extern char *__AQ[] : 0x800000DC;
#pragma scheduling off
s32 fn_800FCB14(char *thread, void *func, void *param, char *stack, s32 size, s32 prio, s32 attr) {
    char *sp;
    char *tail;
    s32 en;
    if (prio < 0 || prio > 31) {
        return 0;
    }
    *(s16 *)(thread + 0x2c8) = 1;
    *(s16 *)(thread + 0x2ca) = attr & 1;
    *(s32 *)(thread + 0x2d4) = prio;
    *(s32 *)(thread + 0x2d0) = prio;
    *(s32 *)(thread + 0x2cc) = 1;
    *(s32 *)(thread + 0x2d8) = -1;
    *(s32 *)(thread + 0x2f0) = 0;
    *(s32 *)(thread + 0x2ec) = 0;
    *(s32 *)(thread + 0x2e8) = 0;
    *(s32 *)(thread + 0x2f8) = 0;
    *(s32 *)(thread + 0x2f4) = 0;
    sp = (char *)((u32)stack & ~7);
    *(s32 *)(sp - 8) = 0;
    *(s32 *)(sp - 4) = 0;
    fn_800F85D0(thread, func, (s32)(sp - 8), -1, (void *)1);
    *(void **)(thread + 0x84) = (void *)fn_800FCC34;
    *(void **)(thread + 0xc) = param;
    *(char **)(thread + 0x304) = stack;
    *(char **)(thread + 0x308) = stack - size;
    **(u32 **)(thread + 0x308) = 0xDEADBABE;
    en = OSDisableInterrupts();
    tail = __AQ[1];
    if (tail == 0) {
        __AQ[0] = thread;
    } else {
        *(char **)(tail + 0x2fc) = thread;
    }
    *(char **)(thread + 0x300) = tail;
    *(s32 *)(thread + 0x2fc) = 0;
    __AQ[1] = thread;
    OSRestoreInterrupts(en);
    return 1;
}
#pragma scheduling reset
extern RT_800FD3B8 *SelectThread(s32);
extern void fn_800FADF8(void *);
extern void fn_800FD3B8(void *);
#pragma push
#pragma peephole on
void fn_800FCC34(s32 arg0) {
    extern s32 RunQueueHint_801FF9D4;
    char *prev;
    char *next;
    char *cur;
    s32 enabled;

    enabled = OSDisableInterrupts();
    cur = *(char **)0x800000E4;
    OSClearContext((OSCtx *)cur);
    if (*(u16 *)(cur + 0x2CA) & 1) {
        prev = *(char **)(cur + 0x2FC);
        next = *(char **)(cur + 0x300);
        if (prev == 0) {
            *(char **)0x800000E0 = next;
        } else {
            *(char **)(prev + 0x300) = next;
        }
        if (next == 0) {
            *(char **)0x800000DC = prev;
        } else {
            *(char **)(next + 0x2FC) = prev;
        }
        *(u16 *)(cur + 0x2C8) = 0;
    } else {
        *(u16 *)(cur + 0x2C8) = 8;
        *(s32 *)(cur + 0x2D8) = arg0;
    }
    fn_800FADF8(cur);
    fn_800FD3B8(cur + 0x2E8);
    RunQueueHint_801FF9D4 = 1;
    if (RunQueueHint_801FF9D4 != 0) {
        SelectThread(0);
    }
    OSRestoreInterrupts(enabled);
}
#pragma optimization_level 1
void OSCancelThread(char *thread) {
    s32 enabled;
    char *p;
    s32 prio;
    enabled = OSDisableInterrupts();
    switch (*(u16 *)(thread + 0x2c8)) {
    case 1:
        if (*(s32 *)(thread + 0x2cc) <= 0) {
            fn_800FC630((RQThread *)thread);
        }
        break;
    case 2:
        RunQueueHint_801FF9D4 = 1;
        break;
    case 4: {
        char *prev = *(char **)(thread + 0x2e0);
        char *next = *(char **)(thread + 0x2e4);
        if (prev == 0) {
            *(char **)(*(char **)(thread + 0x2dc) + 4) = next;
        } else {
            *(char **)(prev + 0x2e4) = next;
        }
        if (next == 0) {
            **(char ***)(thread + 0x2dc) = prev;
        } else {
            *(char **)(next + 0x2e0) = prev;
        }
        *(s32 *)(thread + 0x2dc) = 0;
        if (*(s32 *)(thread + 0x2cc) <= 0) {
            char *q = *(char **)(thread + 0x2f0);
            if (q != 0) {
                p = *(char **)(q + 8);
                do {
                    if (*(s32 *)(p + 0x2cc) > 0) break;
                    prio = fn_800FC698((TT_800FC698 *)p);
                    if (*(s32 *)(p + 0x2d0) == prio) break;
                    p = (char *)fn_800FC6D4((TN_800FC894 *)p, prio);
                } while (p != 0);
            }
        }
        break;
    }
    default:
        OSRestoreInterrupts(enabled);
        return;
    }
    OSClearContext((OSCtx *)thread);
    if (*(u16 *)(thread + 0x2ca) & 1) {
        char *prev = *(char **)(thread + 0x2fc);
        char *next = *(char **)(thread + 0x300);
        if (prev == 0) {
            *(char **)0x800000E0 = next;
        } else {
            *(char **)(prev + 0x300) = next;
        }
        if (next == 0) {
            *(char **)0x800000DC = prev;
        } else {
            *(char **)(next + 0x2fc) = prev;
        }
        *(u16 *)(thread + 0x2c8) = 0;
    } else {
        *(u16 *)(thread + 0x2c8) = 8;
    }
    fn_800FADF8(thread);
    fn_800FD3B8(thread + 0x2e8);
    if (RunQueueHint_801FF9D4 != 0) {
        SelectThread(0);
    }
    OSRestoreInterrupts(enabled);
}
#pragma dont_inline off
#pragma auto_inline on
#pragma inline_depth(4)
#pragma peephole on
s32 fn_800FCED4(s32 arg) {
    OT_800FCED4 *thread = (OT_800FCED4 *)arg;
    s32 enabled = OSDisableInterrupts();
    s32 suspendCount = thread->suspend--;
    if (thread->suspend < 0) {
        thread->suspend = 0;
    } else if (thread->suspend == 0) {
        switch (thread->state) {
        case 1: {
            OT_800FCED4 *prev;
            thread->priority = EffPrio_800FCED4(thread);
            thread->queue = (OQ_800FCED4 *)&RunQueue_801CFE58[thread->priority];
            prev = thread->queue->tail;
            if (prev == 0) {
                thread->queue->head = thread;
            } else {
                prev->next = thread;
            }
            thread->prev = prev;
            thread->next = 0;
            thread->queue->tail = thread;
            RunQueueBits_801FF9D0 |= 1 << (31 - thread->priority);
            RunQueueHint_801FF9D4 = 1;
            break;
        }
        case 4: {
            OT_800FCED4 *next = thread->next;
            OT_800FCED4 *prev = thread->prev;
            OT_800FCED4 *p;
            if (next == 0) {
                thread->queue->tail = prev;
            } else {
                next->prev = prev;
            }
            if (prev == 0) {
                thread->queue->head = next;
            } else {
                prev->next = next;
            }
            thread->priority = EffPrio_800FCED4(thread);
            for (p = thread->queue->head; p && p->priority <= thread->priority; p = p->next) {
            }
            if (p == 0) {
                prev = thread->queue->tail;
                if (prev == 0) {
                    thread->queue->head = thread;
                } else {
                    prev->next = thread;
                }
                thread->prev = prev;
                thread->next = 0;
                thread->queue->tail = thread;
            } else {
                thread->next = p;
                prev = p->prev;
                p->prev = thread;
                thread->prev = prev;
                if (prev == 0) {
                    thread->queue->head = thread;
                } else {
                    prev->next = thread;
                }
            }
            if (thread->mutex) {
                OT_800FCED4 *t = thread->mutex->thread;
                do {
                    s32 pr;
                    if (t->suspend > 0) break;
                    pr = fn_800FC698((TT_800FC698 *)t);
                    if (t->priority == pr) break;
                    t = (OT_800FCED4 *)fn_800FC6D4((TN_800FC894 *)t, pr);
                } while (t);
            }
            break;
        }
        }
        if (RunQueueHint_801FF9D4 != 0) {
            SelectThread(0);
        }
    }
    OSRestoreInterrupts(enabled);
    return suspendCount;
}
#pragma peephole off
s32 fn_800FD15C(char *thread) {
    s32 enabled;
    s32 old;
    char *p;
    char *q;
    char *prev;
    char *next;
    char *tail;
    s32 prio;
    s32 *cnt = (s32 *)(thread + 0x2cc);
    enabled = OSDisableInterrupts();
    old = (*cnt)++;
    if (old == 0) {
        switch (*(u16 *)(thread + 0x2c8)) {
        case 2:
            RunQueueHint_801FF9D4 = 1;
            *(u16 *)(thread + 0x2c8) = 1;
            break;
        case 1:
            fn_800FC630((RQThread *)thread);
            break;
        case 4:
            prev = *(char **)(thread + 0x2e0);
            next = *(char **)(thread + 0x2e4);
            if (prev == 0) {
                *(char **)(*(char **)(thread + 0x2dc) + 4) = next;
            } else {
                *(char **)(prev + 0x2e4) = next;
            }
            if (next == 0) {
                **(char ***)(thread + 0x2dc) = prev;
            } else {
                *(char **)(next + 0x2e0) = prev;
            }
            *(s32 *)(thread + 0x2d0) = 0x20;
            tail = *(char **)(*(char **)(thread + 0x2dc) + 4);
            if (tail == 0) {
                **(char ***)(thread + 0x2dc) = thread;
            } else {
                *(char **)(tail + 0x2e0) = thread;
            }
            *(char **)(thread + 0x2e4) = tail;
            *(char **)(thread + 0x2e0) = 0;
            *(char **)(*(char **)(thread + 0x2dc) + 4) = thread;
            q = *(char **)(thread + 0x2f0);
            if (q != 0) {
                p = *(char **)(q + 8);
                do {
                    if (*(s32 *)(p + 0x2cc) > 0) break;
                    prio = fn_800FC698((TT_800FC698 *)p);
                    if (*(s32 *)(p + 0x2d0) == prio) break;
                    p = (char *)fn_800FC6D4((TN_800FC894 *)p, prio);
                } while (p != 0);
            }
            break;
        }
        if (RunQueueHint_801FF9D4 != 0) {
            SelectThread(0);
        }
    }
    OSRestoreInterrupts(enabled);
    return old;
}
#pragma pop
void fn_800FD2CC(void *arg) {
    WThreadQ *q = arg;
    s32 en = OSDisableInterrupts();
    WThread *cur = *(WThread **)0x800000E4;
    WThread *p;
    WThread *prev;
    cur->state = 4;
    cur->queue = q;
    for (p = q->head; p != 0 && p->priority <= cur->priority; p = p->next) {
    }
    if (p == 0) {
        prev = q->tail;
        if (prev == 0) {
            q->head = cur;
        } else {
            prev->next = cur;
        }
        cur->prev = prev;
        cur->next = 0;
        q->tail = cur;
    } else {
        cur->next = p;
        prev = p->prev;
        p->prev = cur;
        cur->prev = prev;
        if (prev == 0) {
            q->head = cur;
        } else {
            prev->next = cur;
        }
    }
    RunQueueHint_801FF9D4 = 1;
    if (RunQueueHint_801FF9D4 != 0) {
        SelectThread(0);
    }
    OSRestoreInterrupts(en);
}
#pragma scheduling reset
void fn_800FD3B8(void *arg) {
    RQ_800FD3B8 *queue = arg;
    RT_800FD3B8 *t;
    RT_800FD3B8 *n;
    RT_800FD3B8 *tail;
    s32 en = OSDisableInterrupts();
    while ((t = queue->head) != 0) {
        n = t->next;
        if (n == 0) {
            queue->tail = 0;
        } else {
            n->prev = 0;
        }
        queue->head = n;
        t->state = 1;
        if (t->count <= 0) {
            t->queue = (WThreadQ *)&RunQueue_801CFE58[t->priority];
            tail = ((RQ_800FD3B8 *)t->queue)->tail;
            if (tail == 0) {
                ((RQ_800FD3B8 *)t->queue)->head = t;
            } else {
                tail->next = t;
            }
            t->prev = tail;
            t->next = 0;
            ((RQ_800FD3B8 *)t->queue)->tail = t;
            RunQueueBits_801FF9D0 = RunQueueBits_801FF9D0 | (1u << (31 - t->priority));
            RunQueueHint_801FF9D4 = 1;
        }
    }
    if (RunQueueHint_801FF9D4 != 0) {
        SelectThread(0);
    }
    OSRestoreInterrupts(en);
}
#pragma scheduling reset
typedef struct CMtx_800FD558 { struct CThr_800FD558 *thread; u8 pad[0xC]; struct CMtx_800FD558 *next; } CMtx_800FD558;
typedef struct CThr_800FD558 {
    u8 pad0[0x2c8];
    u16 state;
    u16 attr;
    s32 suspend;
    s32 priority;
    s32 base;
    s32 val;
    struct CQ_800FD558 *queue;
    struct CThr_800FD558 *next;
    struct CThr_800FD558 *prev;
    u8 joinQueue[8];
    u32 mutexp;
    CMtx_800FD558 *mutex;
    u32 pad2F8;
    struct CThr_800FD558 *anext;
    struct CThr_800FD558 *aprev;
    u32 stackBase;
    u32 *stackEnd;
} CThr_800FD558;
typedef struct CQ_800FD558 { CThr_800FD558 *head; CThr_800FD558 *tail; } CQ_800FD558;
#define ARPT(line, off, cond) if (!(cond)) { OSReport(s + (off), line); fn_800F8BAC(s + 0x60, line, &lbl_801FEF40); }
extern char lbl_801FEF40;
static inline s32 EffPrio_800FD558(CThr_800FD558 *t) {
    s32 p = t->base;
    CMtx_800FD558 *m;
    for (m = t->mutex; m != 0; m = m->next) {
        if (m->thread != 0 && m->thread->priority < p) p = m->thread->priority;
    }
    return p;
}
static inline int Member_800FD558(CQ_800FD558 *q, CThr_800FD558 *t) {
    CThr_800FD558 *c;
    for (c = q->head; c != 0; c = c->next) {
        if (c == t) return 1;
    }
    return 0;
}
int fn_800FD4BC(TQ_800FD4BC *queue) {
    TH_800FD4BC *thread;
    if (queue->head != 0 && queue->head->prev != 0) return 0;
    if (queue->tail != 0 && queue->tail->next != 0) return 0;
    for (thread = queue->head; thread != 0; thread = thread->next) {
        if (thread->next != 0 && thread != thread->next->prev) return 0;
        if (thread->prev != 0 && thread != thread->prev->next) return 0;
    }
    return 1;
}

extern char lbl_8019FF70[];
s32 fn_800FD558(void) {
    char *s = lbl_8019FF70;
    CQ_800FD558 *rq = (CQ_800FD558 *)RunQueue_801CFE58;
    CQ_800FD558 *act = (CQ_800FD558 *)0x800000DC;
    CThr_800FD558 *thread;
    s32 cc = 0;
    s32 en = OSDisableInterrupts();
    s32 i;
    s32 pad[4];
    thread = (CThr_800FD558 *)rq;
    for (i = 0; i <= 31; i++, thread = (CThr_800FD558 *)((CQ_800FD558 *)thread + 1)) {
        CQ_800FD558 *p = (CQ_800FD558 *)thread;
        if (RunQueueBits_801FF9D0 & (1 << (31 - i))) {
            ARPT(0x566, 0, p->head != 0 && p->tail != 0);
        } else {
            ARPT(0x56b, 0x6C, p->head == 0 && p->tail == 0);
        }
        ARPT(0x56d, 0xCC, fn_800FD4BC((TQ_800FD4BC *)p));
    }
    ARPT(0x572, 0x114, act->head == 0 || act->head->aprev == 0);
    ARPT(0x574, 0x194, act->tail == 0 || act->tail->anext == 0);
    for (thread = act->head; thread != 0; thread = thread->anext) {
        cc++;
        ARPT(0x57c, 0x214, thread->aprev == 0 || thread->aprev->anext == thread);
        ARPT(0x57e, 0x290, thread->anext == 0 || thread->anext->aprev == thread);
        ARPT(0x581, 0x30C, *thread->stackEnd == 0xDEADBABE);
        ARPT(0x584, 0x360, thread->priority >= 0 && thread->priority <= 32);
        ARPT(0x585, 0x3D4, thread->suspend >= 0);
        ARPT(0x586, 0x410, fn_800FD4BC((TQ_800FD4BC *)&thread->joinQueue));
        switch (thread->state) {
        case 1:
            if (thread->suspend <= 0) {
                ARPT(0x58c, 0x45C, thread->queue == (CQ_800FD558 *)&rq[thread->priority]);
                ARPT(0x58d, 0x4B0, Member_800FD558(&rq[thread->priority], thread));
                ARPT(0x58e, 0x504, thread->priority == EffPrio_800FD558(thread));
            }
            break;
        case 2:
            ARPT(0x592, 0x560, thread->suspend <= 0);
            ARPT(0x593, 0x5A4, thread->queue == 0);
            ARPT(0x594, 0x504, thread->priority == EffPrio_800FD558(thread));
            break;
        case 4:
            ARPT(0x597, 0x5E0, thread->queue != 0);
            ARPT(0x598, 0x61C, fn_800FD4BC((TQ_800FD4BC *)thread->queue));
            ARPT(0x599, 0x660, Member_800FD558(thread->queue, thread));
            if (thread->suspend <= 0) {
                ARPT(0x59c, 0x504, thread->priority == EffPrio_800FD558(thread));
            } else {
                ARPT(0x5a0, 0x6A4, thread->priority == 32);
            }
            ARPT(0x5a2, 0x6E0, !fn_800FAF68((N800FAF *)thread));
            break;
        case 8:
            ARPT(0x5a6, 0x720, thread->mutex == 0 && thread->pad2F8 == 0);
            break;
        default:
            OSReport(s + 0x788, thread);
            fn_800F8BAC(s + 0x60, 0x5AC, &lbl_801FEF40);
            break;
        }
        ARPT(0x5b1, 0x7D0, fn_800FAFA0((N800FAF *)thread));
    }
    OSRestoreInterrupts(en);
    return cc;
}

extern long long OSGetTime(void);
#pragma push
#pragma peephole off
long long __OSGetSystemTime(void) {
    long enabled;
    long long *timeAdjustAddr = (long long *)0x800030D8;
    long long result;
    enabled = OSDisableInterrupts();
    result = OSGetTime() + *timeAdjustAddr;
    OSRestoreInterrupts(enabled);
    return result;
}
#pragma peephole off
void fn_800FDD2C(s32 days, s32 *out) {
    extern s32 lbl_801A0780[];
    extern s32 lbl_801A07B0[];
    s32 year;
    s32 base;
    s32 leaps;
    s32 tot;
    s32 *tbl;
    s32 month;
    s32 leap;
    s32 d4;

    out[6] = (days + 6) % 7;
    year = days / 365;
    base = year * 365;
    goto test;
dec:
    base -= 365;
    year -= 1;
test:
    if (year < 1) {
        leaps = 0;
    } else {
        leaps = (year - 1) / 400 + ((year + 3) / 4 - (year - 1) / 100);
    }
    tot = base + leaps;
    if (days < tot) {
        goto dec;
    }
    out[5] = year;
    out[7] = days - tot;
    leap = 1;
    d4 = 0;
    if ((year % 4) == 0 && (year % 100) != 0) {
        d4 = leap;
    }
    if (d4 == 0 && (year % 400) != 0) {
        leap = 0;
    }
    tbl = leap ? lbl_801A07B0 : lbl_801A0780;
    month = 12;
    do {
        month--;
    } while (tot < tbl[month]);
    out[4] = month;
    out[3] = tot - tbl[month] + 1;
}
#pragma peephole reset
extern u32 __OSBusClock2 : 0x800000F8;
void fn_800FDEC8(long long ticks, s32 *td) {
    extern long long fn_800EC1E8(long long, long long);
    extern long long fn_800EC404(long long, long long);
    s32 days, secs;
    long long d;
    d = fn_800EC404(ticks, *(u32 *)0x800000F8 >> 2);
    if (d < 0) {
        d += *(u32 *)0x800000F8 >> 2;
    }
    td[9] = fn_800EC404(fn_800EC1E8(d * 8, (*(u32 *)0x800000F8 >> 2) / 125000), 1000);
    td[8] = fn_800EC404(fn_800EC1E8(d, (*(u32 *)0x800000F8 >> 2) / 1000), 1000);
    ticks -= d;
    {
        long long sd = 86400;
        long long t;
        t = fn_800EC1E8(ticks, *(u32 *)0x800000F8 >> 2);
        days = fn_800EC1E8(t, sd) + 0xB2575;
        t = fn_800EC1E8(ticks, *(u32 *)0x800000F8 >> 2);
        secs = fn_800EC404(t, sd);
    }
    if (secs < 0) {
        days--;
        secs += 86400;
    }
    fn_800FDD2C(days, td);
    td[2] = secs / 60 / 60;
    td[1] = secs / 60 % 60;
    td[0] = secs % 60;
}

#pragma peephole reset
void __init_user(void) {
    M2C_UNK __init_cpp();
    __init_cpp();
}

#pragma optimization_level 0
void __init_cpp(void) {
    void (**f)(void);
    for (f = _ctors; *f != 0; f++) {
        (*f)();
    }
}
#pragma optimization_level reset
void _ExitProcess(void) {
    void PPCHalt(void);
    PPCHalt();
}

void fn_800FE160(s32 arg0, u32 *arg1) {
    extern u8 Ecb_801D0840[];
    extern u32 fn_800F9F14(s32);
    u32 *e = (u32 *)(Ecb_801D0840 + 0x80);
    switch (arg0) {
    case 0:
        if ((arg1[0] == 0 && *e == 0) || (arg1[3] & 0x10)) {
            __OSMaskInterrupts(0x410000);
        } else {
            __OSUnmaskInterrupts(0x410000);
        }
        break;
    case 1:
        if (arg1[0] == 0 || (arg1[3] & 0x10)) {
            __OSMaskInterrupts(0x80000);
        } else {
            __OSUnmaskInterrupts(0x80000);
        }
        break;
    case 2:
        if (fn_800F9F14(0x19) == 0 || (arg1[3] & 0x10)) {
            __OSMaskInterrupts(0x40);
        } else {
            __OSUnmaskInterrupts(0x40);
        }
        break;
    }
}

s32 EXIImm(s32 chan, s32 addr, s32 len, s32 type, s32 cb) {
    extern u8 Ecb_801D0840[];
    extern void fn_800FE844(s32, s32, s32, s32);
    volatile u32 *ecb = (volatile u32 *)(Ecb_801D0840 + chan * 0x40);
    s32 en = OSDisableInterrupts();
    u32 d;
    s32 i;
    if ((ecb[3] & 3) || !(ecb[3] & 4)) {
        OSRestoreInterrupts(en);
        return 0;
    }
    ecb[1] = cb;
    if (ecb[1] != 0) {
        fn_800FE844(chan, 0, 1, 0);
        __OSUnmaskInterrupts(0x200000U >> (chan * 3));
    }
    ecb[3] |= 2;
    if ((u32)type != 0) {
        i = 0;
        d = 0;
        while (i < len) {
            d |= ((u8 *)addr)[i] << ((3 - i) * 8);
            i++;
        }
        __EXIRegs68[chan * 5 + 4] = d;
    }
    ecb[5] = addr;
    ecb[4] = ((u32)type != 1) ? len : 0;
    __EXIRegs68[chan * 5 + 3] = (type << 2) | 1 | ((len - 1) << 4);
    OSRestoreInterrupts(en);
    return 1;
}

extern u8 Ecb_801D0840[];
extern u32 fn_800F9F14(s32);
extern s32 EXIImm(s32, s32, s32, s32, s32);
extern s32 EXISync(s32);
extern u32 fn_800FE844(s32, s32, s32, s32);
s32 fn_800FE4B0(s32 chan, s32 data, s32 len, s32 type) {
    extern s32 EXIImm(s32, s32, s32, s32, s32);
    extern s32 EXISync(s32);
    s32 n;
    while (len != 0) {
        n = (len < 4) ? len : 4;
        if (EXIImm(chan, data, n, type, 0) == 0) {
            return 0;
        }
        if (EXISync(chan) == 0) {
            return 0;
        }
        data += n;
        len -= n;
    }
    return 1;
}

s32 EXIDma(s32 chan, u32 addr, s32 len, s32 type, u32 cb) {
    extern u8 Ecb_801D0840[];
    extern void __OSUnmaskInterrupts(u32);
    extern void fn_800FE844(s32, s32, s32, s32);
    volatile u32 *ecb = (volatile u32 *)(Ecb_801D0840 + chan * 0x40);
    s32 en = OSDisableInterrupts();
    if ((ecb[3] & 3) || !(ecb[3] & 4)) {
        OSRestoreInterrupts(en);
        return 0;
    }
    ecb[1] = cb;
    if (ecb[1] != 0) {
        fn_800FE844(chan, 0, 1, 0);
        __OSUnmaskInterrupts(0x200000U >> (chan * 3));
    }
    ecb[3] |= 1;
    __EXIRegs68[chan * 5 + 1] = addr & 0x03FFFFE0;
    __EXIRegs68[chan * 5 + 2] = len;
    __EXIRegs68[chan * 5 + 3] = (type << 2) | 3;
    OSRestoreInterrupts(en);
    return 1;
}

extern u32 fn_800F6D10(void);
s32 EXISync(s32 chan) {
    s32 pad[2];
    volatile s32 *ecb = (volatile s32 *)(Ecb_801D0840 + chan * 0x40);
    volatile u32 *regs = __EXIRegs68 + chan * 5;
    s32 rc = 0;
    s32 en;
    while (ecb[3] & 4) {
        if (!(regs[3] & 1)) {
            en = OSDisableInterrupts();
            if (ecb[3] & 4) {
                if (ecb[3] & 3) {
                    if (ecb[3] & 2) {
                        s32 len = ecb[4];
                        if (len != 0) {
                            s32 i;
                            u32 d;
                            u8 *buf;
                            buf = (u8 *)ecb[5];
                            d = __EXIRegs68[chan * 5 + 4];
                            for (i = 0; i < len; i++) {
                                *buf++ = d >> ((3 - i) * 8);
                            }
                        }
                    }
                    ecb[3] &= ~3;
                }
                if (fn_800F6D10() != 0xFF || ecb[4] != 4 || (regs[0] & 0x70) || __EXIRegs68[chan * 5 + 4] != 0x1010000) {
                    rc = 1;
                }
            }
            OSRestoreInterrupts(en);
            break;
        }
    }
    return rc;
}

#pragma scheduling off
extern volatile u32 __EXIRegs[] : 0xCC006800;
u32 fn_800FE844(s32 chan, s32 a, s32 b, s32 c) {
    volatile u32 *reg = &__EXIRegs[chan * 5];
    u32 v = *reg;
    u32 old = v;
    v &= 0x7F5;
    if (a != 0) v |= 2;
    if (b != 0) v |= 8;
    if (c != 0) v |= 0x800;
    *reg = v;
    return old;
}
#pragma scheduling reset
extern s32 __EXIProbe(s32);
extern s32 fn_800FF680(s32, s32, s32 *);
void fn_800FE160(s32 arg0, u32 *arg1);
u32 fn_800FE88C(s32 chan, u32 val) {
    u32 *ecb = (u32 *)(Ecb_801D0840 + chan * 0x40);
    u32 old;
    s32 en;
    en = OSDisableInterrupts();
    old = *ecb;
    *ecb = val;
    if (chan != 2) {
        fn_800FE160(chan, ecb);
    } else {
        fn_800FE160(0, (u32 *)Ecb_801D0840);
    }
    OSRestoreInterrupts(en);
    return old;
}

extern u32 __OSLow80[] : 0x80000000;
extern s32 __OSTicks[] : 0x800030C0;
s32 __EXIProbe(s32 chan) {
    extern long long fn_800EC1E8(long long, long long);
    u8 *ecb = Ecb_801D0840 + chan * 0x40;
    s32 enabled;
    s32 rc;
    u32 status;
    s32 *tick;
    long long t;

    if (chan == 2) {
        return 1;
    }
    rc = 1;
    enabled = OSDisableInterrupts();
    status = __EXIRegs68[chan * 5];
    if (!(*(u32 *)(ecb + 0xC) & 8)) {
        if (status & 0x800) {
            u32 cur = __EXIRegs68[chan * 5];
            __EXIRegs68[chan * 5] = (cur & 0x7F5) | 0x800;
            *(u32 *)(ecb + 0x20) = 0;
            __OSTicks[chan] = 0;
        }
        if (status & 0x1000) {
            u32 div;
            s32 now;
            div = (__OSLow80[0xF8 / 4] / 4) / 1000;
            t = fn_800EC1E8(OSGetTime(), (u64)div);
            now = (s32)fn_800EC1E8(t, 100) + 1;
            tick = &__OSTicks[chan];
            if (*tick == 0) {
                *tick = now;
            }
            if (now - *tick < 3) {
                rc = 0;
            }
        } else {
            *(u32 *)(ecb + 0x20) = 0;
            __OSTicks[chan] = 0;
            rc = 0;
        }
    } else if (!(status & 0x1000) || (status & 0x800)) {
        *(u32 *)(ecb + 0x20) = 0;
        __OSTicks[chan] = 0;
        rc = 0;
    }
    OSRestoreInterrupts(enabled);
    return rc;
}

extern u8 Ecb_801D0840[];
extern s32 OSDisableInterrupts(void);
extern void OSRestoreInterrupts(s32);
extern s32 __EXIProbe(s32);
extern s32 fn_800FF680(s32, s32, s32 *);
void fn_800FE160(s32 arg0, u32 *arg1);
#pragma scheduling on
s32 fn_800FEA7C(s32 chan) {
    u8 *ecb = Ecb_801D0840 + chan * 0x40;
    s32 buf;
    s32 r = __EXIProbe(chan);
    if (r != 0 && *(s32 *)(ecb + 0x20) == 0) {
        if (fn_800FF680(chan, 0, &buf) != 0) {
            return 1;
        }
        r = 0;
    }
    return r;
}
#pragma scheduling reset
extern s32 __OSTbl30C0[] : 0x800030C0;
#pragma peephole off
s32 fn_800FEAFC(s32 chan) {
    s32 *ecb = (s32 *)(Ecb_801D0840 + chan * 0x40);
    s32 buf;
    s32 r = __EXIProbe(chan);
    if (r != 0 && ecb[8] == 0) {
        if (fn_800FF680(chan, 0, &buf) != 0) {
            r = 1;
        } else {
            r = 0;
        }
    }
    if (r != 0) {
        return 1;
    }
    if (__OSTbl30C0[chan] != 0) {
        return 0;
    }
    return -1;
}
#pragma peephole reset
s32 fn_800FEBB0(s32 chan, s32 cb) {
    extern u8 Ecb_801D0840[];
    extern s32 __EXIProbe(s32);
    extern s32 fn_800FF680(s32, s32, s32 *);
    extern u32 fn_800FE844(s32, s32, s32, s32);
    s32 r;
    s32 *ecb = (s32 *)(Ecb_801D0840 + chan * 0x40);
    s32 en;
    s32 buf[6];
    if (__EXIProbe(chan) != 0 && ecb[8] == 0) {
        fn_800FF680(chan, 0, &buf[3]);
    }
    en = OSDisableInterrupts();
    if (ecb[8] == 0) {
        OSRestoreInterrupts(en);
        return 0;
    }
    r = OSDisableInterrupts();
    if ((ecb[3] & 8) || __EXIProbe(chan) == 0) {
        OSRestoreInterrupts(r);
        r = 0;
    } else {
        fn_800FE844(chan, 1, 0, 0);
        ecb[2] = cb;
        __OSUnmaskInterrupts(0x100000U >> (chan * 3));
        ecb[3] |= 8;
        OSRestoreInterrupts(r);
        r = 1;
    }
    OSRestoreInterrupts(en);
    return r;
}

#pragma scheduling off
s32 fn_800FECBC(s32 chan) {
    volatile u32 *ecb = (volatile u32 *)(Ecb_801D0840 + chan * 0x40);
    s32 en = OSDisableInterrupts();
    if (!(ecb[3] & 8)) {
        OSRestoreInterrupts(en);
        return 1;
    }
    if ((ecb[3] & 0x10) && ecb[6] == 0) {
        OSRestoreInterrupts(en);
        return 0;
    }
    ecb[3] &= ~8;
    __OSMaskInterrupts(0x700000U >> (chan * 3));
    OSRestoreInterrupts(en);
    return 1;
}
#pragma scheduling reset
s32 EXISelect(s32 chan, u32 dev, s32 freq) {
    volatile u32 *ecb = (volatile u32 *)(Ecb_801D0840 + chan * 0x40);
    s32 en = OSDisableInterrupts();
    if ((ecb[3] & 4) ||
        (chan != 2 && ((dev == 0 && !(ecb[3] & 8) && __EXIProbe(chan) == 0) || !(ecb[3] & 0x10) || ecb[6] != dev))) {
        OSRestoreInterrupts(en);
        return 0;
    }
    ecb[3] |= 4;
    {
        u32 v = __EXIRegs68[chan * 5];
        v &= 0x405;
        v |= ((1 << dev) << 7) | (freq << 4);
        __EXIRegs68[chan * 5] = v;
    }
    if (ecb[3] & 8) {
        switch (chan) {
        case 0:
            __OSMaskInterrupts(0x100000);
            break;
        case 1:
            __OSMaskInterrupts(0x20000);
            break;
        }
    }
    OSRestoreInterrupts(en);
    return 1;
}
#pragma scheduling reset
s32 __EXIProbe(s32);
#pragma scheduling off
s32 EXIDeselect(s32 chan) {
    u32 *exi = (u32 *)(Ecb_801D0840 + chan * 0x40);
    s32 enabled;
    u32 cpr;
    enabled = OSDisableInterrupts();
    if (!(exi[3] & 4)) {
        OSRestoreInterrupts(enabled);
        return 0;
    }
    exi[3] &= ~4;
    cpr = __EXIRegs68[chan * 5];
    __EXIRegs68[chan * 5] = cpr & 0x405;
    if (exi[3] & 8) {
        switch (chan) {
        case 0:
            __OSUnmaskInterrupts(0x100000);
            break;
        case 1:
            __OSUnmaskInterrupts(0x20000);
            break;
        }
    }
    OSRestoreInterrupts(enabled);
    if (chan != 2 && (cpr & 0x80)) {
        if (__EXIProbe(chan) != 0) {
            return 1;
        }
        return 0;
    }
    return 1;
}
#pragma scheduling reset
void EXIIntrruptHandler(s16 irq, void *ctx) {
    struct { FullCtx c; u8 pad[16]; } sp;
    s32 chan = (irq - 9) / 3;
    void (*cb)(s32, void *);
    u32 v = __EXIRegs[chan * 5];
    __EXIRegs[chan * 5] = (v & 0x7F5) | 2;
    cb = (void (*)(s32, void *))*(u32 *)(Ecb_801D0840 + chan * 0x40);
    if (cb != 0) {
        OSClearContext(&sp.c.c);
        OSSetCurrentContext(&sp.c);
        cb(chan, ctx);
        OSClearContext(&sp.c.c);
        OSSetCurrentContext(ctx);
    }
}

void TCIntrruptHandler(s16 irq, void *ctx) {
    FullCtx sp;
    s32 pad[2];
    s32 chan = (irq - 10) / 3;
    volatile s32 *ecb = (volatile s32 *)(Ecb_801D0840 + chan * 0x40);
    void (*cb)(s32, void *);
    __OSMaskInterrupts(0x80000000u >> irq);
    {
        volatile u32 *reg = &__EXIRegs68[chan * 5];
        *reg = (*reg & 0x7F5) | 8;
    }
    cb = (void (*)(s32, void *))ecb[1];
    if (cb != 0) {
        ecb[1] = 0;
        if (ecb[3] & 3) {
            if (ecb[3] & 2) {
                s32 len = ecb[4];
                if (len != 0) {
                    u8 *buf = (u8 *)ecb[5];
                    u32 d = __EXIRegs68[chan * 5 + 4];
                    s32 i;
                    for (i = 0; i < len; i++) {
                        *buf++ = d >> ((3 - i) * 8);
                    }
                }
            }
            ecb[3] &= ~3;
        }
        OSClearContext(&sp.c);
        OSSetCurrentContext(&sp);
        cb(chan, ctx);
        OSClearContext(&sp.c);
        OSSetCurrentContext(ctx);
    }
}

void EXTIntrruptHandler(s16 irq, void *ctx) {
    FullCtx sp;
    s32 chan = (irq - 11) / 3;
    u32 *ecb;
    void (*cb)(s32, void *);
    __OSMaskInterrupts(0x700000U >> (chan * 3));
    __EXIRegs[chan * 5] = 0;
    ecb = (u32 *)(Ecb_801D0840 + chan * 0x40);
    cb = (void (*)(s32, void *))ecb[2];
    ecb[3] &= ~8;
    if (cb != 0) {
        OSClearContext(&sp.c);
        OSSetCurrentContext(&sp);
        ecb[2] = 0;
        cb(chan, ctx);
        OSClearContext(&sp.c);
        OSSetCurrentContext(ctx);
    }
}

extern void TCIntrruptHandler(s16 irq, void *ctx);
#pragma peephole off
extern volatile u32 __HWRegsE[] : 0xCC000000;
#pragma peephole reset
void EXIInit(void) {
    extern u8 Ecb_801D0840[];
    extern s32 __EXIProbe(s32);
    __OSMaskInterrupts(0x7F8000);
    __EXIRegs68[0] = 0;
    __EXIRegs68[5] = 0;
    __EXIRegs68[10] = 0;
    __EXIRegs68[0] = 0x2000;
    __OSSetInterruptHandler(9, EXIIntrruptHandler);
    __OSSetInterruptHandler(0xA, TCIntrruptHandler);
    __OSSetInterruptHandler(0xB, EXTIntrruptHandler);
    __OSSetInterruptHandler(0xC, EXIIntrruptHandler);
    __OSSetInterruptHandler(0xD, TCIntrruptHandler);
    __OSSetInterruptHandler(0xE, EXTIntrruptHandler);
    __OSSetInterruptHandler(0xF, EXIIntrruptHandler);
    __OSSetInterruptHandler(0x10, TCIntrruptHandler);
    if (OSGetConsoleType() & 0x10000000) {
        *(u32 *)0x800030C4 = 0;
        *(u32 *)0x800030C0 = 0;
        *(u32 *)(Ecb_801D0840 + 0x60) = 0;
        *(u32 *)(Ecb_801D0840 + 0x20) = 0;
        __EXIProbe(0);
        __EXIProbe(1);
    }
}
typedef struct EXIEcbS {
    u32 pad[3];
    u32 state;
    u32 pad2[2];
    u32 dev;
    u32 pad3[2];
    s32 count;
    struct { u32 dev; u32 cb; } q[1];
} EXIEcbS;
typedef struct EXIEcbT {
    u32 pad[3];
    u32 state;
    u32 pad2[2];
    u32 dev;
    u32 pad3[2];
    s32 count;
    struct { u32 dev; u32 cb; } q[3];
    u32 pad4[2];
} EXIEcbT;
#pragma scheduling off
s32 EXILock(s32 chan, u32 dev, u32 cb) {
    EXIEcbS *ecb = (EXIEcbS *)(Ecb_801D0840 + chan * 0x40);
    s32 enabled = OSDisableInterrupts();
    s32 i;
    if (ecb->state & 0x10) {
        if (cb != 0) {
            for (i = 0; i < ecb->count; i++) {
                if (ecb->q[i].dev == dev) {
                    OSRestoreInterrupts(enabled);
                    return 0;
                }
            }
            ecb->q[ecb->count].cb = cb;
            ecb->q[ecb->count].dev = dev;
            ecb->count++;
        }
        OSRestoreInterrupts(enabled);
        return 0;
    }
    ecb->dev = dev;
    ecb->state |= 0x10;
    fn_800FE160(chan, (u32 *)ecb);
    OSRestoreInterrupts(enabled);
    return 1;
}
#pragma scheduling reset
extern void fn_800ED0F0(void *, void *, s32);
#pragma peephole off
#pragma scheduling on
s32 EXIUnlock(s32 chan) {
    volatile u32 *ecb = (volatile u32 *)(Ecb_801D0840 + chan * 0x40);
    s32 en = OSDisableInterrupts();
    void (*cb)(s32, s32);
    s32 n;
    if (!(ecb[3] & 0x10)) {
        OSRestoreInterrupts(en);
        return 0;
    }
    ecb[3] &= ~0x10;
    fn_800FE160(chan, (u32 *)ecb);
    n = ecb[9];
    if (n > 0) {
        cb = (void (*)(s32, s32))ecb[11];
        if ((s32)(ecb[9] = n - 1) > 0) {
            fn_800ED0F0((void *)&ecb[10], (void *)&ecb[12], ecb[9] * 8);
        }
        cb(chan, 0);
    }
    OSRestoreInterrupts(en);
    return 1;
}
#pragma peephole reset
#pragma scheduling reset
s32 fn_800FF640(s32 chan) {
    return *(s32 *)(Ecb_801D0840 + chan * 0x40 + 0xC);
}

void fn_800FF658(s32 chan) {
    s64 sp10;
    fn_800FF680(chan, 0, (s32*)&sp10);
}

s32 fn_800FF680(s32 chan, s32 dev, s32 *id) {
    extern u8 Ecb_801D0840[];
    extern s32 __EXIProbe(s32);
    extern s32 EXISelect(s32, s32, s32);
    extern s32 EXIImm(s32, s32 *, s32, s32, s32);
    extern s32 EXISync(s32);
    extern s32 EXIDeselect(s32);
    extern void fn_800FF658(void);
    extern void fn_800FE160(s32, u32 *);
    extern u32 fn_800FE844(s32, s32, s32, s32);
    extern void __OSMaskInterrupts(u32);
    extern u32 __OSUnmaskInterrupts(u32);
    extern void *fn_800ED0F0(void *, const void *, unsigned long);
    u32 *ecb = (u32 *)(Ecb_801D0840 + chan * 0x40);
    s32 err;
    s32 id2;
    s32 enabled;
    s32 cmd;
    s32 ok;
    if (chan < 2 && (u32)dev == 0) {
        if (__EXIProbe(chan) == 0) {
            return 0;
        }
        if ((s32)ecb[8] == ((s32 *)0x800030C0)[chan]) {
            *id = ecb[7];
            return ecb[8];
        }
        enabled = OSDisableInterrupts();
        if ((ecb[3] & 8) || __EXIProbe(chan) == 0) {
            OSRestoreInterrupts(enabled);
            ok = 0;
        } else {
            fn_800FE844(chan, 1, 0, 0);
            ecb[2] = 0;
            __OSUnmaskInterrupts(0x100000U >> (chan * 3));
            ecb[3] |= 8;
            OSRestoreInterrupts(enabled);
            ok = 1;
        }
        if (ok == 0) {
            return 0;
        }
        id2 = ((s32 *)0x800030C0)[chan];
    }
    ok = 0;
    if (chan < 2 && (u32)dev == 0) {
        ok = 1;
    }
    err = !EXILock(chan, dev, ok ? (u32)fn_800FF658 : 0);
    if (err == 0) {
        err = !EXISelect(chan, dev, 0);
        if (err == 0) {
            cmd = 0;
            err |= !EXIImm(chan, &cmd, 2, 1, 0);
            err |= !EXISync(chan);
            err |= !EXIImm(chan, id, 4, 0, 0);
            err |= !EXISync(chan);
            err |= !EXIDeselect(chan);
        }
        enabled = OSDisableInterrupts();
        if (!(ecb[3] & 0x10)) {
            OSRestoreInterrupts(enabled);
        } else {
            void (*cb)(s32, s32);
            ecb[3] &= ~0x10;
            fn_800FE160(chan, ecb);
            if ((s32)ecb[9] > 0) {
                ecb[9]--;
                cb = (void (*)(s32, s32))ecb[11];
                if ((s32)ecb[9] > 0) {
                    fn_800ED0F0(ecb + 10, ecb + 12, ecb[9] * 8);
                }
                cb(chan, 0);
            }
            OSRestoreInterrupts(enabled);
        }
    }
    if (chan < 2 && (u32)dev == 0) {
        enabled = OSDisableInterrupts();
        if (!(ecb[3] & 8)) {
            OSRestoreInterrupts(enabled);
        } else if ((ecb[3] & 0x10) && ecb[6] == 0) {
            OSRestoreInterrupts(enabled);
        } else {
            ecb[3] &= ~8;
            __OSMaskInterrupts(0x700000U >> (chan * 3));
            OSRestoreInterrupts(enabled);
        }
        OSDisableInterrupts();
        err |= (id2 != ((s32 *)0x800030C0)[chan]);
        if (err == 0) {
            ecb[7] = *id;
            ecb[8] = id2;
        }
        OSRestoreInterrupts(0);
        if (err) {
            return 0;
        }
        return ecb[8];
    }
    if (err) {
        return 0;
    }
    return 1;
}

s32 fn_800FF9FC(void) {
    s32 OSGetConsoleType();
    extern s32 lbl_801FF9E0;
    extern s32 lbl_801FF9E4;
    extern s32 lbl_801FF9E8;
    extern s32 lbl_801FF9EC;
    if ((u32) (lbl_801FF9EC + 0x5A010000) == 0x5AU) {
        return 0;
    }
    if (!(OSGetConsoleType() & 0x10000000)) {
        lbl_801FF9E8 = 0;
        return 2;
    }
    lbl_801FF9E8 = 0xA5FF005A;
    lbl_801FF9E0 = 0;
    lbl_801FF9E4 = 1;
    return 0;
}

s32 fn_800FFA6C(void) {
    return 4;
}

s32 fn_800FFA74(char *buf, u32 len) {
    extern s32 lbl_801FF9E0;
    extern s32 lbl_801FF9E4;
    extern u32 lbl_801FF9E8;
    extern s32 EXIImm(s32, s32, s32, s32, s32);
    extern s32 EXISelect(s32, u32, u32);
    extern s32 EXISync(s32);
    extern s32 EXIDeselect(s32);
    extern s32 EXIUnlock(s32);
    char *p;
    u32 xLen;
    s32 qLen;
    u32 data;
    u32 cmd;
    s32 error;
    s32 ret;

    if ((u32)(lbl_801FF9E8 + 0x5A010000) != 0x5A) {
        return 2;
    }
    if (!EXILock(lbl_801FF9E0, lbl_801FF9E4, 0)) {
        return 0;
    }
    for (p = buf; (u32)(p - buf) < len; p++) {
        if (*p == '\n') {
            *p = '\r';
        }
    }
    data = 0xA0010000;
    error = 0;
    while (len) {
        ret = EXISelect(lbl_801FF9E0, lbl_801FF9E4, 3);
        if (!ret) {
            ret = -1;
        } else {
            cmd = 0x20010000;
            EXIImm(lbl_801FF9E0, (s32)&cmd, 4, 1, 0);
            EXISync(lbl_801FF9E0);
            EXIImm(lbl_801FF9E0, (s32)&cmd, 1, 0, 0);
            EXISync(lbl_801FF9E0);
            EXIDeselect(lbl_801FF9E0);
            ret = 16 - (cmd >> 24);
        }
        qLen = ret;
        if (ret < 0) {
            error = 3;
            break;
        }
        if (ret < 12 && (u32)ret < len) {
            continue;
        }
        if (!EXISelect(lbl_801FF9E0, lbl_801FF9E4, 3)) {
            error = 3;
            break;
        }
        EXIImm(lbl_801FF9E0, (s32)&data, 4, 1, 0);
        EXISync(lbl_801FF9E0);
        while (qLen && len) {
            if (qLen < 4 && (u32)qLen < len) {
                break;
            }
            xLen = (len < 4) ? len : 4;
            EXIImm(lbl_801FF9E0, (s32)buf, xLen, 1, 0);
            buf += xLen;
            len -= xLen;
            qLen -= xLen;
            EXISync(lbl_801FF9E0);
        }
        EXIDeselect(lbl_801FF9E0);
    }
    EXIUnlock(lbl_801FF9E0);
    return error;
}

s32 fn_800FFC74(void) {
    if ((s32)Si_801A07E0.pad != -1) {
        return 1;
    }
    return 0;
}

s32 fn_800FFC94(s32 arg0) {
    s32 r = 1;
    if (Packet_801D0900.packet[arg0].chan == -1 && (s32)Si_801A07E0.pad != arg0) {
        r = 0;
    }
    return r;
}

u32 fn_800FFCD0(void) {
    extern s64 TypeTime_801D0A20[];
    extern s64 lbl_801D0A40[];
    SIRegsX *si = &Si_801A07E0;
    volatile u32 *hw = __SIRegs64;
    volatile u32 *csr = &__SIRegs64[13];
    u32 sr;
    u32 i;
    u32 rLen;
    u8 *in;
    u32 *lp;
    sr = hw[14];
    *csr = (*csr | 0x80000000) & ~1;
    if ((s32)si->pad != -1) {
        lbl_801D0A40[si->pad] = __OSGetSystemTime();
        i = 0;
        lp = si->pad2;
        in = (u8 *)lp[1];
        rLen = lp[0] >> 2;
        for (; i < rLen; i++) {
            *(u32 *)in = hw[32 + i];
            in += 4;
        }
        rLen = *lp & 3;
        if (rLen) {
            u32 w = __SIRegs64[32 + i];
            u32 j;
            for (j = 0; j < rLen; j++) {
                *in++ = w >> ((3 - j) * 8);
            }
        }
        if (*csr & 0x20000000) {
            sr = (sr >> ((3 - si->pad) * 8)) & 0xF;
            if (sr & 8) {
                if (!(Type_801A07F4[si->pad] & 0x80)) {
                    Type_801A07F4[si->pad] = 8;
                }
            }
            if (sr == 0) {
                sr = 4;
            }
        } else {
            TypeTime_801D0A20[si->pad] = __OSGetSystemTime();
            sr = 0;
        }
        si->pad = -1;
    }
    return sr;
}

void SIInterruptHandler_800FFFCC(s32 arg0, s32 arg1) {
    extern s32 SITransfer(s32, void *, s32, void *, s32, void *, s64, u32);
    extern void GetTypeCallback(void);
    extern u8 lbl_801FF9F0[];
    extern s64 __OSGetSystemTime(void);
    extern s32 fn_80102D84(void);
    extern s32 fn_80100A2C(s32);
    extern s32 fn_8010060C(s32, u32, u32, u32, u32, u32);
    SIStateX *pk = &Packet_801D0900;
    SIRegsX *si = &Si_801A07E0;
    u32 reg = __SIRegs[13];
    if ((reg & 0xC0000000) == 0xC0000000) {
        s32 chan = si->pad;
        u32 sr = fn_800FFCD0();
        void (*cb)(s32, u32, s32) = (void (*)(s32, u32, s32))si->pad2[2];
        s32 i = 0;
        s32 n = chan;
        SIPacketX *p;
        si->pad2[2] = 0;
        do {
            n = n + 1;
            n = n % 4;
            p = &pk->packet[n];
            if (p->chan != -1 && __OSGetSystemTime() >= *(s64 *)&p->pad[0]) {
                if (fn_8010060C(p->chan, p->output, p->outputBytes, p->input, p->inputBytes, p->callback)) {
                    fn_800F7034(&pk->alarm[n]);
                    p->chan = -1;
                }
                break;
            }
            i++;
        } while (i < 4);
        if (cb) {
            cb(chan, sr, arg1);
        }
        __SIRegs[14] = __SIRegs[14] & (0x0F000000 >> (chan * 8));
        if (Type_801A07F4[chan] == 0x80) {
            s32 r = 1;
            if (pk->packet[chan].chan == -1 && (s32)si->pad != chan) {
                r = 0;
            }
            if (r == 0) {
                SITransfer(chan, lbl_801FF9F0, 1, &Type_801A07F4[chan], 3, (void *)GetTypeCallback, 0,
                           (*(u32 *)0x800000F8 / 500000) * 0x41 >> 3);
            }
        }
    }
    if ((reg & 0x18000000) == 0x18000000) {
        u32 *t = (u32 *)&pk->inputValid[0];
        u32 *q = t;
        u32 now = fn_80102D84() + 1;
        u32 len = (si->poll >> 16) & 0x3FF;
        s32 i;
        u32 half;
        for (i = 0; i < 4; i++) {
            if (fn_80100A2C(i)) {
                *q = now;
            }
            q += 1;
        }
        half = len >> 1;
        for (i = 0; i < 4; i++) {
            if (si->poll & (0x80000000 >> (24 + i))) {
                if (t[i] == 0 || t[i] + half < now) {
                    return;
                }
            }
        }
        {
            u32 *cbs = (u32 *)((u8 *)pk + 0x1A0);
            t[0] = 0; t[1] = 0; t[2] = 0; t[3] = 0;
            for (i = 0; i < 4; i++) {
                void (*f)(s32, s32) = (void (*)(s32, s32))cbs[i];
                if (f) f(arg0, arg1);
            }
        }
    }
}

extern volatile u32 __SIRegs6434[] : 0xCC006434;
#pragma scheduling on
s32 fn_80100310(s32 arg0) {
    u32 *st = (u32 *)&Packet_801D0900;
    s32 pad[4];
    s32 en;
    s32 ret;
    u32 v;
    en = OSDisableInterrupts();
    v = __SIRegs6434[0];
    if (v & 0x08000000) {
        ret = 1;
    } else {
        ret = 0;
    }
    if (arg0 != 0) {
        st[0x78] = 0;
        st[0x79] = 0;
        st[0x7A] = 0;
        st[0x7B] = 0;
        v |= 0x08000000;
    } else {
        v &= ~0x08000000;
    }
    v &= 0x7FFFFFFE;
    __SIRegs6434[0] = v;
    OSRestoreInterrupts(en);
    return ret;
}
#pragma scheduling reset
s32 fn_801003A8(void *arg) {
    s32 en = OSDisableInterrupts();
    s32 i;
    for (i = 0; i < 4; i++) {
        if ((void *)lbl_801D0AA0[i] == arg) {
            OSRestoreInterrupts(en);
            return 1;
        }
    }
    for (i = 0; i < 4; i++) {
        if (lbl_801D0AA0[i] == 0) {
            lbl_801D0AA0[i] = (u32)arg;
            fn_80100310(1);
            OSRestoreInterrupts(en);
            return 1;
        }
    }
    OSRestoreInterrupts(en);
    return 0;
}

#pragma scheduling on
#pragma peephole on
s32 fn_80100474(void *arg) {
    s32 en = OSDisableInterrupts();
    s32 i;
    for (i = 0; i < 4; i++) {
        if ((void *)lbl_801D0AA0[i] == arg) {
            lbl_801D0AA0[i] = 0;
            for (i = 0; i < 4; i++) {
                if (lbl_801D0AA0[i] != 0) break;
            }
            if (i == 4) {
                fn_80100310(0);
            }
            OSRestoreInterrupts(en);
            return 1;
        }
    }
    OSRestoreInterrupts(en);
    return 0;
}
#pragma scheduling on
void SIInit(void) {
    extern void SIInterruptHandler_800FFFCC(void);
    extern u32 SIGetType(s32);
    extern void SISetSamplingRate(s32);
    extern void* __OSSetInterruptHandler(s16, void*);
    SIStateX *si = &Packet_801D0900;
    si->packet[3].chan = -1;
    si->packet[2].chan = -1;
    si->packet[1].chan = -1;
    si->packet[0].chan = -1;
    Si_801A07E0.poll = 0;
    SISetSamplingRate(0);
    {
        volatile u32 *reg = __SIRegs64;
        if (!(reg[13] & 1)) {
            reg[13] = 0x80000000;
        }
    }
    __OSSetInterruptHandler(0x14, SIInterruptHandler_800FFFCC);
    __OSUnmaskInterrupts(0x800);
    SIGetType(0);
    SIGetType(1);
    SIGetType(2);
    SIGetType(3);
}
#pragma scheduling reset
s32 fn_8010060C(s32 chan, u32 output, u32 outputBytes, u32 input, u32 inputBytes, u32 callback) {
    SIHwX *hw = SIHW;
    SIRegsX *si = &Si_801A07E0;
    s32 enabled;
    u32 i;
    u32 words;
    SIComCSRX comcsr;

    enabled = OSDisableInterrupts();
    if ((s32)si->pad != -1) {
        OSRestoreInterrupts(enabled);
        return 0;
    }
    hw->r[14] &= 0x0F000000 >> (chan * 8);
    words = (outputBytes + 3) / 4;
    si->pad = chan;
    si->pad2[2] = callback;
    si->pad2[0] = inputBytes;
    si->pad2[1] = input;
    for (i = 0; i < words; i++) {
        hw->buf[i] = ((u32 *)output)[i];
    }
    *(u32 *)&comcsr = hw->r[13];
    comcsr.tcint = 1;
    comcsr.tcintmsk = callback ? 1 : 0;
    comcsr.outlngth = (outputBytes == 0x80) ? 0 : outputBytes;
    comcsr.inlngth = (inputBytes == 0x80) ? 0 : inputBytes;
    comcsr.channel = chan;
    comcsr.tstart = 1;
    hw->r[13] = *(u32 *)&comcsr;
    OSRestoreInterrupts(enabled);
    return 1;
}

extern volatile u32 __HWRegs2[] : 0xCC000000;
#pragma push
#pragma scheduling off
extern volatile u32 SIStatusReg_80100818[] : 0xCC006400;
s32 fn_80100818(s32 chan) {
    u32 status;
    s32 en = OSDisableInterrupts();
    status = *(volatile u32 *)0xCC006438;
    status >>= (3 - chan) * 8;
    if (status & 8) {
        if (!(Type_801A07F4[chan] & 0x80)) {
            Type_801A07F4[chan] = 8;
        }
    }
    OSRestoreInterrupts(en);
    return status;
}
#pragma pop
void fn_80100894(s32 arg0, u32 arg1) {
    __SIRegs64[arg0 * 3] = arg1;
}

extern volatile u32 __HWRegs[] : 0xCC000000;
void fn_801008A8(void) {
    __HWRegs[0x6438 / 4] = 0x80000000;
}

#pragma peephole off
u32 SISetXY(u32 x, u32 y) {
    u32 poll;
    s32 enabled;
    poll = x << 16;
    poll |= y << 8;
    enabled = OSDisableInterrupts();
    Si_801A07E0.poll &= 0xFC0000FF;
    Si_801A07E0.poll |= poll;
    poll = Si_801A07E0.poll;
    __SIRegs[12] = poll;
    OSRestoreInterrupts(enabled);
    return poll;
}
#pragma peephole reset
u32 fn_80100924(u32 poll) {
    s32 enabled;
    u32 en;
    u32 *p;
    if (poll == 0) {
        return Si_801A07E0.poll;
    }
    enabled = OSDisableInterrupts();
    poll >>= 24;
    en = (poll & 0xF0) >> 4;
    p = &Si_801A07E0.poll;
    *p &= ~en;
    poll &= (en | 0x03FFFFF0);
    poll &= 0xFC0000FF;
    *p |= poll;
    poll = *p;
    __SIRegs64[14] = 0x80000000;
    __SIRegs64[12] = poll;
    OSRestoreInterrupts(enabled);
    return poll;
}

#pragma scheduling off
extern volatile u32 __HWRegsSI[] : 0xCC000000;
u32 fn_801009C0(u32 poll) {
    s32 enabled;
    if (poll == 0) {
        return Si_801A07E0.poll;
    }
    enabled = OSDisableInterrupts();
    poll = (poll >> 24) & 0xF0;
    poll = Si_801A07E0.poll & ~poll;
    __SIRegs[12] = poll;
    Si_801A07E0.poll = poll;
    OSRestoreInterrupts(enabled);
    return poll;
}
#pragma scheduling reset
s32 fn_80100A2C(s32 chan) {
    SIStateX *si = &Packet_801D0900;
    u32 status;
    u32 tmp[2];
    s32 en = OSDisableInterrupts();
    status = __SIRegs[14];
    status >>= (3 - chan) * 8;
    if (status & 8) {
        if (!(Type_801A07F4[chan] & 0x80)) {
            Type_801A07F4[chan] = 8;
        }
    }
    OSRestoreInterrupts(en);
    if (status & 0x20) {
        si->input[chan][0] = __SIRegs64[chan * 3 + 1];
        si->input[chan][1] = __SIRegs64[chan * 3 + 2];
        si->inputValid[chan] = 1;
        return 1;
    }
    return 0;
}

s32 fn_80100B00(s32 chan, u32 *data) {
    SIStateX *si = &Packet_801D0900;
    s32 en;
    s32 valid;
    en = OSDisableInterrupts();
    if (fn_80100818(chan) & 0x20) {
        si->input[chan][0] = __SIRegs64[chan * 3 + 1];
        si->input[chan][1] = __SIRegs64[chan * 3 + 2];
        si->inputValid[chan] = 1;
    }
    valid = si->inputValid[chan];
    si->inputValid[chan] = 0;
    if (valid) {
        data[0] = si->input[chan][0];
        data[1] = si->input[chan][1];
    }
    OSRestoreInterrupts(en);
    return valid;
}

void fn_80100BC4(u8 *arg0) {
    s32 pad[2];
    SIPacketX *p = &Packet_801D0900.packet[(arg0 - lbl_801D0980) / 0x28];
    pad[0] = 0;
    if (p->chan != -1) {
        if (fn_8010060C(p->chan, p->output, p->outputBytes, p->input, p->inputBytes, p->callback) != 0) {
            p->chan = -1;
        }
    }
}

void fn_80100BC4(u8 *arg0);
s32 SITransfer(s32 chan, u32 output, u32 outputBytes, u32 input, u32 inputBytes, u32 callback, s64 delay) {
    extern void fn_800F6FCC(void *, u64, void *);
    s32 enabled;
    s64 now;
    s64 fire;
    SIStateX *si = &Packet_801D0900;
    SIPacketX *packet = &si->packet[chan];

    enabled = OSDisableInterrupts();
    if (packet->chan != -1 || (s32)Si_801A07E0.pad == chan) {
        OSRestoreInterrupts(enabled);
        return 0;
    }
    now = __OSGetSystemTime();
    if (delay == 0) {
        fire = now;
    } else {
        fire = ((s64 *)((char *)si + 0x140))[chan] + delay;
    }
    if (now < fire) {
        u8 *alarm;
        delay = fire - now;
        alarm = (u8 *)si + chan * 0x28;
        fn_800F6FCC(alarm + 0x80, delay, fn_80100BC4);
    } else if (fn_8010060C(chan, output, outputBytes, input, inputBytes, callback)) {
        OSRestoreInterrupts(enabled);
        return 1;
    }
    packet->chan = chan;
    packet->output = output;
    packet->outputBytes = outputBytes;
    packet->input = input;
    packet->inputBytes = inputBytes;
    packet->callback = callback;
    *(s64 *)packet->pad = fire;
    OSRestoreInterrupts(enabled);
    return 1;
}

void GetTypeCallback(s32 chan, u32 type) {
    s32 off = chan * 4;
    u32 *ty = (u32 *)((u8 *)Type_801A07F4 + off);
    u8 *base = PKT;
    u32 sr, id, bit, poll;
    s32 i;

    *ty &= ~0x80;
    *ty |= type;
    *(s64 *)(base + 0x120 + chan * 8) = __OSGetSystemTime();
    bit = 0x80000000 >> chan;
    poll = lbl_801FF9F8;
    sr = *ty;
    lbl_801FF9F8 = poll & ~bit;
    poll &= bit;
    if ((type & 0xF) || (sr & 0x18000000) != 0x08000000 || !(sr & 0x80000000) || (sr & 0x04000000)) {
        fn_800FC33C(chan, 0);
        sr = *ty;
        base += chan * 16 + 0x160;
        for (off = 0; off < 4; off++) {
            void (*f)(s32, u32) = *(void (**)(s32, u32))base;
            if (f) {
                *(void (**)(s32, u32))base = 0;
                f(chan, sr);
            }
            base += 4;
        }
        return;
    }
    id = (u32)fn_800FC2B8(chan) << 8;
    id &= 0xFFFF00;
    if (poll && (id & 0x100000)) {
        *(u32 *)(base + off + 0x1F0) = (id & 0xCFFF00) | 0x4E100000;
        *ty = 0x80;
        SITransfer(chan, (u32)(base + off + 0x1F0), 3, (u32)ty, 3, (u32)GetTypeCallback, 0);
        return;
    }
    if (sr & 0x100000) {
        if ((id & 0xCFFF00) != (sr & 0xCFFF00)) {
            if (!(id & 0x100000)) {
                id = (sr & 0xCFFF00) | 0x100000;
                fn_800FC33C(chan, id >> 8);
            }
            *(u32 *)(base + off + 0x1F0) = id | 0x4E000000;
            *ty = 0x80;
            SITransfer(chan, (u32)(base + off + 0x1F0), 3, (u32)ty, 3, (u32)GetTypeCallback, 0);
            return;
        }
    } else if (sr & 0x40000000) {
        sr = (sr & 0xCFFF00) | 0x100000;
        fn_800FC33C(chan, sr >> 8);
        *(u32 *)(base + off + 0x1F0) = sr | 0x4E000000;
        *ty = 0x80;
        SITransfer(chan, (u32)(base + off + 0x1F0), 3, (u32)ty, 3, (u32)GetTypeCallback, 0);
        return;
    } else {
        fn_800FC33C(chan, 0);
    }
    sr = *ty;
    base += chan * 16 + 0x160;
    for (off = 0; off < 4; off++) {
        void (*f)(s32, u32) = *(void (**)(s32, u32))base;
        if (f) {
            *(void (**)(s32, u32))base = 0;
            f(chan, sr);
        }
        base += 4;
    }
}

extern s64 TypeTime_801D0A20[];
extern u32 lbl_801FF9F8;
extern void GetTypeCallback();
u32 SIGetType(s32 chan) {
    static u32 cmdTypeAndStatus = 0;
    s32 enabled;
    u32 type;
    s64 diff;
    enabled = OSDisableInterrupts();
    type = Type_801A07F4[chan];
    diff = __OSGetSystemTime() - TypeTime_801D0A20[chan];
    if (Si_801A07E0.poll & (0x80 >> chan)) {
        if (type != 8) {
            TypeTime_801D0A20[chan] = __OSGetSystemTime();
            OSRestoreInterrupts(enabled);
            return type;
        }
        Type_801A07F4[chan] = 0x80;
        type = 0x80;
    } else {
        if (diff <= (s64)(u32)(((*(u32 *)0x800000F8 / 4) / 1000) * 50) && type != 8) {
            OSRestoreInterrupts(enabled);
            return type;
        }
        if (diff <= (s64)(u32)(((*(volatile u32 *)0x800000F8 / 4) / 1000) * 75)) {
            Type_801A07F4[chan] = 0x80;
        } else {
            Type_801A07F4[chan] = 0x80;
            type = 0x80;
        }
    }
    TypeTime_801D0A20[chan] = __OSGetSystemTime();
    SITransfer(chan, (u32)&cmdTypeAndStatus, 1, (u32)&Type_801A07F4[chan], 3, (u32)GetTypeCallback, (s64)((((*(u32 *)0x800000F8 / 4) / 125000) * 65) >> 3));
    OSRestoreInterrupts(enabled);
    return type;
}

extern u32 lbl_801D0A60[][4];
#pragma peephole off
#pragma scheduling off
s32 fn_80101218(s32 chan, void *cb) {
    s32 enabled;
    s32 type;
    u32 *list;
    s32 i;
    enabled = OSDisableInterrupts();
    type = SIGetType(chan);
    if (Type_801A07F4[chan] & 0x80) {
        list = lbl_801D0A60[chan];
        for (i = 0; i < 4; i++) {
            u32 cur = list[i];
            if (cur == (u32)cb) break;
            if (cur == 0) {
                list[i] = (u32)cb;
                break;
            }
        }
    } else {
        ((void (*)(s32, s32))cb)(chan, type);
    }
    OSRestoreInterrupts(enabled);
    return type;
}
#pragma scheduling reset
#pragma peephole reset
void SISetSamplingRate(u32 msec) {
    extern s32 SamplingRate_801FFA00;
    extern s32 VIGetTvFormat(void);
    extern s32 OSDisableInterrupts(void);
    extern void OSRestoreInterrupts(s32);
    SIXYEntry *xy;
    SIXYEntry *tbl;
    s32 enabled;
    tbl = XYNTSC_801A08B0;
    if (msec > 11) {
        msec = 11;
    }
    enabled = OSDisableInterrupts();
    SamplingRate_801FFA00 = msec;
    switch (VIGetTvFormat()) {
    case 0:
    case 2:
    case 5:
        xy = tbl;
        break;
    case 1:
        xy = tbl + 12;
        break;
    default:
        OSReport((const char *)(tbl + 24));
        msec = 0;
        xy = tbl;
        break;
    }
    SISetXY(((*(volatile u16 *)0xCC00206C) & 1 ? 2 : 1) * xy[msec].line, xy[msec].count);
    OSRestoreInterrupts(enabled);
}
#pragma peephole reset
void fn_80101438(void) {
    M2C_UNK SISetSamplingRate(s32);
    extern s32 SamplingRate_801FFA00;
    SISetSamplingRate(SamplingRate_801FFA00);
}

extern s32 fn_80102C74(void);
extern volatile u16 vi_regs_8010145C[] : 0xCC002000;
#pragma peephole reset
void fn_8010145C(s16 arg0, void *arg1) {
    extern u32 lbl_801FFA18;
    extern u32 lbl_801FFA1C;
    extern s32 lbl_801FFA0C;
    extern s32 lbl_801FFA38;
    extern u64 lbl_801FFA40;
    extern s32 CurrTvMode_801FFA4C;
    extern u8 lbl_801D0B00[];
    extern u8 *lbl_801FFA48;
    extern u32 lbl_801FFA08;
    extern u8 lbl_801FFA10;
    extern void OSSetCurrentContext(void *);
    extern void OSClearContext(void *);
    extern s32 fn_80102C74(void);
    u8 ctx[0x2C8];
    u8 *b = lbl_801D0B00;
    u32 flags = 0;
    u16 v;
#define VIR ((volatile u16 *)0xCC002000)

    v = VIR[0x18];
    if (v & 0x8000) {
        VIR[0x18] = v & ~0x8000;
        flags |= 1;
    }
    v = VIR[0x1A];
    if (v & 0x8000) {
        VIR[0x1A] = v & ~0x8000;
        flags |= 2;
    }
    v = VIR[0x1C];
    if (v & 0x8000) {
        VIR[0x1C] = v & ~0x8000;
        flags |= 4;
    }
    v = VIR[0x1E];
    if (v & 0x8000) {
        VIR[0x1E] = v & ~0x8000;
        flags |= 8;
    }
    if ((flags & 4) || (flags & 8)) {
        OSSetCurrentContext(arg1);
        return;
    }
    lbl_801FFA08++;
    OSClearContext(ctx);
    OSSetCurrentContext(ctx);
    if (lbl_801FFA18 != 0) {
        ((void (*)(u32))lbl_801FFA18)(lbl_801FFA08);
    }
    if (lbl_801FFA0C != 0) {
        s32 ok;
        if (lbl_801FFA38 == 1 && fn_80102C74() == 0) {
            ok = 0;
        } else {
            while (lbl_801FFA40 != 0) {
                u64 bits = lbl_801FFA40;
                u32 hi = bits >> 32;
                s32 idx;
                if (__cntlzw(hi) < 32) {
                    idx = __cntlzw(hi);
                } else {
                    idx = __cntlzw((u32)bits) + 32;
                }
                VIR[idx] = ((u16 *)b)[idx + 0x3C];
                lbl_801FFA40 &= ~((u64)1 << (63 - idx));
            }
            lbl_801FFA38 = 0;
            ok = 1;
            lbl_801FFA48 = *(u8 **)(b + 0x144);
            CurrTvMode_801FFA4C = *(s32 *)(b + 0x118);
        }
        if (ok) {
            lbl_801FFA0C = 0;
            fn_80101438();
        }
    }
    if (lbl_801FFA1C != 0) {
        OSClearContext(ctx);
        ((void (*)(u32))lbl_801FFA1C)(lbl_801FFA08);
    }
    fn_800FD3B8(&lbl_801FFA10);
    OSClearContext(ctx);
    OSSetCurrentContext(arg1);
}
#pragma peephole off
extern s32 lbl_801FFA18;
extern u32 lbl_801FFA08;
extern u8 lbl_801FFA10;
extern u8 lbl_801A0948[];
s32 OSDisableInterrupts(void);
void OSRestoreInterrupts(s32);
void fn_800FD2CC(void *);
#pragma scheduling off
s32 fn_80101684(s32 arg0) {
    s32 old;
    s32 en;
    old = lbl_801FFA18;
    en = OSDisableInterrupts();
    lbl_801FFA18 = arg0;
    OSRestoreInterrupts(en);
    return old;
}

extern s32 lbl_801FFA1C;
s32 fn_801016C8(s32 arg0) {
    s32 old;
    s32 en;
    old = lbl_801FFA1C;
    en = OSDisableInterrupts();
    lbl_801FFA1C = arg0;
    OSRestoreInterrupts(en);
    return old;
}

#pragma scheduling reset

#pragma peephole reset
u8 *fn_8010170C(u32 arg0) {
    u8 *p = lbl_801A0948;
    switch (arg0) {
    case 0: return p;
    case 1: return p + 0x26;
    case 4: return p + 0x4C;
    case 5: return p + 0x72;
    case 20: return p;
    case 21: return p + 0x26;
    case 8: return p + 0x98;
    case 9: return p + 0xBE;
    case 2: return p + 0xE4;
    case 3: return p + 0x10A;
    case 16: return p + 0x4C;
    case 17: return p + 0x72;
    }
    return 0;
}
#pragma peephole off
extern volatile u16 __VIR[] : 0xCC002000;
void fn_8010179C(u32 arg0) {
    volatile u32 i;
    volatile u32 pad[4];
    u32 chan = arg0 >> 2;
    u32 f = arg0 & 2;
    u8 *t;
    *(u32 *)0x800000CC = chan;
    t = fn_8010170C(arg0);
    __VIR[1] = 2;
    for (i = 0; i < 1000; i += 8) {
    }
    __VIR[1] = 0;
    __VIR[3] = *(u16 *)(t + 0x1A);
    __VIR[2] = t[0x1E] | (t[0x1D] << 8);
    __VIR[5] = t[0x1C] | (t[0x1F] << 7);
    __VIR[4] = (*(u16 *)(t + 0x20) << 1) & 0xFFFE;
    __VIR[0] = t[0];
    __VIR[7] = (*(u16 *)(t + 4)) + ((*(u16 *)(t + 2) << 1) - 2);
    __VIR[6] = *(u16 *)(t + 8) + 2;
    __VIR[9] = (*(u16 *)(t + 6)) + ((*(u16 *)(t + 2) << 1) - 2);
    __VIR[8] = *(u16 *)(t + 0xA) + 2;
    __VIR[11] = t[0xC] | (*(u16 *)(t + 0x10) << 5);
    __VIR[10] = t[0xE] | (*(u16 *)(t + 0x14) << 5);
    __VIR[13] = t[0xD] | (*(u16 *)(t + 0x12) << 5);
    __VIR[12] = t[0xF] | (*(u16 *)(t + 0x16) << 5);
    __VIR[0x24] = 0x2828;
    __VIR[0x1B] = 1;
    __VIR[0x1A] = 0x1001;
    {
        u32 h = (s32)*(u16 *)(t + 0x18) / 2 + 1;
        __VIR[0x19] = *(u16 *)(t + 0x1A) + 1;
        __VIR[0x18] = h | 0x1000;
    }
    if ((s32)arg0 != 2 && (s32)arg0 != 3) {
        __VIR[1] = (f << 2) | 1 | (chan << 8);
        __VIR[0x36] = 0;
    } else {
        __VIR[1] = (chan << 8) | 5;
        __VIR[0x36] = 1;
    }
}

void fn_80101994(void) {
    extern u8 lbl_801D0B00[];
    extern s32 lbl_801FFA20, lbl_801FFA34, lbl_801FFA30, lbl_801FFA44, lbl_801FFA40, lbl_801FFA28, lbl_801FFA38, lbl_801FFA0C;
    extern u32 lbl_801FFA08;
    extern s16 lbl_801FFA24, lbl_801FFA26;
    extern u8 *lbl_801FFA48;
    extern s32 CurrTvMode_801FFA4C;
    volatile u16 *p = (volatile u16 *)0xCC002000;
    u32 tvm;
    u8 *t = lbl_801A0948;
    u8 *b = lbl_801D0B00;
    u16 cfg;
    s32 coeff;
    s32 frac;
    s32 a, c, d;
#define HV ((VIHV *)(b + 0xF0))
#define VR ((volatile u16 *)0xCC002000)

    lbl_801FFA20 = 1;
    if (!(*++p & 1)) {
        fn_8010179C(0);
    }
    tvm = 0;
    lbl_801FFA08 = 0;
    lbl_801FFA34 = 0;
    lbl_801FFA30 = 0;
    lbl_801FFA44 = 0;
    lbl_801FFA40 = 0;
    lbl_801FFA28 = 0;
    lbl_801FFA38 = 0;
    lbl_801FFA0C = 0;
    VR[0x27] = *(u16 *)(t + 0x130) | ((*(u16 *)(t + 0x132) << 10) & 0xFC00);
    VR[0x26] = ((s32)*(u16 *)(t + 0x132) >> 6) | (*(u16 *)(t + 0x134) << 4);
    VR[0x29] = *(u16 *)(t + 0x136) | ((*(u16 *)(t + 0x138) << 10) & 0xFC00);
    VR[0x28] = ((s32)*(u16 *)(t + 0x138) >> 6) | (*(u16 *)(t + 0x13A) << 4);
    VR[0x2B] = *(u16 *)(t + 0x13C) | ((*(u16 *)(t + 0x13E) << 10) & 0xFC00);
    VR[0x2A] = ((s32)*(u16 *)(t + 0x13E) >> 6) | (*(u16 *)(t + 0x140) << 4);
    VR[0x2D] = *(u16 *)(t + 0x142) | (*(u16 *)(t + 0x144) << 8);
    VR[0x2C] = *(u16 *)(t + 0x146) | (*(u16 *)(t + 0x148) << 8);
    VR[0x2F] = *(u16 *)(t + 0x14A) | (*(u16 *)(t + 0x14C) << 8);
    VR[0x2E] = *(u16 *)(t + 0x14E) | (*(u16 *)(t + 0x150) << 8);
    VR[0x31] = *(u16 *)(t + 0x152) | (*(u16 *)(t + 0x154) << 8);
    VR[0x30] = *(u16 *)(t + 0x156) | (*(u16 *)(t + 0x158) << 8);
    VR[0x33] = *(u16 *)(t + 0x15A) | (*(u16 *)(t + 0x15C) << 8);
    VR[0x32] = *(u16 *)(t + 0x15E) | (*(u16 *)(t + 0x160) << 8);
    VR[0x38] = 0x280;
    lbl_801FFA24 = ((s8 *)__OSLockSram())[0x10];
    lbl_801FFA26 = 0;
    __OSUnlockSram(0);
    cfg = *p;
    HV->nonInter = (cfg >> 2) & 1;
    HV->tv = (cfg >> 8) & 3;
    if (HV->tv != 3) {
        tvm = HV->tv;
    }
    HV->timing = fn_8010170C(tvm * 4 + HV->nonInter);
    *(u16 *)(b + 2) = cfg;
    lbl_801FFA48 = HV->timing;
    CurrTvMode_801FFA4C = HV->tv;
    HV->DispSizeX = 0x280;
    HV->DispSizeY = (*(u16 *)(lbl_801FFA48 + 2) * 2) & 0xFFFE;
    HV->DispPosX = (0x2D0 - HV->DispSizeX) / 2;
    HV->DispPosY = 0;
    {
        s32 lim = 0x2D0 - HV->DispSizeX;
        s32 v = HV->DispPosX + lbl_801FFA24;
        if (v > lim) {
            v = lim;
        } else if (v < 0) {
            v = 0;
        }
        HV->AdjDispPosX = v;
    }
    coeff = (HV->FBMode == 0) ? 2 : 1;
    {
        u16 acv = *(u16 *)(lbl_801FFA48 + 2);
        s16 pos;
        frac = HV->DispPosY & 1;
        pos = HV->DispPosY + lbl_801FFA26;
        HV->AdjDispPosY = VI_MAX(pos, frac);
        a = (s16)HV->DispPosY + (s16)(HV->DispSizeY + lbl_801FFA26) - ((acv << 1) - frac);
        a = VI_MAX(a, 0);
        c = (s16)HV->DispPosY + lbl_801FFA26 - frac;
        c = VI_MIN(c, 0);
        HV->AdjDispSizeY = HV->DispSizeY + c - a;
        d = (s16)HV->DispPosY + lbl_801FFA26 - frac;
        d = VI_MIN(d, 0);
        HV->AdjPanPosY = HV->PanPosY - d / coeff;
        a = (s16)HV->DispPosY + (s16)(HV->DispSizeY + lbl_801FFA26) - ((acv << 1) - frac);
        a = VI_MAX(a, 0);
        c = (s16)HV->DispPosY + lbl_801FFA26 - frac;
        c = VI_MIN(c, 0);
        HV->AdjPanSizeY = HV->PanSizeY + c / coeff - a / coeff;
    }
    HV->FBSizeX = 0x280;
    HV->FBSizeY = (*(u16 *)(lbl_801FFA48 + 2) * 2) & 0xFFFE;
    HV->PanPosX = 0;
    HV->PanPosY = 0;
    HV->PanSizeX = 0x280;
    HV->PanSizeY = (*(u16 *)(lbl_801FFA48 + 2) * 2) & 0xFFFE;
    HV->FBMode = 0;
    HV->wpar[0] = 0x28;
    HV->wpar[1] = 0x28;
    HV->wpar[2] = 0x28;
    HV->f3C = 0;
    HV->f40 = 1;
    HV->f44 = 0;
    OSInitThreadQueue(&lbl_801FFA10);
    VR[0x18] &= 0x7FFF;
    VR[0x1A] &= 0x7FFF;
    lbl_801FFA18 = 0;
    lbl_801FFA1C = 0;
    __OSSetInterruptHandler(0x18, fn_8010145C);
    __OSUnmaskInterrupts(0x80);
#undef HV
#undef VR
}

#pragma scheduling off
void fn_80101E0C(void) {
    s32 en = OSDisableInterrupts();
    u32 old = lbl_801FFA08;
    do {
        fn_800FD2CC(&lbl_801FFA10);
    } while (old == lbl_801FFA08);
    OSRestoreInterrupts(en);
}
#pragma scheduling reset
void fn_80101E60(void *a0, void *a1, void *a2, void *a3, void *a4) {
    extern M2C_UNK lbl_801D0B00;
    extern s32 lbl_801FFA30;
    extern s32 lbl_801FFA34;
    VIFbInfo *arg0 = a0;
    u32 *arg1 = a1;
    u32 *arg2 = a2;
    u32 *arg3 = a3;
    u32 *arg4 = a4;
    u8 *regs = (u8 *)&lbl_801D0B00;
    s32 temp_r31;
    u32 var_r10;
    u32 tmp;
    u32 var_r8;
    s32 f20;
    s32 base;
    u32 f16;
    u16 fA;

    temp_r31 = arg0->unk2C << 5;
    f16 = arg0->unk16;
    f20 = arg0->unk20;
    base = arg0->unk30;
    fA = arg0->unkA;
    *arg1 = base + (((f16 << 1) & 0xFFFFFFE0) + (temp_r31 * arg0->unkE));
    if (f20 == 0) {
        var_r8 = *arg1;
    } else {
        var_r8 = *arg1 + temp_r31;
    }
    *arg2 = var_r8;
    if ((s32) (fA % 2) == 1) {
        tmp = *arg1;
        *arg1 = *arg2;
        *arg2 = tmp;
    }
    *arg1 &= 0x3FFFFFFF;
    *arg2 &= 0x3FFFFFFF;
    if (arg0->unk44 != 0) {
        temp_r31 = arg0->unk2C << 5;
        f16 = arg0->unk16;
        f20 = arg0->unk20;
        base = arg0->unk48;
        fA = arg0->unkA;
        *arg3 = base + (((f16 << 1) & 0xFFFFFFE0) + (temp_r31 * arg0->unkE));
        if (f20 == 0) {
            var_r8 = *arg3;
        } else {
            var_r8 = *arg3 + temp_r31;
        }
        *arg4 = var_r8;
        if ((s32) (fA % 2) == 1) {
            tmp = *arg3;
            *arg3 = *arg4;
            *arg4 = tmp;
        }
        *arg3 &= 0x3FFFFFFF;
        *arg4 &= 0x3FFFFFFF;
    }
    if (((u32) *arg1 < 0x01000000U) && ((u32) *arg2 < 0x01000000U) && ((u32) *arg3 < 0x01000000U) && ((u32) *arg4 < 0x01000000U)) {
        var_r10 = 0;
    } else {
        var_r10 = 1;
    }
    if (var_r10 != 0) {
        *arg1 = (u32) *arg1 >> 5U;
        *arg2 = (u32) *arg2 >> 5U;
        *arg3 = (u32) *arg3 >> 5U;
        *arg4 = (u32) *arg4 >> 5U;
    }
    *(s16 *)(regs + 0x1E) = (s16) *arg1;
    lbl_801FFA34 = lbl_801FFA34;
    lbl_801FFA30 |= 0x10000;
    *(s16 *)(regs + 0x1C) = (s16) ((var_r10 << 0xC) | (((u32) *arg1 >> 0x10U) | (arg0->unk3C << 8)));
    lbl_801FFA34 = lbl_801FFA34;
    lbl_801FFA30 |= 0x20000;
    *(s16 *)(regs + 0x26) = (s16) *arg2;
    lbl_801FFA34 = lbl_801FFA34;
    lbl_801FFA30 |= 0x1000;
    *(s16 *)(regs + 0x24) = (s16) ((u32) *arg2 >> 0x10U);
    lbl_801FFA34 = lbl_801FFA34;
    lbl_801FFA30 |= 0x2000;
    if (arg0->unk44 != 0) {
        *(s16 *)(regs + 0x22) = (s16) *arg3;
        lbl_801FFA34 = lbl_801FFA34;
        lbl_801FFA30 |= 0x4000;
        *(s16 *)(regs + 0x20) = (s16) ((u32) *arg3 >> 0x10U);
        lbl_801FFA34 = lbl_801FFA34;
        lbl_801FFA30 |= 0x8000;
        *(s16 *)(regs + 0x2A) = (s16) *arg4;
        lbl_801FFA34 = lbl_801FFA34;
        lbl_801FFA30 |= 0x400;
        *(s16 *)(regs + 0x28) = (s16) ((u32) *arg4 >> 0x10U);
        lbl_801FFA34 = lbl_801FFA34;
        lbl_801FFA30 |= 0x800;
    }
}

#pragma scheduling off
void fn_80102134(u16 arg0, u16 arg1, u8 arg2, u16 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg_sp8) {
    extern M2C_UNK lbl_801D0B00;
    extern s32 lbl_801FFA30;
    extern s32 lbl_801FFA34;
    s16 var_r0;
    s16 var_r3;
    s16 var_r6;
    s16 var_r7;
    s32 temp_r29;
    s32 temp_r29_2;
    s32 temp_r30;
    s32 temp_r30_2;
    s32 temp_r4;
    u16 var_r12;
    u16 var_r29;
    u16 var_r4;

    if (arg2 >= 0xAU) {
        var_r12 = 1;
        var_r29 = 2;
    } else {
        var_r12 = 2;
        var_r29 = 1;
    }
    if ((arg0 % 2) == 0) {
        temp_r29 = var_r29 * arg0;
        temp_r30 = var_r29 * (((var_r12 * arg3) - arg1) - arg0);
        var_r0 = arg4 + temp_r29;
        var_r6 = arg6 + temp_r30;
        var_r3 = arg5 + temp_r29;
        var_r7 = arg7 + temp_r30;
    } else {
        temp_r29_2 = var_r29 * arg0;
        temp_r30_2 = var_r29 * (((var_r12 * arg3) - arg1) - arg0);
        var_r0 = arg5 + temp_r29_2;
        var_r6 = arg7 + temp_r30_2;
        var_r3 = arg4 + temp_r29_2;
        var_r7 = arg6 + temp_r30_2;
    }
    var_r4 = (u16) ((s32) arg1 / (s32) var_r12);
    if (arg_sp8 != 0) {
        temp_r4 = (var_r4 * 2) - 2;
        var_r0 += temp_r4;
        var_r3 += temp_r4;
        var_r4 = 0;
        var_r6 += 2;
        var_r7 += 2;
    }
    M2C_FIELD(&lbl_801D0B00, s16 *, 0) = (s16) (arg2 | ((var_r4 * 0x10) & 0xFFFF0));
    lbl_801FFA34 = lbl_801FFA34;
    lbl_801FFA30 |= 0x80000000;
    M2C_FIELD(&lbl_801D0B00, s16 *, 0xE) = var_r0;
    lbl_801FFA34 = lbl_801FFA34;
    lbl_801FFA30 |= 0x01000000;
    M2C_FIELD(&lbl_801D0B00, s16 *, 0xC) = var_r6;
    lbl_801FFA34 = lbl_801FFA34;
    lbl_801FFA30 |= 0x02000000;
    M2C_FIELD(&lbl_801D0B00, s16 *, 0x12) = var_r3;
    lbl_801FFA34 = lbl_801FFA34;
    lbl_801FFA30 |= 0x400000;
    M2C_FIELD(&lbl_801D0B00, s16 *, 0x10) = var_r7;
    lbl_801FFA34 = lbl_801FFA34;
    lbl_801FFA30 |= 0x800000;
}

void fn_801022D4(u8 *rm) {
    extern u8 lbl_801D0B00[];
    extern u8 lbl_801A0948[];
    extern s32 lbl_801FFA28, lbl_801FFA54;
    u8 *b = lbl_801D0B00;
    u8 *s = lbl_801A0948;
    u32 *ni = (u32 *)(b + 0x114);
    s32 en;
    u32 newNonInter;
    u32 bootTv;
    u32 tvInGame;
    en = OSDisableInterrupts();
    newNonInter = *(u32 *)rm & 3;
    if (*ni != newNonInter) {
        lbl_801FFA28 = 1;
        *ni = newNonInter;
    }
    bootTv = *(u32 *)0x800000CC;
    tvInGame = *(u32 *)rm >> 2;
    if (tvInGame == 4 && lbl_801FFA54 == 0) {
        lbl_801FFA54 = 1;
        OSReport((char *)s + 0x1BC);
        OSReport((char *)s + 0x1E8);
        OSReport((char *)s + 0x214);
        OSReport((char *)s + 0x240);
        OSReport((char *)s + 0x26C);
        OSReport((char *)s + 0x298);
        OSReport((char *)s + 0x1BC);
    }
    OSRestoreInterrupts(en);
}

#pragma scheduling reset
void fn_80102A70(void) {
    extern u8 lbl_801D0B00[];
    extern u16 lbl_801D0B78[];
    extern s32 lbl_801FFA0C;
    extern s32 lbl_801FFA28;
    extern u64 lbl_801FFA30;
    extern s32 lbl_801FFA38;
    extern u64 lbl_801FFA40;
    s32 intr = OSDisableInterrupts();
    u16 *dst = lbl_801D0B78;
    u16 *src = (u16 *)lbl_801D0B00;
    lbl_801FFA38 |= lbl_801FFA28;
    lbl_801FFA28 = 0;
    lbl_801FFA40 |= lbl_801FFA30;
    while (lbl_801FFA30 != 0) {
        u64 bits = lbl_801FFA30;
        u64 mask;
        s32 idx = __cntlzw(bits >> 32);
        if (idx >= 32) {
            idx = __cntlzw(bits & 0xFFFFFFFF) + 32;
        }
        dst[idx] = src[idx];
        mask = (u64)1 << (63 - idx);
        lbl_801FFA30 &= ~mask;
    }
    lbl_801FFA0C = 1;
    OSRestoreInterrupts(intr);
}

extern u8 lbl_801D0B00[];
extern s32 lbl_801FFA50;
void fn_80101E60(void *, void *, void *, void *, void *);
#pragma scheduling off
void fn_80102B8C(s32 arg0) {
    u8 *b = lbl_801D0B00;
    s32 en;
    *(s32 *)(b + 0x120) = arg0;
    en = OSDisableInterrupts();
    lbl_801FFA50 = 1;
    fn_80101E60(b + 0xF0, b + 0x124, b + 0x128, b + 0x13C, b + 0x140);
    OSRestoreInterrupts(en);
}
#pragma scheduling reset
extern u8 lbl_801D0B00[];
extern s32 lbl_801FFA50;
extern u8 *lbl_801FFA48;
s32 OSDisableInterrupts(void);
void OSRestoreInterrupts(s32);
void fn_80101E60(void *, void *, void *, void *, void *);
#pragma scheduling off
void fn_80102BF8(s32 arg0) {
    extern u8 lbl_801D0B00[];
    u8 *b = lbl_801D0B00;
    u8 *p;
    s32 en;
    en = OSDisableInterrupts();
    *(s32 *)(b + 0x130) = arg0;
    p = *(u8 **)(b + 0x144);
    fn_80102134(*(u16 *)(b + 0xFA), *(u16 *)(b + 0xF6), p[0], *(u16 *)(p + 2), *(u16 *)(p + 4), *(u16 *)(p + 6), *(u16 *)(p + 8), *(u16 *)(p + 0xA), *(s32 *)(b + 0x130));
    OSRestoreInterrupts(en);
}
#pragma scheduling reset
extern volatile u16 __VIRegsC74[] : 0xCC002000;
#pragma peephole reset
s32 fn_80102C74(void) {
    u8 *st;
    u32 x, v, h2, h;
    h = __VIRegsC74[0x16] & 0x7FF;
    do {
        h2 = h;
        h = __VIRegsC74[0x16] & 0x7FF;
        x = __VIRegsC74[0x17] & 0x7FF;
    } while (h2 != h);
    st = lbl_801FFA48;
    v = (h - 1) * 2 + (x - 1) / *(u16 *)(st + 0x1A);
    if (v < *(u16 *)(st + 0x18)) return 1;
    return 0;
}
#pragma peephole off
static inline u32 getCurrentHalfLine(void) {
    u32 hcount, vcount0, vcount;
    vcount = *(volatile u16 *)0xCC00202C & 0x7FF;
    do {
        vcount0 = vcount;
        vcount = *(volatile u16 *)0xCC00202C & 0x7FF;
        hcount = *(volatile u16 *)0xCC00202E & 0x7FF;
    } while (vcount0 != vcount);
    return ((vcount - 1) * 2) + ((hcount - 1) / *(u16 *)(lbl_801FFA48 + 0x1A));
}

static inline s32 getCurrentFieldEvenOdd(void) {
    if (getCurrentHalfLine() < *(u16 *)(lbl_801FFA48 + 0x18)) return 1;
    return 0;
}

extern volatile u16 __VIRegs2000[] : 0xCC002000;
extern volatile u16 __VIRegs102CDC[] : 0xCC002000;
#pragma peephole off
s32 fn_80102CDC(void) {
    extern char lbl_801D0BF0[];
    s32 enabled;
    s32 r;
    u32 hcount, vcount0, vcount;
    enabled = OSDisableInterrupts();
    {
        volatile u16 *v = (volatile u16 *)0xCC00202C;
        volatile u16 *h = (volatile u16 *)0xCC00202E;
        vcount = *v & 0x7FF;
        do {
            vcount0 = vcount;
            vcount = *v & 0x7FF;
            hcount = *h & 0x7FF;
        } while (vcount0 != vcount);
    }
    if (((vcount - 1) * 2) + ((hcount - 1) / *(u16 *)(lbl_801FFA48 + 0x1A)) < *(u16 *)(lbl_801FFA48 + 0x18)) {
        r = 1;
    } else {
        r = 0;
    }
    OSRestoreInterrupts(enabled);
    return (r ^ 1) ^ (*(u16 *)(lbl_801D0BF0 + 0xA) & 1);
}
#pragma peephole reset
extern volatile u16 __VIRegs2[] : 0xCC002000;
extern volatile u16 __VIRegs20[] : 0xCC002000;
#pragma peephole reset
u32 fn_80102D84(void) {
    extern u8 *lbl_801FFA48;
    extern void OSRestoreInterrupts();
    u8 *st = lbl_801FFA48;
    u32 v, a, b, x;
    OSDisableInterrupts();
    do {
        a = *(volatile u16 *)0xCC00202C & 0x7FF;
        b = *(volatile u16 *)0xCC00202C & 0x7FF;
        x = *(volatile u16 *)0xCC00202E & 0x7FF;
    } while (a != b);
    v = (b - 1) * 2 + (x - 1) / *(u16 *)(lbl_801FFA48 + 0x1A);
    OSRestoreInterrupts();
    if (v >= *(u16 *)(st + 0x18)) v -= *(u16 *)(st + 0x18);
    return v >> 1;
}
#pragma peephole off
s32 VIGetTvFormat(void) {
    extern s32 CurrTvMode_801FFA4C;
    extern void OSRestoreInterrupts(s32);
    s32 ret;
    s32 en = OSDisableInterrupts();
    switch (CurrTvMode_801FFA4C) {
    case 0:
    case 3:
        ret = 0;
        break;
    case 1:
    case 4:
        ret = 1;
        break;
    case 2:
    case 5:
        ret = CurrTvMode_801FFA4C;
        break;
    }
    OSRestoreInterrupts(en);
    return ret;
}

void DBInit(void) {
    extern s32 DBVerbose;
    extern char __DBExceptionDestination[];
    extern void *__DBInterface;
    __DBInterface = (void *)0x80000040;
    *(u32 *)0x80000048 = (u32)__DBExceptionDestination + 0x80000000;
    DBVerbose = 1;
}

extern char lbl_801A0C10[];
void OSDumpContext(void *);
void PPCHalt(void);
#pragma scheduling on
void fn_80102EC0(void) {
    u32 ctx = *(u32 *)0xC0;
    OSReport(lbl_801A0C10, ctx);
    OSDumpContext((void *)(ctx + 0x80000000));
    PPCHalt();
}
#pragma scheduling reset
s32 __DBIsExceptionMarked(u8 arg0) {
    extern void *__DBInterface;
    return M2C_FIELD(__DBInterface, s32 *, 4) & (1 << arg0);
}

void DBPrintf(const char *fmt, ...) {
}

void fn_80102F84(float m[3][4]) {
    m[0][0] = 1.0f; m[0][1] = 0.0f; m[0][2] = 0.0f; m[0][3] = 0.0f;
    m[1][0] = 0.0f; m[1][1] = 1.0f; m[1][2] = 0.0f; m[1][3] = 0.0f;
    m[2][0] = 0.0f; m[2][1] = 0.0f; m[2][2] = 1.0f; m[2][3] = 0.0f;
}

f32 fn_80102FE4(void) {
    M2C_ERROR(/* unknown instruction: ps_muls0 $f12, $f6, $f0 */);
    M2C_ERROR(/* unknown instruction: ps_muls0 $f13, $f7, $f0 */);
    M2C_ERROR(/* unknown instruction: ps_muls0 $f14, $f6, $f2 */);
    M2C_ERROR(/* unknown instruction: ps_muls0 $f15, $f7, $f2 */);
    M2C_ERROR(/* unknown instruction: ps_madds1 $f12, $f8, $f0, $f12 */);
    M2C_ERROR(/* unknown instruction: ps_madds1 $f14, $f8, $f2, $f14 */);
    M2C_ERROR(/* unknown instruction: ps_madds1 $f13, $f9, $f0, $f13 */);
    M2C_ERROR(/* unknown instruction: ps_madds1 $f15, $f9, $f2, $f15 */);
    M2C_ERROR(/* unknown instruction: ps_madds0 $f12, $f10, $f1, $f12 */);
    M2C_ERROR(/* unknown instruction: ps_madds0 $f13, $f11, $f1, $f13 */);
    M2C_ERROR(/* unknown instruction: ps_madds0 $f14, $f10, $f3, $f14 */);
    M2C_ERROR(/* unknown instruction: ps_madds0 $f15, $f11, $f3, $f15 */);
    M2C_ERROR(/* unknown instruction: ps_muls0 $f2, $f6, $f4 */);
    M2C_ERROR(/* unknown instruction: ps_madds1 $f13, $f31, $f1, $f13 */);
    M2C_ERROR(/* unknown instruction: ps_muls0 $f0, $f7, $f4 */);
    M2C_ERROR(/* unknown instruction: ps_madds1 $f15, $f31, $f3, $f15 */);
    M2C_ERROR(/* unknown instruction: ps_madds1 $f2, $f8, $f4, $f2 */);
    M2C_ERROR(/* unknown instruction: ps_madds1 $f0, $f9, $f4, $f0 */);
    M2C_ERROR(/* unknown instruction: ps_madds0 $f2, $f10, $f5, $f2 */);
    M2C_ERROR(/* unknown instruction: ps_madds0 $f0, $f11, $f5, $f0 */);
    M2C_ERROR(/* unknown instruction: ps_madds1 $f0, $f31, $f5, $f0 */);
    return M2C_ERROR(/* psq_l unimplemented */);
}

s32 fn_80103100(f32 *m, f32 *out) {
    f32 det = m[0] * (m[5] * m[10] - m[6] * m[9]) - m[1] * (m[4] * m[10] - m[6] * m[8]) + m[2] * (m[4] * m[9] - m[5] * m[8]);
    if (det == 0.0f) return 0;
    out[0] = 1.0f / det;
    return 1;
}

f32 fn_800F0344(f32);
f32 fn_800F04D8(f32);
void fn_80103268(s32, s32, f32, f32);
#pragma peephole on
void fn_801031F8(s32 arg0, s32 arg1, f32 farg0) {
    f32 a;
    f32 b;
    a = fn_800F04D8(farg0);
    b = fn_800F0344(farg0);
    fn_80103268(arg0, arg1, a, b);
}
void fn_80103B98(Vec3_ *a, Vec3_ *b);
void fn_80103310(f32 m[3][4], Vec3_ *axis, f32 rad) {
    Vec3_ n;
    f32 s = fn_800F04D8(rad);
    f32 c = fn_800F0344(rad);
    f32 t = 1.0f - c;
    f32 x, y, z;
    fn_80103B98(axis, &n);
    x = n.x;
    y = n.y;
    z = n.z;
    m[0][0] = t * x * x + c;
    m[0][1] = t * x * y - s * z;
    m[0][2] = t * x * z + s * y;
    m[0][3] = 0.0f;
    m[1][0] = t * x * y + s * z;
    m[1][1] = t * y * y + c;
    m[1][2] = t * y * z - s * x;
    m[1][3] = 0.0f;
    m[2][0] = t * x * z - s * y;
    m[2][1] = t * y * z + s * x;
    m[2][2] = t * z * z + c;
    m[2][3] = 0.0f;
}

extern f32 lbl_802017C0;
extern f32 lbl_802017C4;
void fn_80103414(f32 m[3][4], f32 x, f32 y, f32 z) {
    f32 zero = lbl_802017C4;
    f32 one = lbl_802017C0;
    m[0][3] = x;
    m[1][3] = y;
    m[0][1] = zero;
    m[0][2] = zero;
    m[2][0] = zero;
    m[2][1] = zero;
    m[1][0] = zero;
    m[1][2] = zero;
    m[1][1] = one;
    m[2][2] = one;
    m[2][3] = z;
    m[0][0] = one;
}

void fn_80103448(f32 m[3][4], f32 x, f32 y, f32 z) {
    f32 zero = 0.0f;
    m[0][0] = x;
    m[0][1] = zero;
    m[0][2] = zero;
    m[0][3] = zero;
    m[1][0] = zero;
    m[1][1] = y;
    m[1][2] = zero;
    m[1][3] = zero;
    m[2][0] = zero;
    m[2][1] = zero;
    m[2][2] = z;
    m[2][3] = zero;
}

void fn_80103C50(void *, void *, void *);
#pragma push
#pragma peephole on
#pragma fp_contract off
void fn_80103514(f32 *out, f32 *eye, f32 *up, f32 *at) {
    f32 z[3];
    f32 x[3];
    f32 y[3];
    z[0] = eye[0] - at[0];
    z[1] = eye[1] - at[1];
    z[2] = eye[2] - at[2];
    fn_80103B98((Vec3_ *)z, (Vec3_ *)z);
    fn_80103C50(up, z, x);
    fn_80103B98((Vec3_ *)x, (Vec3_ *)x);
    fn_80103C50(z, x, y);
    out[0] = x[0];
    out[1] = x[1];
    out[2] = x[2];
    out[3] = -(eye[0] * x[0] + eye[1] * x[1] + eye[2] * x[2]);
    out[4] = y[0];
    out[5] = y[1];
    out[6] = y[2];
    out[7] = -(eye[0] * y[0] + eye[1] * y[1] + eye[2] * y[2]);
    out[8] = z[0];
    out[9] = z[1];
    out[10] = z[2];
    out[11] = -(eye[0] * z[0] + eye[1] * z[1] + eye[2] * z[2]);
}
#pragma pop
void fn_801036A0(f32 *m, f32 r, f32 l, f32 b, f32 t, f32 n, f32 sx, f32 sy, f32 ox, f32 oy) {
    f32 tmp = 1.0f / (r - l);
    f32 tmp2 = 1.0f / (t - b);
    f32 tn = 2.0f * n;
    m[0] = sx * (tn * tmp2);
    m[1] = 0.0f;
    m[2] = sx * (tmp2 * (t + b)) - ox;
    m[3] = 0.0f;
    m[4] = 0.0f;
    m[5] = sy * (tn * tmp);
    m[6] = sy * (tmp * (r + l)) - oy;
    m[7] = 0.0f;
    m[8] = 0.0f;
    m[9] = 0.0f;
    m[10] = -1.0f;
    m[11] = 0.0f;
}
#pragma scheduling off
void fn_80103734(f32 *m, f32 fov, f32 aspect, f32 a, f32 b, f32 c, f32 d) {
    extern f32 fn_800F02C0(f32, f32);
    f32 cot, h = 0.5f;
    f32 nc = -c, nd = -d;
    cot = 1.0f / fn_800F02C0(0.017453292f * (h * fov), h);
    m[0] = a * (cot / aspect);
    m[1] = 0.0f;
    m[2] = nc;
    m[3] = 0.0f;
    m[4] = 0.0f;
    m[5] = cot * b;
    m[6] = nd;
    m[7] = 0.0f;
    m[8] = 0.0f;
    m[9] = 0.0f;
    m[10] = -1.0f;
    m[11] = 0.0f;
}
#pragma scheduling reset
void fn_80103800(f32 m[4][4], f32 t, f32 b, f32 l, f32 r, f32 sS, f32 sT, f32 tS, f32 tT) {
    f32 tmp2 = 1.0f / (t - b);
    f32 tmp = 1.0f / (r - l);
    m[0][0] = 0.5f * tmp * sS;
    m[0][1] = 0.0f;
    m[0][2] = 0.0f;
    m[0][3] = tS + sS * (tmp * -(r + l));
    m[1][0] = 0.0f;
    m[1][1] = 0.5f * tmp2 * sT;
    m[1][2] = 0.0f;
    m[1][3] = tT + sT * (tmp2 * -(t + b));
    m[2][0] = 0.0f;
    m[2][1] = 0.0f;
    m[2][2] = 0.0f;
    m[2][3] = 1.0f;
}

f32 fn_801038DC(void) {
    M2C_ERROR(/* unknown instruction: ps_mul $f8, $f0, $f6 */);
    M2C_ERROR(/* unknown instruction: ps_mul $f10, $f2, $f6 */);
    M2C_ERROR(/* unknown instruction: ps_mul $f12, $f4, $f6 */);
    M2C_ERROR(/* unknown instruction: ps_sum0 $f8, $f8, $f8, $f8 */);
    M2C_ERROR(/* unknown instruction: ps_sum0 $f10, $f10, $f10, $f10 */);
    M2C_ERROR(/* unknown instruction: ps_sum0 $f12, $f12, $f12, $f12 */);
    M2C_ERROR(/* unknown instruction: ps_madd $f9, $f1, $f7, $f8 */);
    M2C_ERROR(/* unknown instruction: ps_madd $f11, $f3, $f7, $f10 */);
    M2C_ERROR(/* unknown instruction: ps_madd $f13, $f5, $f7, $f12 */);
    return M2C_ERROR(/* psq_l unimplemented */);
}

#pragma fp_contract reset
void fn_80103930(f32 m[4][4], f32 t, f32 b, f32 l, f32 r, f32 n, f32 f) {
    f32 tmp3, tn, tmp2, tmp;
    tmp = 1.0f / (r - l);
    tn = 2.0f * n;
    tmp2 = 1.0f / (t - b);
    m[0][0] = tn * tmp;
    m[0][1] = 0.0f;
    m[0][2] = tmp * (r + l);
    m[0][3] = 0.0f;
    m[1][0] = 0.0f;
    m[1][1] = tn * tmp2;
    m[1][2] = tmp2 * (t + b);
    m[1][3] = 0.0f;
    tmp3 = 1.0f / (f - n);
    m[2][0] = 0.0f;
    m[2][1] = 0.0f;
    m[2][2] = -n * tmp3;
    m[2][3] = tmp3 * -(f * n);
    m[3][0] = 0.0f;
    m[3][1] = 0.0f;
    m[3][2] = -1.0f;
    m[3][3] = 0.0f;
}

void fn_801039CC(f32 *m, f32 fov, f32 aspect, f32 n, f32 f) {
    extern f32 fn_800F02C0(f32, f32);
    f32 tmp;
    f32 cot;
    f32 half = 0.5f * fov;
    cot = 1.0f / fn_800F02C0(0.017453292f * half, aspect);
    m[0] = cot / aspect;
    tmp = 1.0f / (f - n);
    m[1] = 0.0f; m[2] = 0.0f; m[3] = 0.0f; m[4] = 0.0f;
    m[5] = cot;
    m[6] = 0.0f; m[7] = 0.0f; m[8] = 0.0f; m[9] = 0.0f;
    m[10] = -n * tmp;
    m[11] = tmp * -(f * n);
    m[12] = 0.0f; m[13] = 0.0f;
    m[14] = -1.0f;
    m[15] = 0.0f;
}

void fn_80103A9C(f32 m[4][4], f32 t, f32 b, f32 l, f32 r, f32 n, f32 f) {
    f32 tmp3;
    f32 tmp2;
    f32 tmp = 1.0f / (r - l);
    m[0][0] = 2.0f * tmp;
    m[0][1] = 0.0f;
    m[0][2] = 0.0f;
    m[0][3] = -(r + l) * tmp;
    tmp2 = 1.0f / (t - b);
    m[1][0] = 0.0f;
    m[1][1] = 2.0f * tmp2;
    m[1][2] = 0.0f;
    m[1][3] = -(t + b) * tmp2;
    m[2][0] = 0.0f;
    m[2][1] = 0.0f;
    tmp3 = 1.0f / (f - n);
    m[2][2] = -1.0f * tmp3;
    m[2][3] = -f * tmp3;
    m[3][0] = 0.0f;
    m[3][1] = 0.0f;
    m[3][2] = 0.0f;
    m[3][3] = 1.0f;
}

void fn_80103B7C(void) {
    M2C_ERROR(/* unknown instruction: ps_muls0 $f0, $f0, $f1 */);
    M2C_ERROR(/* unknown instruction: ps_muls0 $f0, $f2, $f1 */);
}

void fn_80103B98(Vec3_ *a, Vec3_ *b) {
    f32 s = a->x * a->x + a->y * a->y + a->z * a->z;
    f32 r = __frsqrte(s);
    r = r * 0.5f * (3.0f - r * r * s);
    b->x = a->x * r; b->y = a->y * r; b->z = a->z * r;
}

f32 fn_80103BDC(void *arg0) {
    M2C_ERROR(/* unknown instruction: ps_mul $f0, $f0, $f0 */);
    M2C_ERROR(/* unknown instruction: ps_madd $f1, $f1, $f1, $f0 */);
    return M2C_ERROR(/* unknown instruction: ps_sum0 $f1, $f1, $f0, $f0 */);
}

f32 fn_80103BF4(void *arg0) {
    extern f32 lbl_802017F0;
    extern f32 lbl_802017F4;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f1;

    M2C_ERROR(/* unknown instruction: ps_mul $f0, $f0, $f0 */);
    M2C_ERROR(/* unknown instruction: ps_madd $f1, $f1, $f1, $f0 */);
    temp_f1 = M2C_ERROR(/* unknown instruction: ps_sum0 $f1, $f1, $f0, $f0 */);
    temp_f0_2 = __frsqrte(temp_f1);
    temp_f0 = -((temp_f0_2 * temp_f0_2 * temp_f1) - lbl_802017F4) * (temp_f0_2 * lbl_802017F0);
    return temp_f1 * ((temp_f0 >= 0.0f) ? temp_f0 : temp_f1);
}

f32 fn_80103C30(Vec3_ *a, Vec3_ *b) {
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

void fn_80103C50(void *pa, void *pb, void *po) {
    f32 *a = pa, *b = pb, *out = po;
    out[0] = a[1] * b[2] - a[2] * b[1];
    out[1] = a[2] * b[0] - a[0] * b[2];
    out[2] = a[0] * b[1] - a[1] * b[0];
}

f32 fn_80103C8C(f32 *a, f32 *b)
{
    f32 dx = a[0] - b[0];
    f32 dy = a[1] - b[1];
    return dx * dx + dy * dy;
}

f32 fn_80103CB4(void) {
    extern f32 lbl_802017F0;
    extern f32 lbl_802017F4;
    f32 temp_f0;
    f32 temp_f1;
    f32 temp_f1_2;

    M2C_ERROR(/* unknown instruction: ps_sub $f2, $f0, $f1 */);
    M2C_ERROR(/* unknown instruction: ps_mul $f2, $f2, $f2 */);
    M2C_ERROR(/* unknown instruction: ps_sub $f0, $f0, $f1 */);
    M2C_ERROR(/* unknown instruction: ps_madd $f0, $f0, $f0, $f2 */);
    temp_f0 = M2C_ERROR(/* unknown instruction: ps_sum0 $f0, $f0, $f2, $f2 */);
    temp_f1_2 = __frsqrte(temp_f0);
    temp_f1 = -((temp_f1_2 * temp_f1_2 * temp_f0) - lbl_802017F4) * (temp_f1_2 * lbl_802017F0);
    return temp_f0 * ((temp_f1 >= 0.0f) ? temp_f1 : temp_f0);
}

extern s32 lbl_801D0C48[];
extern s32 lbl_801FFAA4;
extern void fn_80104B10(s32, s32);
extern void OSInitAlarm(void);
extern f32 fn_800F02C0(f32, f32);
extern f32 lbl_802017D8;
extern f32 lbl_802017E0;
extern f32 lbl_802017E4;
extern f32 lbl_802017E8;
extern f32 lbl_802017EC;
void fn_80103D00(void) {
    lbl_801FFAA4 = 0;
    lbl_801D0C48[0] = -1;
    fn_80104B10(0, 0);
    OSInitAlarm();
}

void fn_80103D40(s32 arg0, void *arg1) {
    extern s32 lbl_801D0C48[];
    extern s32 lbl_801FEF50;
    extern s32 lbl_801FFA60;
    extern void (*lbl_801FFA68)(u32);
    extern void (*lbl_801FFA6C)(u32);
    extern s64 lbl_801FFA70;
    extern u32 lbl_801FFA78;
    extern s32 lbl_801FFA7C;
    extern s32 lbl_801FFA80;
    extern s64 lbl_801FFA90;
    extern s32 lbl_801FFAA0;
    extern s32 lbl_801FFAA4;
    extern void fn_80104128(s32, s32, s32, s32);
    extern s32 fn_80104550(u32, s32);
#define DI_SR (*(volatile u32 *)0xCC006000)
#define DI_CVR (*(volatile u32 *)0xCC006004)
    u8 ctx[0x2C8];
    u32 flags = 0;
    u32 v, a, b;
    s32 handled;
    fn_800F7034((u8 *)lbl_801D0C48 + 0x68);
    if (lbl_801FFAA0 != 0) {
        lbl_801FFA90 = __OSGetSystemTime();
        lbl_801FEF50 = 0;
        lbl_801D0C48[0x2E] = lbl_801D0C48[0x31];
        lbl_801D0C48[0x2F] = lbl_801D0C48[0x32];
        lbl_801D0C48[0x30] = lbl_801D0C48[0x33];
        if (lbl_801FFA60 == 1) {
            flags |= 8;
        }
    }
    lbl_801FFAA0 = 0;
    lbl_801FFA60 = 0;
    v = DI_SR;
    a = v & 0x2A;
    b = (v & 0x54) & (a << 1);
    if (b & 0x40) {
        flags |= 8;
    }
    if (b & 0x10) {
        flags |= 1;
    }
    if (b & 4) {
        flags |= 2;
    }
    if (flags != 0) {
        lbl_801FFA78 = 0;
    }
    DI_SR = b | a;
    if (lbl_801FFA78 != 0 && __OSGetSystemTime() - lbl_801FFA70 < (s64)((*(u32 *)0x800000F8 >> 2) / 1000 * 200)) {
        v = DI_CVR;
        if (((v & 4) & ((v << 1) & 4)) & 4) {
            if (lbl_801FFA6C != 0) {
                lbl_801FFA6C(4);
            }
            lbl_801FFA6C = 0;
        }
        DI_CVR = DI_CVR;
    } else if (lbl_801FFA7C != 0) {
        v = DI_CVR;
        a = v & 2;
        b = (v & 4) & ((v << 1) & 4);
        if (b & 4) {
            flags |= 4;
        }
        DI_CVR = b | a;
        lbl_801FFA7C = 0;
    } else {
        DI_CVR = 0;
    }
    if ((flags & 8) && lbl_801FFA80 == 0) {
        flags &= ~8;
    }
    if (flags & 1) {
        s32 off = lbl_801FFAA4 * 0x14;
        s32 type = *(s32 *)((u8 *)lbl_801D0C48 + off);
        if (type == 1) {
            s32 *q = (s32 *)((u8 *)lbl_801D0C48 + off);
            lbl_801FFAA4 += 1;
            fn_80104128(q[1], q[2], q[3], q[4]);
            handled = 1;
        } else if (type == 2) {
            s32 *q = (s32 *)((u8 *)lbl_801D0C48 + off);
            lbl_801FFAA4 += 1;
            fn_80104550(q[3], q[4]);
            handled = 1;
        } else {
            handled = 0;
        }
        if (handled) {
            return;
        }
    } else {
        lbl_801D0C48[0] = -1;
        lbl_801FFAA4 = 0;
    }
    OSClearContext((OSCtx *)ctx);
    OSSetCurrentContext(ctx);
    if (flags != 0) {
        void (*f)(u32) = lbl_801FFA68;
        lbl_801FFA68 = 0;
        if (f != 0) {
            f(flags);
        }
        lbl_801FFA80 = 0;
    }
    OSClearContext((OSCtx *)ctx);
    OSSetCurrentContext(arg1);
}

#pragma opt_common_subs off
void fn_80104034(void) {
    extern s32 lbl_801FFAA4;
    extern s32 lbl_801D0C48[];
    extern void fn_80104128(s32, s32, s32, s32);
    extern s32 fn_80104550(u32, s32);
    s32 off = lbl_801FFAA4 * 20;
    s32 t = *(s32 *)((char *)lbl_801D0C48 + off);
    if (t == 1) {
        s32 *p = (s32 *)((char *)lbl_801D0C48 + lbl_801FFAA4 * 20);
        lbl_801FFAA4++;
        fn_80104128(p[1], p[2], p[3], p[4]);
    } else if (t == 2) {
        s32 *p = (s32 *)((char *)lbl_801D0C48 + lbl_801FFAA4 * 20);
        lbl_801FFAA4++;
        fn_80104550(p[3], p[4]);
    }
}
#pragma opt_common_subs reset
void fn_801040B8(s32 arg0, void *arg1) {
    extern void (*lbl_801FFA68)(s32);
    extern void __OSMaskInterrupts(u32);
    extern void OSClearContext(void *);
    extern void OSSetCurrentContext(void *);
    u8 ctx[0x2C8];
    void (*f)(s32);
    __OSMaskInterrupts(0x400);
    OSClearContext(ctx);
    OSSetCurrentContext(ctx);
    f = lbl_801FFA68;
    lbl_801FFA68 = 0;
    if (f != 0) {
        f(0x10);
    }
    OSClearContext(ctx);
    OSSetCurrentContext(arg1);
}

void fn_80104128(s32 arg0, u32 arg1, u32 arg2, s32 arg3) {
    extern s32 lbl_801FFA60;
    extern u32 lbl_801FFA64;
    extern s32 lbl_801FFA68;
    extern u64 lbl_801FFA98;
    extern s32 lbl_801FFAA0;
    extern s32 lbl_801D0C48[];
    extern u64 __OSGetSystemTime(void);
    extern void fn_800F6D70(void *);
    extern void fn_801040B8(void);
    extern void fn_800F6FCC(void *, u64, void *);
    u8 *base = (u8 *)lbl_801D0C48;
    u32 t;
    lbl_801FFAA0 = 1;
    lbl_801FFA60 = 0;
    lbl_801FFA68 = arg3;
    lbl_801FFA98 = __OSGetSystemTime();
    __DIRegs[2] = 0xA8000000;
    __DIRegs[3] = arg2 >> 2;
    __DIRegs[4] = arg1;
    __DIRegs[5] = arg0;
    __DIRegs[6] = arg1;
    lbl_801FFA64 = arg1;
    __DIRegs[7] = 3;
    if (arg1 > 0xA00000) {
        t = (*(u32 *)0x800000F8 >> 2) * 20;
        fn_800F6D70(base + 0x68);
        fn_800F6FCC(base + 0x68, t, fn_801040B8);
    } else {
        t = (*(u32 *)0x800000F8 >> 2) * 10;
        fn_800F6D70(base + 0x68);
        fn_800F6FCC(base + 0x68, t, fn_801040B8);
    }
}

extern s32 fn_80104550(u32, s32);
void fn_80104238(s32 arg0, s32 arg1, u32 arg2, s32 arg3) {
    extern s32 lbl_801D0C48[];
    extern s32 lbl_801FFA88;
    extern s32 lbl_801FFAA4;
    s32 *p = lbl_801D0C48;
    u32 base = arg2 & 0xFFFF8000;
    s32 addr;
    if (base == 0) {
        addr = 0;
    } else {
        addr = base + lbl_801FFA88;
    }
    p[0] = 2;
    p[3] = addr;
    p[4] = arg3;
    p[5] = 1;
    p[6] = arg0;
    p[7] = arg1;
    p[8] = arg2;
    p[9] = arg3;
    p[10] = -1;
    lbl_801FFAA4 = 0;
    fn_80104550(addr, arg3);
}

extern volatile u32 DIRegs104[] : 0xCC006000;
s32 fn_801042B8(s32 arg0, s32 arg1, u32 arg2, void (*arg3)(u32)) {
    extern s32 lbl_801D0C48[];
    extern volatile u32 lbl_801FFA84;
    extern s32 lbl_801FEF50;
    extern s32 lbl_801FFAA4;
    extern s64 lbl_801FFA90;
    extern u64 __OSGetSystemTime(void);
    extern void fn_80104128(s32, s32, u32, void (*)(u32));
    extern void fn_80104238(s32, s32, u32, void (*)(u32));
    extern u8 *fn_80107D6C(s32, s32);
    extern void fn_800F6D70(void *);
    extern void fn_800F6FCC(void *, int, s64, void *);
    extern void fn_80104034(void);
    volatile u32 *reg = (volatile u32 *)0xCC006000;
    u32 *w = (u32 *)lbl_801D0C48;
    u32 *pcc = &w[0x33];
    u32 *pbc = &w[0x2F];
    u32 *pc0 = &w[0x30];
    reg[6] = arg1;
    w[0x31] = arg0;
    w[0x32] = arg1;
    w[0x33] = arg2;
    if (lbl_801FFA84 == 0) {
        w[0] = -1;
        lbl_801FFAA4 = 0;
        fn_80104128(arg0, arg1, arg2, arg3);
    } else if (lbl_801FFA84 == 1) {
        if (lbl_801FEF50 != 0) {
            fn_80104238(arg0, arg1, arg2, arg3);
        } else {
            u32 a = *pcc >> 15;
            u32 b = (*pc0 + (*pbc - 1)) >> 15;
            s32 n;
            s32 ok;
            if (fn_80107D6C(*pbc, *pc0)[8] != 0) {
                ok = 1;
            } else {
                ok = 0;
            }
            if (ok != 0) {
                n = 5;
            } else {
                n = 0xF;
            }
            if (a > b - 2 || a < b + (n + 3)) {
                ok = 1;
            } else {
                ok = 0;
            }
            if (ok == 0) {
                w[0] = -1;
                lbl_801FFAA4 = 0;
                fn_80104128(arg0, arg1, arg2, arg3);
            } else {
                u32 c = (*pbc - 1 + *pc0) >> 15;
                u32 d = *pcc >> 15;
                if (c == d || c + 1 == d) {
                    s64 now = __OSGetSystemTime();
                    s64 diff = now - lbl_801FFA90;
                    u32 x = *(u32 *)0x800000F8 >> 2;
                    s64 thr = (x / 1000) * 5;
                    if (diff > thr) {
                        w[0] = -1;
                        lbl_801FFAA4 = 0;
                        fn_80104128(arg0, arg1, arg2, arg3);
                    } else {
                        s64 delay;
                        w[0] = 1;
                        w[1] = arg0;
                        w[2] = arg1;
                        w[3] = arg2;
                        w[4] = (u32)arg3;
                        w[5] = -1;
                        lbl_801FFAA4 = 0;
                        delay = (thr - diff) + (((x / 125000) * 500) >> 3);
                        fn_800F6D70(w + 0x10);
                        fn_800F6FCC(w + 0x10, 0, delay, fn_80104034);
                    }
                } else {
                    fn_80104238(arg0, arg1, arg2, arg3);
                }
            }
        }
    }
    return 1;
}

#pragma scheduling on
s32 fn_80104550(u32 arg0, s32 arg1) {
    extern s32 lbl_801FFA60;
    extern s32 lbl_801FFA68;
    extern u8 lbl_801D0CB0[];
    extern void fn_800F6D70(s32 *);
    extern void fn_801040B8(void);
    extern void fn_800F6FCC(void *, u64, void *);
    u32 t;
    lbl_801FFA68 = arg1;
    lbl_801FFA60 = 0;
    __DIRegs[2] = 0xAB000000;
    __DIRegs[3] = arg0 >> 2;
    __DIRegs[7] = 1;
    t = (*(u32 *)0x800000F8 >> 2) * 10;
    fn_800F6D70((s32 *)lbl_801D0CB0);
    fn_800F6FCC(lbl_801D0CB0, t, fn_801040B8);
    return 1;
}
#pragma scheduling reset
s32 fn_801045E4(void *arg0) {
    extern s32 lbl_801FFA60;
    extern s32 lbl_801FFA68;
    extern s32 lbl_801FFA7C;
    volatile u32 *di = __DIRegs;
    lbl_801FFA68 = (s32)arg0;
    lbl_801FFA7C = 1;
    lbl_801FFA60 = 0;
    di[1] = 2;
    return 1;
}
#pragma scheduling on
s32 fn_80104610(u32 arg0, s32 arg1) {
    extern s32 lbl_801FFA60;
    extern s32 lbl_801FFA68;
    extern u8 lbl_801D0CB0[];
    extern void fn_800F6D70(s32 *);
    extern void fn_801040B8(void);
    extern void fn_800F6FCC(void *, u64, void *);
    u32 t;
    lbl_801FFA68 = arg1;
    lbl_801FFA60 = 0;
    __DIRegs[2] = 0xA8000040;
    __DIRegs[3] = 0;
    __DIRegs[4] = 0x20;
    __DIRegs[5] = arg0;
    __DIRegs[6] = 0x20;
    __DIRegs[7] = 3;
    t = (*(u32 *)0x800000F8 >> 2) * 10;
    fn_800F6D70((s32 *)lbl_801D0CB0);
    fn_800F6FCC(lbl_801D0CB0, t, fn_801040B8);
    return 1;
}
#pragma scheduling reset
s32 fn_801046B4(void *arg0) {
    extern s32 lbl_801FFA60;
    extern s32 lbl_801FFA68;
    extern u8 lbl_801D0CB0[];
    extern void fn_800F6D70(void *);
    extern void fn_801040B8(void);
    extern void fn_800F6FCC(void *, u32, u32, s32, void *);
    s32 t;
    lbl_801FFA68 = (s32)arg0;
    lbl_801FFA60 = 0;
    __DIRegs[2] = 0xE3000000;
    __DIRegs[7] = 1;
    t = (*(u32 *)0x800000F8 >> 2) * 10;
    fn_800F6D70(lbl_801D0CB0);
    fn_800F6FCC(lbl_801D0CB0, 0x80000000, 0, t, fn_801040B8);
    return 1;
}
#pragma peephole reset
extern volatile u32 __PIRegs6000[] : 0xCC006000;
#pragma peephole off
s32 fn_80104740(void *arg0) {
    extern s32 lbl_801FFA60;
    extern s32 lbl_801FFA68;
    extern u8 lbl_801D0CB0[];
    extern void fn_800F6D70(s32 *);
    extern void fn_801040B8(void);
    extern void fn_800F6FCC(void *, s64, void *);
    u32 t;
    lbl_801FFA68 = (s32)arg0;
    lbl_801FFA60 = 0;
    __PIRegs6000[2] = 0xE0000000;
    __PIRegs6000[7] = 1;
    t = (*(u32 *)0x800000F8 >> 2) * 10;
    fn_800F6D70((s32 *)lbl_801D0CB0);
    fn_800F6FCC(lbl_801D0CB0, t, fn_801040B8);
    return 1;
}
#pragma peephole reset
s32 fn_801047CC(u32 arg0, s32 arg1) {
    extern s32 lbl_801FFA60;
    extern s32 lbl_801FFA68;
    extern u8 lbl_801D0CB0[];
    extern void fn_800F6D70(s32 *);
    extern void fn_801040B8(void);
    extern void fn_800F6FCC(void *, u64, void *);
    u32 t;
    lbl_801FFA68 = arg1;
    lbl_801FFA60 = 0;
    __DIRegs[2] = 0x12000000;
    __DIRegs[4] = 0x20;
    __DIRegs[5] = arg0;
    __DIRegs[6] = 0x20;
    __DIRegs[7] = 3;
    t = (*(u32 *)0x800000F8 >> 2) * 10;
    fn_800F6D70((s32 *)lbl_801D0CB0);
    fn_800F6FCC(lbl_801D0CB0, t, fn_801040B8);
    return 1;
}

#pragma push
#pragma peephole off
s32 fn_80104868(u32 arg0, s32 arg1, u32 arg2, s32 arg3) {
    extern s32 lbl_801FFA60;
    extern s32 lbl_801FFA68;
    extern u8 lbl_801D0CB0[];
    extern void fn_800F6D70(void *);
    extern void fn_801040B8(void);
    extern void fn_800F6FCC(void *, u64, void *);
    u32 t;
    lbl_801FFA68 = arg3;
    lbl_801FFA60 = 0;
    __DIRegs[2] = arg0 | 0xE1000000;
    __DIRegs[3] = arg2 >> 2;
    __DIRegs[4] = arg1;
    __DIRegs[7] = 1;
    t = (*(u32 *)0x800000F8 >> 2) * 10;
    fn_800F6D70(lbl_801D0CB0);
    fn_800F6FCC(lbl_801D0CB0, t, fn_801040B8);
    return 1;
}
#pragma pop
extern volatile u32 __R6000[] : 0xCC006000;
extern u32 __Base80[] : 0x80000000;
s32 fn_80104900(u32 arg0, s32 arg1) {
    extern s32 lbl_801FFA60;
    extern s32 lbl_801FFA68;
    extern u8 lbl_801D0CB0[];
    extern void fn_800F6D70(void *);
    extern void fn_801040B8(void);
    extern void fn_800F6FCC(void *, u32, u64, void *);
    u32 t;
    lbl_801FFA68 = arg1;
    lbl_801FFA60 = 0;
    __R6000[2] = arg0 | 0xE2000000;
    __R6000[7] = 1;
    t = (*(u32 *)0x800000F8 >> 2) * 10;
    fn_800F6D70(lbl_801D0CB0);
    fn_800F6FCC(lbl_801D0CB0, 0x80000000, t, fn_801040B8);
    return 1;
}

#pragma scheduling on
s32 fn_8010498C(s32 arg0, s32 arg1, s32 arg2) {
    extern s32 lbl_801FFA60;
    extern s32 lbl_801FFA68;
    extern u8 lbl_801D0CB0[];
    extern void fn_800F6D70(s32 *);
    extern void fn_801040B8(void);
    extern void fn_800F6FCC(void *, s32, s32, void *);
    s32 v = 0;
    s32 t;
    lbl_801FFA68 = arg2;
    lbl_801FFA60 = 0;
    if (arg0 != 0) {
        v = 0x10000;
    }
    *(u32 *)0xCC006008 = arg1 | (v | 0xE4000000);
    *(u32 *)0xCC00601C = 1;
    t = (*(u32 *)0x800000F8 >> 2) * 10;
    fn_800F6D70((s32 *)lbl_801D0CB0);
    fn_800F6FCC(lbl_801D0CB0, 0, t, fn_801040B8);
    return 1;
}
#pragma scheduling reset
void fn_80104A28(void) {
    extern u64 lbl_801FFA70;
    extern s32 lbl_801FFA78;
    volatile u32 *p = __PIRegsCb;
    u32 reg;
    u32 wait;
    u64 start;
    s64 now;
    __DIRegs[1] = 2;
    reg = p[9];
    *(p += 9) = (reg & ~4) | 1;
    start = __OSGetSystemTime();
    wait = (*(u32 *)0x800000F8 / 4 / 125000) * 12 / 8;
    do {
        now = __OSGetSystemTime() - start;
    } while (now < (s64)(u64)wait);
    *p = reg | 5;
    lbl_801FFA78 = 1;
    lbl_801FFA70 = __OSGetSystemTime();
}

s32 fn_80104AE4(void) {
    extern s32 lbl_801FFA60;
    extern s32 lbl_801FFA80;
    lbl_801FFA60 = 1;
    lbl_801FFA80 = 1;
    return 1;
}

extern volatile u32 __HWRegs6000[] : 0xCC006000;
#pragma scheduling off
s32 fn_80104AF8(void) {
    extern s32 lbl_801FFA68;
    s32 temp_r3;
    __HWRegs6000[1] = 0;
    temp_r3 = lbl_801FFA68;
    lbl_801FFA68 = 0;
    return temp_r3;
}
#pragma scheduling reset
void fn_80104B10(s32 arg0, s32 arg1) {
    M2C_UNK OSDisableInterrupts();
    M2C_UNK OSRestoreInterrupts();
    extern s32 lbl_801FFA84;
    extern s32 lbl_801FFA88;
    OSDisableInterrupts();
    lbl_801FFA84 = arg0;
    lbl_801FFA88 = arg1;
    OSRestoreInterrupts();
}
#pragma scheduling reset
void fn_80104B54(void) {
    extern u32 lbl_801FFAA8;
    extern DvdEnt *lbl_801FFAB0;
    extern s32 lbl_801FFAB4;
    lbl_801FFAA8 = 0x80000000;
    lbl_801FFAAC = *(DvdEnt **)0x80000038;
    if (lbl_801FFAAC != NULL) {
        lbl_801FFAB4 = lbl_801FFAAC->unk8;
        lbl_801FFAB0 = lbl_801FFAAC + lbl_801FFAB4;
    }
}

s32 fn_80104B8C(p)
char *p;
{
    extern u8 lbl_801A0C28[];
    extern char *lbl_801FFAB0;
    extern s32 lbl_801FFAB8;
    extern s32 __DVDLongFileNameFlag;
    char *ptr;
    int isDir;
    u32 len;
    u32 dir;
    u32 i;
    char *orig = p;
    char *ext;
    int illegal;
    int extStart;
    s32 pad[2];
    dir = lbl_801FFAB8;
    while (1) {
        if (*p == 0) return dir;
        if (*p == '/') { dir = 0; p++; continue; }
        if (*p == '.') {
            if (p[1] == '.') {
                if (p[2] == '/') {
                    dir = lbl_801FFAAC[dir].unk4;
                    p += 3;
                    continue;
                } else if (p[2] == 0) {
                    return lbl_801FFAAC[dir].unk4;
                }
            } else if (p[1] == '/') {
                p += 2;
                continue;
            } else if (p[1] == 0) {
                return dir;
            }
        }
        if ((u32)__DVDLongFileNameFlag == 0) {
            extStart = 0;
            illegal = 0;
            for (ptr = p; *ptr != 0 && *ptr != '/'; ptr++) {
                if (*ptr == '.') {
                    if (ptr - p > 8 || extStart == 1) { illegal = 1; break; }
                    extStart = 1;
                    ext = ptr + 1;
                } else if (*ptr == ' ') {
                    illegal = 1;
                }
            }
            if (extStart == 1 && ptr - ext > 3) illegal = 1;
            if (illegal) fn_800F8BAC(&lbl_801FEF58, 0x178, lbl_801A0C28, orig);
        } else {
            for (ptr = p; *ptr != 0 && *ptr != '/'; ptr++) ;
        }
        isDir = (*ptr == 0) ? 0 : 1;
        len = ptr - p;
        for (i = dir + 1; i < lbl_801FFAAC[dir].unk8; ) {
            int d;
            char *b;
            char *a;
            int same;
            if (!(lbl_801FFAAC[i].flags & 0xFF000000)) d = 0; else d = 1;
            if (d == 0 && isDir == 1) goto next;
            a = lbl_801FFAB0 + (lbl_801FFAAC[i].flags & 0xFFFFFF);
            b = p;
            while (*a != 0) {
                int x = fn_800ECD40(*a++);
                int y = fn_800ECD40(*b++);
                if (y != x) { same = 0; goto cmp; }
            }
            if (*b == '/' || *b == 0) same = 1; else same = 0;
        cmp:
            if (same == 1) goto found;
        next:
            if (!(lbl_801FFAAC[i].flags & 0xFF000000)) d = 0; else d = 1;
            i = d != 0 ? (u32)lbl_801FFAAC[i].unk8 : i + 1;
        }
        return -1;
    found:
        if (!isDir) return i;
        dir = i;
        p += len + 1;
    }
}

s32 fn_80104E80(s32 a, DvdCtx *b) {
    extern u32 lbl_801FFAB4;
    int ok;
    if (a >= 0 && (u32)a < lbl_801FFAB4) {
        if (!(lbl_801FFAAC[a].flags & 0xFF000000)) {
            ok = 0;
        } else {
            ok = 1;
        }
        if (ok != 0) {
            return 0;
        }
        b->unk30 = lbl_801FFAAC[a].unk4;
        b->unk34 = lbl_801FFAAC[a].unk8;
        b->unk38 = NULL;
        *(s32 *)((u8 *)b + 0xC) = 0;
        return 1;
    }
    return 0;
}

s32 fn_80105294(u8 *a, u32 b);
s32 fn_80104EF4(s32 a, DvdCtx *b) {
    extern u8 lbl_801A0CF0[];
    u8 buf[0x80];
    s32 i = fn_80104B8C();
    int ok;
    if (i < 0) {
        fn_80105294(buf, 0x80);
        OSReport((char *)lbl_801A0CF0, a, buf);
        return 0;
    }
    if (!(lbl_801FFAAC[i].flags & 0xFF000000)) {
        ok = 0;
    } else {
        ok = 1;
    }
    if (ok != 0) {
        return 0;
    }
    b->unk30 = lbl_801FFAAC[i].unk4;
    b->unk34 = lbl_801FFAAC[i].unk8;
    b->unk38 = NULL;
    *(s32 *)((u8 *)b + 0xC) = 0;
    return 1;
}

#pragma scheduling off
s32 fn_80104FBC(void) {
    extern void fn_80107C9C(void);
    fn_80107C9C();
    return 1;
}
#pragma scheduling reset
u32 fn_80104FE0(s32 a0, s32 buf0, u32 size) {
    extern u8 *lbl_801FFAB0;
    u32 a = a0;
    u8 *buf = (u8 *)buf0;
    u32 len;
    u32 rem;
    u32 p;
    u8 *name;
    u8 *parent;
    u8 *s;
    u8 *d;
    u32 t;
    s32 pad[2];
    if (a == 0) {
        return 0;
    }
    name = lbl_801FFAB0 + (lbl_801FFAAC[a].flags & 0xFFFFFF);
    p = lbl_801FFAAC[a].unk4;
    if (p == 0) {
        len = 0;
    } else {
        parent = lbl_801FFAB0 + (lbl_801FFAAC[p].flags & 0xFFFFFF);
        len = fn_80104FE0(lbl_801FFAAC[p].unk4, buf0, size);
        if (len == size) {
        } else {
            buf[len++] = '/';
            t = size - len;
            rem = t;
            d = buf + len;
            while (rem != 0 && *(s8 *)parent != 0) {
                *d++ = *parent++;
                rem--;
            }
            len += t - rem;
        }
    }
    if (len == size) {
        return len;
    }
    buf[len++] = '/';
    t = size - len;
    rem = t;
    d = buf + len;
    s = name;
    while (rem != 0 && *(s8 *)s != 0) {
        *d++ = *s++;
        rem--;
    }
    return len + (t - rem);
}

s32 fn_80105140(s32 arg0, void *buf0, s32 size0) {
    extern u8 *lbl_801FFAB0;
    u8 *buf = buf0;
    u32 size = size0;
    u32 len;
    u8 *src;
    u32 rem;
    u32 t;
    u8 *dst;
    if (arg0 == 0) {
        len = 0;
    } else {
        src = lbl_801FFAB0 + (lbl_801FFAAC[arg0].flags & 0xFFFFFF);
        len = fn_80104FE0(lbl_801FFAAC[arg0].unk4, (s32)buf0, size0);
        if (len != size) {
            buf[len++] = '/';
            t = size - len;
            rem = t;
            dst = buf + len;
            while (rem != 0 && *(s8 *)src != 0) {
                *dst++ = *src++;
                rem--;
            }
            len += t - rem;
        }
    }
    if (len == size) {
        buf[size - 1] = 0;
        return 0;
    }
    {
        int ok;
        if (!(lbl_801FFAAC[arg0].flags & 0xFF000000)) ok = 0; else ok = 1;
        if (ok != 0) {
            if (len == size - 1) {
                buf[len] = 0;
                return 0;
            }
            buf[len] = '/';
            len++;
        }
    }
    buf[len] = 0;
    return 1;
}

s32 fn_80105294(u8 *a, u32 b) {
    s32 s = lbl_801FFAB8;
    u32 n = fn_80104FE0(s, (s32)a, b);
    s32 r = 0;
    if (n == b) {
        a[b - 1] = r;
    } else {
        int ok;
        if (!(lbl_801FFAAC[s].flags & 0xFF000000)) ok = 0; else ok = 1;
        if (ok != 0) {
            if (n == b - 1) {
                a[n] = r;
                return n;
            }
            a[n] = '/';
            n++;
        }
        a[n] = r;
        r = 1;
    }
    return r;
}

void fn_80105418(void *a, DvdCtx *b);
s32 fn_80105358(DvdCtx *a, s32 b, s32 c, s32 d, void (*e)(void), s32 f) {
    s32 t;
    if (d < 0 || (u32)d >= a->unk34) {
        fn_800F8BAC(&lbl_801FEF58, 0x2E3, lbl_801A0D28);
    }
    t = d + c;
    if (t < 0 || (u32)t >= a->unk34 + 0x20) {
        fn_800F8BAC(&lbl_801FEF58, 0x2E9, lbl_801A0D28);
    }
    a->unk38 = e;
    fn_801072AC(a, b, c, a->unk30 + d, fn_80105418, f);
    return 1;
}

void fn_80105418(void *a, DvdCtx *b) {
    if (b->unk38 != NULL) {
        b->unk38();
    }
}

extern char lbl_801A0D5C[];
void fn_80105560(void);
s32 fn_80105448(DvdCtx2 *a, s32 b, s32 c, s32 d, s32 e) {
    extern M2C_UNK lbl_801FFAC0;
    s32 t;
    s32 r;
    s32 ints;
    if (d < 0 || (u32)d >= a->unk34) {
        fn_800F8BAC(&lbl_801FEF58, 0x329, lbl_801A0D5C);
    }
    t = d + c;
    if (t < 0 || (u32)t >= a->unk34 + 0x20) {
        fn_800F8BAC(&lbl_801FEF58, 0x32F, lbl_801A0D5C);
    }
    if (fn_801072AC(a, b, c, a->unk30 + d, fn_80105560, e) == 0) {
        return -1;
    }
    ints = OSDisableInterrupts();
    while (1) {
        s32 s = a->unkC;
        if (s == 0) { r = a->unk20; break; }
        if (s == -1) { r = -1; break; }
        if (s == 10) { r = -3; break; }
        fn_800FD2CC(&lbl_801FFAC0);
    }
    OSRestoreInterrupts(ints);
    return r;
}

void fn_80105560(void) {
    M2C_UNK fn_800FD3B8(M2C_UNK *);
    extern M2C_UNK lbl_801FFAC0;
    fn_800FD3B8(&lbl_801FFAC0);
}

#pragma scheduling off
s32 fn_80105584(s32 a, s32 *b) {
    u8 buf[0x80];
    s32 i = fn_80104B8C();
    int ok;
    if (i < 0) {
        fn_80105140(lbl_801FFAB8, buf, 0x80);
        OSReport((char *)lbl_801A0DB4, a, buf);
        return 0;
    }
    if (!(lbl_801FFAAC[i].flags & 0xFF000000)) {
        ok = 0;
    } else {
        ok = 1;
    }
    if (ok == 0) return 0;
    b[0] = i;
    b[1] = i + 1;
    b[2] = lbl_801FFAAC[i].unk8;
    return 1;
}
#pragma scheduling reset
s32 fn_80105644(u32 *a, u32 *b) {
    extern s32 lbl_801FFAB0;
    u32 i = a[1];
    int ok, ok2;
    if (i <= a[0] || a[2] <= i) {
        return 0;
    }
    b[0] = i;
    if (!(lbl_801FFAAC[i].flags & 0xFF000000)) {
        ok2 = 0;
    } else {
        ok2 = 1;
    }
    b[1] = ok2;
    b[2] = lbl_801FFAB0 + (lbl_801FFAAC[i].flags & 0xFFFFFF);
    if (!(lbl_801FFAAC[i].flags & 0xFF000000)) {
        ok = 0;
    } else {
        ok = 1;
    }
    a[1] = (ok != 0) ? lbl_801FFAAC[i].unk8 : i + 1;
    return 1;
}

s32 fn_801056E8(void) {
    return 1;
}

void fn_801056F0(DvdCtx *a, u32 b, u32 c, s32 d) {
    extern u8 lbl_801A0C28[];
    u8 *s = lbl_801A0C28;
    s32 pad[2];
    if ((a->unk30 + c) & 0x7FFF) {
        fn_800F8BAC(&lbl_801FEF58, 0x4A2, s + 0x1C8, a->unk30, c);
    }
    if (b == 0) {
        b = a->unk34 - c;
    }
    if (b & 0x7FFF) {
        fn_800F8BAC(&lbl_801FEF58, 0x4AC, s + 0x230, b);
    }
    if (c >= a->unk34 || c + b > a->unk34) {
        fn_800F8BAC(&lbl_801FEF58, 0x4B4, s + 0x288, c, b);
    }
    a->unk38 = (void (*)(void))d;
    fn_8010752C((u32 *)a, b, a->unk30 + c, (s32)fn_801057DC);
}

void fn_801057DC(void *a, DvdCtx *b) {
    if (b->unk38 != NULL) {
        b->unk38();
    }
}

void fn_801057DC(void *a, DvdCtx *b);
#pragma scheduling off
void fn_8010580C(void) {
    extern s32 lbl_801FFB08, lbl_801FFB04, lbl_801FFACC;
    extern u8 *lbl_801FFAD0;
    extern u8 lbl_801FFAC0, lbl_801A1018[];
    extern void fn_80104B54(void);
    extern void fn_80107F74(void);
    extern void fn_80103D40(void);
    extern void fn_801083DC(void);
    extern void OSInitThreadQueue(void *);
    extern void __OSUnmaskInterrupts(u32);
    char *s = (char *)lbl_801A1018;
    s32 t;
    if (lbl_801FFB08 == 0) {
        OSInitAlarm();
        lbl_801FFB08 = 1;
        fn_80104B54();
        fn_80107F74();
        fn_80103D00();
        lbl_801FFAD0 = (u8 *)0x80000000;
        lbl_801FFACC = 0x80000000;
        __OSSetInterruptHandler(0x15, fn_80103D40);
        __OSUnmaskInterrupts(0x400);
        OSInitThreadQueue(&lbl_801FFAC0);
        ((u32 *)0xCC006000)[0] = 0x2A;
        ((u32 *)0xCC006000)[1] = 0;
        t = *(u32 *)(lbl_801FFAD0 + 0x20);
        if ((u32)(t + 0x1AE00000) == 0x7C22) {
            OSReport(s);
            OSReport(s + 0x18);
            fn_801083DC();
            return;
        }
        if ((u32)(t - 0xD150000) == 0xEA5E) {
            OSReport(s + 0x24);
            return;
        }
        lbl_801FFB04 = 1;
        OSReport(s + 0x40);
    }
}
#pragma scheduling reset
void fn_80105908(void) {
    extern void fn_801042B8(s32, s32, s32, void *);
    extern void fn_8010595C(u32);
    extern char lbl_801D0D20[];
    extern void *lbl_801FFAD0;
    extern void (*lbl_801FFB0C)(void);
    lbl_801FFB0C = fn_80105908;
    fn_801042B8(M2C_FIELD(lbl_801FFAD0, s32 *, 0x38), (M2C_FIELD(lbl_801D0D20, s32 *, 8) + 0x1F) & ~0x1F, M2C_FIELD(lbl_801D0D20, s32 *, 4), fn_8010595C);
}

void fn_8010595C(u32 arg0) {
    extern void fn_80105A84(void *);
    extern void fn_80105B20(void);
    extern void fn_801067D0(void);
    extern char lbl_801D0DA0[];
    extern void *lbl_801FFAC8;
    extern s32 lbl_801FFAFC;
    void *p;

    if (arg0 == 0x10) {
        p = lbl_801FFAC8;
        *(s32 *)((char *)p + 0xC) = -1;
        fn_80105A84(p);
        return;
    }
    if (arg0 & 1) {
        p = lbl_801FFAC8;
        lbl_801FFAFC = 0;
        lbl_801FFAC8 = lbl_801D0DA0;
        *(s32 *)((char *)p + 0xC) = 0;
        if (*(void (**)(s32))((char *)p + 0x28) != NULL) {
            (*(void (**)(s32))((char *)p + 0x28))(0);
        }
        fn_801067D0();
        return;
    }
    fn_80105B20();
}

void fn_801059DC(u32 arg0) {
    extern void fn_80105A84(void *);
    extern void fn_801067D0(void);
    extern char lbl_801D0DA0[];
    extern void *lbl_801FFAC8;
    extern s32 lbl_801FFAE0;
    extern u32 lbl_801FFAE8;
    extern void (*lbl_801FFAEC)(s32, void *);
    void *temp_r31;

    if (arg0 == 0x10U) {
        void *p = lbl_801FFAC8;
        M2C_FIELD(p, s32 *, 0xC) = -1;
        fn_80105A84(p);
        return;
    }
    temp_r31 = lbl_801FFAC8;
    lbl_801FFAE0 = 1;
    lbl_801FFAC8 = lbl_801D0DA0;
    if (M2C_FIELD(temp_r31, void (**)(s32, void *), 0x28) != NULL) {
        M2C_FIELD(temp_r31, void (**)(s32, void *), 0x28)(-1, temp_r31);
    }
    if (lbl_801FFAE8 != 0U) {
        lbl_801FFAE8 = 0U;
        if (lbl_801FFAEC != NULL) {
            lbl_801FFAEC(0, temp_r31);
        }
    }
    fn_801067D0();
}

void fn_80105A84(void) {
    extern void *lbl_801FFAC8;
    extern s32 lbl_801FFAE0;
    extern u32 lbl_801FFAE8;
    extern void (*lbl_801FFAEC)(s32, void *);
    extern char lbl_801D0DA0[];
    void *temp_r31;

    fn_80108288(0x01234568);
    fn_801078E0();
    temp_r31 = lbl_801FFAC8;
    lbl_801FFAE0 = 1;
    lbl_801FFAC8 = lbl_801D0DA0;
    if (M2C_FIELD(temp_r31, void (**)(s32, void *), 0x28) != NULL) {
        M2C_FIELD(temp_r31, void (**)(s32, void *), 0x28)(-1, temp_r31);
    }
    if (lbl_801FFAE8 != 0U) {
        lbl_801FFAE8 = 0U;
        if (lbl_801FFAEC != NULL) {
            lbl_801FFAEC(0, temp_r31);
        }
    }
    fn_801067D0();
}

extern void fn_80105BFC(u32);
void fn_80105B20(void) {
    fn_80104740(&fn_80105BFC);
}

s32 fn_80105B48(u32 arg0) {
    extern void *lbl_801FFAC8;
    extern u32 lbl_801FFAF8;
    extern s32 lbl_801FFAFC;
    u32 temp_r4;

    if ((u32) (arg0 + 0xFFFE0000) == 0x400U) {
        lbl_801FFAF8 = arg0;
        return 1;
    }
    temp_r4 = arg0 & 0xFFFFFF;
    if (((u32) (temp_r4 + 0xFFFA0000) == 0x2800U) || ((u32) (temp_r4 + 0xFFFE0000) == 0x3A00U) || ((u32) (temp_r4 + 0xFFF50000) == 0x5A01U)) {
        return 0;
    }
    lbl_801FFAFC += 1;
    if ((s32) lbl_801FFAFC == 2) {
        if (temp_r4 == (u32) lbl_801FFAF8) {
            lbl_801FFAF8 = temp_r4;
            return 1;
        }
        lbl_801FFAF8 = temp_r4;
        return 2;
    }
    lbl_801FFAF8 = temp_r4;
    if (((u32) (temp_r4 + 0xFFFD0000) == 0x1100U) || ((u32) M2C_FIELD(lbl_801FFAC8, u32 *, 8) == 5U)) {
        return 2;
    }
    return 3;
}

#pragma scheduling on
void fn_80105BFC(u32 arg0) {
    extern void fn_801066C4(void *);
    extern void fn_80106558(void *);
    extern void fn_80105F90(void);
    extern Node fn_80105E90;
    extern char lbl_801D0DA0[];
    extern void *lbl_801FFAC8;
    extern u32 lbl_801FFAE8;
    extern void (*lbl_801FFAEC)(s32, void *);
    extern s32 lbl_801FFAF0;
    extern void (*lbl_801FFB0C)(void *);
    void *temp_r30;
    u32 temp_r29;
    u32 temp_r28;
    u32 temp_r3;
    s32 var_r4;
    s32 var_r0;

    if (arg0 == 0x10) {
        M2C_FIELD((unsigned short)lbl_801FFAC8, s32 *, 0xC) = -1;
        fn_80108288(0x01234568);
        fn_801078E0();
        fn_801059DC(0);
        return;
    }
    if (arg0 & 2) {
        M2C_FIELD(lbl_801FFAC8, s32 *, 0xC) = -1;
        fn_80108288(0x01234567);
        fn_801046B4(fn_801059DC);
        return;
    }
    temp_r29 = *(u32 *)0xCC006020;
    temp_r28 = temp_r29 & 0xFF000000;
    temp_r3 = fn_80105B48(temp_r29);
    if (temp_r3 == 1U) {
        M2C_FIELD(lbl_801FFAC8, s32 *, 0xC) = -1;
        fn_80108288(temp_r29);
        fn_801046B4(fn_801059DC);
        return;
    }
    if ((u32) (temp_r3 - 2) <= 1U) {
        var_r4 = 0;
    } else if (temp_r28 == 0x01000000) {
        var_r4 = 4;
    } else if (temp_r28 == 0x02000000) {
        var_r4 = 6;
    } else if (temp_r28 == 0x03000000) {
        var_r4 = 3;
    } else {
        var_r4 = 5;
    }
    if (lbl_801FFAE8 != 0U) {
        lbl_801FFAF0 = var_r4;
        lbl_801FFAE8 = 0U;
        temp_r30 = lbl_801FFAC8;
        lbl_801FFAC8 = lbl_801D0DA0;
        M2C_FIELD(temp_r30, s32 *, 0xC) = 0xA;
        if (M2C_FIELD(temp_r30, void (**)(s32, void *), 0x28) != NULL) {
            M2C_FIELD(temp_r30, void (**)(s32, void *), 0x28)(-3, temp_r30);
        }
        if (lbl_801FFAEC != NULL) {
            lbl_801FFAEC(0, temp_r30);
        }
        fn_801067D0();
        var_r0 = 1;
    } else {
        var_r0 = 0;
    }
    if (var_r0 == 0) {
        if (temp_r3 == 2U) {
            fn_80108288(temp_r29);
            fn_80105F90();
            return;
        }
        if (temp_r3 == 3U) {
            if ((temp_r29 & 0xFFFFFF) - 0x30000 == 0x1100U) {
                fn_80104550((u32) M2C_FIELD(lbl_801FFAC8, s32 *, 0x10), (s32) &fn_80105E90);
                return;
            }
            lbl_801FFB0C(lbl_801FFAC8);
            return;
        }
        if (temp_r28 == 0x01000000) {
            void *p = lbl_801FFAC8;
            M2C_FIELD(p, s32 *, 0xC) = 5;
            fn_801066C4(p);
            return;
        }
        if (temp_r28 == 0x02000000) {
            void *p = lbl_801FFAC8;
            M2C_FIELD(p, s32 *, 0xC) = 3;
            fn_80106558(p);
            return;
        }
        if (temp_r28 == 0x03000000) {
            void *p = lbl_801FFAC8;
            M2C_FIELD(p, s32 *, 0xC) = 4;
            fn_801066C4(p);
            return;
        }
        M2C_FIELD(lbl_801FFAC8, s32 *, 0xC) = -1;
        fn_80108288(0x01234567);
        fn_801046B4(fn_801059DC);
    }
}
#pragma scheduling reset
void fn_80105E90(u32 arg0) {
    extern void *lbl_801FFAC8;
    extern Node fn_80105EF8;
    void fn_80105F90(void);
    if (arg0 == 0x10) {
        M2C_FIELD(lbl_801FFAC8, s32 *, 0xC) = -1;
        fn_80108288(0x01234568);
        fn_801078E0();
        fn_801059DC(0);
        return;
    }
    if (arg0 & 1) {
        fn_80105F90();
        return;
    }
    fn_80104740(&fn_80105EF8);
}

void fn_80105EF8(u32 arg0) {
    extern void *lbl_801FFAC8;
    if (arg0 == 0x10) {
        M2C_FIELD(lbl_801FFAC8, s32 *, 0xC) = -1;
        fn_80108288(0x01234568);
        fn_801078E0();
        fn_801059DC(0);
        return;
    }
    M2C_FIELD(lbl_801FFAC8, s32 *, 0xC) = -1;
    if (arg0 & 2) {
        fn_80108288(0x01234567);
        fn_801046B4(fn_801059DC);
        return;
    }
    {
        u32 *reg = (u32 *)0xCC006000;
        fn_80108288(reg[8]);
    }
    fn_801046B4(fn_801059DC);
}

void fn_80105F90(void);
void fn_80105F90(void) {
    extern Node fn_80105FB8;
    fn_801046B4(&fn_80105FB8);
}

#pragma push
#pragma scheduling on
static inline s32 fn_80105FB8_helper(void) {
    extern void fn_801067D0(void);
    extern char lbl_801D0DA0[];
    extern void *lbl_801FFAC8;
    extern u32 lbl_801FFAE8;
    extern void (*lbl_801FFAEC)(s32, void *);
    extern s32 lbl_801FFAF0;
    void *temp_r31;
    if (lbl_801FFAE8 != 0U) {
        temp_r31 = lbl_801FFAC8;
        lbl_801FFAF0 = 2;
        lbl_801FFAC8 = lbl_801D0DA0;
        lbl_801FFAE8 = 0U;
        M2C_FIELD(temp_r31, s32 *, 0xC) = 0xA;
        if (M2C_FIELD(temp_r31, void (**)(s32, void *), 0x28) != NULL) {
            M2C_FIELD(temp_r31, void (**)(s32, void *), 0x28)(-3, temp_r31);
        }
        if (lbl_801FFAEC != NULL) {
            lbl_801FFAEC(0, temp_r31);
        }
        fn_801067D0();
        return 1;
    }
    return 0;
}

#pragma push
#pragma scheduling on
void fn_80105FB8(u32 arg0) {
    extern void fn_801066C4(void *);
    extern void fn_801067D0(void);
    extern char lbl_801D0DA0[];
    extern void *lbl_801FFAC8;
    extern volatile u32 lbl_801FFAE4;
    extern u32 lbl_801FFAE8;
    extern void (*lbl_801FFAEC)(s32, void *);
    extern s32 lbl_801FFAF0;
    extern s32 lbl_801FFAFC;
    extern s32 lbl_801FFB00;
    void *temp_r31;
    s32 var_r0;

    if (arg0 == 0x10) {
        M2C_FIELD(lbl_801FFAC8, s32 *, 0xC) = -1;
        fn_80108288(0x01234568);
        fn_801078E0();
        fn_801059DC(0);
        return;
    }
    if (arg0 & 2) {
        M2C_FIELD(lbl_801FFAC8, s32 *, 0xC) = -1;
        fn_80108288(0x01234567);
        fn_801046B4(fn_801059DC);
        return;
    }
    lbl_801FFAFC = 0;
    if (lbl_801FFAE4 == 4U || lbl_801FFAE4 == 5U || lbl_801FFAE4 == 0xDU || lbl_801FFAE4 == 0xFU) {
        lbl_801FFB00 = 1;
    }
    if (lbl_801FFAE8 != 0U) {
        temp_r31 = lbl_801FFAC8;
        lbl_801FFAF0 = 2;
        lbl_801FFAC8 = lbl_801D0DA0;
        lbl_801FFAE8 = 0U;
        M2C_FIELD(temp_r31, s32 *, 0xC) = 0xA;
        if (M2C_FIELD(temp_r31, void (**)(s32, void *), 0x28) != NULL) {
            M2C_FIELD(temp_r31, void (**)(s32, void *), 0x28)(-3, temp_r31);
        }
        if (lbl_801FFAEC != NULL) {
            lbl_801FFAEC(0, temp_r31);
        }
        fn_801067D0();
        var_r0 = 1;
    } else {
        var_r0 = 0;
    }
    if (var_r0 == 0) {
        M2C_FIELD(lbl_801FFAC8, s32 *, 0xC) = 0xB;
        fn_801066C4(lbl_801FFAC8);
    }
}
#pragma pop
void fn_80106110(void) {
    extern void *lbl_801FFAC8;
    extern char lbl_801D0D20[];
    extern s32 lbl_801FFAE4;
    extern void *lbl_801FFACC;
    extern void *lbl_801FFB0C;
    extern Node fn_80106260;
    int fn_801061F4();
    int fn_80106228();
    void *buf;
    buf = lbl_801D0D20 + 0;
    switch (lbl_801FFAE4) {
    case 3:
        if (fn_800ED080(buf, M2C_FIELD(lbl_801FFAC8, s32 *, 0x24), 0x1C) != 0) {
            fn_801046B4(&fn_80106260);
            return;
        }
        memcpy(lbl_801FFACC, buf, 0x20);
        M2C_FIELD(lbl_801FFAC8, s32 *, 0xC) = 1;
        DCInvalidateRange(buf, 0x20);
        lbl_801FFB0C = (void *)fn_80106228;
        fn_80106228(lbl_801FFAC8);
        break;
    default:
        if (fn_800ED080(buf, lbl_801FFACC, 0x20) != 0) {
            fn_801046B4(&fn_80106260);
            return;
        }
        lbl_801FFB0C = (void *)fn_801061F4;
        fn_801061F4(lbl_801FFAC8);
        break;
    }
}

void fn_801061F4(void) {
    extern void fn_8010498C(u8, s32, void *);
    extern void fn_80106418(void);
    extern void *lbl_801FFACC;
    fn_8010498C(M2C_FIELD(lbl_801FFACC, u8 *, 8), 0xA, fn_80106418);
}

void fn_80106228(void) {
    extern void fn_801042B8(void *, s32, s32, void *);
    extern void fn_80106374(void);
    extern char lbl_801D0D20[];
    fn_801042B8(lbl_801D0D20, 0x20, 0x420, fn_80106374);
}

#pragma scheduling reset
void fn_80106260(u32 arg0) {
    extern void fn_801066C4(void *);
    extern void fn_801067D0(void);
    extern char lbl_801D0DA0[];
    extern void *lbl_801FFAC8;
    extern u32 lbl_801FFAE8;
    extern void (*lbl_801FFAEC)(s32, void *);
    extern s32 lbl_801FFAF0;
    extern s32 lbl_801FFAFC;
    void *temp_r31;
    void *p;
    s32 var_r4;

    if (arg0 == 0x10) {
        M2C_FIELD(lbl_801FFAC8, s32 *, 0xC) = -1;
        fn_80108288(0x01234568);
        fn_801078E0();
        fn_801059DC(0);
        return;
    }
    if (arg0 & 2) {
        M2C_FIELD(lbl_801FFAC8, s32 *, 0xC) = -1;
        fn_80108288(0x01234567);
        fn_801046B4(fn_801059DC);
        return;
    }
    var_r4 = 0;
    lbl_801FFAFC = 0;
    if (lbl_801FFAE8 != 0U) {
        temp_r31 = lbl_801FFAC8;
        lbl_801FFAF0 = 1;
        lbl_801FFAE8 = 0U;
        lbl_801FFAC8 = lbl_801D0DA0;
        M2C_FIELD(temp_r31, s32 *, 0xC) = 0xA;
        if (M2C_FIELD(temp_r31, void (**)(s32, void *), 0x28) != NULL) {
            M2C_FIELD(temp_r31, void (**)(s32, void *), 0x28)(-3, temp_r31);
        }
        if (lbl_801FFAEC != NULL) {
            lbl_801FFAEC(0, temp_r31);
        }
        fn_801067D0();
        var_r4 = 1;
    }
    if (var_r4 == 0) {
        p = lbl_801FFAC8;
        M2C_FIELD(p, s32 *, 0xC) = 6;
        fn_801066C4(p);
    }
}
void fn_80106374(u32 arg0) {
    extern void *lbl_801FFAC8;
    extern void *lbl_801FFAD0;
    extern s32 lbl_801FFAFC;
    extern void (*lbl_801FFB0C)(void);
    extern char lbl_801D0D20[];
    extern void fn_80105908(void);
    extern void fn_8010595C(u32);
    if (arg0 == 0x10) {
        M2C_FIELD(lbl_801FFAC8, s32 *, 0xC) = -1;
        fn_80108288(0x01234568);
        fn_801078E0();
        fn_801059DC(0);
        return;
    }
    if (arg0 & 1) {
        lbl_801FFAFC = 0;
        lbl_801FFB0C = fn_80105908;
        fn_801042B8(M2C_FIELD(lbl_801FFAD0, s32 *, 0x38), (M2C_FIELD(lbl_801D0D20, s32 *, 8) + 0x1F) & ~0x1F, M2C_FIELD(lbl_801D0D20, s32 *, 4), fn_8010595C);
        return;
    }
    fn_80104740(&fn_80105BFC);
}

#pragma scheduling on
void fn_80106418(u32 arg0) {
    extern void *lbl_801FFAC8;
    extern u32 lbl_801FFAE8;
    extern void (*lbl_801FFAEC)(s32, void *);
    extern s32 lbl_801FFAF0;
    extern s32 lbl_801FFAFC;
    extern char lbl_801D0DA0[];
    void *temp_r31;

    if (arg0 == 0x10) {
        M2C_FIELD(lbl_801FFAC8, s32 *, 0xC) = -1;
        fn_80108288(0x01234568);
        fn_801078E0();
        fn_801059DC(0);
        return;
    }
    if (arg0 & 1) {
        s32 var_r4 = 0;
        lbl_801FFAFC = 0;
        if (lbl_801FFAE8 != 0U) {
            lbl_801FFAF0 = 0;
            temp_r31 = lbl_801FFAC8;
            lbl_801FFAE8 = 0U;
            lbl_801FFAC8 = lbl_801D0DA0;
            M2C_FIELD(temp_r31, s32 *, 0xC) = 0xA;
            if (M2C_FIELD(temp_r31, void (**)(s32, void *), 0x28) != NULL) {
                M2C_FIELD(temp_r31, void (**)(s32, void *), 0x28)(-3, temp_r31);
            }
            if (lbl_801FFAEC != NULL) {
                lbl_801FFAEC(0, temp_r31);
            }
            fn_801067D0();
            var_r4 = 1;
        }
        if (var_r4 == 0) {
            M2C_FIELD(lbl_801FFAC8, s32 *, 0xC) = 1;
            fn_80106A18(lbl_801FFAC8);
        }
    } else {
        fn_80104740(&fn_80105BFC);
    }
}
#pragma scheduling reset
void fn_80106514(void) {
    extern void DCInvalidateRange(void *, u32);
    extern void fn_80106624(void *);
    extern void fn_801078E0(void);
    extern char lbl_801D0D20[];
    extern void *lbl_801FFAC8;
    extern void (*lbl_801FFB0C)(void *);
    fn_801078E0();
    DCInvalidateRange(lbl_801D0D20, 0x20);
    lbl_801FFB0C = fn_80106624;
    fn_80106624(lbl_801FFAC8);
}

void fn_80106558(void) {
    extern void fn_80107F74(void);
    extern void fn_800F6FCC(void *, u32, u32, u32, void *);
    extern u8 lbl_801D0D20[];
    extern s32 lbl_801FFAE4;
    extern u8 *lbl_801FFAC8;
    extern void fn_80106514(void);
    u8 *old;
    u8 *buf = lbl_801D0D20;
    u32 t;
    switch (lbl_801FFAE4) {
    case 4:
    case 5:
    case 13:
    case 15:
        fn_80107F74();
        old = lbl_801FFAC8;
        lbl_801FFAC8 = buf + 0x80;
        if (*(void (**)(s32))(old + 0x28) != 0) {
            (*(void (**)(s32))(old + 0x28))(-4);
        }
        fn_801067D0();
        break;
    default:
        fn_801078E0();
        fn_800F6D70((s32 *)(buf + 0xB0));
        t = *(u32 *)0x800000F8 / 4;
        fn_800F6FCC(buf + 0xB0, 0x10624DD3, 0, (t / 1000) * 0x47E, &fn_80106514);
        break;
    }
}

void fn_80106624(void) {
    extern u8 lbl_801D0D20[];
    extern void fn_80106654(u32);
    fn_80104610((u32)lbl_801D0D20, (s32)fn_80106654);
}

void fn_80106654(u32 arg0) {
    extern void *lbl_801FFAC8;
    extern s32 lbl_801FFAFC;
    if (arg0 == 0x10) {
        M2C_FIELD(lbl_801FFAC8, s32 *, 0xC) = -1;
        fn_80108288(0x01234568);
        fn_801078E0();
        fn_801059DC(0);
        return;
    }
    if (arg0 & 1) {
        lbl_801FFAFC = 0;
        fn_80106110();
        return;
    }
    fn_80104740(&fn_80105BFC);
}

void fn_801066EC(void);
void fn_801066C4(void) {
    fn_801045E4(&fn_801066EC);
}

#pragma peephole off
void fn_801066EC(void) {
    extern void fn_80107F74(void);
    extern void fn_800F6FCC(void *, u32, u32, u32, void *);
    extern u8 lbl_801D0D20[];
    extern s32 lbl_801FFAE4;
    extern void *lbl_801FFAC8;
    extern void fn_80106514(void);
    s32 pad[2];
    u8 *buf = lbl_801D0D20;
    *(u32 *)0xCC006004 = 0;
    M2C_FIELD(lbl_801FFAC8, s32 *, 0xC) = 3;
    switch (lbl_801FFAE4) {
    case 4:
    case 5:
    case 13:
    case 15: {
        void *old;
        void (*cb)(s32);
        fn_80107F74();
        old = lbl_801FFAC8;
        lbl_801FFAC8 = buf + 0x80;
        cb = M2C_FIELD(old, void (**)(s32), 0x28);
        if (cb != 0) {
            cb(-4);
        }
        fn_801067D0();
        break;
    }
    default:
        fn_801078E0();
        fn_800F6D70((s32 *)(buf + 0xB0));
        fn_800F6FCC(buf + 0xB0, 0x10624DD3, 0, ((*(u32 *)0x800000F8 / 4) / 1000) * 0x47E, &fn_80106514);
        break;
    }
}
#pragma peephole reset
void fn_801067D0(void) {
    extern s32 fn_801080B4(void);
    extern void *fn_80108014(void);
    extern void fn_80107F74(void);
    extern void fn_80108288(s32);
    extern void fn_800F6FCC(void *, u32, u32, u32, void *);
    extern u8 lbl_801D0D20[];
    extern s32 lbl_801FFAD4;
    extern s32 lbl_801FFAD8;
    extern s32 lbl_801FFAE0;
    extern s32 lbl_801FFAE4;
    extern u32 lbl_801FFAF0;
    extern s32 lbl_801FFAF4;
    extern void *lbl_801FFAC8;
    extern void fn_80106514(void);
    extern void fn_801066EC(void);
    extern void fn_801059DC(void);
    extern void fn_801046B4(void *);
    extern void fn_80106A18(void *);
    u8 *buf = lbl_801D0D20;
    void *p;
    if (fn_801080B4() == 0) {
        lbl_801FFAC8 = 0;
        return;
    }
    if (lbl_801FFAD4 != 0) {
        lbl_801FFAD8 = 1;
        lbl_801FFAC8 = 0;
        return;
    }
    lbl_801FFAC8 = fn_80108014();
    if (lbl_801FFAE0 != 0) {
        M2C_FIELD(lbl_801FFAC8, s32 *, 0xC) = -1;
        p = lbl_801FFAC8;
        lbl_801FFAC8 = buf + 0x80;
        if (M2C_FIELD(p, void (**)(s32), 0x28) != 0) {
            M2C_FIELD(p, void (**)(s32), 0x28)(-1);
        }
        fn_801067D0();
        return;
    }
    lbl_801FFAE4 = M2C_FIELD(lbl_801FFAC8, s32 *, 8);
    if (lbl_801FFAF0 != 0) {
        p = lbl_801FFAC8;
        switch (*(volatile u32 *)&lbl_801FFAF0) {
        case 1:
            M2C_FIELD(p, s32 *, 0xC) = 6;
            fn_801045E4(&fn_801066EC);
            break;
        case 2:
            M2C_FIELD(p, s32 *, 0xC) = 0xB;
            fn_801045E4(&fn_801066EC);
            break;
        case 3:
            M2C_FIELD(p, s32 *, 0xC) = 4;
            fn_801045E4(&fn_801066EC);
            break;
        case 7:
            M2C_FIELD(p, s32 *, 0xC) = 7;
            fn_801045E4(&fn_801066EC);
            break;
        case 4:
            M2C_FIELD(p, s32 *, 0xC) = 5;
            fn_801045E4(&fn_801066EC);
            break;
        case 6:
            M2C_FIELD(p, s32 *, 0xC) = 3;
            switch (lbl_801FFAE4) {
            case 4:
            case 5:
            case 13:
            case 15:
                fn_80107F74();
                p = lbl_801FFAC8;
                lbl_801FFAC8 = buf + 0x80;
                if (M2C_FIELD(p, void (**)(s32), 0x28) != 0) {
                    M2C_FIELD(p, void (**)(s32), 0x28)(-4);
                }
                fn_801067D0();
                break;
            default:
                fn_801078E0();
                fn_800F6D70((s32 *)(buf + 0xB0));
                fn_800F6FCC(buf + 0xB0, 0x10624DD3, 0, ((*(u32 *)0x800000F8 / 4) / 1000) * 0x47E, &fn_80106514);
                break;
            }
            break;
        case 5:
            M2C_FIELD(p, s32 *, 0xC) = -1;
            fn_80108288(lbl_801FFAF4);
            fn_801046B4(&fn_801059DC);
            break;
        }
        lbl_801FFAF0 = 0;
        return;
    }
    M2C_FIELD(lbl_801FFAC8, s32 *, 0xC) = 1;
    fn_80106A18(lbl_801FFAC8);
}
#pragma scheduling reset
void fn_80106A18(s32 *blk) {
    extern void (*lbl_801FFB0C)(s32 *);
    extern s32 lbl_801FFADC;
    extern s32 *lbl_801FFAC8;
    extern void fn_801042B8(s32, s32, s32, void *);
    lbl_801FFB0C = fn_80106A18;
    switch (blk[2]) {
    case 5:
        DI_ACK();
        blk[7] = 0x20;
        fn_80104610(blk[6], (s32)fn_80106CD8);
        break;
    case 1:
    case 4: {
        u32 rem;
        DI_ACK();
        rem = blk[5] - blk[8];
        blk[7] = (rem > 0x80000) ? 0x80000 : rem;
        fn_801042B8(blk[6] + blk[8], blk[7], blk[4] + blk[8], fn_80106CD8);
        break;
    }
    case 2:
        DI_ACK();
        fn_80104550(blk[4], (s32)fn_80106CD8);
        break;
    case 3:
        fn_801046B4(fn_80106CD8);
        break;
    case 15:
        fn_801046B4(fn_80106CD8);
        break;
    case 6:
        DI_ACK();
        if (lbl_801FFADC != 0) {
            lbl_801FFAC8[7] = 0;
            fn_80104900(0, (s32)fn_80106CD8);
        } else {
            lbl_801FFAC8[7] = 1;
            fn_80104868(0, blk[5], blk[4], (s32)fn_80106CD8);
        }
        break;
    case 7:
        DI_ACK();
        fn_80104868(0x10000, 0, 0, (s32)fn_80106CD8);
        break;
    case 8:
        DI_ACK();
        lbl_801FFADC = 1;
        fn_80104868(0, 0, 0, (s32)fn_80106CD8);
        break;
    case 9:
        DI_ACK();
        fn_80104900(0, (s32)fn_80106CD8);
        break;
    case 10:
        DI_ACK();
        fn_80104900(0x10000, (s32)fn_80106CD8);
        break;
    case 11:
        DI_ACK();
        fn_80104900(0x20000, (s32)fn_80106CD8);
        break;
    case 12:
        DI_ACK();
        fn_80104900(0x30000, (s32)fn_80106CD8);
        break;
    case 13:
        DI_ACK();
        fn_8010498C(blk[4], blk[5], (s32)fn_80106CD8);
        break;
    case 14:
        DI_ACK();
        blk[7] = 0x20;
        fn_801047CC(blk[6], (s32)fn_80106CD8);
        break;
    case 0:
        break;
    }
}

static inline s32 fn_80106CD8_cancel(s32 code) {
    extern void *lbl_801FFAC8;
    extern u32 lbl_801FFAE8;
    extern void (*lbl_801FFAEC)(s32, void *);
    extern s32 lbl_801FFAF0;
    extern char lbl_801D0D20[];
    void *blk;
    if (lbl_801FFAE8 != 0U) {
        lbl_801FFAF0 = code;
        blk = lbl_801FFAC8;
        lbl_801FFAE8 = 0U;
        lbl_801FFAC8 = lbl_801D0D20 + 0x80;
        M2C_FIELD(blk, s32 *, 0xC) = 0xA;
        if (M2C_FIELD(blk, void (**)(s32, void *), 0x28) != NULL) {
            M2C_FIELD(blk, void (**)(s32, void *), 0x28)(-3, blk);
        }
        if (lbl_801FFAEC != NULL) {
            lbl_801FFAEC(0, blk);
        }
        fn_801067D0();
        return 1;
    }
    return 0;
}

#pragma scheduling off
void fn_80106CD8(u32 arg0) {
    extern void fn_801066EC(void);
    extern void fn_80105BFC(void);
    extern void fn_80106A18(s32 *);
    extern void *lbl_801FFAC8;
    extern s32 lbl_801FFADC;
    extern volatile u32 lbl_801FFAE4;
    extern u32 lbl_801FFAE8;
    extern void (*lbl_801FFAEC)(s32, void *);
    extern s32 lbl_801FFAF0;
    extern s32 lbl_801FFAFC;
    extern s32 lbl_801FFB00;
    extern char lbl_801D0D20[];
    char *buf = lbl_801D0D20;
    void *temp_r30;
    void *p;
    s32 var_r4;
    s32 var_r0;

    if (arg0 == 0x10) {
        M2C_FIELD(lbl_801FFAC8, s32 *, 0xC) = -1;
        fn_80108288(0x01234568);
        fn_801078E0();
        fn_801059DC(0);
        return;
    }
    if (lbl_801FFAE4 == 3 || lbl_801FFAE4 == 0xF) {
        if (arg0 & 2) {
            M2C_FIELD(lbl_801FFAC8, s32 *, 0xC) = -1;
            fn_80108288(0x01234567);
            fn_801046B4(fn_801059DC);
            return;
        }
        lbl_801FFAFC = 0;
        if (lbl_801FFAE4 == 0xF) {
            lbl_801FFB00 = 1;
        }
        if (lbl_801FFAE8 != 0U) {
            temp_r30 = lbl_801FFAC8;
            lbl_801FFAF0 = 7;
            lbl_801FFAE8 = 0U;
            lbl_801FFAC8 = buf + 0x80;
            M2C_FIELD(temp_r30, s32 *, 0xC) = 0xA;
            if (M2C_FIELD(temp_r30, void (**)(s32, void *), 0x28) != NULL) {
                M2C_FIELD(temp_r30, void (**)(s32, void *), 0x28)(-3, temp_r30);
            }
            if (lbl_801FFAEC != NULL) {
                lbl_801FFAEC(0, temp_r30);
            }
            fn_801067D0();
            var_r0 = 1;
        } else {
            var_r0 = 0;
        }
        if (var_r0 == 0) {
            p = lbl_801FFAC8;
            M2C_FIELD(p, s32 *, 0xC) = 7;
            fn_801045E4(fn_801066EC);
        }
        return;
    }
    if (lbl_801FFAE4 == 1 || lbl_801FFAE4 == 4 || lbl_801FFAE4 == 5 || lbl_801FFAE4 == 0xE) {
        p = lbl_801FFAC8;
        M2C_FIELD(p, u32 *, 0x20) += M2C_FIELD(p, u32 *, 0x1C) - __DIRegs[6];
    }
    if (arg0 & 8) {
        temp_r30 = lbl_801FFAC8;
        lbl_801FFAE8 = 0U;
        lbl_801FFAC8 = buf + 0x80;
        M2C_FIELD(temp_r30, s32 *, 0xC) = 0xA;
        if (M2C_FIELD(temp_r30, void (**)(s32, void *), 0x28) != NULL) {
            M2C_FIELD(temp_r30, void (**)(s32, void *), 0x28)(-3, temp_r30);
        }
        if (lbl_801FFAEC != NULL) {
            lbl_801FFAEC(0, temp_r30);
        }
        fn_801067D0();
        return;
    }
    if (arg0 & 1) {
        var_r4 = 0;
        lbl_801FFAFC = 0;
        if (lbl_801FFAE8 != 0U) {
            lbl_801FFAF0 = 0;
            temp_r30 = lbl_801FFAC8;
            lbl_801FFAE8 = 0U;
            lbl_801FFAC8 = buf + 0x80;
            M2C_FIELD(temp_r30, s32 *, 0xC) = 0xA;
            if (M2C_FIELD(temp_r30, void (**)(s32, void *), 0x28) != NULL) {
                M2C_FIELD(temp_r30, void (**)(s32, void *), 0x28)(-3, temp_r30);
            }
            if (lbl_801FFAEC != NULL) {
                lbl_801FFAEC(0, temp_r30);
            }
            fn_801067D0();
            var_r4 = 1;
        }
        if (var_r4 == 0) {
            if (lbl_801FFAE4 == 1 || lbl_801FFAE4 == 4 || lbl_801FFAE4 == 5 || lbl_801FFAE4 == 0xE) {
                p = lbl_801FFAC8;
                if (M2C_FIELD(p, u32 *, 0x20) != M2C_FIELD(p, u32 *, 0x14)) {
                    fn_80106A18(p);
                    return;
                }
                lbl_801FFAC8 = buf + 0x80;
                M2C_FIELD(p, s32 *, 0xC) = 0;
                if (M2C_FIELD(p, void (**)(u32), 0x28) != NULL) {
                    M2C_FIELD(p, void (**)(u32), 0x28)(M2C_FIELD(p, u32 *, 0x20));
                }
                fn_801067D0();
                return;
            }
            if (lbl_801FFAE4 == 9 || lbl_801FFAE4 == 0xA || lbl_801FFAE4 == 0xB || lbl_801FFAE4 == 0xC) {
                u32 v;
                if (lbl_801FFAE4 == 0xB || lbl_801FFAE4 == 0xA) {
                    v = __DIRegs[8] << 2;
                } else {
                    v = __DIRegs[8];
                }
                p = lbl_801FFAC8;
                lbl_801FFAC8 = buf + 0x80;
                M2C_FIELD(p, s32 *, 0xC) = 0;
                if (M2C_FIELD(p, void (**)(u32), 0x28) != NULL) {
                    M2C_FIELD(p, void (**)(u32), 0x28)(v);
                }
                fn_801067D0();
                return;
            }
            if (lbl_801FFAE4 == 6) {
                p = lbl_801FFAC8;
                if (M2C_FIELD(p, u32 *, 0x1C) == 0U) {
                    if (__DIRegs[8] & 1) {
                        lbl_801FFAC8 = buf + 0x80;
                        M2C_FIELD(p, s32 *, 0xC) = 9;
                        if (M2C_FIELD(p, void (**)(s32), 0x28) != NULL) {
                            M2C_FIELD(p, void (**)(s32), 0x28)(-2);
                        }
                        fn_801067D0();
                        return;
                    }
                    lbl_801FFADC = 0;
                    M2C_FIELD(p, u32 *, 0x1C) = 1;
                    fn_80104868(0, M2C_FIELD(lbl_801FFAC8, s32 *, 0x14), M2C_FIELD(lbl_801FFAC8, s32 *, 0x10), (s32)fn_80106CD8);
                    return;
                }
                lbl_801FFAC8 = buf + 0x80;
                M2C_FIELD(p, s32 *, 0xC) = 0;
                if (M2C_FIELD(p, void (**)(s32), 0x28) != NULL) {
                    M2C_FIELD(p, void (**)(s32), 0x28)(0);
                }
                fn_801067D0();
                return;
            }
            p = lbl_801FFAC8;
            lbl_801FFAC8 = buf + 0x80;
            M2C_FIELD(p, s32 *, 0xC) = 0;
            if (M2C_FIELD(p, void (**)(s32), 0x28) != NULL) {
                M2C_FIELD(p, void (**)(s32), 0x28)(0);
            }
            fn_801067D0();
        }
        return;
    }
    if (lbl_801FFAE4 == 0xE) {
        M2C_FIELD(lbl_801FFAC8, s32 *, 0xC) = -1;
        fn_80108288(0x01234567);
        fn_801046B4(fn_801059DC);
        return;
    }
    if (lbl_801FFAE4 == 1 || lbl_801FFAE4 == 4 || lbl_801FFAE4 == 5 || lbl_801FFAE4 == 0xE) {
        temp_r30 = lbl_801FFAC8;
        if (M2C_FIELD(temp_r30, u32 *, 0x20) == M2C_FIELD(temp_r30, u32 *, 0x14)) {
            if (lbl_801FFAE8 != 0U) {
                lbl_801FFAF0 = 0;
                lbl_801FFAE8 = 0U;
                lbl_801FFAC8 = buf + 0x80;
                M2C_FIELD(temp_r30, s32 *, 0xC) = 0xA;
                if (M2C_FIELD(temp_r30, void (**)(s32, void *), 0x28) != NULL) {
                    M2C_FIELD(temp_r30, void (**)(s32, void *), 0x28)(-3, temp_r30);
                }
                if (lbl_801FFAEC != NULL) {
                    lbl_801FFAEC(0, temp_r30);
                }
                fn_801067D0();
                var_r0 = 1;
            } else {
                var_r0 = 0;
            }
            if (var_r0 == 0) {
                p = lbl_801FFAC8;
                lbl_801FFAC8 = buf + 0x80;
                M2C_FIELD(p, s32 *, 0xC) = 0;
                if (M2C_FIELD(p, void (**)(u32), 0x28) != NULL) {
                    M2C_FIELD(p, void (**)(u32), 0x28)(M2C_FIELD(p, u32 *, 0x20));
                }
                fn_801067D0();
            }
            return;
        }
    }
    fn_80104740(&fn_80105BFC);
}
#pragma scheduling reset
s32 fn_801072AC(void *p, s32 arg1, s32 arg2, s32 arg3, void *arg4, s32 arg5) {
    extern void DCInvalidateRange(void *, u32);
    extern s32 fn_80107FAC(s32, QNode *);
    extern s32 lbl_801FEF60;
    extern void *lbl_801FFAC8;
    extern s32 lbl_801FFAD4;
    Req72AC *a = (Req72AC *)p;
    s32 pad[2];
    s32 r;
    s32 en;
    a->state = 1;
    a->f18 = arg1;
    a->f14 = arg2;
    a->f10 = arg3;
    a->f20 = 0;
    a->f28 = arg4;
    if (lbl_801FEF60 != 0 && (a->state == 1 || (a->state - 4) <= 1 || a->state == 0xE)) {
        DCInvalidateRange((void *)a->f18, a->f14);
    }
    en = OSDisableInterrupts();
    a->status = 2;
    r = fn_80107FAC(arg5, (QNode *)a);
    if (lbl_801FFAC8 == 0 && lbl_801FFAD4 == 0) {
        fn_801067D0();
    }
    OSRestoreInterrupts(en);
    return r;
}
#pragma peephole reset
s32 fn_80107388(s32 a0, void *arg1, s32 arg2, s32 arg3, void *arg4) {
    extern void DCInvalidateRange(void *, s32);
    extern void OSRestoreInterrupts(s32);
    extern s32 fn_80107FAC(s32, void *);
    extern void fn_801067D0(void);
    extern s32 lbl_801FEF60;
    extern void *lbl_801FFAC8;
    extern s32 lbl_801FFAD4;
    u32 *arg0 = (u32 *)a0;
    s32 pad[2];
    s32 r;
    s32 ints;
    arg0[2] = 4;
    arg0[6] = (u32)arg1;
    arg0[5] = arg2;
    arg0[4] = arg3;
    arg0[8] = 0;
    arg0[10] = (u32)arg4;
    if (lbl_801FEF60 != 0 && (arg0[2] == 1 || (arg0[2] - 4) <= 1 || arg0[2] == 0xE)) {
        DCInvalidateRange((void *)arg0[6], arg0[5]);
    }
    ints = OSDisableInterrupts();
    arg0[3] = 2;
    r = fn_80107FAC(2, arg0);
    if (lbl_801FFAC8 == 0 && lbl_801FFAD4 == 0) {
        fn_801067D0();
    }
    OSRestoreInterrupts(ints);
    return r;
}

#pragma peephole off
#pragma scheduling on
s32 fn_80107458(s32 a0, s32 arg1, void *arg2) {
    extern void DCInvalidateRange(void *, s32);
    extern void OSRestoreInterrupts(s32);
    extern s32 fn_80107FAC(s32, void *);
    extern void fn_801067D0(void);
    extern s32 lbl_801FEF60;
    extern void *lbl_801FFAC8;
    extern s32 lbl_801FFAD4;
    u32 *arg0 = (u32 *)a0;
    s32 r;
    s32 ints;
    u32 tmp[2];
    arg0[2] = 5;
    arg0[6] = arg1;
    arg0[5] = 0x20;
    arg0[4] = 0;
    arg0[8] = 0;
    arg0[10] = (u32)arg2;
    if (lbl_801FEF60 != 0 && (arg0[2] == 1 || (arg0[2] - 4) <= 1 || arg0[2] == 0xE)) {
        DCInvalidateRange((void *)arg0[6], arg0[5]);
    }
    ints = OSDisableInterrupts();
    arg0[3] = 2;
    r = fn_80107FAC(2, arg0);
    if (lbl_801FFAC8 == 0 && lbl_801FFAD4 == 0) {
        fn_801067D0();
    }
    OSRestoreInterrupts(ints);
    return r;
}
#pragma scheduling reset
#pragma peephole reset
s32 fn_8010752C(u32 *arg0, s32 arg1, s32 arg2, s32 arg3) {
    extern void DCInvalidateRange(void *, u32);
    extern s32 fn_80107FAC(s32, QNode *);
    extern s32 lbl_801FEF60;
    extern u32 lbl_801FFAC8;
    extern s32 lbl_801FFAD4;
    s32 pad[2];
    s32 r;
    s32 en;
    arg0[2] = 6;
    arg0[5] = arg1;
    arg0[4] = arg2;
    arg0[10] = arg3;
    if (lbl_801FEF60 != 0 && (arg0[2] == 1 || (arg0[2] - 4) <= 1 || arg0[2] == 0xE)) {
        DCInvalidateRange((void *)arg0[6], arg0[5]);
    }
    en = OSDisableInterrupts();
    arg0[3] = 2;
    r = fn_80107FAC(1, (QNode *)arg0);
    if (lbl_801FFAC8 == 0 && lbl_801FFAD4 == 0) {
        fn_801067D0();
    }
    OSRestoreInterrupts(en);
    return r;
}
#pragma scheduling reset
s32 fn_801075F0(u32 *arg0, s32 arg1) {
    extern void DCInvalidateRange(void *, u32);
    extern s32 fn_80107FAC(s32, QNode *);
    extern s32 lbl_801FEF60;
    extern void *lbl_801FFAC8;
    extern s32 lbl_801FFAD4;
    s32 pad[2];
    s32 r;
    s32 en;
    arg0[2] = 7;
    arg0[10] = arg1;
    if (lbl_801FEF60 != 0 && (arg0[2] == 1 || (arg0[2] - 4) <= 1 || arg0[2] == 0xE)) {
        DCInvalidateRange((void *)arg0[6], arg0[5]);
    }
    en = OSDisableInterrupts();
    arg0[3] = 2;
    r = fn_80107FAC(1, (QNode *)arg0);
    if (lbl_801FFAC8 == 0 && lbl_801FFAD4 == 0) {
        fn_801067D0();
    }
    OSRestoreInterrupts(en);
    return r;
}
#pragma scheduling reset
s32 fn_801076AC(u32 *arg0, s32 arg1) {
    extern void DCInvalidateRange(void *, u32);
    extern s32 fn_80107FAC(s32, QNode *);
    extern s32 lbl_801FEF60;
    extern void *lbl_801FFAC8;
    extern s32 lbl_801FFAD4;
    s32 pad[2];
    s32 r;
    s32 en;
    arg0[2] = 8;
    arg0[10] = arg1;
    if (lbl_801FEF60 != 0 && (arg0[2] == 1 || (arg0[2] - 4) <= 1 || arg0[2] == 0xE)) {
        DCInvalidateRange((void *)arg0[6], arg0[5]);
    }
    en = OSDisableInterrupts();
    arg0[3] = 2;
    r = fn_80107FAC(1, (QNode *)arg0);
    if (lbl_801FFAC8 == 0 && lbl_801FFAD4 == 0) {
        fn_801067D0();
    }
    OSRestoreInterrupts(en);
    return r;
}
#pragma scheduling reset
s32 fn_80107768(u32 *arg0, s32 arg1) {
    extern void DCInvalidateRange(void *, u32);
    extern s32 fn_80107FAC(s32, QNode *);
    extern s32 lbl_801FEF60;
    extern void *lbl_801FFAC8;
    extern s32 lbl_801FFAD4;
    s32 pad[2];
    s32 r;
    s32 en;
    arg0[2] = 9;
    arg0[10] = arg1;
    if (lbl_801FEF60 != 0 && (arg0[2] == 1 || (arg0[2] - 4) <= 1 || arg0[2] == 0xE)) {
        DCInvalidateRange((void *)arg0[6], arg0[5]);
    }
    en = OSDisableInterrupts();
    arg0[3] = 2;
    r = fn_80107FAC(1, (QNode *)arg0);
    if (lbl_801FFAC8 == 0 && lbl_801FFAD4 == 0) {
        fn_801067D0();
    }
    OSRestoreInterrupts(en);
    return r;
}
#pragma scheduling reset
s32 fn_80107824(u32 *arg0, s32 arg1) {
    extern void DCInvalidateRange(void *, u32);
    extern s32 fn_80107FAC(s32, QNode *);
    extern s32 lbl_801FEF60;
    extern void *lbl_801FFAC8;
    extern s32 lbl_801FFAD4;
    s32 pad[2];
    s32 r;
    s32 en;
    arg0[2] = 0xA;
    arg0[10] = arg1;
    if (lbl_801FEF60 != 0 && (arg0[2] == 1 || (arg0[2] - 4) <= 1 || arg0[2] == 0xE)) {
        DCInvalidateRange((void *)arg0[6], arg0[5]);
    }
    en = OSDisableInterrupts();
    arg0[3] = 2;
    r = fn_80107FAC(1, (QNode *)arg0);
    if (lbl_801FFAC8 == 0 && lbl_801FFAD4 == 0) {
        fn_801067D0();
    }
    OSRestoreInterrupts(en);
    return r;
}

void fn_801078E0(void) {
    extern s32 lbl_801FFAF0;
    extern s32 lbl_801FFB00;
    volatile u32 *di;
    fn_80104A28();
    __HWRegs[0x6000 / 4] = 0x2A;
    di = __DIRegs;
    di[1] = __HWRegs[0x6004 / 4];
    lbl_801FFB00 = 0;
    lbl_801FFAF0 = 0;
}

#pragma scheduling off
s32 fn_80107924(void *arg0) {
    M2C_UNK OSDisableInterrupts();
    M2C_UNK OSRestoreInterrupts();
    s32 temp_r0;
    s32 var_r31;

    OSDisableInterrupts();
    temp_r0 = M2C_FIELD(arg0, s32 *, 0xC);
    if (temp_r0 == 3) {
        var_r31 = 1;
    } else {
        var_r31 = temp_r0;
    }
    OSRestoreInterrupts();
    return var_r31;
}
#pragma scheduling off
s32 fn_80107970(void) {
    extern char lbl_801D0DA0[];
    extern u32 lbl_801FFAC8;
    extern s32 lbl_801FFAD8;
    extern s32 lbl_801FFAE0;
    s32 pad[2];
    u32 ret;
    s32 en;
    s32 en2;
    en = OSDisableInterrupts();
    if (lbl_801FFAE0 != 0) {
        ret = -1;
    } else if (lbl_801FFAD8 != 0) {
        ret = 8;
    } else {
        ret = lbl_801FFAC8;
        if (ret == 0) {
            ret = 0;
        } else if (ret == (u32)lbl_801D0DA0) {
            ret = 0;
        } else {
            en2 = OSDisableInterrupts();
            ret = *(s32 *)(ret + 0xC);
            if ((s32)ret == 3) {
                ret = 1;
            }
            OSRestoreInterrupts(en2);
        }
    }
    OSRestoreInterrupts(en);
    return ret;
}
#pragma scheduling reset
s32 fn_80107A1C(s32 arg0) {
    extern s32 lbl_801FEF60;
    s32 temp_r0;

    temp_r0 = lbl_801FEF60;
    lbl_801FEF60 = arg0;
    return temp_r0;
}

#pragma scheduling on
s32 fn_80107A2C(u32 *arg0, void (*cb)(s32, u32 *)) {
    extern u32 lbl_801FFAE8;
    extern void (*lbl_801FFAEC)(s32, u32 *);
    extern s32 lbl_801FFAF0;
    extern void fn_801066EC(void);
    extern s32 fn_8010810C(void *);
    s32 en;

    en = OSDisableInterrupts();
    switch ((s32)arg0[3]) {
    case -1:
    case 0:
    case 10:
        if (cb != NULL) {
            cb(0, arg0);
        }
        break;
    case 1:
        if (lbl_801FFAE8 != 0U) {
            OSRestoreInterrupts(en);
            return 0;
        }
        lbl_801FFAE8 = 1;
        lbl_801FFAEC = cb;
        if (arg0[2] == 4) {
            goto waiting;
        }
        if (arg0[2] == 1) {
            fn_80104AE4();
        }
        break;
    case 2:
    waiting:
        fn_8010810C(arg0);
        arg0[3] = 10;
        if (arg0[10] != 0) {
            ((void (*)(s32, u32 *))arg0[10])(-3, arg0);
        }
        if (cb != NULL) {
            cb(0, arg0);
        }
        break;
    case 3:
        switch ((s32)arg0[2]) {
        case 4:
        case 5:
        case 13:
        case 15:
            if (cb != NULL) {
                cb(0, arg0);
            }
            break;
        default:
            if (lbl_801FFAE8 != 0U) {
                OSRestoreInterrupts(en);
                return 0;
            }
            lbl_801FFAE8 = 1;
            lbl_801FFAEC = cb;
            break;
        }
        break;
    case 4:
    case 5:
    case 6:
    case 7:
    case 11:
        if ((void (*)(void))fn_80104AF8() != fn_801066EC) {
            OSRestoreInterrupts(en);
            return 0;
        }
        if ((s32)arg0[3] == 4) {
            lbl_801FFAF0 = 3;
        }
        if ((s32)arg0[3] == 5) {
            lbl_801FFAF0 = 4;
        }
        if ((s32)arg0[3] == 6) {
            lbl_801FFAF0 = 1;
        }
        if ((s32)arg0[3] == 11) {
            lbl_801FFAF0 = 2;
        }
        if ((s32)arg0[3] == 7) {
            lbl_801FFAF0 = 7;
        }
        arg0[3] = 10;
        if (arg0[10] != 0) {
            ((void (*)(s32, u32 *))arg0[10])(-3, arg0);
        }
        if (cb != NULL) {
            cb(0, arg0);
        }
        fn_801067D0();
        break;
    }
    OSRestoreInterrupts(en);
    return 1;
}
#pragma scheduling reset
s32 fn_80107C9C(u32 *arg0) {
    extern s32 fn_80107A2C(void *, void *);
    extern void fn_80107D48(void);
    extern char lbl_801FFAC0;
    s32 en;
    s32 st;
    u32 k;

    if (fn_80107A2C(arg0, fn_80107D48) == 0) {
        return -1;
    }
    en = OSDisableInterrupts();
    while (1) {
        st = arg0[3];
        if ((u32)(st + 1) <= 1U || st == 0xA) break;
        if (st == 3) {
            k = arg0[2];
            if ((u32)(k - 4) <= 1U || k == 0xDU || k == 0xFU) break;
        }
        fn_800FD2CC(&lbl_801FFAC0);
    }
    OSRestoreInterrupts(en);
    return 0;
}
#pragma scheduling reset
void fn_80107D48(void) {
    M2C_UNK fn_800FD3B8(M2C_UNK *);
    extern M2C_UNK lbl_801FFAC0;
    fn_800FD3B8(&lbl_801FFAC0);
}

s32 fn_80107D6C(void) {
    return 0x80000000;
}

#pragma scheduling off
s32 fn_80107D74(void) {
    extern s32 lbl_801FFAE0;
    extern s32 lbl_801FFAD8;
    extern s32 *lbl_801FFAC8;
    extern char lbl_801D0DA0[];
    s32 en;
    s32 res;
    s32 state;
    s32 *cur;
    u32 reg;

    en = OSDisableInterrupts();
    if (lbl_801FFAE0 != 0) {
        state = -1;
    } else if (lbl_801FFAD8 != 0) {
        state = 8;
    } else {
        cur = lbl_801FFAC8;
        if (cur == NULL) {
            state = 0;
        } else if ((char *)cur == lbl_801D0DA0) {
            state = 0;
        } else {
            state = cur[3];
        }
    }
    switch (state) {
    case 1:
    case 2:
    case 9:
    case 10:
        res = 1;
        break;
    case -1:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 11:
        res = 0;
        break;
    case 0:
    case 8:
        reg = __DIRegs[1];
        if (((reg >> 2) & 1) || (reg & 1)) {
            res = 0;
        } else {
            res = 1;
        }
        break;
    }
    OSRestoreInterrupts(en);
    return res;
}
#pragma scheduling reset
void fn_80107E58(void (*arg0)(s32, s32)) {
    extern s32 OSDisableInterrupts(void);
    extern void OSRestoreInterrupts(s32);
    extern void fn_80107F74(void);
    extern void fn_801067D0(void);
    extern s32 fn_80107A2C(void *, void *);
    extern void *fn_80108014(void);
    extern void *lbl_801FFAC8;
    extern s32 lbl_801FFAD4;
    extern s32 lbl_801FFAD8;
    extern u32 lbl_801FFAE8;
    extern void (*lbl_801FFAEC)(s32, s32);
    s32 b;
    s32 a;
    s32 c;
    void *n;
    a = OSDisableInterrupts();
    fn_80107F74();
    if (lbl_801FFAE8 != 0) {
        lbl_801FFAEC = arg0;
    } else {
        if (lbl_801FFAC8 != NULL) {
            M2C_FIELD(lbl_801FFAC8, s32 *, 0x28) = 0;
        }
        b = OSDisableInterrupts();
        c = OSDisableInterrupts();
        lbl_801FFAD4 = 1;
        if (lbl_801FFAC8 == NULL) {
            lbl_801FFAD8 = 1;
        }
        OSRestoreInterrupts(c);
        while ((n = fn_80108014()) != NULL) {
            fn_80107A2C(n, NULL);
        }
        if (lbl_801FFAC8 != NULL) {
            fn_80107A2C(lbl_801FFAC8, arg0);
        } else if (arg0 != NULL) {
            arg0(0, 0);
        }
        c = OSDisableInterrupts();
        lbl_801FFAD4 = 0;
        if (lbl_801FFAD8 != 0) {
            lbl_801FFAD8 = 0;
            fn_801067D0();
        }
        OSRestoreInterrupts(c);
        OSRestoreInterrupts(b);
    }
    OSRestoreInterrupts(a);
}

void fn_80107F74(void) {
    QNode *a = &lbl_801D0DF8[0];
    QNode *c = &lbl_801D0DF8[2];
    QNode *b = &lbl_801D0DF8[1];
    QNode *d = &lbl_801D0DF8[3];
    a->next = a;
    a->prev = a;
    b->next = b;
    b->prev = b;
    c->next = c;
    c->prev = c;
    d->next = d;
    d->prev = d;
}

#pragma scheduling off
s32 fn_80107FAC(s32 idx, QNode *node) {
    s32 en = OSDisableInterrupts();
    QNode *q = &lbl_801D0DF8[idx];
    q->prev->next = node;
    node->prev = q->prev;
    node->next = q;
    q->prev = node;
    OSRestoreInterrupts(en);
    return 1;
}
#pragma scheduling reset
QNode *fn_80108014(void) {
    s32 en = OSDisableInterrupts();
    s32 i;
    for (i = 0; i < 4; i++) {
        QNode *q = &lbl_801D0DF8[i];
        if (q->next != q) {
            QNode *n;
            OSRestoreInterrupts(en);
            en = OSDisableInterrupts();
            q = &lbl_801D0DF8[i];
            n = q->next;
            q->next = n->next;
            n->next->prev = q;
            OSRestoreInterrupts(en);
            n->next = 0;
            n->prev = 0;
            return n;
        }
    }
    OSRestoreInterrupts(en);
    return 0;
}

s32 fn_801080B4(void) {
    s32 en = OSDisableInterrupts();
    s32 i;
    for (i = 0; i < 4; i++) {
        QNode *q = &lbl_801D0DF8[i];
        if (q->next != q) {
            OSRestoreInterrupts(en);
            return 1;
        }
    }
    OSRestoreInterrupts(en);
    return 0;
}

s32 fn_8010810C(void *arg0) {
    s32 en;
    void **prev;
    void **next;

    en = OSDisableInterrupts();
    prev = ((void ***)arg0)[1];
    next = ((void **)arg0)[0];
    if (prev == NULL || next == NULL) {
        OSRestoreInterrupts(en);
        return 0;
    }
    *prev = next;
    next[1] = prev;
    OSRestoreInterrupts(en);
    return 1;
}

extern u32 lbl_801A1130[18];
u8 fn_8010816C(u32 arg0) {
    int i;
    for (i = 0; i < 18; i++) {
        if (arg0 == lbl_801A1130[i]) {
            return i;
        }
    }
    if (arg0 >= 0x100000 && arg0 <= 0x100008) {
        return 0x11;
    }
    return 0x1D;
}

void fn_80108288(u32 arg0) {
    extern u8 fn_8010816C(s32);
    u8 var_r31;
    u32 temp_r0;
    u32 var_r31_2;
    u8 temp_r3;

    temp_r0 = arg0 + 0xFEDD0000;
    if (temp_r0 == 0x4567U) {
        var_r31 = 0xFF;
    } else if (temp_r0 == 0x4568U) {
        var_r31 = 0xFE;
    } else {
        var_r31_2 = arg0 >> 0x18U;
        temp_r3 = fn_8010816C(arg0 & 0xFFFFFF);
        if (var_r31_2 >= 6U) {
            var_r31_2 = 6;
        }
        var_r31 = temp_r3 + (var_r31_2 * 0x1E);
    }
    *(u8 *)((char *)fn_800FBCB4() + 0x24) = var_r31;
    fn_800FC03C(1);
}

extern s32 lbl_801FFB10;
extern char *lbl_801FFB14;
extern s32 lbl_801FFB18;
void fn_80108304(s32 arg0, s32 arg1) {
    if (arg0 > 0) {
        switch (lbl_801FFB10) {
        case 0:
            lbl_801FFB10 = 1;
            fn_80107388(arg1, (void *)lbl_801FFB14, 0x20, 0x420, fn_80108304);
            break;
        case 1:
            lbl_801FFB10 = 2;
            fn_80107388(arg1, *(void **)(lbl_801FFB14 + 0x10), (*(s32 *)(lbl_801FFB14 + 8) + 0x1F) & ~0x1F, *(s32 *)(lbl_801FFB14 + 4), fn_80108304);
            break;
        }
    } else if (arg0 == -1) {
    } else if (arg0 == -4) {
        lbl_801FFB10 = 0;
        fn_801078E0();
        fn_80107458(arg1, lbl_801FFB18, fn_80108304);
    }
}

extern char lbl_801A1178[];
extern char lbl_801D0E18[];
extern char lbl_801D0E58[];
extern char lbl_801FEF68[];
extern char lbl_801FEF6C[];
extern char lbl_801FEF70[];
extern s32 OSGetArenaHi(void);
extern void fn_80108304(s32, s32);
extern char lbl_801FEF68[4];
extern char lbl_801FEF6C[4];
extern char lbl_801FEF70[4];
#pragma peephole on
void fn_801083DC(void) {
    u8 buf[0x40];
    u32 pad[1];
    u8 *bi;
    char *s = lbl_801A1178;
    OSGetArenaHi();
    lbl_801FFB18 = (s32)(buf + 0x1F) & ~0x1F;
    lbl_801FFB14 = (char *)(((s32)lbl_801D0E18 + 0x1F) & ~0x1F);
    fn_801078E0();
    fn_80107458((s32)lbl_801D0E58, lbl_801FFB18, fn_80108304);
    while (fn_80107970() != 0) {
    }
    *(s32 *)0x80000038 = *(s32 *)(lbl_801FFB14 + 0x10);
    *(s32 *)0x8000003C = *(s32 *)(lbl_801FFB14 + 0xC);
    bi = (u8 *)0x80000000;
    memcpy(bi, (void *)lbl_801FFB18, 0x20);
    OSReport("\n");
    OSReport(s, (s8)bi[0], (s8)bi[1], (s8)bi[2], (s8)bi[3]);
    OSReport(s + 0x1C, (s8)bi[4], (s8)bi[5]);
    OSReport(s + 0x34, bi[6]);
    OSReport(s + 0x48, bi[7]);
    OSReport(s + 0x5C, *(u8 *)0x80000008 == 0 ? "OFF" : "ON");
    OSReport("\n");
    OSSetArenaHi(*(s32 *)(lbl_801FFB14 + 0x10));
}
void fn_80108544(s32 arg0) {
    extern u8 lbl_801D0E98[];
    extern u32 lbl_801FEF7C;
    extern u32 lbl_801FEF80;
    u32 bit = 0x80000000U >> arg0;
    u8 *p = lbl_801D0E98 + arg0 * 0xC;
    u32 mode = lbl_801FEF80 & 0x700;
    switch (mode) {
    case 0x600:
    case 0x700:
    case 0x500:
    case 0x0:
        p[6] &= ~0xF;
        p[7] &= ~0xF;
        p[8] &= ~0xF;
        p[9] &= ~0xF;
        break;
    case 0x100:
        p[4] &= ~0xF;
        p[5] &= ~0xF;
        p[8] &= ~0xF;
        p[9] &= ~0xF;
        break;
    case 0x200:
        p[4] &= ~0xF;
        p[5] &= ~0xF;
        p[6] &= ~0xF;
        p[7] &= ~0xF;
        break;
    case 0x300:
    case 0x400:
        break;
    }
    p[2] -= 0x80;
    p[3] -= 0x80;
    p[4] -= 0x80;
    p[5] -= 0x80;
    if ((lbl_801FEF7C & bit) && ((s8)p[2] > 0x40) && ((SIGetType(arg0) & 0xFFFF0000) == 0x09000000)) {
        p[2] = 0;
    }
}

void fn_801086E8(s32 arg0, u32 arg1) {
    extern s32 fn_80108544(s32);
    extern s32 fn_80101218(s32, void *);
    extern void *memset(void *, s32, u32);
    extern void fn_80108944(void);
    extern s32 lbl_801FEF78;
    extern u8 lbl_801D0E98[];
    extern u32 lbl_801FEF80;
    extern u32 lbl_801FFB24;
    extern u32 lbl_801FFB28;
    u32 sp[3];
    u32 pad[3];
    u32 c;
    if ((arg1 & 0xF) == 0) {
        fn_80108544(lbl_801FEF78);
        c = lbl_801FEF78;
        lbl_801FFB24 |= 0x80000000U >> c;
        fn_80100B00(c, sp);
        fn_80100894(c, lbl_801FEF80 | 0x400000);
        fn_80100924(lbl_801FFB24);
    }
    lbl_801FEF78 = __cntlzw(lbl_801FFB28);
    if (lbl_801FEF78 != 0x20) {
        lbl_801FFB28 &= ~(0x80000000U >> lbl_801FEF78);
        memset(lbl_801D0E98 + lbl_801FEF78 * 0xC, 0, 0xC);
        fn_80101218(lbl_801FEF78, fn_80108944);
    }
}

#pragma scheduling off
void fn_801087AC(s32 arg0, s32 arg1) {
    extern s32 OSDisableInterrupts();
    extern void OSRestoreInterrupts(s32);
    extern u32 lbl_801FFB24;
    extern u32 lbl_801FFB30;
    extern u32 lbl_801FFB34;
    extern u32 lbl_801FFB38;
    s32 ints;
    u32 mask = 0x80000000U >> arg0;
    u32 pad;
    pad = 0;
    if (lbl_801FFB24 & mask) {
        if (!(arg1 & 0xF)) {
            fn_80108544(arg0);
        }
        if (arg1 & 8) {
            ints = OSDisableInterrupts();
            fn_801009C0(mask);
            lbl_801FFB24 &= ~mask;
            lbl_801FFB30 &= ~mask;
            lbl_801FFB34 &= ~mask;
            lbl_801FFB38 &= ~mask;
            fn_800FC33C(arg0, 0);
            OSRestoreInterrupts(ints);
        }
    }
}
#pragma scheduling reset
void fn_8010886C(s32 arg0, u32 arg1) {
    extern s32 fn_80101218(s32, void *);
    extern void *memset(void *, s32, u32);
    extern void fn_80108944(void);
    extern u8 lbl_801D0E98[];
    extern s32 lbl_801FEF78;
    extern u32 lbl_801FEF80;
    extern u32 lbl_801FFB24;
    extern u32 lbl_801FFB28;
    extern u32 lbl_801FFB30;
    u32 sp[4];
    u32 pad[1];
    s32 c;
    if ((arg1 & 0xF) == 0) {
        c = lbl_801FEF78;
        lbl_801FFB24 |= 0x80000000U >> c;
        fn_80100B00(c, sp);
        fn_80100894(c, lbl_801FEF80 | 0x400000);
        fn_80100924(lbl_801FFB24);
        lbl_801FFB30 |= 0x80000000U >> lbl_801FEF78;
    }
    lbl_801FEF78 = __cntlzw(lbl_801FFB28);
    if (lbl_801FEF78 != 0x20) {
        lbl_801FFB28 &= ~(0x80000000U >> lbl_801FEF78);
        memset(lbl_801D0E98 + lbl_801FEF78 * 0xC, 0, 0xC);
        fn_80101218(lbl_801FEF78, fn_80108944);
    }
}

extern u32 lbl_801FFB28;
#define fn_80108944_tail(b) do { \
    extern void *memset(void *, s32, u32); \
    extern void fn_80108944(); \
    extern s32 lbl_801FEF78; \
    lbl_801FEF78 = __cntlzw(lbl_801FFB28); \
    if (lbl_801FEF78 != 0x20) { \
        lbl_801FFB28 &= ~(0x80000000U >> lbl_801FEF78); \
        memset((b) + lbl_801FEF78 * 0xC + 0x10, 0, 0xC); \
        fn_80101218(lbl_801FEF78, fn_80108944); \
    } \
} while (0)
#define fn_80108944_next() do { \
    extern void *memset(void *, s32, u32); \
    extern void fn_80108944(); \
    extern u8 lbl_801D0E88[]; \
    extern s32 lbl_801FEF78; \
    lbl_801FEF78 = __cntlzw(lbl_801FFB28); \
    if (lbl_801FEF78 != 0x20) { \
        lbl_801FFB28 &= ~(0x80000000U >> lbl_801FEF78); \
        memset(lbl_801D0E88 + lbl_801FEF78 * 0xC + 0x10, 0, 0xC); \
        fn_80101218(lbl_801FEF78, fn_80108944); \
    } \
} while (0)

void fn_80108944(s32 arg0, u32 arg1) {
    extern s32 SITransfer(s32, void *, u32, void *, u32, void *, s64);
    extern void fn_801086E8();
    extern void fn_8010886C();
    extern u8 lbl_801D0E88[];
    extern s32 lbl_801FEF78;
    extern u32 lbl_801FEF80;
    extern u32 lbl_801FEF84;
    extern u8 lbl_801FEF8C;
    extern u8 lbl_801FEF90;
    extern u32 lbl_801FFB24;
    extern u32 lbl_801FFB2C;
    extern u32 lbl_801FFB38;
    u32 sp[3];
    u32 pad[5];
    u8 *b = lbl_801D0E88;
    s32 c;
    u32 mask;
    u32 pend;
    u32 type;
    s32 r = 1;
    c = lbl_801FEF78;
    mask = 0x80000000U >> c;
    pend = lbl_801FFB2C;
    lbl_801FFB2C = pend & ~mask;
    pend = pend & mask;
    if ((arg1 & 0xF) != 0) {
        fn_80108944_tail(b);
    } else {
        type = arg1 & 0xFFFFFF00;
        ((u32 *)b)[c] = type;
        if (((arg1 & 0x18000000) != 0x08000000) || !(type & 0x01000000)) {
            fn_80108944_tail(b);
        } else if (lbl_801FEF84 < 2) {
            lbl_801FFB24 |= mask;
            fn_80100B00(c, sp);
            fn_80100894(c, lbl_801FEF80 | 0x400000);
            fn_80100924(lbl_801FFB24);
            fn_80108944_tail(b);
        } else {
            if (!(type & 0x80000000) || (type & 0x04000000)) {
                if (pend != 0) {
                    r = SITransfer(c, &lbl_801FEF90, 3, b + c * 0xC + 0x10, 0xA, fn_801086E8, 0);
                } else {
                    r = SITransfer(c, &lbl_801FEF8C, 1, b + c * 0xC + 0x10, 0xA, fn_801086E8, 0);
                }
            } else if ((type & 0x100000) && !(type & 0x80000) && !(type & 0x40000)) {
                if (type & 0x40000000) {
                    r = SITransfer(c, &lbl_801FEF8C, 1, b + c * 0xC + 0x10, 0xA, fn_801086E8, 0);
                } else {
                    r = SITransfer(c, b + c * 4 + 0x40, 3, b + c * 0xC + 0x10, 8, fn_8010886C, 0);
                }
            }
            if (r == 0) {
                lbl_801FFB38 |= mask;
                fn_80108944_tail(b);
            }
        }
    }
}

#pragma peephole reset
void fn_80108C70(s32 arg0, u32 arg1) {
    extern s32 OSDisableInterrupts();
    extern void OSRestoreInterrupts(s32);
    extern s32 SITransfer(s32, void *, u32, void *, u32, void *, s64);
    extern u8 lbl_801D0E98[];
    extern u8 lbl_801FEF8C;
    extern u32 lbl_801FFB24;
    extern u32 lbl_801FFB30;
    extern u32 lbl_801FFB34;
    extern u32 lbl_801FFB38;
    u32 mask = 0x80000000U >> arg0;
    s32 ints;
    u32 type;
    if (lbl_801FFB24 & mask) {
        lbl_801FFB30 = lbl_801FFB30 & ~mask;
        lbl_801FFB34 = lbl_801FFB34 & ~mask;
        type = arg1 & 0xFFFFFF00;
        if (!(arg1 & 0xF) && (type & 0x80000000) && (type & 0x100000) && (type & 0x40000000) && !(type & 0x04000000) && !(type & 0x80000) && !(type & 0x40000)) {
            SITransfer(arg0, &lbl_801FEF8C, 1, lbl_801D0E98 + arg0 * 0xC, 10, fn_801087AC, 0);
        } else {
            ints = OSDisableInterrupts();
            fn_801009C0(mask);
            lbl_801FFB24 &= ~(0x80000000U >> arg0);
            lbl_801FFB30 &= ~(0x80000000U >> arg0);
            lbl_801FFB34 &= ~(0x80000000U >> arg0);
            lbl_801FFB38 &= ~(0x80000000U >> arg0);
            fn_800FC33C(arg0, 0);
            OSRestoreInterrupts(ints);
        }
    }
}
#pragma peephole off
s32 fn_80108DA4(u32 arg0) {
    extern s32 OSDisableInterrupts();
    extern void OSRestoreInterrupts(s32);
    extern s32 fn_80101218(s32, void *);
    extern void *memset(void *, s32, u32);
    extern void fn_80108944(void);
    extern u8 lbl_801D0E98[];
    extern s32 lbl_801FEF78;
    extern u32 lbl_801FEF84;
    extern u32 lbl_801FFB24;
    extern u32 lbl_801FFB28;
    extern u32 lbl_801FFB2C;
    extern u32 lbl_801FFB30;
    extern u32 lbl_801FFB34;
    extern u32 lbl_801FFB38;
    s32 ints;
    u32 old;
    u32 res;
    ints = OSDisableInterrupts();
    arg0 |= lbl_801FFB38;
    arg0 &= ~(lbl_801FFB30 | lbl_801FFB34);
    old = lbl_801FFB24;
    lbl_801FFB38 = 0;
    lbl_801FFB28 |= arg0;
    lbl_801FFB24 = old & ~arg0;
    res = lbl_801FFB28 & old;
    if (lbl_801FEF84 == 4) {
        lbl_801FFB2C |= arg0;
    }
    fn_801009C0(res);
    if (lbl_801FEF78 == 0x20) {
        lbl_801FEF78 = __cntlzw(lbl_801FFB28);
        if (lbl_801FEF78 != 0x20) {
            lbl_801FFB28 &= ~(0x80000000U >> lbl_801FEF78);
            memset(lbl_801D0E98 + lbl_801FEF78 * 0xC, 0, 0xC);
            fn_80101218(lbl_801FEF78, fn_80108944);
        }
    }
    OSRestoreInterrupts(ints);
    return 1;
}

static inline void pad_enable(u32 arg0) {
    extern s32 OSDisableInterrupts();
    extern void OSRestoreInterrupts(s32);
    extern s32 fn_80101218(s32, void *);
    extern void *memset(void *, s32, u32);
    extern void fn_80108944(void);
    extern u8 lbl_801D0E98[];
    extern s32 lbl_801FEF78;
    extern u32 lbl_801FEF84;
    extern u32 lbl_801FFB24;
    extern u32 lbl_801FFB28;
    extern u32 lbl_801FFB2C;
    extern u32 lbl_801FFB30;
    extern u32 lbl_801FFB34;
    extern u32 lbl_801FFB38;
    s32 ints;
    u32 old;
    u32 res;
    ints = OSDisableInterrupts();
    arg0 |= lbl_801FFB38;
    arg0 &= ~(lbl_801FFB30 | lbl_801FFB34);
    old = lbl_801FFB24;
    lbl_801FFB38 = 0;
    lbl_801FFB28 |= arg0;
    lbl_801FFB24 = old & ~arg0;
    res = lbl_801FFB28 & old;
    if (lbl_801FEF84 == 4) {
        lbl_801FFB2C |= arg0;
    }
    fn_801009C0(res);
    if (lbl_801FEF78 == 0x20) {
        lbl_801FEF78 = __cntlzw(lbl_801FFB28);
        if (lbl_801FEF78 != 0x20) {
            lbl_801FFB28 &= ~(0x80000000U >> lbl_801FEF78);
            memset(lbl_801D0E98 + lbl_801FEF78 * 0xC, 0, 0xC);
            fn_80101218(lbl_801FEF78, fn_80108944);
        }
    }
    OSRestoreInterrupts(ints);
}

s32 fn_80108EA4(void) {
    extern s32 OSDisableInterrupts();
    extern void OSRestoreInterrupts(s32);
    extern u64 OSGetTime();
    extern void OSRegisterResetFunction(void *);
    extern void fn_80109504(u32);
    extern void fn_80101438(u32);
    extern s32 fn_80101218(s32, void *);
    extern void *memset(void *, s32, u32);
    extern void fn_80108944(void);
    extern u32 lbl_801D0E88[];
    extern u8 lbl_801A11E8[];
    extern u32 __PADSpec;
    extern u32 lbl_801FF9F8;
    extern s32 lbl_801FFB20;
    extern s32 lbl_801FEF78;
    extern u32 lbl_801FEF84;
    extern u32 lbl_801FFB24;
    extern u32 lbl_801FFB28;
    extern u32 lbl_801FFB2C;
    extern u32 lbl_801FFB30;
    extern u32 lbl_801FFB34;
    extern u32 lbl_801FFB38;
    s32 ints;
    u32 mask;
    u32 old;
    u64 t;
    s32 pad[2];
    u32 *p = lbl_801D0E88;
    if (lbl_801FFB20) {
        return 1;
    }
    if (__PADSpec) {
        fn_80109504(__PADSpec);
    }
    lbl_801FFB20 = 1;
    if (lbl_801FF9F8) {
        t = OSGetTime();
        lbl_801FFB2C = 0xF0000000;
        *(u16 *)0x800030E0 = ((t & 0xFFFF) + ((t >> 16) & 0xFFFF) + ((t >> 32) & 0xFFFF) + ((t >> 48) & 0xFFFF)) & 0x3FFF;
    }
    p[0x40 / 4] = ((*(u16 *)0x800030E0 << 8) & 0x3FFF00) | 0x4D000000;
    p[0x44 / 4] = ((*(u16 *)0x800030E0 << 8) & 0x3FFF00) | 0x4D400000;
    p[0x48 / 4] = ((*(u16 *)0x800030E0 << 8) & 0x3FFF00) | 0x4D800000;
    p[0x4C / 4] = ((*(u16 *)0x800030E0 << 8) & 0x3FFF00) | 0x4DC00000;
    fn_80101438(0x80000000);
    OSRegisterResetFunction(lbl_801A11E8);
    mask = 0xF0000000;
    ints = OSDisableInterrupts();
    mask |= lbl_801FFB38;
    mask &= ~(lbl_801FFB30 | lbl_801FFB34);
    old = lbl_801FFB24;
    lbl_801FFB38 = 0;
    lbl_801FFB28 |= mask;
    lbl_801FFB24 = old & ~mask;
    if (lbl_801FEF84 == 4) {
        lbl_801FFB2C |= mask;
    }
    fn_801009C0(lbl_801FFB28 & old);
    if (lbl_801FEF78 == 0x20) {
        lbl_801FEF78 = __cntlzw(lbl_801FFB28);
        if (lbl_801FEF78 != 0x20) {
            lbl_801FFB28 &= ~(0x80000000U >> lbl_801FEF78);
            memset((u8 *)p + 0x10 + lbl_801FEF78 * 0xC, 0, 0xC);
            fn_80101218(lbl_801FEF78, fn_80108944);
        }
    }
    OSRestoreInterrupts(ints);
    return 1;
}

static inline void padDoReset801090B4(void) {
    extern s32 fn_80101218(s32, void *);
    extern void *memset(void *, s32, u32);
    extern void fn_80108944(void);
    extern u8 lbl_801D0E98[];
    extern s32 lbl_801FEF78;
    extern u32 lbl_801FFB28;
    u32 chanBit;

    lbl_801FEF78 = __cntlzw(lbl_801FFB28);
    if (lbl_801FEF78 == 0x20) {
        return;
    }
    chanBit = 0x80000000U >> lbl_801FEF78;
    lbl_801FFB28 &= ~chanBit;
    memset(lbl_801D0E98 + lbl_801FEF78 * 0xC, 0, 0xC);
    fn_80101218(lbl_801FEF78, fn_80108944);
}

static inline void padReset801090B4(u32 mask) {
    extern s32 OSDisableInterrupts();
    extern void OSRestoreInterrupts(s32);
    extern s32 lbl_801FEF78;
    extern u32 lbl_801FEF84;
    extern u32 lbl_801FFB24;
    extern u32 lbl_801FFB28;
    extern u32 lbl_801FFB2C;
    extern u32 lbl_801FFB30;
    extern u32 lbl_801FFB34;
    extern u32 lbl_801FFB38;
    s32 enabled;
    u32 disableBits;

    enabled = OSDisableInterrupts();
    mask |= lbl_801FFB38;
    lbl_801FFB38 = 0;
    mask &= ~(lbl_801FFB30 | lbl_801FFB34);
    lbl_801FFB28 |= mask;
    disableBits = lbl_801FFB28 & lbl_801FFB24;
    lbl_801FFB24 &= ~mask;
    if (lbl_801FEF84 == 4) {
        lbl_801FFB2C |= mask;
    }
    fn_801009C0(disableBits);
    if (lbl_801FEF78 == 0x20) {
        padDoReset801090B4();
    }
    OSRestoreInterrupts(enabled);
}

static inline void padDisable801090B4(s32 chan) {
    extern s32 OSDisableInterrupts();
    extern void OSRestoreInterrupts(s32);
    extern void fn_800FC33C(s32, s32);
    extern u32 lbl_801FFB24;
    extern u32 lbl_801FFB30;
    extern u32 lbl_801FFB34;
    extern u32 lbl_801FFB38;
    s32 enabled;
    u32 chanBit;

    enabled = OSDisableInterrupts();
    chanBit = 0x80000000U >> chan;
    fn_801009C0(chanBit);
    lbl_801FFB24 &= ~chanBit;
    lbl_801FFB30 &= ~chanBit;
    lbl_801FFB34 &= ~chanBit;
    lbl_801FFB38 &= ~chanBit;
    fn_800FC33C(chan, 0);
    OSRestoreInterrupts(enabled);
}

s32 fn_801090B4(u8 *status) {
    extern s32 OSDisableInterrupts();
    extern void OSRestoreInterrupts(s32);
    extern u32 SIGetType(s32);
    extern s32 SITransfer(s32, void *, u32, void *, u32, void *, s64);
    extern void fn_800FC33C(s32, s32);
    extern s32 fn_800FFC94(s32);
    extern u32 fn_80100818(s32);
    extern s32 fn_80100B00(s32, u32 *);
    extern s32 fn_80101218(s32, void *);
    extern void *memset(void *, s32, u32);
    extern void fn_80108944(void);
    extern void fn_80108C70(void);
    extern void fn_801087AC(void);
    extern u8 lbl_801D0E98[];
    extern u8 lbl_801FEF8C;
    extern s32 lbl_801FEF78;
    extern u32 lbl_801FEF84;
    extern void (*lbl_801FEF88)(s32, void *, u32 *);
    extern u32 lbl_801FFB24;
    extern u32 lbl_801FFB28;
    extern u32 lbl_801FFB2C;
    extern u32 lbl_801FFB30;
    extern u32 lbl_801FFB34;
    extern u32 lbl_801FFB38;
    u8 *p = status;
    s32 ints2;
    u32 mask;
    s32 ints;
    s32 chan;
    u32 resetting;
    u32 sr;
    u32 pad[2];
    u32 m;
    u32 t;
    u32 type;
    u32 top = 0x80000000U;
    ints = OSDisableInterrupts();
    resetting = 0;
    for (chan = 0; chan < 4; chan++, p += 0xC) {
        mask = top >> chan;
        if (lbl_801FFB38 & mask) {
            ints2 = OSDisableInterrupts();
            m = lbl_801FFB38 & ~(lbl_801FFB30 | lbl_801FFB34);
            lbl_801FFB28 |= m;
            t = lbl_801FFB28 & lbl_801FFB24;
            lbl_801FFB38 = 0;
            lbl_801FFB24 &= ~m;
            if (lbl_801FEF84 == 4) {
                lbl_801FFB2C |= m;
            }
            fn_801009C0(t);
            if (lbl_801FEF78 == 0x20) {
                lbl_801FEF78 = __cntlzw(lbl_801FFB28);
                if (lbl_801FEF78 != 0x20) {
                    lbl_801FFB28 &= ~(top >> lbl_801FEF78);
                    memset(lbl_801D0E98 + lbl_801FEF78 * 0xC, 0, 0xC);
                    fn_80101218(lbl_801FEF78, fn_80108944);
                }
            }
            OSRestoreInterrupts(ints2);
            p[10] = -2;
            memset(p, 0, 10);
        } else if ((lbl_801FFB28 & mask) || lbl_801FEF78 == chan) {
            p[10] = -2;
            memset(p, 0, 10);
        } else if (!(lbl_801FFB24 & mask)) {
            p[10] = -1;
            memset(p, 0, 10);
        } else if (fn_800FFC94(chan)) {
            p[10] = -3;
            memset(p, 0, 10);
        } else if (fn_80100818(chan) & 8) {
            fn_80100B00(chan, &sr);
            if (lbl_801FFB30 & mask) {
                p[10] = 0;
                memset(p, 0, 10);
                if (!(lbl_801FFB34 & mask)) {
                    lbl_801FFB34 |= mask;
                    fn_80101218(chan, fn_80108C70);
                }
            } else {
                ints2 = OSDisableInterrupts();
                fn_801009C0(mask);
                lbl_801FFB24 &= ~mask;
                lbl_801FFB30 &= ~mask;
                lbl_801FFB34 &= ~mask;
                lbl_801FFB38 &= ~mask;
                fn_800FC33C(chan, 0);
                OSRestoreInterrupts(ints2);
                p[10] = -1;
                memset(p, 0, 10);
            }
        } else {
            type = SIGetType(chan);
            if (!(type & 0x20000000)) {
                resetting |= mask;
            }
            if (!fn_80100B00(chan, &sr)) {
                p[10] = -3;
                memset(p, 0, 10);
            } else if (sr & 0x80000000) {
                p[10] = -3;
                memset(p, 0, 10);
            } else {
                lbl_801FEF88(chan, p, &sr);
                if (*(u16 *)p & 0x2000) {
                    p[10] = -3;
                    memset(p, 0, 10);
                    SITransfer(chan, &lbl_801FEF8C, 1, lbl_801D0E98 + chan * 0xC, 10, fn_801087AC, 0);
                } else {
                    p[10] = 0;
                    *(u16 *)p &= ~0x80;
                }
            }
        }
    }
    OSRestoreInterrupts(ints);
    return resetting;
}

#pragma peephole reset
void fn_80109460(s32 arg0, u32 arg1) {
    s32 OSDisableInterrupts();
    void OSRestoreInterrupts(s32);
    s32 SIGetType(s32);
    void fn_80100894(s32, s32);
    void fn_801008A8();
    extern s32 lbl_801FEF80;
    extern u32 lbl_801FEF84;
    extern s32 lbl_801FFB24;
    s32 temp_r31;
    u32 var_r30;
    u32 pad[2];

    var_r30 = arg1;
    temp_r31 = OSDisableInterrupts();
    if ((lbl_801FFB24 & (0x80000000U >> arg0)) && !(SIGetType(arg0) & 0x20000000)) {
        if (((u32) lbl_801FEF84 < 2U) && (var_r30 == 2)) {
            var_r30 = 0;
        }
        fn_80100894(arg0, lbl_801FEF80 | 0x400000 | (var_r30 & 3));
        fn_801008A8();
    }
    OSRestoreInterrupts(temp_r31);
}
void fn_80109504(s32 arg0) {
    extern s32 __PADSpec;
    extern void fn_80109564();
    extern void fn_801096D8();
    extern void fn_8010984C();
    extern s32 lbl_801FEF84;
    extern void (*lbl_801FEF88)();
    __PADSpec = 0;
    switch (arg0) {
    case 0:
        lbl_801FEF88 = fn_80109564;
        break;
    case 1:
        lbl_801FEF88 = fn_801096D8;
        break;
    case 2:
    case 3:
    case 4:
    case 5:
        lbl_801FEF88 = fn_8010984C;
        break;
    }
    lbl_801FEF84 = arg0;
}

void fn_80109564(void *unused, PadStatusX *status, u32 *data) {
    status->button = 0;
    status->button |= ((data[0] >> 16) & 8) ? 0x100 : 0;
    status->button |= ((data[0] >> 16) & 0x20) ? 0x200 : 0;
    status->button |= ((data[0] >> 16) & 0x100) ? 0x400 : 0;
    status->button |= ((data[0] >> 16) & 1) ? 0x800 : 0;
    status->button |= ((data[0] >> 16) & 0x10) ? 0x1000 : 0;
    status->stickX = (s8)(data[1] >> 16);
    status->stickY = (s8)(data[1] >> 24);
    status->substickX = (s8)(data[1]);
    status->substickY = (s8)(data[1] >> 8);
    status->triggerL = (u8)(data[0] >> 8);
    status->triggerR = (u8)(data[0]);
    status->analogA = 0;
    status->analogB = 0;
    if (status->triggerL >= 0xAA) status->button |= 0x40;
    if (status->triggerR >= 0xAA) status->button |= 0x20;
    status->stickX -= 128;
    status->stickY -= 128;
    status->substickX -= 128;
    status->substickY -= 128;
}

void fn_801096D8(void *unused, u8 *out, u32 *in) {
    *(u16 *)out = 0;
    *(u16 *)out |= ((in[0] >> 16) & 0x80) ? 0x100 : 0;
    *(u16 *)out |= ((in[0] >> 16) & 0x100) ? 0x200 : 0;
    *(u16 *)out |= ((in[0] >> 16) & 0x20) ? 0x400 : 0;
    *(u16 *)out |= ((in[0] >> 16) & 0x10) ? 0x800 : 0;
    *(u16 *)out |= ((in[0] >> 16) & 0x200) ? 0x1000 : 0;
    out[2] = (s8)(in[1] >> 16);
    out[3] = (s8)(in[1] >> 24);
    out[4] = (s8)in[1];
    out[5] = (s8)(in[1] >> 8);
    out[6] = (u8)(in[0] >> 8);
    out[7] = (u8)in[0];
    out[8] = 0;
    out[9] = 0;
    if (out[6] >= 0xAA) {
        *(u16 *)out |= 0x40;
    }
    if (out[7] >= 0xAA) {
        *(u16 *)out |= 0x20;
    }
    out[2] = out[2] - 0x80;
    out[3] = out[3] - 0x80;
    out[4] = out[4] - 0x80;
    out[5] = out[5] - 0x80;
}

void fn_8010984C(s32 idx, PadCmdOut *d, u32 *src) {
    extern u8 lbl_801D0E98[];
    extern u32 lbl_801FEF80;
    u8 *tbl;
    s8 t;
    u8 a;
    u8 b;
    u8 uv;
    u8 ut;
    s32 q;
    d->a = (src[0] >> 16) & 0x3FFF;
    d->s2 = src[0] >> 8;
    d->s3 = src[0];
    switch (lbl_801FEF80 & 0x700) {
    case 0x600:
    case 0x700:
    case 0x500:
    case 0x0:
        d->s4 = src[1] >> 24;
        d->s5 = src[1] >> 16;
        d->u6 = (src[1] >> 8) & 0xF0;
        d->u7 = (src[1] >> 4) & 0xF0;
        d->u8_ = src[1] & 0xF0;
        d->u9 = (src[1] << 4) & 0xF0;
        break;
    case 0x100:
        q = (src[1] >> 24) & 0xF0;
        d->s4 = (s8)q;
        q = (src[1] >> 20) & 0xF0;
        d->s5 = (s8)q;
        d->u6 = src[1] >> 16;
        d->u7 = src[1] >> 8;
        d->u8_ = src[1] & 0xF0;
        d->u9 = (src[1] << 4) & 0xF0;
        break;
    case 0x200:
        q = (src[1] >> 24) & 0xF0;
        d->s4 = (s8)q;
        q = (src[1] >> 20) & 0xF0;
        d->s5 = (s8)q;
        d->u6 = (src[1] >> 16) & 0xF0;
        d->u7 = (src[1] >> 12) & 0xF0;
        d->u8_ = src[1] >> 8;
        d->u9 = src[1];
        break;
    case 0x300:
        d->s4 = src[1] >> 24;
        d->s5 = src[1] >> 16;
        d->u6 = src[1] >> 8;
        d->u7 = src[1];
        d->u8_ = 0;
        d->u9 = 0;
        break;
    case 0x400:
        d->s4 = src[1] >> 24;
        d->s5 = src[1] >> 16;
        d->u6 = 0;
        d->u7 = 0;
        d->u8_ = src[1] >> 8;
        d->u9 = src[1];
        break;
    }
    d->s2 -= 0x80;
    tbl = lbl_801D0E98 + idx * 12;
    d->s3 -= 0x80;
    d->s4 -= 0x80;
    d->s5 -= 0x80;
    CLAMP2(s2, 2)
    CLAMP2(s3, 3)
    CLAMP2(s4, 4)
    CLAMP2(s5, 5)
    uv = tbl[6];
    ut = d->u6;
    if (ut < uv) ut = uv;
    d->u6 = ut - uv;
    uv = tbl[7];
    ut = d->u7;
    if (ut < uv) ut = uv;
    d->u7 = ut - uv;
}

#pragma scheduling off
s32 fn_80109C44(s32 arg0) {
    extern s32 OSDisableInterrupts();
    extern void OSRestoreInterrupts(s32);
    extern s32 fn_80101218(s32, void *);
    extern void *memset(void *, s32, u32);
    extern void fn_80108944(void);
    extern void fn_80109E38(s32);
    extern u8 lbl_801D0E98[];
    extern s32 lbl_801FEF78;
    extern u32 lbl_801FFB24;
    extern u32 lbl_801FFB28;
    extern u32 lbl_801FFB2C;
    extern u32 lbl_801FFB30;
    extern u32 lbl_801FFB34;
    extern u32 lbl_801FFB38;
    extern u32 lbl_801FFB3C;
    extern s32 lbl_801FFB40;
    u32 pad[4];
    u32 old;
    s32 ok;
    s32 ints;

    if (lbl_801FFB3C != 0) {
        fn_80109E38(0);
    }
    if (arg0 == 0) {
        arg0 = 0;
        ok = arg0;
        if (lbl_801FFB28 == 0 && lbl_801FEF78 == 0x20) {
            ok = 1;
        }
        if (ok != 0 && fn_800FFC74() == 0) {
            arg0 = 1;
        }
        if (lbl_801FFB40 == 0 && arg0 != 0) {
            arg0 = 0xF0000000;
            ints = OSDisableInterrupts();
            arg0 |= lbl_801FFB38;
            arg0 &= ~(lbl_801FFB30 | lbl_801FFB34);
            lbl_801FFB38 = 0;
            lbl_801FFB28 |= arg0;
            old = lbl_801FFB24;
            if (!(*(u8 *)0x800030E3 & 0x40)) {
                lbl_801FFB2C |= arg0;
            }
            lbl_801FFB24 = old & ~arg0;
            fn_801009C0(lbl_801FFB28 & old);
            if (lbl_801FEF78 == 0x20) {
                lbl_801FEF78 = __cntlzw(lbl_801FFB28);
                if (lbl_801FEF78 != 0x20) {
                    lbl_801FFB28 &= ~(0x80000000U >> lbl_801FEF78);
                    memset(lbl_801D0E98 + lbl_801FEF78 * 0xC, 0, 0xC);
                    fn_80101218(lbl_801FEF78, fn_80108944);
                }
            }
            OSRestoreInterrupts(ints);
            lbl_801FFB40 = 1;
            return 0;
        }
        return arg0;
    }
    lbl_801FFB40 = 0;
    return 1;
}
#pragma scheduling reset
void fn_80109DD8(u32 unused, void *arg1) {
    u8 ctx[0x2C8];
    void OSClearContext(void *);
    void OSSetCurrentContext(void *);
    if (lbl_801FFB3C != 0) {
        OSClearContext(ctx);
        OSSetCurrentContext(ctx);
        ((void (*)(void)) lbl_801FFB3C)();
        OSClearContext(ctx);
        OSSetCurrentContext(arg1);
    }
}

#pragma scheduling off
u32 fn_80109E38(u32 arg0) {
    u32 old = lbl_801FFB3C;
    lbl_801FFB3C = arg0;
    if (arg0 != 0) {
        fn_801003A8(fn_80109DD8);
    } else {
        fn_80100474(fn_80109DD8);
    }
    return old;
}
#pragma scheduling on
s32 __PADDisableRecalibration(s32 arg0) {
    s32 en = OSDisableInterrupts();
    s32 old;
    if (*(volatile u8 *)0x800030E3 & 0x40) {
        old = 1;
    } else {
        old = 0;
    }
    *(volatile u8 *)0x800030E3 = *(volatile u8 *)0x800030E3 & 0xBF;
    if (arg0 != 0) {
        *(volatile u8 *)0x800030E3 = *(volatile u8 *)0x800030E3 | 0x40;
    }
    OSRestoreInterrupts(en);
    return old;
}
#pragma scheduling reset
extern s32 lbl_801FFB4C;
s32 fn_80109F08(s32 arg0) {
    extern s32 lbl_801FFB4C;
    s32 old;
    s32 en;
    old = lbl_801FFB4C;
    en = OSDisableInterrupts();
    lbl_801FFB4C = arg0;
    OSRestoreInterrupts(en);
    return old;
}

#pragma scheduling off
extern volatile u16 __DSPA[] : 0xCC005000;
extern volatile u16 __DSPB[] : 0xCC005000;
extern volatile u16 __DSPC[] : 0xCC005000;
void fn_80109F4C(u32 arg0, u32 arg1) {
    s32 en = OSDisableInterrupts();
    DSPREG(0x30) = (DSPREG(0x30) & 0xFC00) | (arg0 >> 16);
    DSPREG(0x32) = (DSPREG(0x32) & 0xFFE0) | (arg0 & 0xFFFF);
    DSPREG(0x36) = (DSPREG(0x36) & 0x8000) | ((arg1 >> 5) & 0xFFFF);
    OSRestoreInterrupts(en);
}
#pragma scheduling reset
extern volatile u16 __DSPRegs[];
void fn_80109FD4(void) {
    __DSPRegs[0x36 / 2] |= 0x8000;
}
#pragma scheduling reset
s32 fn_80109FEC(void) {
    return (*(u16 *)0xCC00503A << 5) & 0xFFFE0;
}

extern s32 lbl_801FFB48;
extern u32 lbl_801FFB3C;
s32 fn_8010A13C(void);
s32 fn_8010A22C(void);
s32 fn_8010A314(void);
void fn_8010A324(u32);
u32 fn_8010A340(void);
void fn_8010A350(u32);
u32 fn_8010A36C(void);
void fn_8010A644(void);
#pragma scheduling off
s32 fn_80109FFC(s32 arg0) {
    s32 old;
    s32 en;
    old = lbl_801FFB48;
    en = OSDisableInterrupts();
    lbl_801FFB48 = arg0;
    OSRestoreInterrupts(en);
    return old;
}
#pragma scheduling reset
void fn_8010A040(void) {
    *(s32 *)0xCC006C00 = (*(s32 *)0xCC006C00 & 0xFFFFFFDF) | 0x20;
}

void fn_8010A058(s32 arg0) {
    *(s32 *)0xCC006C0C = arg0;
}

#pragma scheduling off
void fn_8010A064(u32 arg0) {
    s32 en;
    u32 a;
    u32 b;
    if (arg0 != fn_8010A13C()) {
        if ((u32)fn_8010A314() == 0 && arg0 == 1) {
            a = fn_8010A36C();
            b = fn_8010A340();
            fn_8010A350(0);
            fn_8010A324(0);
            en = OSDisableInterrupts();
            fn_8010A644();
            SIREG6C00 = (SIREG6C00 & ~0x20) | 0x20;
            SIREG6C00 = (SIREG6C00 & ~1) | 1;
            OSRestoreInterrupts(en);
            fn_8010A324(a);
            fn_8010A350(b);
        } else {
            SIREG6C00 = (SIREG6C00 & ~1) | arg0;
        }
    }
}
#pragma scheduling reset
s32 fn_8010A13C(void) {
    return *(s32 *)0xCC006C00 & 1;
}

void fn_8010A14C(u32 arg0) {
    u32 d, c, a, b;
    s32 en;
    if (arg0 != fn_8010A22C()) {
        SIREG6C00 &= ~0x40;
        if (arg0 == 0) {
            a = fn_8010A340();
            b = fn_8010A36C();
            c = SIREG6C00 & 1;
            d = fn_8010A314();
            fn_8010A324(0);
            fn_8010A350(0);
            en = OSDisableInterrupts();
            fn_8010A644();
            SIREG6C00 = (SIREG6C00 & ~0x20) | 0x20;
            SIREG6C00 = (SIREG6C00 & ~2) | (d << 1);
            SIREG6C00 = (SIREG6C00 & ~1) | c;
            SIREG6C00 |= 0x40;
            OSRestoreInterrupts(en);
            fn_8010A324(a);
            fn_8010A350(b);
        }
    }
}

s32 fn_8010A22C(void) {
    return (((u32) *(u32 *)0xCC006C00 >> 6U) & 1) ^ 1;
}

#pragma scheduling off
void fn_8010A240(u32 arg0) {
    s32 en;
    u32 a, b, c, d;
    if (arg0 != fn_8010A314()) {
        a = SIREG6C00 & 1;
        b = fn_8010A340();
        c = fn_8010A36C();
        fn_8010A350(0);
        fn_8010A324(0);
        d = SIREG6C00 & 0x40;
        SIREG6C00 &= ~0x40;
        en = OSDisableInterrupts();
        fn_8010A644();
        SIREG6C00 |= d;
        SIREG6C00 = (SIREG6C00 & ~0x20) | 0x20;
        SIREG6C00 = (SIREG6C00 & ~2) | (arg0 << 1);
        OSRestoreInterrupts(en);
        fn_8010A064(a);
        fn_8010A324(b);
        fn_8010A350(c);
    }
}
#pragma scheduling reset
s32 fn_8010A314(void) {
    return ((u32) *(u32 *)0xCC006C00 >> 1U) & 1;
}

void fn_8010A324(u32 arg0) {
    __SIRegs6C00[1] = (__SIRegs6C00[1] & 0xFFFFFF00) | (arg0 & 0xFF);
}

u32 fn_8010A340(void) {
    return (u8) *(s32 *)0xCC006C04;
}

extern volatile u32 __SIRegs6C[] : 0xCC006C00;
void fn_8010A350(u32 arg0) {
    __SIRegs6C[1] = (__SIRegs6C[1] & 0xFFFF00FF) | ((arg0 & 0xFF) << 8);
}

u32 fn_8010A36C(void) {
    return (u8) ((u32) *(u32 *)0xCC006C04 >> 8U);
}

void fn_8010A55C(s32, void *);
void fn_8010A4E0(u32, void *);
extern volatile u32 __AIRegs8010A37C[] : 0xCC006C00;
#pragma peephole off
#pragma scheduling on
void fn_8010A37C(s32 arg0) {
    extern s32 lbl_801FFB58, lbl_801FFB50, lbl_801FFB60, lbl_801FFB64, lbl_801FFB68, lbl_801FFB6C;
    extern s32 lbl_801FFB70, lbl_801FFB74, lbl_801FFB78, lbl_801FFB7C, lbl_801FFB80, lbl_801FFB84;
    extern s32 lbl_801FFB4C;
    u32 t;
    if (lbl_801FFB58 != 1) {
        t = (*(u32 *)0x800000F8 / 4) / 125000;
        lbl_801FFB64 = (t * 0x7B24) / 8000;
        lbl_801FFB6C = (t * (0x10000 - 0x5BD8)) / 8000;
        lbl_801FFB74 = (t * (0x10000 - 0x5BF0)) / 8000;
        lbl_801FFB7C = (t * (0x10000 - 0x9E8)) / 8000;
        lbl_801FFB84 = (t * 0xBB8) / 8000;
        SIREG6C00 = (SIREG6C00 & ~0x20) | 0x20;
        lbl_801FFB60 = 0;
        lbl_801FFB68 = 0;
        lbl_801FFB70 = 0;
        lbl_801FFB78 = 0;
        lbl_801FFB80 = 0;
        *(u32 *)0xCC006C04 &= 0xFFFF00FF;
        *(u32 *)0xCC006C04 &= 0xFFFFFF00;
        *(u32 *)0xCC006C0C = 0;
        fn_8010A240(1);
        fn_8010A14C(0);
        lbl_801FFB48 = 0;
        lbl_801FFB4C = 0;
        lbl_801FFB50 = arg0;
        __OSSetInterruptHandler(5, fn_8010A55C);
        __OSUnmaskInterrupts(0x4000000);
        __OSSetInterruptHandler(8, fn_8010A4E0);
        __OSUnmaskInterrupts(0x800000);
        lbl_801FFB58 = 1;
    }
}
#pragma peephole reset
#pragma scheduling reset
void fn_8010A4E0(u32 unused, void *arg1) {
    u8 ctx[0x2C8];
    void OSClearContext(void *);
    void OSSetCurrentContext(void *);
    __SIRegs6C[0] |= 8;
    OSClearContext(ctx);
    OSSetCurrentContext(ctx);
    if ((u32)lbl_801FFB48 != 0) {
        ((void (*)(s32))lbl_801FFB48)(__SIRegs6C[2]);
    }
    OSClearContext(ctx);
    OSSetCurrentContext(arg1);
}
#pragma scheduling reset
extern volatile u16 __PERegs5000[] : 0xCC005000;
void fn_8010A55C(s32 arg0, void *arg1) {
    extern s32 lbl_801FFB4C;
    extern s32 lbl_801FFB50;
    extern void fn_8010A5EC(s32);
    FullCtx sp;
    u16 reg = __PERegs5000[5];
    reg = (reg & ~0xA0) | 8;
    __PERegs5000[5] = reg;
    OSClearContext(&sp.c);
    OSSetCurrentContext(&sp.c);
    if ((u32)lbl_801FFB4C != 0) {
        if ((u32)lbl_801FFB50 != 0) {
            fn_8010A5EC(lbl_801FFB4C);
        } else {
            ((void (*)(void))lbl_801FFB4C)();
        }
    }
    OSClearContext(&sp.c);
    OSSetCurrentContext(arg1);
}

extern void *lbl_801FFB54;
void fn_8010A5EC(void (*arg0)(void)) {
    arg0();
}

extern s64 OSGetTime(void);
void fn_8010A644(void) {
    extern s64 lbl_801FFB60, lbl_801FFB68, lbl_801FFB70, lbl_801FFB78, lbl_801FFB80;
    s64 start = 0, res = 0, d, end;
    u32 done = 0;
    do {
        volatile u32 *p = (volatile u32 *)0xCC006C08;
        u32 v;
        s64 A, B, E;
        *(s32 *)0xCC006C00 = (*(s32 *)0xCC006C00 & 0xFFFFFFDF) | 0x20;
        *(s32 *)0xCC006C00 &= 0xFFFFFFFD;
        *(s32 *)0xCC006C00 = (*(s32 *)0xCC006C00 & 0xFFFFFFFE) | 1;
        v = *p;
        while (v == *p) {}
        start = OSGetTime();
        *(s32 *)0xCC006C00 = (*(s32 *)0xCC006C00 & 0xFFFFFFFD) | 2;
        *(s32 *)0xCC006C00 = (*(s32 *)0xCC006C00 & 0xFFFFFFFE) | 1;
        v = *p;
        while (v == *p) {}
        d = OSGetTime() - start;
        A = lbl_801FFB60; E = lbl_801FFB80;
        *(s32 *)0xCC006C00 &= 0xFFFFFFFD;
        *(s32 *)0xCC006C00 &= 0xFFFFFFFE;
        if (d < A - E) {
            res = lbl_801FFB70;
            done = 1;
        } else if (d > A + E) {
            done = 0;
        } else {
            B = lbl_801FFB68;
            if (d > B - E) {
                res = lbl_801FFB78;
                done = 1;
            } else done = 0;
        }
    } while (!done);
    end = start + res;
    while (OSGetTime() < end) {}
}

#pragma dont_inline on
extern s32 lbl_801FFB88;
extern s32 lbl_801FFB98;
extern s32 lbl_801FFB9C;
extern s32* lbl_801FFBA0;
extern s32 lbl_801FFBA4;
extern void* __OSSetInterruptHandler(s16, void*);
extern void fn_8010AA90(u32, void *);
extern void fn_8010AB08(void);
#pragma scheduling off
s32 fn_8010A828(s32 arg0) {
    s32 old;
    s32 en;
    old = lbl_801FFB88;
    en = OSDisableInterrupts();
    lbl_801FFB88 = arg0;
    OSRestoreInterrupts(en);
    return old;
}
#pragma scheduling reset

#pragma scheduling off
void fn_8010A86C(s32 arg0, u32 arg1, u32 arg2, u32 arg3) {
    s32 en = OSDisableInterrupts();
    __DSPRegs[0x10] = (u16)((__DSPRegs[0x10] & ~0x3FF) | (arg1 >> 16));
    __DSPRegs[0x11] = (u16)((__DSPRegs[0x11] & ~0xFFE0) | (arg1 & 0xFFFF));
    __DSPRegs[0x12] = (u16)((__DSPRegs[0x12] & ~0x3FF) | (arg2 >> 16));
    __DSPRegs[0x13] = (u16)((__DSPRegs[0x13] & ~0xFFE0) | (arg2 & 0xFFFF));
    __DSPRegs[0x14] = (u16)((__DSPRegs[0x14] & ~0x8000) | (arg0 << 15));
    __DSPRegs[0x14] = (u16)((__DSPRegs[0x14] & ~0x3FF) | (arg3 >> 16));
    __DSPRegs[0x15] = (u16)((__DSPRegs[0x15] & ~0xFFE0) | (arg3 & 0xFFFF));
    OSRestoreInterrupts(en);
}
#pragma scheduling reset
s32 fn_8010A95C(s32 arg0) {
    s32 en;
    s32 old;
    s32 *p;
    en = OSDisableInterrupts();
    old = lbl_801FFB98;
    p = lbl_801FFBA0;
    lbl_801FFB98 = old + arg0;
    *p = arg0;
    lbl_801FFBA0 = lbl_801FFBA0 + 1;
    lbl_801FFB9C = lbl_801FFB9C - 1;
    OSRestoreInterrupts(en);
    return old;
}

#pragma scheduling reset
s32 fn_8010A9C4(s32* arg0, s32 arg1) {
    s32 en;
    if (lbl_801FFBA4 == 1) {
        return 0x4000;
    }
    en = OSDisableInterrupts();
    lbl_801FFB88 = 0;
    __OSSetInterruptHandler(6, fn_8010AA90);
    __OSUnmaskInterrupts(0x2000000);
    lbl_801FFB9C = arg1;
    lbl_801FFB98 = 0x4000;
    lbl_801FFBA0 = arg0;
    __DSPRegs50[13] = (u16)((__DSPRegs50[13] & ~0xFF) | (__HWBase[0x280D] & 0xFF));
    fn_8010AB08();
    lbl_801FFBA4 = 1;
    OSRestoreInterrupts(en);
    return lbl_801FFB98;
}
s32 fn_8010AA80(void) {
    return 0x4000;
}

s32 fn_8010AA88(void) {
    extern s32 lbl_801FFB8C;
    return lbl_801FFB8C;
}

extern volatile u16 __PERegs[] : 0xCC005000;
void fn_8010AA90(u32 unused, void *arg1) {
    u8 ctx[0x2C8];
    void OSClearContext(void *);
    void OSSetCurrentContext(void *);
    u16 reg = __PERegs[5];
    reg = (reg & ~0x88) | 0x20;
    __PERegs[5] = reg;
    OSClearContext(ctx);
    OSSetCurrentContext(ctx);
    if ((u32) lbl_801FFB88 != 0) {
        ((void (*)(void)) lbl_801FFB88)();
    }
    OSClearContext(ctx);
    OSSetCurrentContext(arg1);
}

void fn_8010AB08(void) {
    extern volatile u16 __DSPRegs[];
    extern s32 lbl_801FFB8C;
    extern s32 lbl_801FFB90;
    extern s32 lbl_801FFB94;
    extern void DCFlushRange(void *, u32);
    extern void DCInvalidateRange(void *, u32);
    extern void *memset(void *, s32, u32);
    extern void fn_800F6458();
#define ARDMA(mem, aram, rd) \
    __DSPRegs[0x20 / 2] = (u16)((__DSPRegs[0x20 / 2] & ~0x3FF) | ((u32)(mem) >> 16)); \
    __DSPRegs[0x22 / 2] = (u16)((__DSPRegs[0x22 / 2] & ~0xFFE0) | ((u32)(mem) & 0xFFFF)); \
    __DSPRegs[0x24 / 2] = (u16)((__DSPRegs[0x24 / 2] & ~0x3FF) | ((u32)(aram) >> 16)); \
    __DSPRegs[0x26 / 2] = (u16)((__DSPRegs[0x26 / 2] & ~0xFFE0) | ((u32)(aram) & 0xFFFF)); \
    if (rd) __DSPRegs[0x28 / 2] = (u16)(__DSPRegs[0x28 / 2] | 0x8000); \
    else __DSPRegs[0x28 / 2] = (u16)(__DSPRegs[0x28 / 2] & ~0x8000); \
    __DSPRegs[0x28 / 2] = (u16)(__DSPRegs[0x28 / 2] & ~0x3FF); \
    __DSPRegs[0x2A / 2] = (u16)((__DSPRegs[0x2A / 2] & ~0xFFE0) | 0x20); \
    while (__DSPRegs[5] & 0x200) { } \
    __DSPRegs[5] = (u16)((__DSPRegs[5] & ~0x88) | 0x20);
    u32 buf1[0x10];
    u32 buf2[0x10];
    u32 buf3[0x10];
    u32 *test_data = (u32 *)(((u32)buf1 + 0x1F) & ~0x1F);
    u32 *dummy = (u32 *)(((u32)buf2 + 0x1F) & ~0x1F);
    u32 *buffer = (u32 *)(((u32)buf3 + 0x1F) & ~0x1F);
    u32 base;
    u32 size;
    s32 i;
    while (!(__DSPRegs[0x16 / 2] & 1)) { }
    lbl_801FFB90 = 0x1000000;
    __DSPRegs[9] = (u16)((__DSPRegs[9] & ~0x3F) | 0x23);
    base = 0x1000000;
    size = 3;
    for (i = 0; i < 8; i++) {
        test_data[i] = 0xDEADBEEF;
        dummy[i] = 0xBAD0BAD0;
    }
    DCFlushRange(test_data, 0x20);
    DCFlushRange(dummy, 0x20);
    lbl_801FFB94 = 0;
    ARDMA(dummy, base, 0);
    ARDMA(dummy, base + 0x200000, 0);
    ARDMA(dummy, base + 0x1000000, 0);
    ARDMA(dummy, base + 0x200, 0);
    ARDMA(dummy, base + 0x400000, 0);
    memset(buffer, 0, 0x20);
    DCFlushRange(buffer, 0x20);
    ARDMA(test_data, base, 0);
    DCInvalidateRange(buffer, 0x20);
    ARDMA(buffer, base, 1);
    fn_800F6458();
    if (buffer[0] == test_data[0]) {
        memset(buffer, 0, 0x20);
        DCFlushRange(buffer, 0x20);
        ARDMA(buffer, base + 0x200000, 1);
        fn_800F6458();
        if (buffer[0] == test_data[0]) {
            lbl_801FFB94 = 0x200000;
            base += 0x200000;
        } else {
            memset(buffer, 0, 0x20);
            DCFlushRange(buffer, 0x20);
            ARDMA(buffer, base + 0x1000000, 1);
            fn_800F6458();
            if (buffer[0] == test_data[0]) {
                lbl_801FFB94 = 0x400000;
                size |= 8;
                base += 0x400000;
            }
        }
        __DSPRegs[9] = (u16)((__DSPRegs[9] & ~0x3F) | size);
    }
    *(volatile s32 *)0xC00000D0 = base;
    lbl_801FFB8C = base;
}

void fn_8010B41C(void) {
    extern QEnt *lbl_801FFBB0;
    extern QEnt *lbl_801FFBBC;
    extern void (*lbl_801FFBC4)(QEnt *);
    extern u32 lbl_801FFBC8;
    void fn_8010A86C(u32, int, int, u32);
    if (lbl_801FFBBC == NULL && lbl_801FFBB0 != NULL) {
        lbl_801FFBBC = lbl_801FFBB0;
        lbl_801FFBB0 = lbl_801FFBB0->next;
    }
    if (lbl_801FFBBC != NULL) {
        if (lbl_801FFBBC->unk18 <= lbl_801FFBC8) {
            if (lbl_801FFBBC->unk8 == 0) {
                fn_8010A86C(lbl_801FFBBC->unk8, lbl_801FFBBC->unk10, lbl_801FFBBC->unk14, lbl_801FFBBC->unk18);
            } else {
                fn_8010A86C(lbl_801FFBBC->unk8, lbl_801FFBBC->unk14, lbl_801FFBBC->unk10, lbl_801FFBBC->unk18);
            }
            lbl_801FFBC4 = lbl_801FFBBC->unk1C;
        } else if (lbl_801FFBBC->unk8 == 0) {
            fn_8010A86C(lbl_801FFBBC->unk8, lbl_801FFBBC->unk10, lbl_801FFBBC->unk14, lbl_801FFBC8);
        } else {
            fn_8010A86C(lbl_801FFBBC->unk8, lbl_801FFBBC->unk14, lbl_801FFBBC->unk10, lbl_801FFBC8);
        }
        lbl_801FFBBC->unk18 -= lbl_801FFBC8;
        lbl_801FFBBC->unk10 += lbl_801FFBC8;
        lbl_801FFBBC->unk14 += lbl_801FFBC8;
    }
}

void fn_8010B51C(void) {

}

void fn_8010B520(void) {
    extern QEnt *lbl_801FFBA8;
    extern QEnt *lbl_801FFBB8;
    extern QEnt *lbl_801FFBBC;
    extern void (*lbl_801FFBC0)(QEnt *);
    extern void (*lbl_801FFBC4)(QEnt *);
    void fn_8010A86C(u32, int, int, u32);
    void fn_8010B41C(void);
    if (lbl_801FFBC0 != NULL) {
        lbl_801FFBC0(lbl_801FFBB8);
        lbl_801FFBB8 = NULL;
        lbl_801FFBC0 = NULL;
    } else if (lbl_801FFBC4 != NULL) {
        lbl_801FFBC4(lbl_801FFBBC);
        lbl_801FFBBC = NULL;
        lbl_801FFBC4 = NULL;
    }
    if (lbl_801FFBA8 != NULL) {
        if (lbl_801FFBA8->unk8 == 0) {
            fn_8010A86C(lbl_801FFBA8->unk8, lbl_801FFBA8->unk10, lbl_801FFBA8->unk14, lbl_801FFBA8->unk18);
        } else {
            fn_8010A86C(lbl_801FFBA8->unk8, lbl_801FFBA8->unk14, lbl_801FFBA8->unk10, lbl_801FFBA8->unk18);
        }
        lbl_801FFBC0 = lbl_801FFBA8->unk1C;
        lbl_801FFBB8 = lbl_801FFBA8;
        lbl_801FFBA8 = lbl_801FFBA8->next;
    }
    if (lbl_801FFBB8 == NULL) {
        fn_8010B41C();
    }
}

void fn_8010B5EC(void) {
    extern void fn_8010A828(void (*)());
    extern void fn_8010B520();
    extern s32 lbl_801FFBA8;
    extern s32 lbl_801FFBB0;
    extern s32 lbl_801FFBB8;
    extern s32 lbl_801FFBBC;
    extern s32 lbl_801FFBC0;
    extern s32 lbl_801FFBC4;
    extern s32 lbl_801FFBC8;
    extern s32 lbl_801FFBCC;
    if (lbl_801FFBCC != 1) {
        lbl_801FFBB0 = 0;
        lbl_801FFBA8 = 0;
        lbl_801FFBC8 = 0x1000;
        fn_8010A828(fn_8010B520);
        lbl_801FFBB8 = 0;
        lbl_801FFBBC = 0;
        lbl_801FFBC0 = 0;
        lbl_801FFBC4 = 0;
        lbl_801FFBCC = 1;
    }
}

#pragma scheduling on
void fn_8010B654(QEnt *ent, int a4, u32 a5, int type, int a7, int a8, u32 a9, void *cb) {
    extern QEnt *lbl_801FFBA8;
    extern QEnt *lbl_801FFBAC;
    extern QEnt *lbl_801FFBB0;
    extern QEnt *lbl_801FFBB4;
    extern QEnt *lbl_801FFBB8;
    extern QEnt *lbl_801FFBBC;
    extern void *lbl_801FFBC0;
    int level;
    void fn_8010A86C(u32, int, int, u32);
    void fn_8010B41C(void);
    int OSDisableInterrupts(void);
    void OSRestoreInterrupts(int);
    void fn_8010B51C(void);
    ent->next = NULL;
    ent->pad4 = a4;
    ent->unk8 = a5;
    ent->unk10 = a7;
    ent->unk14 = a8;
    ent->unk18 = a9;
    if (cb != NULL) {
        ent->unk1C = cb;
    } else {
        ent->unk1C = fn_8010B51C;
    }
    level = OSDisableInterrupts();
    switch (type) {
    case 0:
        if (lbl_801FFBB0 != NULL) {
            lbl_801FFBB4->next = ent;
        } else {
            lbl_801FFBB0 = ent;
        }
        lbl_801FFBB4 = ent;
        break;
    case 1:
        if (lbl_801FFBA8 != NULL) {
            lbl_801FFBAC->next = ent;
        } else {
            lbl_801FFBA8 = ent;
        }
        lbl_801FFBAC = ent;
        break;
    }
    if (lbl_801FFBB8 == NULL && lbl_801FFBBC == NULL) {
        if (lbl_801FFBA8 != NULL) {
            if (lbl_801FFBA8->unk8 == 0) {
                fn_8010A86C(lbl_801FFBA8->unk8, lbl_801FFBA8->unk10, lbl_801FFBA8->unk14, lbl_801FFBA8->unk18);
            } else {
                fn_8010A86C(lbl_801FFBA8->unk8, lbl_801FFBA8->unk14, lbl_801FFBA8->unk10, lbl_801FFBA8->unk18);
            }
            lbl_801FFBC0 = lbl_801FFBA8->unk1C;
            lbl_801FFBB8 = lbl_801FFBA8;
            lbl_801FFBA8 = lbl_801FFBA8->next;
        }
        if (lbl_801FFBB8 == NULL) {
            fn_8010B41C();
        }
    }
    OSRestoreInterrupts(level);
}
#pragma scheduling reset
s32 fn_8010B7B0(void) {
    return ((u16) *(u16 *)0xCC005000 >> 0xFU) & 1;
}

s32 fn_8010B7C0(void) {
    return ((u16) *(u16 *)0xCC005004 >> 0xFU) & 1;
}

s32 fn_8010B7D0(void) {
    return (DSPREG(4) << 16) | DSPREG(6);
}

#pragma scheduling off
extern volatile u16 __MIRegs5000[] : 0xCC005000;
extern volatile u16 __Regs5000[] : 0xCC005000;
void fn_8010B7E8(u32 arg0) {
    volatile u16 *r = (volatile u16 *)0xCC005000;
    r[0] = arg0 >> 16;
    r[1] = arg0;
}
#pragma scheduling reset
void fn_8010B7FC(void) {
    extern char lbl_801A11F8[];
    extern s32 lbl_801FFBD0;
    extern s32 lbl_801FFBE0;
    extern s32 lbl_801FFBE4;
    extern s32 lbl_801FFBE8;
    extern s32 lbl_801FFBEC;
    s32 OSDisableInterrupts(void);
    void OSRestoreInterrupts(s32);
    void __OSSetInterruptHandler(s32, void *);
    void __OSUnmaskInterrupts(u32);
    extern void fn_8010B974(void);
    void fn_8010B924(const char *fmt, ...);
    s32 en;

    fn_8010B924(lbl_801A11F8, lbl_801A11F8 + 0x20, lbl_801A11F8 + 0x2C);
    if (lbl_801FFBD0 != 1) {
        en = OSDisableInterrupts();
        __OSSetInterruptHandler(7, fn_8010B974);
        __OSUnmaskInterrupts(0x01000000);
        __DSPRegs50[5] = (__HWBase[0x2805] & ~0xA8) | 0x800;
        __DSPRegs50[5] = __DSPRegs50[5] & ~0xAC;
        lbl_801FFBE0 = 0;
        lbl_801FFBEC = 0;
        lbl_801FFBE4 = 0;
        lbl_801FFBE8 = 0;
        lbl_801FFBD0 = 1;
        OSRestoreInterrupts(en);
    }
}

#pragma scheduling on
s32 *fn_8010B8B4(s32 *arg0) {
    extern s32 *lbl_801FFBE8;
    s32 OSDisableInterrupts(void);
    void OSRestoreInterrupts(s32);
    void fn_8010BF38(s32 *);
    void fn_8010C0C4(s32 *);
    s32 en;

    en = OSDisableInterrupts();
    fn_8010C0C4(arg0);
    arg0[0] = 0;
    arg0[2] = 1;
    OSRestoreInterrupts(en);
    if (arg0 == lbl_801FFBE8) {
        fn_8010BF38(arg0);
    }
    return arg0;
}
#pragma scheduling reset
void fn_8010B924(const char *fmt, ...) {
}

void fn_8010B974(s32 unused, void *arg1) {
    extern void OSClearContext(void *);
    extern void OSSetCurrentContext(void *);
    extern u32 fn_8010B7B0(void);
    extern u32 fn_8010B7C0(void);
    extern s32 fn_8010B7D0(void);
    extern void fn_8010B7E8(u32);
    extern void fn_8010BD98(void *, void *);
    extern void fn_8010C164(void *);
    extern s32 lbl_801FFBD8;
    extern Blk8010B974 *lbl_801FFBDC;
    extern Blk8010B974 *lbl_801FFBE4;
    extern Blk8010B974 *lbl_801FFBE8;
    extern Blk8010B974 *lbl_801FFBEC;
    volatile u16 *dsp = __DSPRegs50;
    s32 r;
    u8 sp10[0x2C8];
    u16 v = dsp[5];
    dsp[5] = (u16)((v & ~0x28) | 0x80);
    OSClearContext(sp10);
    OSSetCurrentContext(sp10);
    while (fn_8010B7C0() == 0) {
    }
    r = fn_8010B7D0();
    if ((lbl_801FFBEC->flags & 2) && (u32)(r + 0x232F0000) == 2) {
        r = 0xDCD10003;
    }
    switch (r) {
    case 0xDCD10000:
        lbl_801FFBEC->state = 1;
        if (lbl_801FFBEC->cb28 != NULL) {
            lbl_801FFBEC->cb28();
        }
        break;
    case 0xDCD10001:
        lbl_801FFBEC->state = 1;
        if (lbl_801FFBEC->cb2C != NULL) {
            lbl_801FFBEC->cb2C();
        }
        break;
    case 0xDCD10002:
        if (lbl_801FFBD8 != 0) {
            if (lbl_801FFBEC == lbl_801FFBDC) {
                fn_8010B7E8(0xCDD10003);
                while (fn_8010B7B0() != 0) {
                }
                lbl_801FFBDC = NULL;
                lbl_801FFBD8 = 0;
                if (lbl_801FFBEC->cb2C != NULL) {
                    lbl_801FFBEC->cb2C();
                }
            } else {
                fn_8010B7E8(0xCDD10001);
                while (fn_8010B7B0() != 0) {
                }
                fn_8010BD98(lbl_801FFBEC, lbl_801FFBDC);
                lbl_801FFBEC->state = 2;
                lbl_801FFBEC = lbl_801FFBDC;
                lbl_801FFBD8 = 0;
                lbl_801FFBDC = NULL;
            }
        } else if (lbl_801FFBEC->next == NULL) {
            if (lbl_801FFBEC == lbl_801FFBE8) {
                fn_8010B7E8(0xCDD10003);
                while (fn_8010B7B0() != 0) {
                }
                if (lbl_801FFBEC->cb2C != NULL) {
                    lbl_801FFBEC->cb2C();
                }
            } else {
                fn_8010B7E8(0xCDD10001);
                while (fn_8010B7B0() != 0) {
                }
                fn_8010BD98(lbl_801FFBEC, lbl_801FFBE8);
                lbl_801FFBEC->state = 2;
                lbl_801FFBEC = lbl_801FFBE8;
            }
        } else {
            fn_8010B7E8(0xCDD10001);
            while (fn_8010B7B0() != 0) {
            }
            fn_8010BD98(lbl_801FFBEC, lbl_801FFBEC->next);
            lbl_801FFBEC->state = 2;
            lbl_801FFBEC = lbl_801FFBEC->next;
        }
        break;
    case 0xDCD10003:
        if (lbl_801FFBD8 != 0) {
            if (lbl_801FFBEC->cb30 != NULL) {
                lbl_801FFBEC->cb30(lbl_801FFBEC);
            }
            fn_8010B7E8(0xCDD10001);
            while (fn_8010B7B0() != 0) {
            }
            fn_8010BD98(NULL, lbl_801FFBDC);
            fn_8010C164(lbl_801FFBEC);
            lbl_801FFBEC = lbl_801FFBDC;
            lbl_801FFBD8 = 0;
            lbl_801FFBDC = NULL;
        } else if (lbl_801FFBEC->next == NULL) {
            if (lbl_801FFBEC == lbl_801FFBE8) {
                if (lbl_801FFBEC->cb30 != NULL) {
                    lbl_801FFBEC->cb30(lbl_801FFBEC);
                }
                fn_8010B7E8(0xCDD10002);
                while (fn_8010B7B0() != 0) {
                }
                lbl_801FFBEC->state = 3;
                fn_8010C164(lbl_801FFBEC);
            } else {
                if (lbl_801FFBEC->cb30 != NULL) {
                    lbl_801FFBEC->cb30(lbl_801FFBEC);
                }
                fn_8010B7E8(0xCDD10001);
                while (fn_8010B7B0() != 0) {
                }
                lbl_801FFBEC->state = 3;
                fn_8010BD98(NULL, lbl_801FFBE8);
                lbl_801FFBEC = lbl_801FFBE8;
                fn_8010C164(lbl_801FFBE4);
            }
        } else {
            if (lbl_801FFBEC->cb30 != NULL) {
                lbl_801FFBEC->cb30(lbl_801FFBEC);
            }
            fn_8010B7E8(0xCDD10001);
            while (fn_8010B7B0() != 0) {
            }
            lbl_801FFBEC->state = 3;
            fn_8010BD98(NULL, lbl_801FFBEC->next);
            lbl_801FFBEC = lbl_801FFBEC->next;
            fn_8010C164(lbl_801FFBEC->arg);
        }
        break;
    case 0xDCD10004:
        if (lbl_801FFBEC->cb34 != NULL) {
            lbl_801FFBEC->cb34(lbl_801FFBEC);
        }
        break;
    }
    OSClearContext(sp10);
    OSSetCurrentContext(arg1);
}

#pragma peephole off
void fn_8010BD98(u32 *arg0, u32 *arg1) {
    if (arg0 != NULL) {
        fn_8010B7E8(arg0[6]);
        while ((u32)fn_8010B7B0() != 0) {
        }
        fn_8010B7E8(arg0[7]);
        while ((u32)fn_8010B7B0() != 0) {
        }
        fn_8010B7E8(arg0[8]);
        while ((u32)fn_8010B7B0() != 0) {
        }
    } else {
        fn_8010B7E8(0);
        while ((u32)fn_8010B7B0() != 0) {
        }
        fn_8010B7E8(0);
        while ((u32)fn_8010B7B0() != 0) {
        }
        fn_8010B7E8(0);
        while ((u32)fn_8010B7B0() != 0) {
        }
    }
    fn_8010B7E8(arg1[3]);
    while ((u32)fn_8010B7B0() != 0) {
    }
    fn_8010B7E8(arg1[4]);
    while ((u32)fn_8010B7B0() != 0) {
    }
    fn_8010B7E8(arg1[5]);
    while ((u32)fn_8010B7B0() != 0) {
    }
    if (arg1[0] == 0) {
        fn_8010B7E8(*(u16 *)((u8 *)arg1 + 0x24));
        while ((u32)fn_8010B7B0() != 0) {
        }
        fn_8010B7E8(0);
        while ((u32)fn_8010B7B0() != 0) {
        }
        fn_8010B7E8(0);
        while ((u32)fn_8010B7B0() != 0) {
        }
        fn_8010B7E8(0);
        while ((u32)fn_8010B7B0() != 0) {
        }
    } else {
        fn_8010B7E8(*(u16 *)((u8 *)arg1 + 0x26));
        while ((u32)fn_8010B7B0() != 0) {
        }
        fn_8010B7E8(arg1[6]);
        while ((u32)fn_8010B7B0() != 0) {
        }
        fn_8010B7E8(arg1[7]);
        while ((u32)fn_8010B7B0() != 0) {
        }
        fn_8010B7E8(arg1[8]);
        while ((u32)fn_8010B7B0() != 0) {
        }
    }
}
#pragma peephole reset
extern char lbl_801A1230[];
#pragma scheduling off
void fn_8010BF38(u32 *arg0) {
    volatile s32 spC;
    char *fmt = lbl_801A1230;
    u16 *h = (u16 *)arg0;

    do {
    } while ((u32)fn_8010B7C0() == 0);
    spC = fn_8010B7D0();
    fn_8010B7E8(0x80F3A001);
    while ((u32)fn_8010B7B0() != 0) {
    }
    fn_8010B7E8(arg0[3]);
    while ((u32)fn_8010B7B0() != 0) {
    }
    fn_8010B7E8(0x80F3C002);
    while ((u32)fn_8010B7B0() != 0) {
    }
    fn_8010B7E8((u16)arg0[5]);
    while ((u32)fn_8010B7B0() != 0) {
    }
    fn_8010B7E8(0x80F3A002);
    while ((u32)fn_8010B7B0() != 0) {
    }
    fn_8010B7E8(arg0[4]);
    while ((u32)fn_8010B7B0() != 0) {
    }
    fn_8010B7E8(0x80F3B002);
    while ((u32)fn_8010B7B0() != 0) {
    }
    fn_8010B7E8(0);
    while ((u32)fn_8010B7B0() != 0) {
    }
    fn_8010B7E8(0x80F3D001);
    while ((u32)fn_8010B7B0() != 0) {
    }
    fn_8010B7E8(h[0x12]);
    while ((u32)fn_8010B7B0() != 0) {
    }
    fn_8010B924(fmt, arg0);
    fn_8010B924(fmt + 0x20, arg0[3]);
    fn_8010B924(fmt + 0x50, arg0[5]);
    fn_8010B924(fmt + 0x80, arg0[4]);
    fn_8010B924(fmt + 0xB0, arg0[7]);
    fn_8010B924(fmt + 0xE0, h[0x12]);
}
#pragma scheduling reset
void fn_8010C0C4(SortNode *arg0) {
    extern SortNode *lbl_801FFBE4;
    extern SortNode *lbl_801FFBE8;
    extern SortNode *lbl_801FFBEC;
    SortNode *n;
    SortNode *p;

    if (lbl_801FFBE8 == NULL) {
        lbl_801FFBEC = arg0;
        lbl_801FFBE4 = arg0;
        lbl_801FFBE8 = arg0;
        arg0->prev = NULL;
        arg0->next = NULL;
        return;
    }
    for (n = lbl_801FFBE8; n != NULL; n = n->next) {
        if (arg0->key < n->key) {
            arg0->prev = n->prev;
            n->prev = arg0;
            arg0->next = n;
            p = arg0->prev;
            if (p == NULL) {
                lbl_801FFBE8 = arg0;
            } else {
                p->next = arg0;
            }
            break;
        }
    }
    if (n == NULL) {
        lbl_801FFBE4->next = arg0;
        arg0->next = NULL;
        arg0->prev = lbl_801FFBE4;
        lbl_801FFBE4 = arg0;
    }
}

void fn_8010C164(TNode *node) {
    extern TNode *lbl_801FFBE4;
    extern TNode *lbl_801FFBE8;
    extern TNode *lbl_801FFBEC;
    node->unk_8 = 0;
    node->state = 3;
    if (lbl_801FFBE8 == node) {
        if (node->next != NULL) {
            lbl_801FFBE8 = node->next;
            node->next->prev = NULL;
            return;
        }
        lbl_801FFBEC = NULL;
        lbl_801FFBE4 = NULL;
        lbl_801FFBE8 = NULL;
        return;
    }
    if (lbl_801FFBE4 == node) {
        lbl_801FFBE4 = node->prev;
        node->prev->next = NULL;
        lbl_801FFBEC = lbl_801FFBE8;
        return;
    }
    lbl_801FFBEC = node->next;
    node->prev->next = node->next;
    node->next->prev = node->prev;
}

void fn_8010C1F8(void) {

}

#pragma peephole off
void fn_8010C1FC(s32 arg0) {
    char *p = lbl_801D0ED8 + arg0 * 0x110;
    void (*cb)(s32, s32);
    if (*(s32 *)p != 0) {
        *(s32 *)p = 0;
        fn_800FE88C(arg0, 0);
        fn_800F7034(p + 0xE0);
        cb = *(void (**)(s32, s32))(p + 0xCC);
        if (cb != 0) {
            *(s32 *)(p + 0xCC) = 0;
            cb(arg0, -3);
        }
        if (*(s32 *)(p + 4) != -1) {
            *(s32 *)(p + 4) = -3;
        }
        cb = *(void (**)(s32, s32))(p + 0xC4);
        if (cb != 0 && *(s32 *)(p + 0x24) >= 7) {
            *(s32 *)(p + 0xC4) = 0;
            cb(arg0, -3);
        }
    }
}
#pragma peephole reset
extern s32 fn_8010C5D8(s32, s32 *);
extern s32 fn_8010C6C8(s32);
extern s32 fn_8010C818(s32);
#pragma scheduling on
void fn_8010C2D4(s32 arg0) {
    char *p = lbl_801D0ED8 + arg0 * 0x110;
    u8 st[8];
    s32 pad[1];
    void (*cb)(s32, s32);
    s32 r;
    fn_800F7034(p + 0xE0);
    if (*(s32 *)p != 0) {
        if (EXILock(arg0, 0, 0) == 0) {
            r = -0x80;
        } else {
            r = fn_8010C5D8(arg0, (s32 *)st);
            if (r >= 0) {
                r = fn_8010C6C8(arg0);
                if (r >= 0) {
                    r = (st[0] & 0x18) ? -5 : 0;
                    if (r == -5) {
                        s32 n = *(s32 *)(p + 0xA8) - 1;
                        *(s32 *)(p + 0xA8) = n;
                        if (n > 0) {
                            r = fn_8010C818(arg0);
                            if (r >= 0) {
                                return;
                            }
                            goto cbk;
                        }
                    }
                }
            }
            EXIUnlock(arg0);
        }
cbk:
        cb = *(void (**)(s32, s32))(p + 0xCC);
        if (cb != 0) {
            *(s32 *)(p + 0xCC) = 0;
            cb(arg0, r);
        }
    }
}
#pragma scheduling reset
void fn_8010C3EC(s32 arg0) {
    s32 ok;
    s32 r;
    char *p;
    void (*cb)(s32, s32);
    p = lbl_801D0ED8 + arg0 * 0x110;
    ok = !EXIDeselect(arg0);
    EXIUnlock(arg0);
    cb = *(void (**)(s32, s32))(p + 0xC8);
    if (cb != 0) {
        *(s32 *)(p + 0xC8) = r = 0;
        if (!ok && fn_800FEA7C(arg0) != 0) {
            r = 1;
        }
        cb(arg0, r != 0 ? 0 : -3);
    }
}

#pragma scheduling on
#pragma peephole off
void fn_8010C494(s32 arg0) {
    char *p = lbl_801D0ED8 + arg0 * 0x110;
    void (*cb)(s32, s32) = *(void (**)(s32, s32))(p + 0xDC);
    if (cb != 0) {
        *(s32 *)(p + 0xDC) = 0;
        cb(arg0, fn_800FEA7C(arg0) != 0 ? 1 : -3);
    }
}
#pragma scheduling on
s32 fn_8010C518(s32 chan, s32 flag) {
    extern s32 EXISelect(s32, u32, u32);
    extern s32 EXIImm(s32, u32 *, s32, s32, s32);
    extern s32 EXISync(s32);
    extern s32 EXIDeselect(s32);
    u32 cmd;
    s32 err;

    if (!EXISelect(chan, 0, 4)) {
        return -3;
    }
    cmd = flag ? 0x81010000 : 0x81000000;
    err = 0;
    err |= !EXIImm(chan, &cmd, 2, 1, 0);
    err |= !EXISync(chan);
    err |= !EXIDeselect(chan);
    if (err) {
        return -3;
    }
    return 0;
}
#pragma scheduling reset
s32 fn_8010C5D8(s32 arg0, s32 *arg1) {
    s32 EXISelect(s32, s32, s32);
    s32 EXISync(s32);
    s32 EXIDeselect(s32);
    u32 cmd;
    s32 err;
    if (!EXISelect(arg0, 0, 4)) {
        return -3;
    }
    cmd = 0x83000000;
    err = 0;
    err |= !EXIImm(arg0, (s32)&cmd, 2, 1, 0);
    err |= !EXISync(arg0);
    err |= !EXIImm(arg0, (s32)arg1, 1, 0, 0);
    err |= !EXISync(arg0);
    err |= !EXIDeselect(arg0);
    if (err) {
        return -3;
    }
    return 0;
}
#pragma peephole reset
s32 fn_8010C6C8(s32 arg0) {
    s32 EXISelect(s32, s32, s32);
    s32 EXISync(s32);
    s32 EXIDeselect(s32);
    u32 cmd;
    s32 err;
    if (!EXISelect(arg0, 0, 4)) {
        return -3;
    }
    cmd = 0x89000000;
    err = !EXIImm(arg0, (s32)&cmd, 1, 1, 0);
    err |= !EXISync(arg0);
    err |= !EXIDeselect(arg0);
    if (err) {
        return -3;
    }
    return 0;
}
void fn_8010C774(char *arg0) {
    s32 chan = 0;
    char *base = lbl_801D0ED8;
    char *p = base;
    void (*cb)(s32, s32);
    if (arg0 != base + 0xE0) {
        chan = 1;
        base += 0x110;
        p = base;
        if (arg0 != lbl_801D0ED8 + 0x1F0) {
            chan = 2;
        }
    }
    if (*(s32 *)p != 0) {
        fn_800FE88C(chan, 0);
        cb = *(void (**)(s32, s32))(p + 0xCC);
        if (cb != 0) {
            *(s32 *)(p + 0xCC) = 0;
            cb(chan, -5);
        }
    }
}
#pragma peephole off
#pragma peephole reset
extern void fn_8010C3EC();
#pragma scheduling on
s32 fn_8010C818(s32 arg0) {
    extern void fn_800F6FCC(void *, long long, void *);
    char *p = lbl_801D0ED8 + arg0 * 0x110;
    if (EXISelect(arg0, 0, 4) == 0) {
        EXIUnlock(arg0);
        return -3;
    }
    fn_800F7034(p + 0xE0);
    switch (*(u8 *)(p + 0x94)) {
    case 0xF3:
        break;
    case 0xF2:
        fn_800F6FCC(p + 0xE0, ((*(u32 *)0x800000F8 / 4) / 1000) * 100, (void *)fn_8010C774);
        break;
    case 0xF1:
    case 0xF4:
        fn_800F6FCC(p + 0xE0, (long long)(*(s32 *)(p + 0xC) / 0x2000) * ((long long)(*(u32 *)0x800000F8 / 4) * 2), (void *)fn_8010C774);
        break;
    }
    if (fn_800FE4B0(arg0, (s32)(p + 0x94), *(s32 *)(p + 0xA0), 1) == 0) {
        EXIDeselect(arg0);
        EXIUnlock(arg0);
        return -3;
    }
    if (*(u8 *)(p + 0x94) == 0x52 && fn_800FE4B0(arg0, *(s32 *)(p + 0x80) + 0x200, *(s32 *)(p + 0x14), 1) == 0) {
        EXIDeselect(arg0);
        EXIUnlock(arg0);
        return -3;
    }
    if (*(u32 *)(p + 0xA4) == 0xFFFFFFFF) {
        EXIDeselect(arg0);
        EXIUnlock(arg0);
        return 0;
    }
    if (EXIDma(arg0, *(u32 *)(p + 0xB4), *(u8 *)(p + 0x94) == 0x52 ? 0x200 : 0x80, *(s32 *)(p + 0xA4), (u32)fn_8010C3EC) == 0) {
        EXIDeselect(arg0);
        EXIUnlock(arg0);
        return -3;
    }
    return 0;
}
#pragma scheduling reset
extern void fn_8010C494();
#pragma scheduling off
void fn_8010CA44(s32 arg0, s32 arg1) {
    char *p = lbl_801D0ED8 + arg0 * 0x110;
    void (*cb)(s32);
    if (arg1 >= 0) {
        *(void (**)(s32, s32))(p + 0xDC) = fn_8010CA44;
        if (EXILock(arg0, 0, (u32)fn_8010C494) == 0) {
            arg1 = 0;
        } else {
            *(void **)(p + 0xDC) = 0;
            arg1 = fn_8010C818(arg0);
        }
    }
    if (arg1 < 0) {
        switch (*(u8 *)(p + 0x94)) {
        case 0x52:
            cb = *(void (**)(s32))(p + 0xC8);
            if (cb) {
                *(void **)(p + 0xC8) = 0;
                cb(arg0);
            }
            break;
        case 0xF1:
        case 0xF2:
        case 0xF4:
            cb = *(void (**)(s32))(p + 0xCC);
            if (cb) {
                *(void **)(p + 0xCC) = 0;
                cb(arg0);
            }
            break;
        }
    }
}
#pragma scheduling reset
s32 fn_8010CB54(arg0, arg1, arg2)
s32 arg0;
u32 arg1;
u32 arg2;
{
    extern void fn_800F6FCC(void *, long long, void *);
    char *p;
    s32 en;
    s32 r;
    en = OSDisableInterrupts();
    p = lbl_801D0ED8 + arg0 * 0x110;
    if (*(s32 *)p == 0) {
        r = -3;
    } else {
        if (arg1 != 0) {
            *(u32 *)(p + 0xC8) = arg1;
        }
        if (arg2 != 0) {
            *(u32 *)(p + 0xCC) = arg2;
        }
        *(void **)(p + 0xDC) = (void *)fn_8010CA44;
        if (EXILock(arg0, 0, (u32)fn_8010C494) == 0) {
            r = -1;
        } else {
            *(s32 *)(p + 0xDC) = 0;
            if (EXISelect(arg0, 0, 4) == 0) {
                EXIUnlock(arg0);
                r = -3;
            } else {
                fn_800F7034(p + 0xE0);
                switch (*(u8 *)(p + 0x94)) {
                case 0xF3:
                    break;
                case 0xF2:
                    fn_800F6FCC(p + 0xE0, ((*(u32 *)0x800000F8 / 4) / 1000) * 100, (void *)fn_8010C774);
                    break;
                case 0xF1:
                case 0xF4:
                    fn_800F6FCC(p + 0xE0, (long long)(*(s32 *)(p + 0xC) / 0x2000) * ((long long)(*(u32 *)0x800000F8 / 4) * 2), (void *)fn_8010C774);
                    break;
                }
                r = 0;
            }
        }
    }
    OSRestoreInterrupts(en);
    return r;
}

#pragma scheduling on
s32 fn_8010CD08(s32 arg0, void (*arg1)(s32, s32)) {
    S_8010CE3C *p = (S_8010CE3C *)(lbl_801D0ED8 + arg0 * 0x110);
    s32 r;
    p->cmd[0] = 0x52;
    p->cmd[1] = (p->unkB0 >> 17) & 0x7F;
    p->cmd[2] = p->unkB0 >> 9;
    p->cmd[3] = (p->unkB0 >> 7) & 3;
    p->cmd[4] = p->unkB0 & 0x7F;
    p->len = 5;
    p->unkA4 = 0;
    p->unkA8 = 0;
    r = fn_8010CB54(arg0, arg1, 0);
    if (r == -1) {
        return 0;
    }
    if (r >= 0) {
        if (fn_800FE4B0(arg0, (s32)p->cmd, p->len, 1) == 0 || fn_800FE4B0(arg0, *(s32 *)((char *)p + 0x80) + 0x200, *(s32 *)((char *)p + 0x14), 1) == 0 || EXIDma(arg0, p->unkB4, 0x200, p->unkA4, (u32)fn_8010C3EC) == 0) {
            *(s32 *)((char *)p + 0xC8) = 0;
            EXIDeselect(arg0);
            EXIUnlock(arg0);
            return -3;
        }
        return 0;
    }
    return r;
}
#pragma scheduling reset
s32 fn_8010CE3C(s32 arg0, void (*arg1)(s32, s32)) {
    S_8010CE3C *p = (S_8010CE3C *)(lbl_801D0ED8 + arg0 * 0x110);
    s32 r;
    p->cmd[0] = 0xF2;
    p->cmd[1] = (p->unkB0 >> 17) & 0x7F;
    p->cmd[2] = p->unkB0 >> 9;
    p->cmd[3] = (p->unkB0 >> 7) & 3;
    p->cmd[4] = p->unkB0 & 0x7F;
    p->len = 5;
    p->unkA4 = 1;
    p->unkA8 = 3;
    r = fn_8010CB54(arg0, 0, arg1);
    if (r == -1) {
        return 0;
    }
    if (r >= 0) {
        if (fn_800FE4B0(arg0, (s32)p->cmd, p->len, 1) == 0 || EXIDma(arg0, p->unkB4, 0x80, p->unkA4, (u32)fn_8010C3EC) == 0) {
            p->unkCC = 0;
            EXIDeselect(arg0);
            EXIUnlock(arg0);
            return -3;
        }
        r = 0;
    }
    return r;
}
#pragma scheduling reset
s32 fn_8010CF58(s32 arg0, s32 arg1, void *arg2) {
    S_8010CF58 *p = (S_8010CF58 *)(lbl_801D0ED8 + arg0 * 0x110);
    s32 r;
    p->cmd[0] = 0xF1;
    p->cmd[1] = ((u32)arg1 >> 17) & 0x7F;
    p->cmd[2] = (u32)arg1 >> 9;
    p->len = 3;
    p->unkA4 = -1;
    p->unkA8 = 3;
    r = fn_8010CB54(arg0, 0);
    if (r == -1) {
        r = 0;
    } else if (r >= 0) {
        if (fn_800FE4B0(arg0, (s32)p->cmd, p->len, 1) == 0) {
            p->unkCC = 0;
            r = -3;
        } else {
            r = 0;
        }
        EXIDeselect(arg0);
        EXIUnlock(arg0);
    }
    return r;
}
#pragma peephole reset
#pragma scheduling reset
void fn_8010D038(void) {
    extern void OSInitAlarm(void);
    extern void OSInitThreadQueue(void *);
    extern void OSRegisterResetFunction(void *);
    extern void fn_8010B7FC(void);
    extern void fn_800F6D70(void *);
    extern void fn_8010D0D4(u32);
    extern char lbl_801A1370[];
    extern char lbl_801D0ED8[];
    char *p = lbl_801D0ED8;
    s32 i;
    if (*(u32 *)(p + 0x10C) == 0 || *(u32 *)(p + 0x21C) == 0) {
        fn_8010B7FC();
        OSInitAlarm();
        for (i = 0; i < 2; i++) {
            *(s32 *)(p + 4) = -3;
            OSInitThreadQueue(p + 0x8C);
            fn_800F6D70(p + 0xE0);
            p += 0x110;
        }
        fn_8010D0D4(0x80000000);
        OSRegisterResetFunction(lbl_801A1370);
    }
}
#pragma scheduling reset
void fn_8010D0D4(void *arg0) {
    char *b = lbl_801D0ED8;
    *(void **)(b + 0x10C) = arg0 ? arg0 : b + 0x220;
    *(void **)(b + 0x21C) = arg0 ? arg0 : b + 0x220;
}

#pragma scheduling on
s32 fn_8010D10C(s32 arg0, void **arg1) {
    s32 ret;
    char *p = lbl_801D0ED8 + arg0 * 0x110;
    s32 en;
    if (arg0 < 0 || arg0 >= 2 || *(u32 *)(p + 0x10C) == 0) {
        return -0x80;
    }
    en = OSDisableInterrupts();
    if (*(s32 *)p == 0) {
        ret = -3;
    } else if (*(s32 *)(p + 4) == -1) {
        ret = -1;
    } else {
        *(s32 *)(p + 4) = -1;
        ret = 0;
        *(s32 *)(p + 0xD0) = 0;
        *arg1 = p;
    }
    OSRestoreInterrupts(en);
    return ret;
}
#pragma scheduling reset
s32 fn_8010D1C4(s32 *arg0, s32 arg1) {
    s32 en = OSDisableInterrupts();
    if (arg0[0] != 0) {
        arg0[1] = arg1;
    } else if (arg0[1] == -1) {
        arg0[1] = arg1;
    }
    OSRestoreInterrupts(en);
    return arg1;
}
#pragma pop
s32 fn_8010D228(s32 arg0) {
    if (arg0 < 0 || arg0 >= 2) {
        return -0x80;
    }
    return *(s32 *)(lbl_801D0ED8 + arg0 * 0x110 + 4);
}

s32 fn_8010D10C(s32, void **);
s32 fn_8010EA1C(void *);
s32 fn_8010EE20(void *);
s32 fn_8010D258(s32 arg0, s32 *arg1, s32 *arg2) {
    s32 pad1[1];
    s32 *cb;
    s32 pad[1];
    u8 *ent;
    u8 *dir;
    u16 i;
    s32 en;
    s32 r;

    r = fn_8010D10C(arg0, (void **)&cb);
    if (r < 0) {
        return r;
    }
    dir = (u8 *)fn_8010EA1C(cb);
    ent = (u8 *)fn_8010EE20(cb);
    if (dir == 0 || ent == 0) {
        s32 *c = cb;
        en = OSDisableInterrupts();
        if (c[0] != 0) {
            c[1] = -6;
        } else if (c[1] == -1) {
            c[1] = -6;
        }
        OSRestoreInterrupts(en);
        return -6;
    }
    if (arg1 != 0) {
        *arg1 = cb[3] * *(u16 *)(dir + 6);
    }
    if (arg2 != 0) {
        *arg2 = 0;
        for (i = 0; i < 0x7F; i++) {
            if (ent[8] == 0xFF) {
                *arg2 += 1;
            }
            ent += 0x40;
        }
    }
    {
        s32 *c = cb;
        en = OSDisableInterrupts();
        if (c[0] != 0) {
            c[1] = 0;
        } else if (c[1] == -1) {
            c[1] = 0;
        }
        OSRestoreInterrupts(en);
    }
    return 0;
}

s32 fn_8010D3A8(s32 arg0, u16 *arg1) {
    s32 *c;
    s32 *q;
    s32 en;
    s32 *d;
    s32 r = fn_8010D10C(arg0, (void **)&c);
    if (r < 0) {
        return r;
    }
    d = *(s32 **)((char *)c + 0x80);
    *arg1 = *(u16 *)((char *)d + 0x24);
    q = c;
    en = OSDisableInterrupts();
    if (*q != 0) {
        q[1] = 0;
    } else if (q[1] == -1) {
        q[1] = 0;
    }
    OSRestoreInterrupts(en);
    return 0;
}

s32 fn_8010D430(s32 arg0, u16 *arg1) {
    s32 *c;
    s32 *q;
    s32 en;
    s32 r = fn_8010D10C(arg0, (void **)&c);
    if (r < 0) {
        return r;
    }
    *arg1 = *(u16 *)((char *)c + 8);
    q = c;
    en = OSDisableInterrupts();
    if (*q != 0) {
        q[1] = 0;
    } else if (q[1] == -1) {
        q[1] = 0;
    }
    OSRestoreInterrupts(en);
    return 0;
}

s32 fn_8010D4B4(s32 arg0, s32 *arg1) {
    s32 *c;
    s32 *q;
    s32 en;
    s32 r = fn_8010D10C(arg0, (void **)&c);
    if (r < 0) {
        return r;
    }
    *arg1 = c[3];
    q = c;
    en = OSDisableInterrupts();
    if (*q != 0) {
        q[1] = 0;
    } else if (q[1] == -1) {
        q[1] = 0;
    }
    OSRestoreInterrupts(en);
    return 0;
}

s32 fn_8010D538(s32 arg0) {
    s32 fn_801107E0(M2C_UNK);
    if ((arg0 == 0) && ((fn_801107E0(0) == -1) || (fn_801107E0(1) == -1))) {
        return 0;
    }
    return 1;
}

u32 fn_8010D588(u32 arg0) {
    u32 res;
    u32 i;
    s32 a;
    s32 b;
    a = 0;
    b = 1;
    res = 0;
    for (i = 0; i < 32; i++) {
        if (i > 15) {
            if (i == 31) {
                res |= arg0 >> 31;
            } else {
                res |= (arg0 & (1 << i)) >> b;
                b += 2;
            }
        } else {
            res |= (arg0 & (1 << i)) << ((31 - i) - a);
            a++;
        }
    }
    return res;
}

s32 fn_8010D6F4(s32 arg0, u32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    extern s32 EXISelect(s32, s32, s32);
    extern void *memset(void *, s32, u32);
    u8 cmd[5];
    char *p = lbl_801D0ED8 + arg0 * 0x110;
    s32 err;

    if (!EXISelect(arg0, 0, 4)) {
        return -3;
    }
    arg1 &= 0xFFFFF000;
    memset(cmd, 0, 5);
    cmd[0] = 0x52;
    if (arg4 == 0) {
        cmd[1] = (arg1 >> 29) & 3;
        cmd[2] = arg1 >> 21;
        cmd[3] = (arg1 >> 19) & 3;
        cmd[4] = (arg1 >> 12) & 0x7F;
    } else {
        cmd[1] = arg1 >> 24;
        cmd[2] = arg1 >> 16;
    }
    err = !fn_800FE4B0(arg0, (s32)cmd, 5, 1);
    err |= !fn_800FE4B0(arg0, *(s32 *)(p + 0x80) + 0x200, *(s32 *)(p + 0x14), 1);
    err |= !fn_800FE4B0(arg0, arg2, arg3, 0);
    err |= !EXIDeselect(arg0);
    if (err) {
        return -3;
    }
    return 0;
}

#pragma scheduling off
s32 fn_8010D838(void) {
    extern void fn_800EEEB0();
    extern s32 fn_800EEEB8(void);
    extern u32 OSGetTick(void);
    u32 sh = 1;
    u32 n = 0;
    s32 r;
    u32 t;
    OSGetTick();
    fn_800EEEB0();
    r = (fn_800EEEB8() & 0x1F) + 1;
    while (r < 4 && n < 10) {
        t = OSGetTick() << sh;
        sh++;
        if (sh > 0x10) {
            sh = 1;
        }
        fn_800EEEB0(t);
        r = (fn_800EEEB8() & 0x1F) + 1;
        n++;
    }
    if (r < 4) {
        r = 4;
    }
    return r;
}
#pragma scheduling reset
s32 fn_8010D8CC(s32 arg0, u32 *arg1) {
    extern void fn_800EEEB0();
    extern s32 fn_800EEEB8(u32);
    extern u32 OSGetTick(void);
    extern s32 fn_8010D838(void);
    extern s32 fn_8010D6F4(s32, u32, u32 *, s32, s32);
    extern void DCFlushRange(void *, u32);
    extern void DCInvalidateRange(void *, u32);
    extern void fn_8010B8B4(void *, void *, s32);
    extern void fn_8010E408(u32);
    extern void fn_8010E478(char *);
    extern char lbl_801A1380[];
    u32 a, b, c, d, e;
    u32 w[21];
    u32 lo[22];
    u32 k;
    u32 n;
    s32 len2;
    s32 len;
    u32 r;
    u32 key;
    char *p;
    u32 *q;
    u32 *d30;
    u32 *blk;
    u32 *buf;
    u32 *buf2;
    p = lbl_801D0ED8 + arg0 * 0x110;
    q = (u32 *)p;
    d30 = (u32 *)(p + 0x30);
    blk = *(u32 **)(p + 0x80);
    buf = (u32 *)(((u32)blk + 0x2F) & ~0x1F);
    buf2 = buf + 8;
    OSGetTick();
    fn_800EEEB0();
    key = 0x7FEC8000;
    key |= fn_800EEEB8(0x7FED0000);
    key &= 0xFFFFF000;
    len = fn_8010D838();
    if (fn_8010D6F4(arg0, key, w, len, 0) < 0) {
        return -3;
    }
    n = len * 8 + 1;
    for (k = 0; k < n; k++) {
        key = (key >> 1) | ((~(key ^ (key >> 7) ^ (key >> 15) ^ (key >> 23)) << 30) & 0x40000000);
    }
    q[10] = key | (~(key ^ (key >> 7) ^ (key >> 15) ^ (key >> 23)) << 31);
    q[10] = fn_8010D588(q[10]);
    len2 = fn_8010D838();
    if (fn_8010D6F4(arg0, 0, w, len2 + 0x14, 1) < 0) {
        return -3;
    }
    r = q[10];
    a = w[0] ^ r;
    for (k = 0; k < 32; k++) {
        r = (r << 1) | ((~(r ^ (r << 7) ^ (r << 15) ^ (r << 23)) >> 30) & 2);
    }
    r = r | (~(r ^ (r << 7) ^ (r << 15) ^ (r << 23)) >> 31);
    q[10] = r;
    r = q[10];
    b = w[1] ^ r;
    for (k = 0; k < 32; k++) {
        r = (r << 1) | ((~(r ^ (r << 7) ^ (r << 15) ^ (r << 23)) >> 30) & 2);
    }
    r = r | (~(r ^ (r << 7) ^ (r << 15) ^ (r << 23)) >> 31);
    q[10] = r;
    r = q[10];
    c = w[2] ^ r;
    for (k = 0; k < 32; k++) {
        r = (r << 1) | ((~(r ^ (r << 7) ^ (r << 15) ^ (r << 23)) >> 30) & 2);
    }
    r = r | (~(r ^ (r << 7) ^ (r << 15) ^ (r << 23)) >> 31);
    q[10] = r;
    r = q[10];
    d = w[3] ^ r;
    for (k = 0; k < 32; k++) {
        r = (r << 1) | ((~(r ^ (r << 7) ^ (r << 15) ^ (r << 23)) >> 30) & 2);
    }
    r = r | (~(r ^ (r << 7) ^ (r << 15) ^ (r << 23)) >> 31);
    q[10] = r;
    n = len2 * 8;
    r = q[10];
    e = w[4] ^ r;
    for (k = 0; k < n; k++) {
        r = (r << 1) | ((~(r ^ (r << 7) ^ (r << 15) ^ (r << 23)) >> 30) & 2);
    }
    r = r | (~(r ^ (r << 7) ^ (r << 15) ^ (r << 23)) >> 31);
    q[10] = r;
    for (k = 0; k < 33; k++) {
        r = (r << 1) | ((~(r ^ (r << 7) ^ (r << 15) ^ (r << 23)) >> 30) & 2);
    }
    q[10] = r | (~(r ^ (r << 7) ^ (r << 15) ^ (r << 23)) >> 31);
    buf[0] = d;
    buf[1] = e;
    blk[0] = (u32)buf;
    blk[1] = 8;
    blk[3] = (u32)buf2;
    blk[2] = 0;
    DCFlushRange(buf, 8);
    DCInvalidateRange(buf2, 4);
    DCFlushRange(blk, 0x10);
    d30[1] = 0xFF;
    d30[3] = (u32)lbl_801A1380 + 0x80000000;
    d30[4] = 0x160;
    d30[5] = 0;
    d30[9] = 0x10;
    d30[10] = (u32)fn_8010E408;
    d30[11] = 0;
    d30[12] = (u32)fn_8010E478;
    d30[13] = 0;
    fn_8010B8B4(d30, fn_8010E408, 0x10);
    arg1[0] = a;
    arg1[1] = b;
    arg1[2] = c;
    return 0;
}

void fn_8010E408(u32 arg0) {
    char *c = lbl_801D0ED8;
    s32 v;
    if (c + 0x30 == (char *)arg0) {
    } else if (c + 0x140 == (char *)arg0) {
        c = c + 0x110;
    } else {
        c = c + 0x110;
    }
    v = *(s32 *)(c + 0x80);
    fn_8010B7E8(0xFF000000);
    while ((u32)fn_8010B7B0() != 0) {
    }
    fn_8010B7E8(v);
    while ((u32)fn_8010B7B0() != 0) {
    }
}

#pragma scheduling reset
void fn_8010E478(char *arg0) {
    extern void EXIUnlock(s32);
    extern s32 fn_800FEA7C(s32);
    extern s32 fn_8010C5D8(s32, u8 *);
    extern s32 fn_8010D6F4(s32, u32, u8 *, s32, s32);
    extern s32 fn_8010D838(void);
    extern void fn_8011049C(s32, s32);
    u32 chan = 0;
    u32 key;
    char *p = lbl_801D0ED8;
    s32 len;
    s32 res;
    u32 i;
    u32 n;
    u32 r;
    u8 buf[0x44];
    u8 st[0x24];
    if (p + 0x30 != arg0) {
        chan = 1;
        p = lbl_801D0ED8 + 0x110;
        if (lbl_801D0ED8 + 0x140 != arg0) {
            chan = 2;
        }
    }
    key = *(u32 *)(((*(u32 *)(p + 0x80) + 0x2F) & ~0x1F) + 0x20);
    len = fn_8010D838();
    if (fn_8010D6F4(chan, (key ^ *(u32 *)(p + 0x28)) & 0xFFFF0000, buf, len, 1) < 0) {
        EXIUnlock(chan);
        fn_8011049C(chan, -3);
        return;
    }
    r = *(u32 *)(p + 0x28);
    n = (len + *(s32 *)(p + 0x14) + 4) * 8 + 1;
    for (i = 0; i < n; i++) {
        r = (r << 1) | ((~(r ^ (r << 7) ^ (r << 15) ^ (r << 23)) >> 30) & 2);
    }
    r = r | (~(r ^ (r << 7) ^ (r << 15) ^ (r << 23)) >> 31);
    *(u32 *)(p + 0x28) = r;
    if (fn_8010D6F4(chan, ((key << 16) ^ *(u32 *)(p + 0x28)) & 0xFFFF0000, buf, fn_8010D838(), 1) < 0) {
        EXIUnlock(chan);
        fn_8011049C(chan, -3);
        return;
    }
    res = fn_8010C5D8(chan, st);
    if (fn_800FEA7C(chan) == 0) {
        EXIUnlock(chan);
        fn_8011049C(chan, -3);
        return;
    }
    if (res == 0 && !(st[0] & 0x40)) {
        EXIUnlock(chan);
        res = -5;
    }
    fn_8011049C(chan, res);
}
void fn_8010E79C(s32 arg0, s32 arg1) {
    DvdSlot *p = (DvdSlot *)lbl_801D0ED8 + arg0;
    void (*cb)(s32, s32);
    if (arg1 >= 0) {
        p->unkB8 += 0x200;
        p->unkB0 += 0x200;
        p->unkB4 += 0x200;
        if (--p->unkAC > 0) {
            arg1 = fn_8010CD08(arg0, fn_8010E79C);
            if (arg1 >= 0) {
                return;
            }
        }
    }
    if (p->unkD0 == 0) {
        fn_8010D1C4((s32 *)p, arg1);
    }
    cb = p->unkD4;
    if (cb != NULL) {
        p->unkD4 = NULL;
        cb(arg0, arg1);
    }
}
extern s32 fn_8010CD08(s32, void (*)(s32, s32));
extern s32 fn_8010CE3C(s32, void (*)(s32, s32));
void fn_8010E79C(s32 arg0, s32 arg1);
void fn_8010E8DC(s32 arg0, s32 arg1);
s32 fn_8010E878(s32 arg0, s32 arg1, u32 arg2, s32 arg3, void (*arg4)(s32, s32)) {
    DvdSlot *p = (DvdSlot *)lbl_801D0ED8 + arg0;
    if (p->unk0 == 0) {
        return -3;
    }
    p->unkD4 = arg4;
    p->unkAC = arg2 >> 9;
    p->unkB0 = arg1;
    p->unkB4 = arg3;
    return fn_8010CD08(arg0, fn_8010E79C);
}

extern s32 fn_8010CD08(s32, void (*)(s32, s32));
extern s32 fn_8010CE3C(s32, void (*)(s32, s32));
void fn_8010E79C(s32 arg0, s32 arg1);
void fn_8010E8DC(s32 arg0, s32 arg1);
void fn_8010E8DC(s32 arg0, s32 arg1) {
    DvdSlot *p = (DvdSlot *)lbl_801D0ED8 + arg0;
    void (*cb)(s32, s32);
    if (arg1 >= 0) {
        p->unkB8 += 0x80;
        p->unkB0 += 0x80;
        p->unkB4 += 0x80;
        if (--p->unkAC > 0) {
            arg1 = fn_8010CE3C(arg0, fn_8010E8DC);
            if (arg1 >= 0) {
                return;
            }
        }
    }
    if (p->unkD0 == 0) {
        fn_8010D1C4((s32 *)p, arg1);
    }
    cb = p->unkD4;
    if (cb != NULL) {
        p->unkD4 = NULL;
        cb(arg0, arg1);
    }
}

s32 fn_8010E9B8(s32 arg0, s32 arg1, s32 arg2, s32 arg3, void *arg4) {
    DvdSlot *p = (DvdSlot *)lbl_801D0ED8 + arg0;
    if (p->unk0 == 0) {
        return -3;
    }
    p->unkD4 = arg4;
    p->unkAC = (u32)arg2 >> 7;
    p->unkB0 = arg1;
    p->unkB4 = arg3;
    return fn_8010CE3C(arg0, fn_8010E8DC);
}

s32 fn_8010EA1C(void *arg0) {
    return M2C_FIELD(arg0, s32 *, 0x88);
}

#pragma scheduling off
void fn_8010EA24(s32 arg0, s32 arg1) {
    char *c = lbl_801D0ED8 + arg0 * 0x110;
    void (*cb)(s32, s32);
    if (arg1 >= 0) {
        u32 base = *(u32 *)(c + 0x80);
        u32 a = base + 0x6000;
        u32 b = base + 0x8000;
        if (*(u32 *)(c + 0x88) == a) {
            *(u32 *)(c + 0x88) = b;
            memcpy((void *)b, (void *)a, 0x2000);
        } else {
            *(u32 *)(c + 0x88) = a;
            memcpy((void *)a, (void *)b, 0x2000);
        }
    }
    if (*(u32 *)(c + 0xD0) == 0) {
        fn_8010D1C4((s32 *)c, arg1);
    }
    cb = *(void (**)(s32, s32))(c + 0xD8);
    if (cb != 0) {
        *(void **)(c + 0xD8) = 0;
        cb(arg0, arg1);
    }
}
#pragma scheduling reset
void fn_8010EAF8(s32 arg0, s32 arg1) {
    s32 pad[2];
    char *p = lbl_801D0ED8 + arg0 * 0x110;
    s32 r = arg1;
    void (*cb)(s32, s32);
    if (r >= 0) {
        char *end = *(char **)(p + 0x88);
        r = fn_8010E9B8(arg0, *(s32 *)(p + 0xC) * ((u32)(end - *(char **)(p + 0x80)) >> 13), 0x2000, (s32)end, fn_8010EA24);
        if (r >= 0) return;
    }
    if (*(u32 *)(p + 0xD0) == 0) {
        fn_8010D1C4((s32 *)p, r);
    }
    cb = *(void (**)(s32, s32))(p + 0xD8);
    if (cb != 0) {
        *(s32 *)(p + 0xD8) = 0;
        cb(arg0, r);
    }
}

s32 fn_8010EBC0(s32 arg0, u32 arg1, s32 arg2) {
    u8 *p = (u8 *)lbl_801D0ED8 + arg0 * 0x110;
    u16 *q;
    u16 cur;
    u16 first;
    u16 prev;
    u16 cnt;

    if (*(s32 *)p == 0) {
        return -3;
    }
    if ((q = *(u16 **)(p + 0x88))[3] < arg1) {
        return -9;
    }
    q[3] -= arg1;
    first = 0xFFFF;
    cur = q[4];
    for (cnt = 0; arg1 != 0; ) {
        u16 n = *(u16 *)(p + 0x10);
        cnt++;
        if (n - 5 < cnt) {
            return -6;
        }
        cur++;
        if (cur < 5 || cur >= n) {
            cur = 5;
        }
        if (q[cur] == 0) {
            if (first == 0xFFFF) {
                first = cur;
            } else {
                q[prev] = cur;
            }
            q[cur] = 0xFFFF;
            prev = cur;
            arg1--;
        }
    }
    q[4] = cur;
    *(u16 *)(p + 0xBE) = first;
    return fn_8010ED74(arg0, (char *)q, arg2);
}

extern s32 fn_8010ED74(s32, char *, s32);
s32 fn_8010ECD8(s32 arg0, u16 arg1, void (*arg2)(s32, s32)) {
    u8 *q;
    u16 *e;
    u8 *p;

    p = (u8 *)lbl_801D0ED8 + arg0 * 0x110;
    if (*(s32 *)p == 0) {
        return -3;
    }
    q = *(u8 **)(p + 0x88);
    while (arg1 != 0xFFFF) {
        if (arg1 < 5 || arg1 >= *(u16 *)(p + 0x10)) {
            return -6;
        }
        e = (u16 *)q + arg1;
        arg1 = *e;
        *e = 0;
        *(u16 *)(q + 6) += 1;
    }
    return fn_8010ED74(arg0, (char *)q, (s32)arg2);
}

#pragma scheduling on
s32 fn_8010ED74(s32 arg0, char *arg1, s32 arg2) {
    char *p;
    u16 *cnt = (u16 *)(arg1 + 4);
    *cnt += 1;
    p = lbl_801D0ED8 + arg0 * 0x110;
    fn_8010F084(arg1 + 4, 0x1FFC, arg1, arg1 + 2);
    fn_800F7D94(arg1, 0x2000);
    *(s32 *)(p + 0xD8) = arg2;
    return fn_8010CF58(arg0, *(s32 *)(p + 0xC) * ((u32)(arg1 - *(char **)(p + 0x80)) >> 13), fn_8010EAF8);
}
#pragma scheduling reset
s32 fn_8010EE20(void *arg0) {
    return M2C_FIELD(arg0, s32 *, 0x84);
}

extern void fn_8010F084(void *, s32, void *, void *);
extern void fn_800F7D94(void *, s32);
extern s32 fn_8010CF58(s32, s32, void *);
extern s32 fn_8010E9B8(s32, s32, s32, s32, void *);
#pragma scheduling on
void fn_8010EE28(s32 arg0, s32 arg1) {
    char *p = lbl_801D0ED8 + arg0 * 0x110;
    void (*cb)(s32, s32);
    if (arg1 >= 0) {
        char *base = *(char **)(p + 0x80);
        char *a = base + 0x2000;
        char *b = base + 0x4000;
        if (*(char **)(p + 0x84) == a) {
            *(char **)(p + 0x84) = b;
            memcpy(b, a, 0x2000);
        } else {
            *(char **)(p + 0x84) = a;
            memcpy(a, b, 0x2000);
        }
    }
    if (*(u32 *)(p + 0xD0) == 0) {
        fn_8010D1C4((s32 *)p, arg1);
    }
    cb = *(void (**)(s32, s32))(p + 0xD8);
    if (cb != 0) {
        *(s32 *)(p + 0xD8) = 0;
        cb(arg0, arg1);
    }
}
#pragma scheduling reset
void fn_8010EEF8(s32 arg0, s32 arg1) {
    char *p = lbl_801D0ED8 + arg0 * 0x110;
    void (*cb)(s32, s32);
    s32 r = arg1;
    s32 pad[2];
    if (r < 0 || (r = fn_8010E9B8(arg0, *(s32 *)(p + 0xC) * ((u32)(*(char **)(p + 0x84) - *(char **)(p + 0x80)) >> 13), 0x2000, *(s32 *)(p + 0x84), fn_8010EE28)) < 0) {
        if (*(u32 *)(p + 0xD0) == 0) {
            fn_8010D1C4((s32 *)p, r);
        }
        cb = *(void (**)(s32, s32))(p + 0xD8);
        if (cb != 0) {
            *(s32 *)(p + 0xD8) = 0;
            cb(arg0, r);
        }
    }
}

#pragma scheduling off
s32 fn_8010EFC0(s32 arg0, s32 arg1) {
    char *q;
    char *p;
    char *b;
    s32 pad[2];
    p = lbl_801D0ED8 + arg0 * 0x110;
    if (*(s32 *)p == 0) {
        return -3;
    }
    q = *(char **)(p + 0x84);
    *(s16 *)(q + 0x1FFA) += 1;
    b = q + 0x1FC0;
    fn_8010F084(q, 0x1FFC, b + 0x3C, b + 0x3E);
    fn_800F7D94(q, 0x2000);
    *(s32 *)(p + 0xD8) = arg1;
    return fn_8010CF58(arg0, *(s32 *)(p + 0xC) * ((u32)(q - *(char **)(p + 0x80)) >> 13), fn_8010EEF8);
}
#pragma scheduling reset
void fn_8010F084(void *p0, s32 arg1, void *p2, void *p3) {
    u16 *arg0 = p0;
    u16 *arg2 = p2;
    u16 *arg3 = p3;
    *arg3 = 0;
    for (arg1 /= 2, *arg2 = 0; arg1 > 0; arg1--) {
        *arg2 += *arg0;
        *arg3 += ~*arg0;
        arg0++;
    }
    if (*arg2 == 0xFFFF) {
        *arg2 = 0;
    }
    if (*arg3 == 0xFFFF) {
        *arg3 = 0;
    }
}

s32 fn_8010F234(char *arg0) {
    u16 *f;
    u16 sum, inv;
    s32 length;
    u8 *pw;
    u64 s;
    s32 slot, i;
    u16 *blk = *(u16 **)(arg0 + 0x80);
    u8 *cp;
    if (blk[0x10] != 0 || blk[0x11] != *(u16 *)(arg0 + 8)) {
        return -6;
    }
    f = blk;
    length = 0x1FC;
    length /= 2;
    inv = 0;
    sum = 0;
    for (; length > 0; length--) {
        sum += *f;
        inv += (u16)~*f;
        f++;
    }
    if (sum == 0xFFFF) sum = 0;
    if (inv == 0xFFFF) inv = 0;
    if (blk[0xFE] != sum || blk[0xFF] != inv) {
        return -6;
    }
    if (blk[0x12] != fn_800F919C()) {
        return -0xD;
    }
    s = ((u64)*(u32 *)((u8 *)blk + 0xC) << 32) | *(u32 *)((u8 *)blk + 0x10);
    slot = (arg0 - lbl_801D0ED8) / 0x110;
    pw = (u8 *)fn_800FBCB4() + slot * 0xC;
    cp = (u8 *)blk;
    for (i = 0; i < 0xC; i++) {
        s = (s * 0x41C64E6DULL + 0x3039) >> 16;
        if (*cp != (u8)(s + *pw)) {
            fn_800FC03C(0);
            return -6;
        }
        s = ((s * 0x41C64E6DULL + 0x3039) >> 16) & 0x7FFF;
        pw++;
        cp++;
    }
    fn_800FC03C(0);
    return 0;
}

static inline void fn_8010F4B8_sum(u16 *p, s32 len, u16 *s1, u16 *s2) {
    u16 a = 0;
    u16 b = 0;
    for (len /= 2; len > 0; len--) {
        a += *p;
        b += ~*p;
        p++;
    }
    if (a == 0xFFFF) {
        a = 0;
    }
    if (b == 0xFFFF) {
        b = 0;
    }
    *s1 = a;
    *s2 = b;
}

s32 fn_8010F4B8(void *arg0, s32 *arg1) {
    char *base = (char *)arg0;
    u16 *blk[2];
    u16 *dir[2];
    u16 **pb = blk;
    u16 **pd = dir;
    s32 bad = 0;
    s32 cur = 0;
    s32 i;
    for (i = 0; i < 2; i++, pb++, pd++) {
        u16 *w;
        u16 a, b;
        s32 n;
        *pb = (u16 *)(*(char **)(base + 0x80) + ((i + 1) << 13));
        *pd = (u16 *)((char *)*pb + 0x1FC0);
        w = *pb;
        a = 0;
        b = 0;
        n = 0x1FFC;
        n /= 2;
        for (; n > 0; n--) {
            a += *w;
            b += ~*w;
            w++;
        }
        if (a == 0xFFFF) {
            a = 0;
        }
        if (b == 0xFFFF) {
            b = 0;
        }
        if (a != (*pd)[0x3C / 2] || b != (*pd)[0x3E / 2]) {
            *(u16 **)(base + 0x84) = 0;
            cur = i;
            bad++;
        }
    }
    if (bad == 0) {
        if (*(u16 **)(base + 0x84) == 0) {
            if ((s16)dir[0][0x3A / 2] - (s16)dir[1][0x3A / 2] < 0) {
                cur = 0;
            } else {
                cur = 1;
            }
            *(u16 **)(base + 0x84) = blk[cur];
            memcpy(blk[cur], blk[cur ^ 1], 0x2000);
        } else {
            cur = (*(u16 **)(base + 0x84) == blk[0]) ? 0 : 1;
        }
    }
    if (arg1 != 0) {
        *arg1 = cur;
    }
    return bad;
}

s32 fn_8010F6F8(u8 *arg0, s32 *arg1) {
    u8 *bufs[2];
    s32 i;
    s32 bad = 0;
    s32 idx = 0;
    for (i = 0; i < 2; i++) {
        u8 *p = *(u8 **)(arg0 + 0x80) + ((i + 3) << 13);
        u16 *f = (u16 *)(p + 4);
        u16 sum, inv;
        s32 length;
        bufs[i] = p;
        length = 0x1FFC;
        length /= 2;
        inv = 0;
        sum = 0;
        for (; length > 0; length--) {
            sum += *f;
            inv += (u16)~*f;
            f++;
        }
        if (sum == 0xFFFF) sum = 0;
        if (inv == 0xFFFF) inv = 0;
        if (*(u16 *)p != sum || *(u16 *)(p + 2) != inv) {
            *(u8 **)(arg0 + 0x88) = 0;
            idx = i;
            bad++;
        } else {
            u16 cnt = 0;
            u16 k;
            for (k = 5; k < *(u16 *)(arg0 + 0x10); k++) {
                if (*(u16 *)(p + 0xA + (k - 5) * 2) == 0) cnt++;
            }
            if (cnt != *(u16 *)(p + 6)) {
                *(u8 **)(arg0 + 0x88) = 0;
                idx = i;
                bad++;
            }
        }
    }
    if (bad == 0) {
        u8 *cur = *(u8 **)(arg0 + 0x88);
        if (cur == 0) {
            if (*(s16 *)(bufs[0] + 4) - *(s16 *)(bufs[1] + 4) < 0) idx = 0;
            else idx = 1;
            *(u8 **)(arg0 + 0x88) = bufs[idx];
            memcpy(bufs[idx], bufs[idx ^ 1], 0x2000);
        } else {
            idx = (cur == bufs[0]) ? 0 : 1;
        }
    }
    if (arg1 != 0) *arg1 = idx;
    return bad;
}

#pragma peephole on

#pragma peephole off
s32 fn_8010F97C(s32 arg0) {
    s32 fn_8010F234();
    s32 fn_8010F4B8(s32, s32);
    s32 fn_8010F6F8(s32, s32);
    s32 r;
    s32 sum;

    r = fn_8010F234();
    if (r < 0) {
        return r;
    }
    sum = fn_8010F4B8(arg0, 0);
    sum += fn_8010F6F8(arg0, 0);
    switch (sum) {
    case 0:
        return 0;
    case 1:
        return -6;
    default:
        return -6;
    }
}
#pragma peephole on
static inline void fn_8010FA08_sum(u16 *ptr, s32 length, u16 *checksum, u16 *checksum_inv) {
    s32 i;
    length /= 2;
    *checksum = 0;
    *checksum_inv = 0;
    for (i = 0; i < length; i++) {
        *checksum += ptr[i];
        *checksum_inv += ~ptr[i];
    }
    if (*checksum == 0xFFFF) {
        *checksum = 0;
    }
    if (*checksum_inv == 0xFFFF) {
        *checksum_inv = 0;
    }
}
s32 fn_8010FA08(s32 arg0, s32 *arg1, s32 arg2) {
    extern s32 OSDisableInterrupts(void);
    extern void OSRestoreInterrupts(s32);
    u8 *cardv[2];
    u8 *dirs[2];
    u8 *fats[2];
    s32 cur_fat;
    s32 cur_dir;
    s32 fixed = 0;
    s32 updated_dir = 0;
    s32 updated_fat = 0;
    s32 bad;
    u8 *fc;
    s32 r;
    u16 num;
    u16 free_cnt;
    s32 k;
#define card cardv[0]

    if (arg1 != 0) {
        *arg1 = 0;
    }
    r = fn_8010D10C(arg0, (void **)&cardv[0]);
    if (r < 0) {
        return r;
    }
    r = fn_8010F234((char *)card);
    if (r < 0) {
        return fn_8010D1C4((s32 *)card, r);
    }
    bad = fn_8010F4B8(card, &cur_dir);
    bad += fn_8010F6F8(card, &cur_fat);
    if (bad > 1) {
        return fn_8010D1C4((s32 *)card, -6);
    }
    {
        u8 *base = *(u8 **)(card + 0x80);
        dirs[0] = base + 0x2000;
        fats[0] = base + 0x6000;
        dirs[1] = base + 0x4000;
        fats[1] = base + 0x8000;
    }
    switch (bad) {
    case 1:
        if (*(u8 **)(card + 0x84) == 0) {
            *(u8 **)(card + 0x84) = dirs[cur_dir];
            memcpy(dirs[cur_dir], dirs[cur_dir ^ 1], 0x2000);
            updated_dir = 1;
        } else {
            *(u8 **)(card + 0x88) = fats[cur_fat];
            memcpy(fats[cur_fat], fats[cur_fat ^ 1], 0x2000);
            updated_fat = 1;
        }
        break;
    case 0:
        break;
    }
    fc = fats[cur_fat ^ 1];
    memset(fc, 0, 0x2000);
    for (k = 0; k < 127; k++) {
        u8 *ent = *(u8 **)(card + 0x84) + k * 0x40;
        if (ent[0] != 0xFF) {
            u16 b = *(u16 *)(ent + 0x36);
            u16 j = 0;
            while (b != 0xFFFF && j < *(u16 *)(ent + 0x38)) {
                if (b < 5 || b >= *(u16 *)(card + 0x10) || ++*(u16 *)(fc + b * 2) > 1) {
                    return fn_8010D1C4((s32 *)card, -6);
                }
                j++;
                b = *(u16 *)(*(u8 **)(card + 0x88) + b * 2);
            }
            if (j != *(u16 *)(ent + 0x38) || b != 0xFFFF) {
                return fn_8010D1C4((s32 *)card, -6);
            }
        }
    }
    free_cnt = 0;
    for (num = 5; num < *(u16 *)(card + 0x10); num++) {
        u16 *fp = (u16 *)(*(u8 **)(card + 0x88) + num * 2);
        u16 v = *fp;
        if (*(u16 *)(fc + num * 2) == 0) {
            if (v != 0) {
                *fp = 0;
                fixed = 1;
            }
            free_cnt++;
        } else if ((v < 5 || v >= *(u16 *)(card + 0x10)) && v != 0xFFFF) {
            return fn_8010D1C4((s32 *)card, -6);
        }
    }
    {
        u16 *fat = (u16 *)*(u8 **)(card + 0x88);
        if (free_cnt != fat[3]) {
            fat[3] = free_cnt;
            fixed = 1;
        }
    }
    if (fixed != 0) {
        u16 *fat = (u16 *)*(u8 **)(card + 0x88);
        u16 *w = fat + 2;
        s32 len = 0x1FFC;
        s32 i;
        len /= 2;
        fat[1] = 0;
        fat[0] = 0;
        for (i = 0; i < len; i++) {
            fat[0] += w[i];
            fat[1] += ~w[i];
        }
        if (fat[0] == 0xFFFF) {
            fat[0] = 0;
        }
        if (fat[1] == 0xFFFF) {
            fat[1] = 0;
        }
    }
    memcpy(fats[cur_fat ^ 1], fats[cur_fat], 0x2000);
    if (updated_dir != 0) {
        if (arg1 != 0) {
            *arg1 = 0x2000;
        }
        return fn_8010EFC0(arg0, arg2);
    }
    if ((updated_fat | fixed) != 0) {
        if (arg1 != 0) {
            *arg1 = 0x2000;
        }
        return fn_8010ED74(arg0, *(char **)(card + 0x88), arg2);
    }
    fn_8010D1C4((s32 *)card, 0);
    if (arg2 != 0) {
        s32 en = OSDisableInterrupts();
        ((void (*)(s32, s32))arg2)(arg0, 0);
        OSRestoreInterrupts(en);
    }
    return 0;
#undef card
}

void fn_8010FF98(s32 a, s32 b) {
    void fn_8010FA08(s32, void *, s32);
    s32 sp10;
    fn_8010FA08(a, &sp10, b);
}

s32 fn_8010FFC0(s32 a) {
    s32 fn_800FEA7C(s32);
    if (*(u8 *)0x800030E3 & 0x80) {
        return 0;
    }
    return fn_800FEA7C(a);
}

s32 fn_8010FFF8(s32 arg0) {
    extern u16 lbl_801FEF98;
    extern u32 lbl_801A14E0[];
    extern u32 lbl_801A1500[];
    extern s32 fn_8010D8CC(s32, void *);
    extern void fn_8011049C(s32, s32);
    extern void fn_80110744(s32, s32);
    char *p = lbl_801D0ED8 + arg0 * 0x110;
    s32 r;
    s32 sp18;
    u8 sp14;
    s32 i;
    u16 w;
    u8 sum;
    u8 *d;
    u8 *buf;

    if (*(s32 *)(p + 0x24) == 0) {
        if (fn_800FF680(arg0, 0, &sp18) == 0) {
            r = -3;
        } else if ((sp18 == 0x80000004 && lbl_801FEF98 != 0xFFFF) || ((sp18 & 0xFFFF0000) == 0 && (sp18 & 3) == 0)) {
            r = 0;
        } else {
            r = -2;
        }
        if (r < 0) goto fail;
        *(s32 *)(p + 0x108) = sp18;
        *(u16 *)(p + 8) = sp18 & 0xFC;
        switch (*(u16 *)(p + 8)) {
        case 4: case 8: case 0x10: case 0x20: case 0x40: case 0x80:
            break;
        default:
            r = -2;
            goto fail;
        }
        *(u32 *)(p + 0xC) = *(u32 *)((char *)lbl_801A14E0 + (((u32)sp18 >> 9) & 0x1C));
        if (*(s32 *)(p + 0xC) == 0) {
            r = -2;
            goto fail;
        }
        *(u16 *)(p + 0x10) = (s32)((s32)(*(u16 *)(p + 8) << 20) / 8) / *(s32 *)(p + 0xC);
        if (*(u16 *)(p + 0x10) < 8) {
            r = -2;
            goto fail;
        }
        *(u32 *)(p + 0x14) = *(u32 *)((char *)lbl_801A1500 + (((u32)sp18 >> 6) & 0x1C));
        r = fn_8010C6C8(arg0);
        if (r < 0) goto fail;
        r = fn_8010C5D8(arg0, (s32 *)&sp14);
        if (r < 0) goto fail;
        if (fn_800FEA7C(arg0) == 0) {
            r = -3;
            goto fail;
        }
        if (!(sp14 & 0x40)) {
            r = fn_8010D8CC(arg0, p + 0x18);
            if (r < 0) goto fail;
            buf = (u8 *)fn_800FBCB4();
            d = buf + arg0 * 0xC;
            sum = 0;
            for (i = 0; i < 12; i++) {
                *d++ = p[0x18 + i];
                sum += p[0x18 + i];
            }
            buf[arg0 + 0x26] = ~sum;
            fn_800FC03C(1);
            return r;
        }
        *(s32 *)(p + 0x24) = 1;
        buf = (u8 *)fn_800FBCB4();
        d = buf + arg0 * 0xC;
        sum = 0;
        for (i = 0; i < 12; i++) {
            sum += *d++;
        }
        fn_800FC03C(0);
        if (buf[arg0 + 0x26] != (u8)~sum) {
            r = -5;
            goto fail;
        }
    }
    if (*(s32 *)(p + 0x24) == 1) {
        if (*(s32 *)(p + 0x108) == 0x80000004) {
            w = *(u16 *)((u8 *)fn_800FBCB4() + arg0 * 0xC);
            fn_800FC03C(0);
            if (lbl_801FEF98 != 0xFFFF && w != lbl_801FEF98) {
                r = -2;
                goto fail;
            }
        }
        *(s32 *)(p + 0x24) = 2;
        r = fn_8010C518(arg0, 1);
        if (r < 0) goto fail;
        fn_800FE88C(arg0, (u32)fn_8010C2D4);
        EXIUnlock(arg0);
        DCInvalidateRange(*(void **)(p + 0x80), 0xA000);
    }
    i = *(s32 *)(p + 0x24) - 2;
    r = fn_8010E878(arg0, *(s32 *)(p + 0xC) * i, 0x2000, *(s32 *)(p + 0x80) + (i << 13), (void *)fn_8011049C);
    if (r < 0) {
        fn_8010D1C4((s32 *)p, r);
    }
    return r;
fail:
    EXIUnlock(arg0);
    fn_80110744(arg0, r);
    return r;
}

s32 fn_8010FFF8(s32);
void fn_80110744(s32, s32);
#pragma scheduling on
#pragma peephole off
void fn_8011049C(s32 arg0, s32 arg1) {
    char *p = lbl_801D0ED8 + arg0 * 0x110;
    void (*cb)(s32, s32);
    s32 t;

    switch (arg1) {
    case 0:
        t = *(s32 *)(p + 0x24) + 1;
        *(s32 *)(p + 0x24) = t;
        if (t < 7) {
            arg1 = fn_8010FFF8(arg0);
            if (arg1 >= 0) {
                return;
            }
        } else {
            arg1 = fn_8010F97C((s32)p);
        }
        break;
    case 1:
        arg1 = fn_8010FFF8(arg0);
        if (arg1 >= 0) {
            return;
        }
        break;
    case -3:
    case -5:
        fn_80110744(arg0, arg1);
        break;
    }
    cb = *(void (**)(s32, s32))(p + 0xD0);
    *(s32 *)(p + 0xD0) = 0;
    fn_8010D1C4((s32 *)p, arg1);
    cb(arg0, arg1);
}
#pragma peephole reset
#pragma scheduling reset
extern s32 fn_800FF640(s32);
extern void fn_8011049C();
extern void fn_8010C1FC();
s32 fn_801105A4(s32 arg0, s32 arg1, s32 arg2, void *arg3) {
    char *p;
    s32 en;
    if (arg0 < 0 || arg0 >= 2) {
        return -0x80;
    }
    if (*(u8 *)0x800030E3 & 0x80) {
        return -3;
    }
    p = lbl_801D0ED8 + arg0 * 0x110;
    en = OSDisableInterrupts();
    if (*(s32 *)(p + 4) == -1) {
        OSRestoreInterrupts(en);
        return -1;
    }
    if (*(s32 *)p == 0 && (fn_800FF640(arg0) & 8)) {
        OSRestoreInterrupts(en);
        return -2;
    }
    *(s32 *)(p + 4) = -1;
    *(s32 *)(p + 0x80) = arg1;
    *(s32 *)(p + 0xC4) = arg2;
    *(void **)(p + 0xD0) = arg3 != 0 ? arg3 : (void *)fn_8010C1F8;
    *(s32 *)(p + 0xCC) = 0;
    if (*(s32 *)p == 0 && fn_800FEBB0(arg0, (s32)fn_8010C1FC) == 0) {
        *(s32 *)(p + 4) = -3;
        OSRestoreInterrupts(en);
        return -3;
    }
    arg3 = 0;
    *(s32 *)(p + 0x24) = (s32)arg3;
    *(s32 *)p = 1;
    fn_800FE88C(arg0, 0);
    fn_800F7034(p + 0xE0);
    *(s32 *)(p + 0x84) = (s32)arg3;
    *(s32 *)(p + 0x88) = (s32)arg3;
    OSRestoreInterrupts(en);
    *(void **)(p + 0xDC) = (void *)fn_8011049C;
    if (EXILock(arg0, 0, (u32)fn_8010C494) == 0) {
        return 0;
    }
    *(s32 *)(p + 0xDC) = (s32)arg3;
    return fn_8010FFF8(arg0);
}

extern char lbl_801D0ED8[];
void fn_800F7034(void *);
#pragma peephole reset
void fn_80110744(s32 arg0, s32 arg1) {
    s32 *p = (s32 *)(lbl_801D0ED8 + arg0 * 0x110);
    s32 en = OSDisableInterrupts();
    if (p[0] != 0) {
        fn_800FE88C(arg0, 0);
        fn_800FECBC(arg0);
        fn_800F7034((char *)p + 0xE0);
        p[0] = 0;
        p[1] = arg1;
        p[9] = 0;
    }
    OSRestoreInterrupts(en);
}
#pragma peephole off
s32 fn_801107E0(s32 arg0) {
    void *tmp;
    s32 en;
    char *p;
    s32 r = fn_8010D10C(arg0, &tmp);
    if (r < 0) {
        return r;
    }
    p = lbl_801D0ED8 + arg0 * 0x110;
    en = OSDisableInterrupts();
    if (*(s32 *)p != 0) {
        fn_800FE88C(arg0, 0);
        fn_800FECBC(arg0);
        fn_800F7034(p + 0xE0);
        *(s32 *)p = 0;
        *(s32 *)(p + 4) = -3;
        *(s32 *)(p + 0x24) = 0;
    }
    OSRestoreInterrupts(en);
    return 0;
}
#pragma peephole off
void fn_8011088C(s32 id, s32 r) {
    char *p = lbl_801D0ED8 + id * 0x110;
    void (*cb)(s32, s32);
    s32 n;
    if (r >= 0) {
        *(s32 *)(p + 0x24) = *(s32 *)(p + 0x24) + 1;
        n = *(s32 *)(p + 0x24);
        if (n < 5) {
            r = fn_8010CF58(id, *(s32 *)(p + 0xC) * n, fn_8011088C);
            if (r >= 0) {
                return;
            }
        } else if (n < 10) {
            s32 k = n - 5;
            r = fn_8010E9B8(id, *(s32 *)(p + 0xC) * k, 0x2000, *(s32 *)(p + 0x80) + (k << 13), fn_8011088C);
            if (r >= 0) {
                return;
            }
        } else {
            *(s32 *)(p + 0x84) = *(s32 *)(p + 0x80) + 0x2000;
            memcpy(*(void **)(p + 0x84), *(char **)(p + 0x80) + 0x4000, 0x2000);
            *(s32 *)(p + 0x88) = *(s32 *)(p + 0x80) + 0x6000;
            memcpy(*(void **)(p + 0x88), *(char **)(p + 0x80) + 0x8000, 0x2000);
        }
    }
    cb = *(void (**)(s32, s32))(p + 0xD0);
    *(s32 *)(p + 0xD0) = 0;
    fn_8010D1C4((s32 *)p, r);
    cb(id, r);
}
s32 fn_801109D0(s32 chan, s16 arg1, void *cb) {
    extern s32 fn_8010D10C(void *);
    extern void fn_8010D1C4(void *, s32);
    extern void *fn_800FBCB4(void);
    extern void fn_800FC03C(int);
    extern void fn_8010F084(void *, int, void *, void *);
    extern void fn_800F7D94(void *, int, void *);
    extern s32 fn_8010CF58(s32, s32, void *, void *);
    extern void fn_8010C1F8(void);
    extern void fn_8011088C(void);
    extern void *memset(void *, int, u32);
    extern void *__OSLockSram(void);
    extern void __OSUnlockSram(int);
    extern s64 OSGetTime(void);
    char *card;
    char *id;
    char *work;
    u8 *flash;
    u16 enc;
    u64 rnd;
    s64 t;
    s16 i;
    s32 ret;
    s32 res;
    char *sram;

    res = fn_8010D10C(&card);
    if (res < 0) {
        return res;
    }
    id = *(char **)(card + 0x80);
    memset(id, 0xFF, 0x2000);
    enc = *(u16 *)0xCC00206E;
    *(s16 *)(id + 0x24) = arg1;
    sram = __OSLockSram();
    *(u32 *)(id + 0x14) = *(u32 *)(sram + 0xC);
    *(u32 *)(id + 0x18) = *(u8 *)(sram + 0x12);
    __OSUnlockSram(0);
    t = OSGetTime();
    rnd = t;
    flash = (u8 *)fn_800FBCB4() + chan * 12;
    for (i = 0; i < 12; i++) {
        rnd = (rnd * 0x41C64E6DULL + 0x3039) >> 16;
        id[i] = flash[i] + (u8)rnd;
        rnd = ((rnd * 0x41C64E6DULL + 0x3039) >> 16) & 0x7FFF;
    }
    fn_800FC03C(0);
    *(u32 *)(id + 0x1C) = enc;
    *(u32 *)(id + 0x10) = (u32)t;
    *(u32 *)(id + 0xC) = (u32)(t >> 32);
    *(s16 *)(id + 0x20) = 0;
    *(u16 *)(id + 0x22) = *(u16 *)(card + 8);
    fn_8010F084(id, 0x1FC, id + 0x1FC, id + 0x1FE);
    for (i = 0; i < 2; i++) {
        work = *(char **)(card + 0x80) + ((i + 1) << 13);
        memset(work, 0xFF, 0x2000);
        *(s16 *)(work + 0x1FFA) = i;
        fn_8010F084(work, 0x1FFC, work + 0x1FFC, work + 0x1FFE);
    }
    for (i = 0; i < 2; i++) {
        work = *(char **)(card + 0x80) + ((i + 3) << 13);
        memset(work, 0, 0x2000);
        *(s16 *)(work + 4) = i;
        *(s16 *)(work + 6) = *(u16 *)(card + 0x10) - 5;
        *(s16 *)(work + 8) = 4;
        fn_8010F084(work + 4, 0x1FFC, work, work + 2);
    }
    *(void **)(card + 0xD0) = cb ? cb : (void *)fn_8010C1F8;
    fn_800F7D94(*(void **)(card + 0x80), -0x6000 + 0x10000, card);
    *(s32 *)(card + 0x24) = 0;
    ret = fn_8010CF58(chan, *(s32 *)(card + 0xC) * *(s32 *)(card + 0x24), (void *)fn_8011088C, card);
    if (ret < 0) {
        fn_8010D1C4(card, ret);
    }
    return ret;
}

#pragma peephole reset
void fn_80111028(s32 arg0, s32 arg1) {
    s32 fn_800F919C();
    M2C_UNK fn_801109D0(s32, s32, s32);
    fn_801109D0(arg0, fn_800F919C(), arg1);
}
#pragma peephole on
s32 fn_80111070(s32 arg0, s8 *arg1) {
    s8 *p = (s8 *)(arg0 + 8);
    s8 a;
    s8 b;
    s32 i = 0x20;
    while (--i >= 0) {
        a = *p++;
        b = *arg1++;
        if (a != b) {
            return 0;
        }
        if (b == 0) {
            return 1;
        }
    }
    if (*arg1 == 0) {
        return 1;
    }
    return 0;
}
static inline s32 fn_801112F0_chk(u8 *cb, u8 *q) {
    extern char lbl_801D10F8[];
    s32 fn_800ED080(u8 *, u8 *, s32);
    if (*q == 0xFF) {
        return -4;
    }
    if (*(char **)(cb + 0x10C) == lbl_801D10F8
        || (fn_800ED080(q, *(u8 **)(cb + 0x10C), 4) == 0
            && fn_800ED080(q + 4, *(u8 **)(cb + 0x10C) + 4, 2) == 0)) {
        return 0;
    }
    return -0xA;
}
#pragma push
#pragma peephole on
s32 fn_801110D8(u8 *arg0, u8 *arg1) {
    extern char lbl_801D10F8[];
    s32 fn_800ED080(u8 *, u8 *, s32);
    u8 *a = arg0 + 0;
    if (*arg1 == 0xFF) {
        return -4;
    }
    if (*(char **)(a + 0x10C) == lbl_801D10F8
        || (fn_800ED080(arg1 + 0, *(u8 **)(a + 0x10C), 4) == 0
            && fn_800ED080(arg1 + 4, *(u8 **)(a + 0x10C) + 4, 2) == 0)) {
        return 0;
    }
    return -0xA;
}
#pragma pop
s32 fn_80111170(void *arg0) {
    if ((u8) M2C_FIELD(arg0, u8 *, 0) == 0xFF) {
        return -4;
    }
    if (M2C_FIELD(arg0, u8 *, 0x34) & 4) {
        return 0;
    }
    return -0xA;
}

s32 fn_801111A0(void *a0, s32 a1, s32 *arg2) {
    extern char lbl_801D10F8[];
    s32 fn_8010EE20(u8 *);
    s32 fn_800ED080(u8 *, u8 *, s32);
    u8 *arg0 = a0;
    s8 *arg1 = (s8 *)a1;
    u8 *p;
    s32 i;
    s32 r;

    if (*(s32 *)arg0 == 0) {
        return -3;
    }
    p = (u8 *)fn_8010EE20(arg0);
    for (i = 0; i < 0x7F; i++, p += 0x40) {
        if (*p == 0xFF) {
            r = -4;
        } else if (*(char **)(arg0 + 0x10C) == lbl_801D10F8
                   || (fn_800ED080(p, *(u8 **)(arg0 + 0x10C), 4) == 0
                       && fn_800ED080(p + 4, *(u8 **)(arg0 + 0x10C) + 4, 2) == 0)) {
            r = 0;
        } else {
            r = -0xA;
        }
        if (r >= 0) {
            s8 *a = (s8 *)(p + 8);
            s8 *b = arg1;
            s32 n = 0x20;
            s32 eq;
            while (--n >= 0) {
                s8 x = *a++;
                s8 y = *b++;
                if (x != y) { eq = 0; goto done; }
                if (y == 0) { eq = 1; goto done; }
            }
            eq = (*b == 0) ? 1 : 0;
done:
            if (eq != 0) {
                *arg2 = i;
                return 0;
            }
        }
    }
    return -4;
}

void fn_801112F0(s32 arg0, s32 arg1, s32 *arg2) {
    extern char lbl_801D10F8[];
    u8 *p;
    u8 *cb;
    s32 res;
    s32 idx;
    s32 i;
    u8 *sp14;
    s32 r;
    arg2[0] = -1;
    if (fn_8010D10C(arg0, (void **)&sp14) < 0) {
        return;
    }
    cb = sp14;
    if (*(s32 *)cb == 0) {
        res = -3;
    } else {
        p = (u8 *)fn_8010EE20(cb);
        i = 0;
        for (; i < 0x7F; i++, p += 0x40) {
            u8 *q = p;
            if (*q == 0xFF) {
                r = -4;
            } else if (*(char **)(cb + 0x10C) == lbl_801D10F8
                       || (fn_800ED080(q, *(u8 **)(cb + 0x10C), 4) == 0
                           && fn_800ED080(q + 4, *(u8 **)(cb + 0x10C) + 4, 2) == 0)) {
                r = 0;
            } else {
                r = -0xA;
            }
            if (r >= 0 && fn_80111070((s32)p, (s8 *)arg1) != 0) {
                idx = i;
                res = 0;
                goto done;
            }
        }
        res = -4;
    }
done:
    if (res >= 0) {
        u8 *e = (u8 *)fn_8010EE20(sp14) + (idx << 6);
        u32 v = *(u16 *)(e + 0x36);
        if (v < 5 || v >= *(u16 *)(sp14 + 0x10)) {
            res = -6;
        } else {
            arg2[0] = arg0;
            arg2[1] = idx;
            arg2[2] = 0;
            *(u16 *)((u8 *)arg2 + 0x10) = *(u16 *)(e + 0x36);
        }
    }
    fn_8010D1C4((s32 *)sp14, res);
}

#pragma optimization_level 3
void fn_80111468(s32 *arg0) {
    s32 fn_8010D10C(s32, s32 *);
    M2C_UNK fn_8010D1C4(s32, M2C_UNK);
    s32 spC;

    if (fn_8010D10C(*arg0, &spC) >= 0) {
        *arg0 = -1;
        fn_8010D1C4(spC, 0);
        return;
    }
    return;
}
#pragma optimization_level reset
s32 fn_801114BC(void *arg0, s32 arg1) {
    return 0;
}

extern long long fn_800EC1E8(long long, long long);
void fn_801114C4(s32 arg0, s32 arg1) {
    char *p = lbl_801D0ED8 + arg0 * 0x110;
    u8 *e;
    void (*cb)(s32, s32) = *(void (**)(s32, s32))(p + 0xD0);
    *(void **)(p + 0xD0) = 0;
    if (arg1 >= 0) {
        u32 t;
        e = (u8 *)fn_8010EE20(p) + (*(u16 *)(p + 0xBC) << 6);
        memcpy(e, *(void **)(p + 0x10C), 4);
        memcpy(e + 4, *(char **)(p + 0x10C) + 4, 2);
        e[0x34] = 4;
        e[0x35] = 0;
        *(u16 *)(e + 0x36) = *(u16 *)(p + 0xBE);
        e[7] = 0;
        *(s32 *)(e + 0x2C) = -1;
        *(u16 *)(e + 0x30) = 0;
        *(u16 *)(e + 0x32) = 0;
        *(s32 *)(e + 0x3C) = -1;
        *(u16 *)(e + 0x32) = (*(u16 *)(e + 0x32) & ~3) | 1;
        *(s32 *)(*(char **)(p + 0xC0) + 8) = 0;
        *(u16 *)(*(char **)(p + 0xC0) + 0x10) = *(u16 *)(e + 0x36);
        t = *(u32 *)0x800000F8 >> 2;
        *(s32 *)(e + 0x28) = (s32)fn_800EC1E8(OSGetTime(), t);
        arg1 = fn_8010EFC0(arg0, (s32)cb);
        if (arg1 >= 0) {
            return;
        }
    }
    fn_8010D1C4((s32 *)p, arg1);
    if (cb != 0) {
        cb(arg0, arg1);
    }
}

extern s32 strlen(char *);
extern s32 fn_800EF0A4(u8 *, char *, s32, u8 *, u8 *);
extern void fn_801114C4(s32, s32);
s32 fn_801115F4(s32 arg0, char *arg1, u32 arg2, s32 *arg3, void *arg4) {
    u8 *dir;
    u8 *p;
    u16 found;
    u16 i;
    s32 res;
    u8 *t;
    u8 *sp1C;

    if ((u32)strlen(arg1) > 0x20) {
        return -0xC;
    }
    res = fn_8010D10C(arg0, (void **)&sp1C);
    if (res < 0) {
        return res;
    }
    if (arg2 == 0 || (arg2 % *(u32 *)(sp1C + 0xC)) != 0) {
        return -0x80;
    }
    found = 0xFFFF;
    dir = (u8 *)fn_8010EE20(sp1C);
    p = dir;
    for (i = 0; i < 0x7F; p += 0x40, i++) {
        if (*p == 0xFF) {
            if (found == 0xFFFF) {
                found = i;
            }
        } else if (fn_800ED080(p, *(u8 **)(sp1C + 0x10C), 4) == 0
                   && fn_800ED080(p + 4, *(u8 **)(sp1C + 0x10C) + 4, 2) == 0
                   && fn_80111070((s32)p, (s8 *)arg1) != 0) {
            return fn_8010D1C4((s32 *)sp1C, -7);
        }
    }
    if (found == 0xFFFF) {
        return fn_8010D1C4((s32 *)sp1C, -8);
    }
    t = (u8 *)fn_8010EA1C(sp1C);
    if (*(u32 *)(sp1C + 0xC) * *(u16 *)(t + 6) < arg2) {
        return fn_8010D1C4((s32 *)sp1C, -9);
    }
    *(void **)(sp1C + 0xD0) = arg4 != 0 ? arg4 : (void *)fn_8010C1F8;
    p = dir + (found << 6);
    *(u16 *)(sp1C + 0xBC) = found;
    *(u16 *)(p + 0x38) = arg2 / *(u32 *)(sp1C + 0xC);
    fn_800EF0A4(p + 8, arg1, 0x20, sp1C, p);
    *(s32 **)(sp1C + 0xC0) = arg3;
    arg3[0] = arg0;
    arg3[1] = found;
    res = fn_8010EBC0(arg0, arg2 / *(u32 *)(sp1C + 0xC), (s32)fn_801114C4);
    if (res < 0) {
        return fn_8010D1C4((s32 *)sp1C, res);
    }
    return res;
}

s32 fn_80111814(u8 *arg0, s32 arg1, s32 arg2, u8 **arg3) {
    u8 *sp18;
    u8 *e;
    u16 *tbl;
    s32 r;
    s32 n;

    r = fn_8010D10C(*(s32 *)arg0, (void **)&sp18);
    if (r < 0) {
        return r;
    }
    if (*(u16 *)(arg0 + 0x10) < 5 || *(u16 *)(arg0 + 0x10) >= *(u16 *)(sp18 + 0x10)
        || (s32)(*(u16 *)(sp18 + 0x10) * *(s32 *)(sp18 + 0xC)) <= *(s32 *)(arg0 + 8)) {
        return fn_8010D1C4((s32 *)sp18, -0x80);
    }
    e = (u8 *)fn_8010EE20(sp18) + (*(s32 *)(arg0 + 4) << 6);
    n = *(s32 *)(sp18 + 0xC) * *(u16 *)(e + 0x38);
    if (n <= arg2 || n < arg2 + arg1) {
        return fn_8010D1C4((s32 *)sp18, -0xB);
    }
    *(u8 **)(sp18 + 0xC0) = arg0;
    *(s32 *)(arg0 + 0xC) = arg1;
    if (arg2 < *(s32 *)(arg0 + 8)) {
        *(s32 *)(arg0 + 8) = 0;
        *(u16 *)(arg0 + 0x10) = *(u16 *)(e + 0x36);
        if (*(u16 *)(arg0 + 0x10) < 5 || *(u16 *)(arg0 + 0x10) >= *(u16 *)(sp18 + 0x10)) {
            return fn_8010D1C4((s32 *)sp18, -6);
        }
    }
    tbl = (u16 *)fn_8010EA1C(sp18);
    while ((u32)*(s32 *)(arg0 + 8) < (u32)(arg2 & ~(*(s32 *)(sp18 + 0xC) - 1))) {
        *(s32 *)(arg0 + 8) += *(s32 *)(sp18 + 0xC);
        *(u16 *)(arg0 + 0x10) = tbl[*(u16 *)(arg0 + 0x10)];
        if (*(u16 *)(arg0 + 0x10) < 5 || *(u16 *)(arg0 + 0x10) >= *(u16 *)(sp18 + 0x10)) {
            return fn_8010D1C4((s32 *)sp18, -6);
        }
    }
    *(s32 *)(arg0 + 8) = arg2;
    *arg3 = sp18;
    return 0;
}

void fn_801119CC(s32 arg0, s32 arg1) {
    char *p = lbl_801D0ED8 + arg0 * 0x110;
    char *q;
    s32 n;
    u32 idx;
    void (*cb)(s32, s32);
    if (arg1 >= 0) {
        q = *(char **)(p + 0xC0);
        if (*(s32 *)(q + 0xC) < 0) {
            arg1 = -0xE;
        } else {
            s32 a = *(s32 *)(p + 0xC);
            s32 b = *(s32 *)(q + 8);
            n = ((a - 1) ^ -1) & (b + a);
            n -= b;
            *(s32 *)(q + 0xC) -= n;
            if (*(s32 *)(q + 0xC) > 0) {
                u16 *tbl = (u16 *)fn_8010EA1C(p);
                *(s32 *)(q + 8) += n;
                *(u16 *)(q + 0x10) = tbl[*(u16 *)(q + 0x10)];
                idx = *(u16 *)(q + 0x10);
                if (idx < 5 || idx >= *(u16 *)(p + 0x10)) {
                    arg1 = -6;
                } else {
                    arg1 = fn_8010E878(arg0, *(s32 *)(p + 0xC) * idx,
                        *(s32 *)(q + 0xC) < *(s32 *)(p + 0xC) ? *(s32 *)(q + 0xC) : *(s32 *)(p + 0xC),
                        *(s32 *)(p + 0xB4), fn_801119CC);
                    if (arg1 >= 0) {
                        return;
                    }
                }
            }
        }
    }
    cb = *(void (**)(s32, s32))(p + 0xD0);
    *(void **)(p + 0xD0) = 0;
    fn_8010D1C4((s32 *)p, arg1);
    cb(arg0, arg1);
}

s32 fn_80111AFC(void *arg0, s32 arg1, s32 arg2, s32 arg3, void *arg4) {
    extern s32 fn_80111814();
    u8 *sp1C;
    s32 r;
    u8 *off;
    void *cb;
    s32 sec;
    s32 rem;
    s32 pos;

    if ((arg3 & 0x1FF) || (arg2 & 0x1FF)) {
        return -0x80;
    }
    r = fn_80111814(arg0, arg2, arg3, (void **)&sp1C);
    if (r < 0) {
        return r;
    }
    off = (u8 *)fn_8010EE20(sp1C) + (*(s32 *)((u8 *)arg0 + 4) << 6);
    r = fn_801110D8(sp1C, off);
    if (r == -10) {
        r = fn_80111170(off);
    }
    if (r < 0) {
        return fn_8010D1C4((s32 *)sp1C, r);
    }
    DCInvalidateRange((void *)arg1, arg2);
    if (arg4 != 0) {
        cb = arg4;
    } else {
        cb = (void *)fn_8010C1F8;
    }
    *(void **)(sp1C + 0xD0) = cb;
    pos = *(s32 *)((u8 *)arg0 + 8);
    sec = *(s32 *)(sp1C + 0xC);
    rem = pos & (sec - 1);
    pos = sec - rem;
    if (arg2 < pos) {
        pos = arg2;
    }
    arg2 = pos;
    r = fn_8010E878(*(s32 *)arg0, rem + sec * *(u16 *)((u8 *)arg0 + 0x10), arg2, arg1, (void *)fn_801119CC);
    if (r < 0) {
        fn_8010D1C4((s32 *)sp1C, r);
    }
    return r;
}

void fn_80111DB4(s32, s32);
#pragma push
#pragma peephole on
void fn_80111C44(s32 arg0, s32 arg1) {
    void fn_8010D1C4(void *, s32);
    char *p = lbl_801D0ED8 + arg0 * 0x110;
    char *q;
    void (*cb)(s32, s32);
    if (arg1 >= 0) {
        q = *(char **)(p + 0xC0);
        if (*(s32 *)(q + 0xC) < 0) {
            arg1 = -0xE;
        } else {
            *(s32 *)(q + 0xC) = *(s32 *)(q + 0xC) - *(s32 *)(p + 0xC);
            if (*(s32 *)(q + 0xC) <= 0) {
                u32 t;
                char *e;
                e = (char *)fn_8010EE20(p) + (*(s32 *)(q + 4) << 6);
                t = *(u32 *)0x800000F8 >> 2;
                *(u32 *)(e + 0x28) = fn_800EC1E8(OSGetTime(), t);
                cb = *(void (**)(s32, s32))(p + 0xD0);
                *(s32 *)(p + 0xD0) = 0;
                arg1 = fn_8010EFC0(arg0, (s32)cb);
            } else {
                u16 *tbl = (u16 *)fn_8010EA1C(p);
                u32 v;
                *(s32 *)(q + 8) = *(s32 *)(q + 8) + *(s32 *)(p + 0xC);
                *(u16 *)(q + 0x10) = tbl[*(u16 *)(q + 0x10)];
                v = *(u16 *)(q + 0x10);
                if (v < 5 || v >= *(u16 *)(p + 0x10)) {
                    arg1 = -6;
                    goto fail;
                }
                arg1 = fn_8010CF58(arg0, *(s32 *)(p + 0xC) * v, fn_80111DB4);
            }
            if (arg1 >= 0) return;
        }
    }
fail:
    cb = *(void (**)(s32, s32))(p + 0xD0);
    *(s32 *)(p + 0xD0) = 0;
    fn_8010D1C4(p, arg1);
    cb(arg0, arg1);
}
#pragma pop
extern s32 fn_8010E9B8(s32, s32, s32, s32, void *);
extern void fn_80111C44(s32, s32);
#pragma scheduling off
typedef void (*Cb)(s32, s32);
void fn_80111DB4(s32 arg0, s32 arg1) {
    void fn_8010D1C4(s32, s32);
    char *p = lbl_801D0ED8 + arg0 * 0x110;
    void (*cb)(s32, s32);
    if (arg1 >= 0) {
        arg1 = fn_8010E9B8(arg0, *(s32 *)(p + 0xC) * *(u16 *)(*(char **)(p + 0xC0) + 0x10), *(s32 *)(p + 0xC), *(s32 *)(p + 0xB4), fn_80111C44);
        if (arg1 >= 0) {
            return;
        }
    }
    cb = *(void (**)(s32, s32))(p + 0xD0);
    *(s32 *)(p + 0xD0) = 0;
    fn_8010D1C4((s32)p, arg1);
    cb(arg0, arg1);
}
#pragma scheduling reset
extern s32 fn_80111814();
s32 fn_80111E64(void *arg0, s32 arg1, s32 arg2, s32 arg3, void *arg4) {
    u8 *sp1C;
    s32 r;
    s32 mask;
    void *cb;
    u8 *off;

    r = fn_80111814(arg0, arg2, arg3, (void **)&sp1C);
    if (r < 0) {
        return r;
    }
    mask = *(s32 *)(sp1C + 0xC) - 1;
    if ((arg3 & mask) || (arg2 & mask)) {
        return fn_8010D1C4((s32 *)sp1C, -0x80);
    }
    off = (u8 *)fn_8010EE20(sp1C) + (*(s32 *)((u8 *)arg0 + 4) << 6);
    r = fn_801110D8(sp1C, off);
    if (r < 0) {
        return fn_8010D1C4((s32 *)sp1C, r);
    }
    fn_800F7D94((void *)arg1, arg2);
    if (arg4 != 0) {
        cb = arg4;
    } else {
        cb = (void *)fn_8010C1F8;
    }
    *(void **)(sp1C + 0xD0) = cb;
    *(s32 *)(sp1C + 0xB4) = arg1;
    r = fn_8010CF58(*(s32 *)arg0, *(s32 *)(sp1C + 0xC) * *(u16 *)((u8 *)arg0 + 0x10), (void *)fn_80111DB4);
    if (r < 0) {
        fn_8010D1C4((s32 *)sp1C, r);
    }
    return r;
}

extern s32 fn_8010ECD8(s32, u16, void (*)(s32, s32));
#pragma scheduling off
void fn_80111F78(s32 arg0, s32 arg1) {
    char *p = lbl_801D0ED8 + arg0 * 0x110;
    void (*cb)(s32, s32) = *(void (**)(s32, s32))(p + 0xD0);
    *(void (**)(s32, s32))(p + 0xD0) = 0;
    if (arg1 < 0 || (arg1 = fn_8010ECD8(arg0, *(u16 *)(p + 0xBE), cb)) < 0) {
        fn_8010D1C4((s32 *)p, arg1);
        if (cb != 0) {
            cb(arg0, arg1);
        }
    }
}
#pragma scheduling reset
extern s32 fn_801111A0(void *, s32, s32 *);
#pragma scheduling off
s32 fn_8011201C(s32 arg0, s32 arg1, void *arg2) {
    u8 *sp18;
    s32 sp14;
    s32 r;
    u8 *p;

    r = fn_8010D10C(arg0, (void **)&sp18);
    if (r < 0) {
        return r;
    }
    r = fn_801111A0(sp18, arg1, &sp14);
    if (r < 0) {
        return fn_8010D1C4((s32 *)sp18, r);
    }
    if (fn_801114BC(sp18, sp14) != 0) {
        return fn_8010D1C4((s32 *)sp18, -1);
    }
    p = (u8 *)fn_8010EE20(sp18) + (sp14 << 6);
    *(u16 *)(sp18 + 0xBE) = *(u16 *)(p + 0x36);
    memset(p, 0xFF, 0x40);
    *(void **)(sp18 + 0xD0) = arg2 != 0 ? arg2 : (void *)fn_8010C1F8;
    r = fn_8010EFC0(arg0, (s32)fn_80111F78);
    if (r < 0) {
        fn_8010D1C4((s32 *)sp18, r);
    }
    return r;
}
#pragma scheduling reset
void fn_8011212C(u8 *a, u8 *b) {
    s32 shift;
    s32 *p;
    u32 off;
    s32 any;
    s32 i;
    off = *(u32 *)(a + 0x2c);
    if (off == 0xFFFFFFFF) {
        *(u8 *)(b + 0x2e) = 0;
        off = 0;
        *(u16 *)(b + 0x34) = 0;
        *(u16 *)(b + 0x36) = 0;
    }
    any = 0;
    switch (a[7] & 3) {
    case 1:
        *(s32 *)(b + 0x3c) = off;
        *(s32 *)(b + 0x40) = off + 0xc00;
        off += 0xe00;
        break;
    case 2:
        *(s32 *)(b + 0x3c) = off;
        off += 0x1800;
        *(s32 *)(b + 0x40) = -1;
        break;
    default:
        *(s32 *)(b + 0x3c) = -1;
        *(s32 *)(b + 0x40) = -1;
        break;
    }
    p = (s32 *)b;
    i = 0;
    shift = 0;
    for (; i < 8; i++) {
        switch ((*(u16 *)(a + 0x30) >> shift) & 3) {
        case 1:
            p[0x44 / 4] = off;
            any = 1;
            off += 0x400;
            break;
        case 2:
            p[0x44 / 4] = off;
            off += 0x800;
            break;
        default:
            p[0x44 / 4] = -1;
            break;
        }
        shift += 2;
        p++;
    }
    if (any) {
        *(s32 *)(b + 0x64) = off;
        off += 0x200;
    } else {
        *(s32 *)(b + 0x64) = -1;
    }
    *(s32 *)(b + 0x68) = off;
}

#pragma scheduling on
s32 fn_80112324(s32 arg0, s32 arg1, u8 *arg2) {
    extern s32 fn_8010D10C(s32, u8 **);
    extern s32 fn_8010D1C4(u8 *, s32);
    extern u8 *fn_8010EE20(u8 *);
    extern s32 fn_801110D8(u8 *, u8 *);
    extern s32 fn_80111170(u8 *);
    extern void fn_8011212C(u8 *, u8 *);
    extern void *memcpy(void *, const void *, u32);
    u8 *sp14;
    s32 r;
    s32 var_r30;
    u8 *p;
    if (arg1 < 0 || arg1 >= 0x7F) {
        return -0x80;
    }
    r = fn_8010D10C(arg0, &sp14);
    if (r < 0) {
        return r;
    }
    p = fn_8010EE20(sp14) + (arg1 << 6);
    var_r30 = fn_801110D8(sp14, p);
    if (var_r30 == -0xA) {
        var_r30 = fn_80111170(p);
    }
    if (var_r30 >= 0) {
        memcpy(arg2 + 0x28, p, 4);
        memcpy(arg2 + 0x2C, p + 4, 2);
        *(s32 *)(arg2 + 0x20) = *(u16 *)(p + 0x38) * *(s32 *)(sp14 + 0xC);
        memcpy(arg2, p + 8, 0x20);
        *(s32 *)(arg2 + 0x24) = *(s32 *)(p + 0x28);
        arg2[0x2E] = p[7];
        *(s32 *)(arg2 + 0x30) = *(s32 *)(p + 0x2C);
        *(u16 *)(arg2 + 0x34) = *(u16 *)(p + 0x30);
        *(u16 *)(arg2 + 0x36) = *(u16 *)(p + 0x32);
        *(s32 *)(arg2 + 0x38) = *(s32 *)(p + 0x3C);
        fn_8011212C(p, arg2);
    }
    return fn_8010D1C4(sp14, var_r30);
}
#pragma scheduling reset
s32 fn_80112450(s32 arg0, s32 arg1, u8 *arg2, s32 arg3) {
    extern s32 fn_8010D10C(s32, u8 **);
    extern s32 fn_8010D1C4(u8 *, s32);
    extern u8 *fn_8010EE20(u8 *);
    extern s32 fn_801110D8(u8 *, u8 *);
    extern void fn_8011212C(u8 *, u8 *);
    extern s32 fn_8010EFC0(s32, s32);
    extern long long fn_800EC1E8(long long, long long);
    extern long long OSGetTime(void);
    u8 *sp18;
    s32 r;
    s32 var_r30;
    u8 *e;
    u32 t;
    if (arg1 < 0 || arg1 >= 0x7F ||
        (*(u32 *)(arg2 + 0x30) != 0xFFFFFFFF && *(u32 *)(arg2 + 0x30) >= 0x200) ||
        (*(u32 *)(arg2 + 0x38) != 0xFFFFFFFF && (*(u32 *)(arg2 + 0x38) & 0x1FFF) > 0x1FC0)) {
        return -0x80;
    }
    r = fn_8010D10C(arg0, &sp18);
    if (r < 0) {
        return r;
    }
    e = fn_8010EE20(sp18) + (arg1 << 6);
    var_r30 = fn_801110D8(sp18, e);
    if (var_r30 < 0) {
        return fn_8010D1C4(sp18, var_r30);
    }
    e[7] = arg2[0x2E];
    *(u32 *)(e + 0x2C) = *(u32 *)(arg2 + 0x30);
    *(u16 *)(e + 0x30) = *(u16 *)(arg2 + 0x34);
    *(u16 *)(e + 0x32) = *(u16 *)(arg2 + 0x36);
    *(u32 *)(e + 0x3C) = *(u32 *)(arg2 + 0x38);
    fn_8011212C(e, arg2);
    if (*(u32 *)(e + 0x2C) == 0xFFFFFFFF) {
        *(u16 *)(e + 0x32) = (*(u16 *)(e + 0x32) & ~3) | 1;
    }
    t = *(u32 *)0x800000F8 >> 2;
    *(u32 *)(e + 0x28) = fn_800EC1E8(OSGetTime(), t);
    r = fn_8010EFC0(arg0, arg3);
    if (r < 0) {
        fn_8010D1C4(sp18, r);
    }
    return r;
}
void fn_801125C4(s32 arg0) {
    extern s32 lbl_801FEFA0;
    extern s32 lbl_801FFBF0;
    lbl_801FEFA0 = -1;
    lbl_801FFBF0 = 0;
    if (arg0 < 2) {
        fn_800FE88C(arg0, 0);
    }
}

void fn_80112600(void) {
    extern M2C_UNK (*lbl_801FFBF4)();
    if (((M2C_UNK (*)()) lbl_801FFBF4) != NULL) {
        lbl_801FFBF4();
    }
}

extern volatile u32 __PIRegs[] : 0xCC003000;
void fn_80112630(u32 unused, void *arg1) {
    extern void (*lbl_801FFBF4)(void);
    u8 ctx[0x2C8];
    void OSClearContext(void *);
    void OSSetCurrentContext(void *);
    __PIRegs[0] = 0x1000;
    if (lbl_801FFBF4 != 0) {
        OSClearContext(ctx);
        OSSetCurrentContext(ctx);
        lbl_801FFBF4();
        OSClearContext(ctx);
        OSSetCurrentContext(arg1);
    }
}

void fn_8011269C(void) {
    M2C_UNK EXIDeselect(s32);
    M2C_UNK EXIUnlock(s32);
    extern s32 lbl_801FEFA0;
    extern M2C_UNK (*lbl_801FFBF8)();
    EXIDeselect(lbl_801FEFA0);
    EXIUnlock(lbl_801FEFA0);
    if (((M2C_UNK (*)()) lbl_801FFBF8) != NULL) {
        lbl_801FFBF8();
    }
}

void fn_801126DC(void) {
    M2C_UNK EXIDeselect(s32);
    M2C_UNK EXIUnlock(s32);
    extern s32 lbl_801FEFA0;
    extern M2C_UNK (*lbl_801FFBFC)();
    EXIDeselect(lbl_801FEFA0);
    EXIUnlock(lbl_801FEFA0);
    if (((M2C_UNK (*)()) lbl_801FFBFC) != NULL) {
        lbl_801FFBFC();
    }
}

#pragma scheduling off
s32 fn_8011271C(s32 (*arg0)(s32)) {
    extern s32 lbl_801FEFA0;
    extern s32 lbl_801FFBF0;
    s32 buf;
    s32 i;
    if (lbl_801FEFA0 != -1 || arg0 == 0) {
        return 0;
    }
    lbl_801FFBF0 = 0;
    for (i = 0; i <= 2; i++) {
        if (i < 2) {
            while (fn_800FEAFC(i) == 0) {
            }
        }
        if (fn_800FF680(i, lbl_801FFBF0, &buf) != 0 && buf == 0x1010000 && arg0(i) == 0) {
            return 1;
        }
    }
    return 1;
}
#pragma scheduling reset
s32 fn_801127E4(s32 arg0, u32 arg1) {
    extern s32 lbl_801FEFA0;
    extern u32 lbl_801FFBF0;
    extern u32 lbl_801FFBF4;
    extern s32 lbl_801FFBF8;
    extern s32 lbl_801FFBFC;
    extern s32 fn_800FEBB0(s32, u32);
    extern void fn_800FECBC(s32);
    extern void fn_801125C4(void);
    extern void fn_80112600(void);
    extern void fn_80112630(void);
    extern void __OSSetInterruptHandler(s32, void *);
    extern void __OSUnmaskInterrupts(u32);
    s32 EXIImm(s32, s32 *, s32, s32, s32);
    s32 sp14;
    s32 sp10;
    s32 err;
    if (fn_800F6D10() == 0xFF) {
        lbl_801FEFA0 = -1;
        lbl_801FFBF0 = 0;
        return 0;
    }
    if (lbl_801FEFA0 != -1) {
        return 1;
    }
    lbl_801FEFA0 = arg0;
    lbl_801FFBF4 = arg1;
    lbl_801FFBF8 = 0;
    lbl_801FFBFC = 0;
    if (arg0 < 2 && lbl_801FFBF0 == 0) {
        while (fn_800FEAFC(lbl_801FEFA0) == 0) {
        }
        if (fn_800FEBB0(lbl_801FEFA0, (u32)fn_801125C4) == 0) {
            lbl_801FEFA0 = -1;
            lbl_801FFBF0 = 0;
            return 0;
        }
    }
    if (EXILock(lbl_801FEFA0, lbl_801FFBF0, 0) == 0) {
        fn_800FECBC(lbl_801FEFA0);
        lbl_801FEFA0 = -1;
        lbl_801FFBF0 = 0;
        return 0;
    }
    if (EXISelect(lbl_801FEFA0, lbl_801FFBF0, 0) == 0) {
        EXIUnlock(lbl_801FEFA0);
        fn_800FECBC(lbl_801FEFA0);
        lbl_801FEFA0 = -1;
        lbl_801FFBF0 = 0;
        return 0;
    }
    sp14 = 0;
    err = !EXIImm(lbl_801FEFA0, &sp14, 2, 1, 0);
    err |= !EXISync(lbl_801FEFA0);
    err |= !EXIImm(lbl_801FEFA0, &sp10, 4, 0, 0);
    err |= !EXISync(lbl_801FEFA0);
    err |= !EXIDeselect(lbl_801FEFA0);
    EXIUnlock(lbl_801FEFA0);
    if (err || sp10 + 0xFEFF0000 != 0) {
        if (arg0 < 2 && lbl_801FFBF0 == 0) {
            fn_800FECBC(lbl_801FEFA0);
        }
        EXIUnlock(lbl_801FEFA0);
        lbl_801FEFA0 = -1;
        lbl_801FFBF0 = 0;
        return 0;
    }
    if (lbl_801FFBF4 != 0) {
        if (arg0 < 2) {
            if (lbl_801FFBF0 == 0) {
                fn_800FE88C(lbl_801FEFA0, (u32)fn_80112600);
            } else {
                fn_800FE88C(2, (u32)fn_80112600);
            }
        } else {
            __OSSetInterruptHandler(0x19, fn_80112630);
            __OSUnmaskInterrupts(0x40);
        }
    }
    return 1;
}
#pragma peephole on
s32 fn_80112A78(s32 *arg0) {
    extern s32 lbl_801FEFA0;
    extern s32 lbl_801FFBF0;
    s32 cmd;
    s32 err;
    s32 EXIDeselect(s32);
    s32 EXIImm(s32, s32 *, s32, s32, s32);
    s32 EXISelect(s32, s32, s32);
    s32 EXISync(s32);
    void EXIUnlock(s32);
    if (lbl_801FEFA0 == -1 || fn_800F6D10() == 0xFF) {
        return 0;
    }
    if (!EXILock(lbl_801FEFA0, lbl_801FFBF0, 0)) {
        return 0;
    }
    if (!EXISelect(lbl_801FEFA0, lbl_801FFBF0, 4)) {
        EXIUnlock(lbl_801FEFA0);
        return 0;
    }
    cmd = 0x60000000;
    err = !EXIImm(lbl_801FEFA0, &cmd, 2, 1, 0);
    err |= !EXISync(lbl_801FEFA0);
    err |= !EXIImm(lbl_801FEFA0, arg0, 4, 0, 0);
    err |= !EXISync(lbl_801FEFA0);
    err |= !EXIDeselect(lbl_801FEFA0);
    EXIUnlock(lbl_801FEFA0);
    return !err;
}
s32 fn_80112BA8(u32 arg0) {
    extern s32 lbl_801FEFA0;
    extern s32 lbl_801FFBF0;
    s32 cmd;
    s32 err;
    s32 EXIDeselect(s32);
    s32 EXIImm(s32, s32 *, s32, s32, s32);
    s32 EXISelect(s32, s32, s32);
    s32 EXISync(s32);
    void EXIUnlock(s32);
    if (lbl_801FEFA0 == -1 || fn_800F6D10() == 0xFF) {
        return 0;
    }
    if (!EXILock(lbl_801FEFA0, lbl_801FFBF0, 0)) {
        return 0;
    }
    if (!EXISelect(lbl_801FEFA0, lbl_801FFBF0, 4)) {
        EXIUnlock(lbl_801FEFA0);
        return 0;
    }
    cmd = (arg0 & 0x1FFFFFFF) | 0xC0000000;
    err = !EXIImm(lbl_801FEFA0, &cmd, 4, 1, 0);
    err |= !EXISync(lbl_801FEFA0);
    err |= !EXIDeselect(lbl_801FEFA0);
    EXIUnlock(lbl_801FEFA0);
    return !err;
}

s32 fn_80112C9C(u32 arg0, s32 arg1, s32 arg2) {
    extern s32 lbl_801FEFA0;
    extern s32 lbl_801FFBF0;
    s32 cmd;
    s32 err;
    s32 EXIDeselect(s32);
    s32 EXIDma(s32, s32, s32, s32, s32);
    s32 EXIImm(s32, s32 *, s32, s32, s32);
    s32 EXISelect(s32, s32, s32);
    s32 EXISync(s32);
    void EXIUnlock(s32);
    if (lbl_801FEFA0 == -1 || fn_800F6D10() == 0xFF) {
        return 0;
    }
    if (!EXILock(lbl_801FEFA0, lbl_801FFBF0, 0)) {
        return 0;
    }
    if (!EXISelect(lbl_801FEFA0, lbl_801FFBF0, 4)) {
        EXIUnlock(lbl_801FEFA0);
        return 0;
    }
    cmd = ((arg0 << 8) & 0x01FFFC00) | 0x20000000;
    err = 0;
    err |= !EXIImm(lbl_801FEFA0, &cmd, 4, 1, 0);
    err |= !EXISync(lbl_801FEFA0);
    err |= !EXIDma(lbl_801FEFA0, arg1, arg2, 0, 0);
    err |= !EXISync(lbl_801FEFA0);
    err |= !EXIDeselect(lbl_801FEFA0);
    EXIUnlock(lbl_801FEFA0);
    return !err;
}
#pragma scheduling on
s32 fn_80112DE0(s32 arg0, void *arg1, s32 arg2) {
    extern s32 lbl_801FEFA0;
    extern s32 lbl_801FFBF0;
    s32 cmd;
    s32 err;
    s32 EXIDeselect(s32);
    s32 EXIImm(s32, s32 *, s32, s32, s32);
    s32 EXIDma(s32, void *, s32, s32, s32);
    s32 EXISelect(s32, s32, s32);
    s32 EXISync(s32);
    void EXIUnlock(s32);
    if (lbl_801FEFA0 == -1 || fn_800F6D10() == 0xFF) {
        return 0;
    }
    if (!EXILock(lbl_801FEFA0, lbl_801FFBF0, 0)) {
        return 0;
    }
    if (!EXISelect(lbl_801FEFA0, lbl_801FFBF0, 4)) {
        EXIUnlock(lbl_801FEFA0);
        return 0;
    }
    cmd = ((arg0 << 8) & 0x01FFFC00) | 0xA0000000;
    err = !EXIImm(lbl_801FEFA0, &cmd, 4, 1, 0);
    err |= !EXISync(lbl_801FEFA0);
    err |= !EXIDma(lbl_801FEFA0, arg1, arg2, 1, 0);
    err |= !EXISync(lbl_801FEFA0);
    err |= !EXIDeselect(lbl_801FEFA0);
    EXIUnlock(lbl_801FEFA0);
    return !err;
}
#pragma peephole off
s32 fn_80112F24(u32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    extern s32 lbl_801FEFA0;
    extern s32 lbl_801FFBF0;
    extern s32 lbl_801FFBFC;
    extern void fn_801126DC();
    s32 cmd;
    s32 err;
    s32 EXIDma(s32, s32, s32, s32, void *);
    s32 EXIImm(s32, s32 *, s32, s32, s32);
    s32 EXISelect(s32, s32, s32);
    s32 EXISync(s32);
    void EXIUnlock(s32);
    if (lbl_801FEFA0 == -1 || fn_800F6D10() == 0xFF) {
        return 0;
    }
    lbl_801FFBFC = arg3;
    if (!EXILock(lbl_801FEFA0, lbl_801FFBF0, 0)) {
        return 0;
    }
    if (!EXISelect(lbl_801FEFA0, lbl_801FFBF0, 4)) {
        EXIUnlock(lbl_801FEFA0);
        return 0;
    }
    cmd = ((arg0 << 8) & 0x01FFFC00) | 0x20000000;
    err = !EXIImm(lbl_801FEFA0, &cmd, 4, 1, 0);
    err |= !EXISync(lbl_801FEFA0);
    err |= !EXIDma(lbl_801FEFA0, arg1, arg2, 0, fn_801126DC);
    return !err;
}
#pragma peephole reset
s32 fn_8011304C(u32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    extern s32 lbl_801FEFA0;
    extern s32 lbl_801FFBF0;
    extern s32 lbl_801FFBF8;
    extern void fn_8011269C();
    s32 cmd;
    s32 err;
    s32 EXIDma(s32, s32, s32, s32, void *);
    s32 EXIImm(s32, s32 *, s32, s32, s32);
    s32 EXISelect(s32, s32, s32);
    s32 EXISync(s32);
    void EXIUnlock(s32);
    if (lbl_801FEFA0 == -1 || fn_800F6D10() == 0xFF) {
        return 0;
    }
    lbl_801FFBF8 = arg3;
    if (!EXILock(lbl_801FEFA0, lbl_801FFBF0, 0)) {
        return 0;
    }
    if (!EXISelect(lbl_801FEFA0, lbl_801FFBF0, 4)) {
        EXIUnlock(lbl_801FEFA0);
        return 0;
    }
    cmd = ((arg0 << 8) & 0x01FFFC00) | 0xA0000000;
    err = !EXIImm(lbl_801FEFA0, &cmd, 4, 1, 0);
    err |= !EXISync(lbl_801FEFA0);
    err |= !EXIDma(lbl_801FEFA0, arg1, arg2, 1, fn_8011269C);
    return !err;
}
#pragma peephole off
s32 fn_80113174(s32 *arg0) {
    extern s32 lbl_801FEFA0;
    extern s32 lbl_801FFBF0;
    s32 cmd;
    s32 err;
    s32 EXIDeselect(s32);
    s32 EXIImm(s32, s32 *, s32, s32, s32);
    s32 EXISelect(s32, s32, s32);
    s32 EXISync(s32);
    void EXIUnlock(s32);
    if (lbl_801FEFA0 == -1 || fn_800F6D10() == 0xFF) {
        return 0;
    }
    if (!EXILock(lbl_801FEFA0, lbl_801FFBF0, 0)) {
        return 0;
    }
    if (!EXISelect(lbl_801FEFA0, lbl_801FFBF0, 4)) {
        EXIUnlock(lbl_801FEFA0);
        return 0;
    }
    cmd = 0x40000000;
    err = !EXIImm(lbl_801FEFA0, &cmd, 2, 1, 0);
    err |= !EXISync(lbl_801FEFA0);
    err |= !EXIImm(lbl_801FEFA0, arg0, 4, 0, 0);
    err |= !EXISync(lbl_801FEFA0);
    err |= !EXIDeselect(lbl_801FEFA0);
    EXIUnlock(lbl_801FEFA0);
    return !err;
}
#pragma peephole reset
void fn_801132A4(s32 arg0, u32 arg1) {
    Slot801D1120 *s = lbl_801D1120;
    if (arg1 == 0x10) {
        s[arg0].unkC = 1;
    }
    if (arg1 == 0x20) {
        s[arg0].unkC = 1;
    }
    if (arg1 == 1) {
        s[arg0].unk10 = 1;
    }
    if (arg1 == 2) {
        s[arg0].unk10 = 1;
    }
    if (arg1 == 0x100) {
        s[arg0].unk10 = 1;
    }
}

#pragma scheduling on
s32 fn_80113328(s32 arg0, s32 arg1) {
    Slot801D1120 *s = lbl_801D1120;
    s32 ret = 0;
    if (fn_80114A70(arg0, arg1, fn_801132A4) != 0) {
        s[arg0].unk14 = 0;
        ret = 1;
        s[arg0].unk10 = 0;
        s[arg0].unkC = 0;
    }
    return ret;
}
#pragma scheduling reset
extern s32 fn_80114A70(s32, s32, void *);
extern void fn_801132A4(s32, u32);
extern void *memset(void *, int, unsigned long);
s32 fn_801133A0(s32 arg0) {
    Slot801D1120 *s = lbl_801D1120;
    s[arg0].unk14 = 0;
    return fn_80114C8C(arg0);
}

#pragma scheduling on
s32 fn_801133D8(s32 arg0, u8 *arg1, u32 arg2) {
    extern s32 lbl_801FFC0C;
    extern s32 fn_801137A0(void *);
    extern s32 fn_80113C88(u32, s32 *, s32);
    extern s32 fn_80114884(s32, s32);
    extern s32 fn_801146F4(s32, u8 *);
    extern s32 fn_801151B4(s32, s32, void *, s32, s32);
    u8 sp14[4];
    Slot801D1120 *base;
    Slot801D1120 *slot;
    u8 *p;
    u32 n;

    base = lbl_801D1120;
    if (lbl_801FFC0C == 0) {
        lbl_801FFC08 = 1;
    } else if (arg0 < 1 || arg0 >= 0x10) {
        lbl_801FFC08 = 0xE;
    } else if (fn_801137A0(base) == 0) {
        lbl_801FFC08 = 0xB;
    } else {
        n = arg2;
        if (base[arg0].unk14 != 1) {
            base[arg0].unk14 = 1;
        } else {
            fn_80114884(arg0, 0);
        }
        slot = &base[arg0];
        if (fn_80113C88(5, &slot->unk10, 1) == 0) {
            lbl_801FFC08 = 2;
        } else {
            p = 0;
            slot->unk10 = (s32)p;
            if (fn_801146F4(arg0, sp14) != 0) {
                *(u32 *)((u8 *)base + 0x180) = n;
                if (fn_801151B4(arg0, 0, (u8 *)base + 0x180, 0x20, 0) != 0) {
                    base = (Slot801D1120 *)&slot->unkC;
                    if (fn_80113C88(5, &slot->unkC, 1) == 0) {
                        lbl_801FFC08 = 2;
                    } else {
                        slot->unkC = (s32)p;
                        p = arg1;
                        while (n != 0) {
                            if (fn_801151B4(arg0, 0, p, sp14[1] << 13, 0) == 0) {
                                break;
                            }
                            if (fn_80113C88(5, (s32 *)base, 1) == 0) {
                                lbl_801FFC08 = 2;
                                break;
                            }
                            slot->unkC = 0;
                            p += sp14[1] << 13;
                            if (n > sp14[1]) {
                                n -= sp14[1];
                            } else {
                                n = 0;
                                break;
                            }
                        }
                        return n == 0;
                    }
                }
            }
        }
    }
    return 0;
}
#pragma scheduling reset
s32 fn_801135B8(s32 arg0, u8 *arg1) {
    extern s32 lbl_801FFC0C;
    extern s32 fn_801137A0(void *);
    extern s32 fn_80113C88(u32, s32 *, s32);
    extern s32 fn_80114884(s32, s32);
    extern s32 fn_801146F4(s32, u8 *);
    extern s32 fn_80114E68(s32, s32, void *, s32, s32);
    u8 sp10[4];
    u8 *src = arg1;
    Slot801D1120 *slot;
    s32 *cp;
    s32 off;
    u32 n;
    u32 total;
    u8 *p;
    s32 sz;
    u32 *hdr = (u32 *)((u8 *)lbl_801D1120 + 0x180);

    if (lbl_801FFC0C == 0) {
        lbl_801FFC08 = 1;
    } else if (arg0 < 1 || arg0 >= 0x10) {
        lbl_801FFC08 = 0xE;
    } else if (fn_801137A0(lbl_801D1120) == 0) {
        lbl_801FFC08 = 0xB;
    } else {
        if (lbl_801D1120[arg0].unk14 != 1) {
            lbl_801D1120[arg0].unk14 = 1;
        } else {
            fn_80114884(arg0, 0);
        }
        slot = &lbl_801D1120[arg0];
        if (fn_80113C88(5, &slot->unk10, 1) == 0) {
            lbl_801FFC08 = 2;
        } else {
            off = 0;
            slot->unk10 = off;
            if (fn_801146F4(arg0, sp10) != 0) {
                cp = &slot->unkC;
                if (fn_80113C88(5, cp, 1) == 0) {
                    lbl_801FFC08 = 2;
                } else {
                    slot->unkC = off;
                    if (fn_80114E68(arg0, 0, hdr, 0x20, 0) != 0) {
                        n = *hdr;
                        p = src;
                        total = n;
                        while (n != 0) {
                            if (fn_80113C88(5, cp, 1) == 0) {
                                lbl_801FFC08 = 2;
                                break;
                            }
                            slot->unkC = 0;
                            if (n > sp10[1]) {
                                sz = sp10[1] << 13;
                            } else {
                                sz = n << 13;
                            }
                            if (fn_80114E68(arg0, 0, p, sz, 0) == 0) {
                                break;
                            }
                            p += sp10[1] << 13;
                            if (n > sp10[1]) {
                                n -= sp10[1];
                            } else {
                                n = 0;
                                break;
                            }
                        }
                        return total - n;
                    }
                }
            }
        }
    }
    return 0;
}

#pragma scheduling on
s32 fn_801137A0(void *arg0) {
    extern s32 lbl_801FEFA8;
    extern s32 fn_80112C9C(s32, void *, s32);
    extern void DCInvalidateRange(void *, u32);
    struct { s32 a, b; s32 ret; } st;
    u8 *base = (u8 *)lbl_801D1120;
    u8 tries;

    st.ret = 0;
    if (lbl_801FEFA8 == 0) {
        st.ret = 1;
    } else {
        tries = 0;
        while ((st.ret = fn_80112C9C(0x700, base + 0x1E0, 0x40)) != 1) {
            if ((u8)--tries == 0) break;
        }
        if (st.ret != 0) {
            s32 *src;
            s32 *dst;
            u8 i;
            DCInvalidateRange(base + 0x1E0, 0x40);
            dst = arg0;
            src = (s32 *)(base + 0x1E0);
            for (i = 0; i < 0x10; i += 8) {
                dst[0] = src[0];
                dst[6] = src[1];
                dst[12] = src[2];
                dst[18] = src[3];
                dst[24] = src[4];
                dst[30] = src[5];
                dst[36] = src[6];
                dst[42] = src[7];
                src += 8;
                dst += 48;
            }
            fn_801139C0(0);
            return st.ret;
        }
    }
    return st.ret;
}
#pragma scheduling reset
s32 fn_801138BC(u32 *arg0) {
    volatile s32 sp10 = 0;
    volatile s32 sp8;
    u8 i;
    s32 r;
    u32 *dst = (u32 *)((u8 *)lbl_801D1120 + 0x1E0);
    u8 *base = (u8 *)lbl_801D1120;
    for (i = 0; i < 0x10; i += 8) {
        dst[0] = arg0[0];
        dst[1] = arg0[6];
        dst[2] = arg0[12];
        dst[3] = arg0[18];
        dst[4] = arg0[24];
        dst[5] = arg0[30];
        dst[6] = arg0[36];
        dst[7] = arg0[42];
        arg0 += 48;
        dst += 8;
    }
    DCFlushRange(base + 0x1E0, 0x40);
    goto first;
    do {
        if (--i == 0) break;
first:
        r = fn_80112DE0(0x700, base + 0x1E0, 0x40);
        sp10 = r;
    } while (r != 1);
    if (sp10 != 0) {
        fn_801139C0(1);
        sp10 = fn_80113B80(0, 5, 0xA);
    }
    return sp10;
}

void fn_801139C0(s32 arg0) {
    extern s32 lbl_801FEFA8;
    lbl_801FEFA8 = arg0;
}

void fn_801139C8(u8 *arg0) {
    u8 i;
    u8 j;
    memset(arg0, 0, 0x10);
    for (i = 0; i < 0x10; i++) {
        if (lbl_801D1120[i].unk2 != 0) {
            for (j = 0; j < lbl_801D1120[i].unk1; j++) {
                if (j + lbl_801D1120[i].unk0 < 0x10) {
                    arg0[j + lbl_801D1120[i].unk0] = i + 1;
                } else {
                    lbl_801FFC08 = 0xD;
                }
            }
        }
    }
    arg0[0] = 0xFF;
}

#pragma push
#pragma peephole reset
u8 fn_80113A80(s32 arg0, s8 *arg1) {
    u8 buf[16];
    u8 lim;
    u8 *p;
    u8 i;
    s8 best;
    u8 run;
    fn_801139C8(buf);
    run = 0;
    best = 0;
    lim = (arg0 == 0) ? 0x10 : 0;
    p = buf;
    for (i = 0; i <= 0x10; p++, i++) {
        if (*p != 0 || i == 0x10) {
            if (run != 0) {
                if (arg0 == 0) {
                    if (lim > run) {
                        lim = run;
                        best = i - run;
                    }
                } else if (arg0 == 1) {
                    if (lim < run) {
                        lim = run;
                        best = i - run;
                    }
                } else if (arg0 == 2) {
                    lim += run;
                }
                run = 0;
            }
        } else {
            run++;
        }
    }
    if (arg1 != 0) {
        *arg1 = best;
    }
    return lim;
}
s32 fn_80113B80(s32 arg0, s32 arg1, s32 arg2) {
    u32 cmd;
    u32 temp_r29;
    s32 sp24;
    volatile u32 sp20;
    volatile u32 sp1C;
    volatile u32 sp18;
    volatile u32 sp14;

    sp24 = 0;
    sp20 = OSGetTick();
    cmd = arg0 << 0x18;
    cmd |= arg1 & 0x10000000;
    cmd |= arg1 & 0xFFFFFF;
    temp_r29 = (u32) *(u32 *)0x800000F8 >> 2U;
    do {
        fn_80113174(&sp24);
        if (sp24 & 2) {
            sp1C = OSGetTick();
            sp18 = (sp20 < sp1C) ? (sp1C - sp20) : ((-1 - sp20) + sp1C);
            sp18 = sp18 / temp_r29;
            if (((u32)arg2 != 0U) && (sp18 <= (u32)arg2)) {
                continue;
            }
        }
        break;
    } while (1);
    if (fn_80112BA8(cmd) == 0) {
        lbl_801FFC08 = 6;
    } else {
        return 1;
    }
    return 0;
}
s32 fn_80113C88(u32 arg0, s32 *arg1, s32 arg2) {
    s32 OSGetTick();
    u32 var_r0;
    u32 temp_r3;
    u32 temp_r31;
    s32 temp_r30;
    s32 temp_r29;

    temp_r30 = OSGetTick();
    temp_r29 = 0x80000000 - temp_r30;
    goto init;
loop:
    temp_r3 = OSGetTick() - temp_r30;
    if (temp_r3 & 0x80000000) {
        var_r0 = temp_r29 + OSGetTick();
    } else {
        var_r0 = temp_r3;
    }
    if (var_r0 / temp_r31 >= arg0) {
        return 0;
    }
    goto check;
init:
    temp_r31 = *(u32 *)0x800000F8 >> 2;
check:
    if (*arg1 != arg2) {
        goto loop;
    }
    return 1;
}

void fn_80113D18(void) {
    typedef void (*Fn80113D18Cb)(s32, s32, s32);
    extern void (*lbl_801FFC00)(s32);
    extern s32 lbl_801FFC04;
    extern s32 lbl_801FFC14;
    extern s32 lbl_801FEFA8;
    extern s32 lbl_801FFC10;
    extern s32 lbl_801FFC0C;
    Slot801D1120 *base = lbl_801D1120;
    u32 sp18;
    u32 unused[4];
    s32 temp_r30;
    s32 var_r29;
    u8 temp_r27;
    s32 var_r28;
    s32 var_r26;

    var_r28 = 0;
    sp18 = 0;
    if (fn_80112A78((s32 *)&sp18) == 0) {
        lbl_801FFC08 = 5;
        return;
    }
    var_r26 = (sp18 & 0x10000000) != 0;
    temp_r30 = (sp18 >> 24) & 0xF;
    temp_r27 = (sp18 >> 24) & 0xF;
    var_r29 = sp18 & 0xFFFFFF;
    if (temp_r30 == 0) {
        s32 go;
        var_r26 = 1;
        go = 1;
        switch (var_r29) {
        case 2:
            lbl_801FFC0C = 1;
            lbl_801FFC10 = 1;
            lbl_801FFC04 = 1;
            break;
        case 3:
            fn_80113B80(0, 4, 0xA);
            break;
        case 1:
            lbl_801FFC10 = 0;
            break;
        case 4:
            if (lbl_801FFC14 == 0) {
                go = 0;
            }
            lbl_801FFC14 = 0;
            break;
        case 5:
            lbl_801FEFA8 = 1;
            break;
        default:
            if ((u32)var_r29 == 8) {
                go = 0;
            } else {
                var_r29 = 0;
            }
            break;
        }
        if (go != 0 && lbl_801FFC00 != NULL) {
            lbl_801FFC00(var_r29);
        }
    } else {
        if (fn_801137A0(base) == 0) {
            lbl_801FFC08 = 0xB;
            return;
        }
        if (temp_r30 <= 0 || temp_r30 >= 0x10) {
            lbl_801FFC08 = 0xE;
            var_r28 = 0;
        } else if (base[temp_r30].unk2 & 2) {
            var_r28 = 1;
        } else {
            var_r28 = 0;
        }
        if (var_r28 != 0) {
            if (var_r26 != 0) {
                Fn80113D18Cb cb = *(Fn80113D18Cb *)((u8 *)base + temp_r27 * 0x18 + 4);
                if (cb != NULL) {
                    cb(temp_r30, 0x100, var_r29);
                }
            } else {
                switch (var_r29) {
                case 1:
                case 2:
                case 4:
                case 8:
                case 0x10:
                case 0x20: {
                    Fn80113D18Cb cb = *(Fn80113D18Cb *)((u8 *)base + temp_r27 * 0x18 + 4);
                    if (cb != NULL) {
                        cb(temp_r30, var_r29, 0);
                    }
                    break;
                }
                case 0x40:
                case 0x80:
                    break;
                default: {
                    Fn80113D18Cb cb = *(Fn80113D18Cb *)((u8 *)base + temp_r27 * 0x18 + 4);
                    if (cb != NULL) {
                        cb(temp_r30, 0, 0);
                    }
                    break;
                }
                }
            }
        }
    }
}

void fn_80113FA0(void) {
    M2C_UNK fn_80113D18();
    fn_80113D18();
}

void fn_80113FC0(void) {
    extern u16 lbl_801FFC18;
    lbl_801FFC18 &= 0xFFFF0FFF;
    lbl_801FFC18 |= 0x2000;
}

void fn_80113FDC(void) {
    extern u16 lbl_801FFC18;
    lbl_801FFC18 &= 0xFFFF0FFF;
    lbl_801FFC18 |= 0x2000;
}

#pragma peephole off
s32 fn_80113FF8(u8 arg0) {
    typedef struct B80113FF8 { u8 pad[0x1C0]; u8 b[0x20]; } B80113FF8;
    extern s32 fn_80112C9C(s32, void *, s32);
    extern void DCInvalidateRange(void *, s32);
    extern void DCFlushRange(void *, s32);
    extern s32 fn_800EEF54(void *, void *);
    extern void fn_800EF0E8(void *, void *);
    extern s32 fn_801138BC(void *);
    extern s32 fn_80113B80(s32, s32, s32);
    extern u32 OSGetTick(void);
    extern void *memset(void *, int, u32);
    extern char lbl_801A1520[], lbl_801A1540[];
    extern s32 lbl_801FEFA8, lbl_801FFC04, lbl_801FFC0C, lbl_801FFC10;
    extern void (*lbl_801FFC00)(s32);
    B80113FF8 *base = (B80113FF8 *)lbl_801D1120;
    s32 ok;
    s32 i;
    Slot801D1120 *p;
    u32 ticks, wrap, start, t;
    s32 done;

    ok = fn_80112C9C(0x600, base->b, 0x20);
    if (ok != 0) {
        DCInvalidateRange(base->b, 0x20);
        ok = fn_800EEF54(base->b, lbl_801A1540) == 0;
    }
    if (ok == 0) {
        if (lbl_801FFC0C != 0) {
            if (lbl_801FFC10 == 0) {
                lbl_801FEFA8 = 1;
                p = (Slot801D1120 *)base;
                for (i = 0; i < 16; i++, p++) {
                    p->unk0 = 0;
                    p->unk1 = 0;
                    p->unk2 = 0;
                    p->pad3 = 0;
                    p->pad8 = 0;
                    p->pad4 = 0;
                    p->unkC = 0;
                }
                if (fn_801138BC(base) == 0) {
                    lbl_801FFC08 = 0xA;
                    return 0;
                }
            }
            return 1;
        }
        fn_800EF0E8(base->b, lbl_801A1520);
        DCFlushRange(base->b, 0x20);
        fn_80112DE0(0x600, base->b, 0x20);
        if (fn_801138BC(base) == 0) {
            lbl_801FFC08 = 0xA;
            goto fail;
        }
        if (arg0 != 0) {
            start = OSGetTick();
            wrap = 0x80000000 - start;
            done = 0;
            while (ticks = *(u32 *)0x800000F8 >> 2, lbl_801FFC04 != 1) {
                t = OSGetTick() - start;
                if (t & 0x80000000) {
                    t = wrap + OSGetTick();
                }
                if (t / ticks >= arg0) {
                    done = 1;
                    break;
                }
            }
            if (done) {
                memset(base->b, 0, 0x20);
                DCFlushRange(base->b, 0x20);
                fn_80112DE0(0x600, base->b, 0x20);
                lbl_801FFC08 = 2;
                return 0;
            }
        }
        return 1;
    }
    memset(base->b, 0, 0x20);
    DCFlushRange(base->b, 0x20);
    fn_80112DE0(0x600, base->b, 0x20);
    if (fn_80113B80(0, 2, 0) == 0) {
        lbl_801FFC08 = 4;
        goto fail;
    }
    if (lbl_801FFC00 != NULL) {
        lbl_801FFC00(2);
    }
    lbl_801FFC0C = 1;
    lbl_801FFC10 = 1;
    return 1;
fail:
    return 0;
}
#pragma peephole reset
s32 fn_80114328(u32 arg0, s32 arg1, s32 arg2) {
    typedef struct B { Slot801D1120 s[16]; u8 a[0x20]; u8 b[0x20]; } B;
    extern s32 fn_80113FF8(s32);
    extern s32 fn_801127E4();
    extern void fn_80113FA0(void);
    extern s32 fn_80112C9C(s32, void *, s32);
    extern s32 fn_80113174(s32 *);
    extern void DCInvalidateRange(void *, u32);
    extern void DCFlushRange(void *, u32);
    extern u32 OSGetTick(void);
    extern s32 lbl_801FEFA8;
    extern s32 lbl_801FFC00;
    B *p = (B *)lbl_801D1120;
    volatile u8 buf[0x2c];
    s32 sp38;
    s32 sp34;
    u32 hz;
    u32 t0;
    u32 rem;
    u32 t;
    s32 i;

    if (lbl_801FFC0C != 0) {
        lbl_801FEFA8 = 1;
        return fn_80113FF8(arg1);
    }
    if (arg0 > 2U) {
        lbl_801FFC08 = 4;
        return 0;
    }
    if (fn_801127E4(fn_80113FA0) == 0) {
        lbl_801FFC08 = 4;
        goto fail;
    }
    if (fn_80112C9C(0x680, p->b, 0x20) != 0) {
        DCInvalidateRange(p->b, 0x20);
    }
    if (fn_80112C9C(0x680, p->b, 0x20) != 0) {
        DCInvalidateRange(p->b, 0x20);
        p->b[0] = 1;
        DCFlushRange(p->b, 0x20);
        fn_80112DE0(0x680, p->b, 0x20);
    }
    sp38 = 0;
    sp34 = 0;
    if (fn_80113174(&sp34) != 0 && (sp34 & 1)) {
        fn_80112A78(&sp38);
    }
    t0 = OSGetTick();
    rem = 0x80000000 - t0;
    hz = (u32) *(u32 *)0x800000F8 >> 2U;
    do {
        t = OSGetTick() - t0;
        if (t & 0x80000000) {
            t = rem + OSGetTick();
        }
    } while (t / hz < 1U);
    if (fn_80113B80(0, 1, 0) == 0) {
        lbl_801FFC08 = 4;
        goto fail;
    }
    lbl_801FFC00 = arg2;
    lbl_801FFC08 = 0;
    lbl_801FEFA8 = 1;
    for (i = 0; i < 2; i++) {
#define S(k) ((Slot801D1120 *)p)[k]
        S(0).unk0 = 0; S(0).unk1 = 0; S(0).unk2 = 0; S(0).pad3 = 0; S(0).pad8 = 0; S(0).pad4 = 0; S(0).unkC = 0;
        S(1).unk0 = 0; S(1).unk1 = 0; S(1).unk2 = 0; S(1).pad3 = 0; S(1).pad8 = 0; S(1).pad4 = 0; S(1).unkC = 0;
        S(2).unk0 = 0; S(2).unk1 = 0; S(2).unk2 = 0; S(2).pad3 = 0; S(2).pad8 = 0; S(2).pad4 = 0; S(2).unkC = 0;
        S(3).unk0 = 0; S(3).unk1 = 0; S(3).unk2 = 0; S(3).pad3 = 0; S(3).pad8 = 0; S(3).pad4 = 0; S(3).unkC = 0;
        S(4).unk0 = 0; S(4).unk1 = 0; S(4).unk2 = 0; S(4).pad3 = 0; S(4).pad8 = 0; S(4).pad4 = 0; S(4).unkC = 0;
        S(5).unk0 = 0; S(5).unk1 = 0; S(5).unk2 = 0; S(5).pad3 = 0; S(5).pad8 = 0; S(5).pad4 = 0; S(5).unkC = 0;
        S(6).unk0 = 0; S(6).unk1 = 0; S(6).unk2 = 0; S(6).pad3 = 0; S(6).pad8 = 0; S(6).pad4 = 0; S(6).unkC = 0;
        S(7).unk0 = 0; S(7).unk1 = 0; S(7).unk2 = 0; S(7).pad3 = 0; S(7).pad8 = 0; S(7).pad4 = 0; S(7).unkC = 0;
        p = (B *)((Slot801D1120 *)p + 8);
    }
    lbl_801FFC18 = 0;
    return fn_80113FF8(arg1);
fail:
    return 0;
}

#pragma push
#pragma dont_inline off
void fn_801145CC(void) {
    extern s32 lbl_801FFC0C;
    extern s32 lbl_801FFC10;
    u8 i;
    s32 pad[2];
    if (lbl_801FFC0C == 0) {
        lbl_801FFC08 = 1;
    } else {
        for (i = 1; i < 0x10; i++) {
            s32 ok;
            s32 n = i;
            if (n <= 0 || n >= 0x10) {
                lbl_801FFC08 = 0xE;
                ok = 0;
            } else if (*(u8 *)((u8 *)lbl_801D1120 + n * 0x18 + 2) & 2) {
                ok = 1;
            } else {
                ok = 0;
            }
            if (ok != 0) {
                fn_80114C8C(n);
            }
        }
        lbl_801FFC08 = 0;
    }
    lbl_801FFC0C = 0;
    lbl_801FFC10 = 0;
}
#pragma pop
extern s32 fn_8011271C();
s32 fn_80114694(u32 arg0) {
    if (arg0 == 0) {
        lbl_801FFC08 = 0xD;
    }
    if (fn_8011271C() == 0) {
        lbl_801FFC08 = 0xD;
    } else {
        lbl_801FFC08 = 0;
        return 1;
    }
    return 0;
}

u8 fn_801146EC(void) {
    extern u8 lbl_801FFC08;
    return lbl_801FFC08;
}

#pragma scheduling off
s32 fn_801146F4(s32 arg0, u32 arg1) {
    extern s32 lbl_801FFC0C;
    extern s32 fn_801137A0(void *);
    u8 buf[16];
    if (lbl_801FFC0C == 0) {
        lbl_801FFC08 = 1;
    } else if (arg0 <= 0 || arg0 >= 0x10) {
        lbl_801FFC08 = 0xE;
    } else if (arg1 == 0) {
        lbl_801FFC08 = 0xD;
    } else if (fn_801137A0(lbl_801D1120) == 0) {
        lbl_801FFC08 = 0xB;
    } else {
        memcpy((void *)arg1, (u8 *)lbl_801D1120 + arg0 * 0x18, 4);
        lbl_801FFC08 = 0;
        return 1;
    }
    return 0;
}
#pragma scheduling reset
s32 fn_801147C4(s32 arg0, s32 *arg1) {
    extern s32 lbl_801FFC0C;
    extern u16 lbl_801FFC18;
    extern s32 fn_801146F4(s32 id, u8 *buf);
    struct { u8 pad[8]; u8 buf[8]; } s;
    if (lbl_801FFC0C == 0) {
        lbl_801FFC08 = 1;
        return 0;
    }
    if (arg0 < 1 || arg0 >= 16) {
        lbl_801FFC08 = 0xE;
        return 0;
    }
    if (lbl_801FFC18 & 0x1000) {
        lbl_801FFC08 = 0x15;
        return 0;
    }
    if (arg1 == NULL) {
        lbl_801FFC08 = 0xD;
    } else if (fn_801146F4(arg0, s.buf) != 0) {
        *arg1 = s.buf[2];
        lbl_801FFC08 = 0;
        return 1;
    }
    return 0;
}

extern s32 fn_801137A0(void *);
extern s32 fn_80113B80(s32, s32, s32);
extern s32 fn_801147C4(s32, s32 *);
extern s32 lbl_801FFC0C;
#pragma scheduling on
s32 fn_80114884(s32 arg0, s32 arg1) {
    s32 sp1C;
    s32 pad[3];

    if (lbl_801FFC0C == 0) {
        lbl_801FFC08 = 1;
    } else if (arg0 <= 0 || arg0 >= 0x10) {
        lbl_801FFC08 = 0xE;
    } else if (fn_801137A0(lbl_801D1120) == 0) {
        lbl_801FFC08 = 0xB;
    } else if (fn_801147C4(arg0, &sp1C) == 0) {
        lbl_801FFC08 = 9;
    } else if (sp1C != 3) {
        lbl_801FFC08 = 0x12;
    } else {
        arg1 |= 0x10000000;
        return fn_80113B80(arg0, arg1, 0xA);
    }
    return 0;
}
#pragma scheduling reset
s32 fn_80114960(s32 arg0, u16 arg1) {
    extern s32 lbl_801FFC0C;
    extern s32 fn_801137A0(void *);
    Slot801D1120 *base = lbl_801D1120;
    s32 ret = -1;
    s32 ok;
    s32 pad[4];
    if (lbl_801FFC0C == 0) {
        lbl_801FFC08 = 1;
    } else if (arg0 <= 0 || arg0 >= 0x10) {
        lbl_801FFC08 = 0xE;
    } else if (fn_801137A0(base) == 0) {
        lbl_801FFC08 = 0xB;
    } else {
        if (arg0 <= 0 || arg0 >= 0x10) {
            lbl_801FFC08 = 0xE;
            goto fail;
        }
        if (base[arg0].unk2 & 2) {
            ok = 1;
        } else {
fail:
            ok = 0;
        }
        if (ok == 0) {
            lbl_801FFC08 = 0x12;
        } else {
            Slot801D1120 *s = &base[arg0];
            ret = s->pad8;
            s->pad8 = arg1;
        }
    }
    return ret;
}

s32 fn_80114A70(s32 arg0, s32 arg1, void *arg2) {
    Slot801D1120 *base = lbl_801D1120;
    s8 sp34;
    s32 pad[10];
    void (*cb)(s32, s32, s32);
    u32 id;

    if (lbl_801FFC0C == 0) {
        lbl_801FFC08 = 1;
        return 0;
    }
    if (arg0 < 1 || arg0 >= 0x10) {
        lbl_801FFC08 = 0xE;
        return 0;
    }
    if (lbl_801FFC18 & 0x1000) {
        lbl_801FFC08 = 0x15;
        return 0;
    }
    id = arg1 & 0xFF;
    if (id == 0) {
        lbl_801FFC08 = 0xF;
        return 0;
    }
    if (arg0 <= 0 || arg0 >= 0x10) {
        lbl_801FFC08 = 0xE;
    } else if (fn_801137A0(base) == 0) {
        lbl_801FFC08 = 0xB;
    } else if (base[arg0].unk2 == 0) {
        if (id > fn_80113A80(1, &sp34)) {
            lbl_801FFC08 = 0xC;
        } else {
            base[arg0].unk0 = sp34;
            base[arg0].unk1 = arg1;
            base[arg0].unk2 = 2;
            base[arg0].pad3 = 0;
            base[arg0].pad8 = 0;
            base[arg0].pad4 = (s32)arg2;
            base[arg0].unkC = 0;
            if (fn_801138BC((u32 *)base) == 0) {
                lbl_801FFC08 = 0xA;
            } else {
                lbl_801FFC08 = 0;
                return 1;
            }
        }
    } else if (base[arg0].unk2 & 2) {
        lbl_801FFC08 = 0x11;
    } else if (id != base[arg0].unk1) {
        lbl_801FFC08 = 0xD;
    } else {
        base[arg0].unk2 = 3;
        base[arg0].pad4 = (s32)arg2;
        if (fn_801138BC((u32 *)base) == 0) {
            lbl_801FFC08 = 0xA;
        } else {
            if (!(base[arg0].pad8 & 1)) {
                fn_80113B80(arg0, 1, 0xA);
                cb = (void (*)(s32, s32, s32))base[arg0].pad4;
                if (cb != 0) {
                    cb(arg0, 1, 0);
                }
            }
            lbl_801FFC08 = 0;
            return 1;
        }
    }
    return 0;
}

s32 fn_80114C8C(s32 arg0) {
    extern s32 lbl_801FFC0C;
    extern u16 lbl_801FFC18;
    extern s32 fn_801137A0(void *);
    extern s32 fn_801138BC(void *);
    s32 pad[6];
    s32 ok;
    Slot801D1120 *s;
    s32 off;
    u8 *p;
    Slot801D1120 *base = lbl_801D1120;
    if (lbl_801FFC0C == 0) {
        lbl_801FFC08 = 1;
        return 0;
    }
    if (arg0 < 1 || arg0 >= 0x10) {
        lbl_801FFC08 = 0xE;
        return 0;
    }
    if (lbl_801FFC18 & 0x1000) {
        lbl_801FFC08 = 0x15;
        return 0;
    }
    if (fn_801137A0(base) == 0) {
        lbl_801FFC08 = 0xB;
    } else {
        if (arg0 <= 0 || arg0 >= 0x10) {
            lbl_801FFC08 = 0xE;
            goto fail;
        }
        if (base[arg0].unk2 & 2) {
            ok = 1;
        } else {
fail:
            ok = 0;
        }
        if (ok == 0) {
            lbl_801FFC08 = 0x12;
        } else {
            u8 *b2 = (u8 *)base + 2;
            off = arg0 * 0x18;
            p = b2 + off;
            *p &= ~2;
            if (*p == 0) {
                s = (Slot801D1120 *)((u8 *)base + off);
                ((u8 *)base)[off] = 0;
                s->unk1 = 0;
                b2[off] = 0;
                s->pad3 = 0;
                s->pad8 = 0;
                s->pad4 = 0;
                s->unkC = 0;
            }
            if (fn_801138BC(base) == 0) {
                lbl_801FFC08 = 0xA;
            } else {
                if (*p != 0) {
                    s = (Slot801D1120 *)((u8 *)base + off);
                    if (~s->pad8 & 2) {
                        void (*cb)(s32, s32, s32);
                        fn_80113B80(arg0, 2, 0xA);
                        cb = (void (*)(s32, s32, s32))s->pad4;
                        if (cb != 0) {
                            cb(arg0, 2, 0);
                        }
                    }
                }
                lbl_801FFC08 = 0;
                return 1;
            }
        }
    }
    return 0;
}

s32 fn_80115518(void);
s32 fn_80114E68(s32 arg0, s32 off, void *buf, s32 len, s32 mode) {
    s32 pad[12];
    s32 m = mode;
    Slot801D1120 *base = lbl_801D1120;
    s32 o;
    s32 ok;
    u32 lim;
    Slot801D1120 *e;
    if (lbl_801FFC0C == 0) {
        lbl_801FFC08 = 1;
        return 0;
    }
    if (arg0 < 1 || arg0 >= 0x10) {
        lbl_801FFC08 = 0xE;
        return 0;
    }
    if ((u32)m > 1) {
        lbl_801FFC08 = 0xD;
        return 0;
    }
    if ((off & 3) || ((s32)buf & 0x1F) || (len % 32 != 0)) {
        lbl_801FFC08 = 0xD;
        return 0;
    }
    if (lbl_801FFC18 & 0x1000) {
        lbl_801FFC08 = 0x15;
        return 0;
    }
    if (fn_801137A0(base) == 0) {
        lbl_801FFC08 = 0xB;
        goto fail;
    }
    if (arg0 <= 0 || arg0 >= 0x10) {
        lbl_801FFC08 = 0xE;
        ok = 0;
    } else if (base[arg0].unk2 & 2) {
        ok = 1;
    } else {
        ok = 0;
    }
    if (ok == 0) {
        lbl_801FFC08 = 0x12;
        goto fail;
    }
    o = arg0 * 0x18;
    e = (Slot801D1120 *)((u8 *)base + o);
    lim = e->unk1 << 13;
    if ((u32)off > lim) {
        lbl_801FFC08 = 0x10;
        goto fail;
    }
    if ((u32)(off + len) > lim) {
        lbl_801FFC08 = 0xF;
        goto fail;
    }
    if (m == 1) {
        if (fn_80115518() == 0) {
            lbl_801FFC08 = 0x15;
            goto fail;
        }
        m = 0;
        lbl_801FFC18 = 0;
        lbl_801FFC18 &= 0xFFFF0FFF;
        lbl_801FFC18 |= 0x1000;
        lbl_801FFC18 |= (u8)arg0;
        lbl_801FFC18 = lbl_801FFC18;
        if (fn_80112F24(off + (*((u8 *)base + o) << 13), (s32)buf, len, (s32)fn_80113FDC) == 0) {
            lbl_801FFC08 = 7;
            goto fail;
        }
        DCInvalidateRange(buf, len);
        lbl_801FFC08 = m;
        return 1;
    }
    if (fn_80112C9C(off + (*((u8 *)base + o) << 13), (s32)buf, len) == 0) {
        lbl_801FFC08 = 7;
        goto fail;
    }
    DCInvalidateRange(buf, len);
    if (~e->pad8 & 0x10) {
        if (fn_801137A0(base) == 0) {
            lbl_801FFC08 = 0xB;
        } else {
            if (arg0 <= 0 || arg0 >= 0x10) {
                lbl_801FFC08 = 0xE;
                ok = 0;
            } else if (e->unk2 & 2) {
                ok = 1;
            } else {
                ok = 0;
            }
            if (ok == 0) {
                lbl_801FFC08 = 0x12;
            } else {
                fn_80113B80(arg0, 0x10, 0xA);
            }
        }
    }
    if (~e->pad8 & 0x40) {
        void (*cb)(s32, s32, s32) = (void (*)(s32, s32, s32))((Slot801D1120 *)((u8 *)base + o))->pad4;
        if (cb != 0) {
            cb(arg0, 0x40, 0);
        }
    }
    lbl_801FFC08 = 0;
    return 1;
fail:
    return 0;
}

#pragma dont_inline off
s32 fn_801151B4(s32 arg0, u32 arg1, s32 arg2, s32 arg3, u32 arg4) {
    s32 pad[12];
    s32 ok;
    u32 limit;
    s32 off;
    Slot801D1120 *slot;
    Slot801D1120 *base = lbl_801D1120;
    s32 *flags;
    if (lbl_801FFC0C == 0) {
        lbl_801FFC08 = 1;
        return 0;
    }
    if (arg0 < 1 || arg0 >= 0x10) {
        lbl_801FFC08 = 0xE;
        return 0;
    }
    if (arg4 > 1) {
        lbl_801FFC08 = 0xD;
        return 0;
    }
    if ((arg1 & 3) || (arg2 & 0x1F) || (arg3 % 32) != 0) {
        lbl_801FFC08 = 0xD;
        return 0;
    }
    if (lbl_801FFC18 & 0x1000) {
        lbl_801FFC08 = 0x15;
        return 0;
    }
    if (fn_801137A0(base) == 0) {
        lbl_801FFC08 = 0xB;
        goto fail;
    }
    if (arg0 <= 0 || arg0 >= 0x10) {
        lbl_801FFC08 = 0xE;
        ok = 0;
    } else if (base[arg0].unk2 & 2) {
        ok = 1;
    } else {
        ok = 0;
    }
    if (ok == 0) {
        lbl_801FFC08 = 0x12;
        goto fail;
    }
    off = arg0 * 0x18;
    slot = (Slot801D1120 *)((u8 *)base + off);
    if (slot->pad3 == 1) {
        lbl_801FFC08 = 0x13;
        goto fail;
    }
    limit = slot->unk1 << 13;
    if (arg1 > limit) {
        lbl_801FFC08 = 0x10;
        goto fail;
    }
    if (arg1 + arg3 > limit) {
        lbl_801FFC08 = 0xF;
        goto fail;
    }
    if ((s32)arg4 == 1) {
        if (fn_80115518() == 0) {
            lbl_801FFC08 = 0x15;
            goto fail;
        }
        arg4 = 0;
        lbl_801FFC18 = 0;
        lbl_801FFC18 &= 0xFFFF0FFF;
        lbl_801FFC18 |= 0x1000;
        lbl_801FFC18 |= (u8)arg0;
        lbl_801FFC18 |= 0x100;
        DCFlushRange((void *)arg2, arg3);
        if (fn_8011304C(arg1 + (*(u8 *)((u8 *)base + off) << 13), arg2, arg3, (s32)fn_80113FC0) == 0) {
            lbl_801FFC08 = 8;
            goto fail;
        }
        lbl_801FFC08 = arg4;
        return 1;
    }
    DCFlushRange((void *)arg2, arg3);
    if (fn_80112DE0(arg1 + (*(u8 *)((u8 *)base + off) << 13), (void *)arg2, arg3) == 0) {
        lbl_801FFC08 = 8;
        goto fail;
    }
    flags = &slot->pad8;
    if (~*flags & 0x20) {
        if (fn_801137A0(base) == 0) {
            lbl_801FFC08 = 0xB;
        } else {
            if (arg0 <= 0 || arg0 >= 0x10) {
                lbl_801FFC08 = 0xE;
                ok = 0;
            } else if (slot->unk2 & 2) {
                ok = 1;
            } else {
                ok = 0;
            }
            if (ok == 0) {
                lbl_801FFC08 = 0x12;
            } else {
                fn_80113B80(arg0, 0x20, 0xA);
            }
        }
    }
    if (~*flags & 0x80) {
        void (*cb)(s32, s32, s32) = (void (*)(s32, s32, s32))((Slot801D1120 *)((u8 *)base + off))->pad4;
        if (cb != 0) {
            cb(arg0, 0x80, 0);
        }
    }
    lbl_801FFC08 = 0;
    return 1;
fail:
    return 0;
}
#pragma dont_inline on
s32 fn_80115518(void) {
    extern s32 lbl_801FFC0C;
    extern u16 lbl_801FFC18;
    extern s32 fn_801137A0(void *);
    Slot801D1120 *base = lbl_801D1120;
    u32 st;
    s32 pad[6];
    if (lbl_801FFC0C == 0) {
        lbl_801FFC08 = 1;
        return 0;
    }
    st = lbl_801FFC18 & 0xF000;
    if (st == 0x1000) {
        return 0;
    }
    if (st != 0 && st == 0x2000) {
        Slot801D1120 *s;
        s32 idx;
        u32 hi;
        u16 v;
        s32 ok;
        ok = 0;
        v = lbl_801FFC18;
        hi = lbl_801FFC18 & 0xF00;
        lbl_801FFC18 = ok;
        idx = (u8)v;
        if (hi == 0) {
            s = &base[idx];
            if (~s->pad8 & 0x10) {
                if (fn_801137A0(base) == 0) {
                    lbl_801FFC08 = 0xB;
                } else {
                    if (idx <= 0 || idx >= 0x10) {
                        lbl_801FFC08 = 0xE;
                    } else if (base[idx].unk2 & 2) {
                        ok = 1;
                    } else {
                        ok = 0;
                    }
                    if (ok == 0) {
                        lbl_801FFC08 = 0x12;
                    } else {
                        fn_80113B80(idx, 0x10, 0xA);
                    }
                }
            }
            if (~s->pad8 & 0x40) {
                void (*cb)(s32, s32, s32) = (void (*)(s32, s32, s32))base[idx].pad4;
                if (cb != 0) {
                    cb(idx, 0x40, 0);
                }
            }
        } else {
            s = &base[idx];
            if (~s->pad8 & 0x20) {
                if (fn_801137A0(base) == 0) {
                    lbl_801FFC08 = 0xB;
                } else {
                    if (idx <= 0 || idx >= 0x10) {
                        lbl_801FFC08 = 0xE;
                    } else if (base[idx].unk2 & 2) {
                        ok = 1;
                    } else {
                        ok = 0;
                    }
                    if (ok == 0) {
                        lbl_801FFC08 = 0x12;
                    } else {
                        fn_80113B80(idx, 0x20, 0xA);
                    }
                }
            }
            if (~s->pad8 & 0x80) {
                void (*cb)(s32, s32, s32) = (void (*)(s32, s32, s32))base[idx].pad4;
                if (cb != 0) {
                    cb(idx, 0x80, 0);
                }
            }
        }
    }
    return 1;
}

void fn_80115734(s32 arg0, s32 arg1, u32 arg2) {
    extern s32 lbl_801FEFB4;
    extern s32 lbl_801FFC24;
    extern s32 lbl_801FFC28;
    extern s32 lbl_801FFC30;
    extern s32 lbl_801FFC3C;
    switch (arg1) {
    case 1:
        lbl_801FFC24 = arg0;
        break;
    case 2:
        lbl_801FFC24 = 0;
        break;
    case 0x100:
        switch (arg2 & 0xF00000) {
        case 0x200000:
            if ((arg2 & 0xFFFF) == 0x120) {
                lbl_801FFC28 = 1;
            }
            break;
        case 0xF00000:
            lbl_801FEFB4 = 1;
            if (lbl_801FFC3C != 0) {
                lbl_801FFC3C = 2;
            }
            break;
        }
        break;
    case 0x10:
        lbl_801FFC30 = 0x10;
        break;
    case 0x20:
        lbl_801FFC30 = 0x20;
        break;
    }
}

#pragma peephole off
s32 fn_801157F4(s32 arg0, s32 arg1, s32 arg2) {
    extern s32 fn_80114328(s32, s32, s32);
    extern void fn_80115734(void);
    extern u8 lbl_801FEFB0;
    extern u8 lbl_801FEFB1;
    extern s32 lbl_801FEFB4;
    extern s32 lbl_801FFC20;
    extern s32 lbl_801FFC24;
    extern s32 lbl_801FFC28;
    extern s32 lbl_801FFC2C;
    extern u8 lbl_801FFC34;
    extern s32 lbl_801FFC38;
    extern s32 lbl_801FFC3C;
    extern s32 lbl_801FFC40;
    if (fn_80114328(arg0, 0xA, 0) == 0) {
        lbl_801FFC34 = 0x87;
    } else if (fn_80114A70(arg1, arg2, fn_80115734) == 0) {
        lbl_801FFC34 = 0x87;
    } else {
        lbl_801FFC24 = arg1;
        lbl_801FEFB4 = 1;
        lbl_801FFC20 = arg1;
        lbl_801FEFB1 = arg2;
        lbl_801FEFB0 = arg2;
        lbl_801FFC28 = 0;
        lbl_801FFC2C = 0;
        lbl_801FFC34 = 0;
        lbl_801FFC3C = 0;
        lbl_801FFC40 = 0;
        lbl_801FFC38 = 0;
        return 1;
    }
    return 0;
}
#pragma peephole reset
void fn_801158B0(void) {
    extern u8 lbl_801FEFB0;
    extern u8 lbl_801FEFB1;
    extern s32 lbl_801FEFB4;
    extern s32 lbl_801FFC20;
    extern s32 lbl_801FFC24;
    extern s32 lbl_801FFC28;
    extern s32 lbl_801FFC2C;
    extern u8 lbl_801FFC34;
    extern s32 lbl_801FFC38;
    extern s32 lbl_801FFC3C;
    extern s32 lbl_801FFC40;
    if (fn_80114C8C(lbl_801FFC24) == 0) {
        lbl_801FFC34 = 0x87;
        return;
    }
    lbl_801FEFB4 = 1;
    lbl_801FFC24 = 0;
    lbl_801FFC20 = 0;
    lbl_801FEFB1 = 1;
    lbl_801FEFB0 = 1;
    lbl_801FFC28 = 0;
    lbl_801FFC2C = 0;
    lbl_801FFC34 = 0;
    lbl_801FFC3C = 0;
    lbl_801FFC40 = 0;
    lbl_801FFC38 = 0;
}
#pragma scheduling reset
s32 fn_8011591C(void) {
    extern s32 OSGetTick();
    extern void OSReport(const char *, ...);
    extern s32 fn_80114884(s32);
    extern char lbl_801A1560[];
    extern s32 lbl_801FFC24;
    extern s32 lbl_801FFC28;
    extern u8 lbl_801FFC34;
    s32 start;
    s32 ok;
    u32 hz;
    u32 t;

    if (lbl_801FFC24 != 0) {
        lbl_801FFC28 = 0;
        if (fn_80114884(0x100120) == 0) {
            lbl_801FFC34 = 0x87;
        } else {
            start = OSGetTick();
            while (hz = *(u32 *)0x800000F8 >> 2U, lbl_801FFC28 != 1) {
                t = OSGetTick() - start;
                if (t & 0x80000000) {
                    t = (0x80000000 - start) + OSGetTick();
                }
                if (t / hz >= 10U) {
                    OSReport(lbl_801A1560);
                    ok = 0;
                    goto done;
                }
            }
            ok = 1;
done:
            if (ok == 0) {
                lbl_801FFC34 = 0x88;
            } else {
                lbl_801FFC34 = 0;
                return 1;
            }
        }
    }
    start = OSGetTick();
    hz = *(u32 *)0x800000F8 >> 2U;
    do {
    } while ((OSGetTick() - start) / hz < 5U);
    return 0;
}

#pragma peephole off
s32 fn_80115A3C(char *arg0, u32 arg1) {
    extern u8 lbl_801FFC34;
    extern s32 lbl_801FFC3C;
    extern s32 fn_801162C4();
    extern u32 *fn_80116200(s32, s32, s32);
    extern u32 *fn_80116408(s32, s32);
    u32 *p;
    u32 *buf;
    if (arg0 == 0) {
        lbl_801FFC34 = 0xB0;
    } else if (arg1 & ~0xE03) {
        lbl_801FFC34 = 0xB0;
    } else if (lbl_801FFC3C != 0) {
        lbl_801FFC34 = 0xA1;
    } else {
        buf = fn_80116200(0, strlen(arg0) + 5, 0);
        *buf = arg1;
        memcpy(buf + 1, arg0, strlen(arg0) + 1);
        if (fn_801162C4(1, 0) != 0) {
            p = fn_80116408(1, 1);
            if (p != 0) {
                if (*p != 0) {
                    lbl_801FFC34 = *p;
                } else {
                    lbl_801FFC34 = 0;
                    return p[1];
                }
            }
        }
    }
    return -1;
}
#pragma peephole reset
s32 fn_80115B44(s32 arg0) {
    extern u8 lbl_801FFC34;
    extern s32 lbl_801FFC3C;
    extern s32 fn_801162C4();
    extern s32 *fn_80116200(s32, s32, s32);
    extern u32 *fn_80116408(s32, s32);
    u32* p;
    if (arg0 == 0) {
        lbl_801FFC34 = 0xB0;
    } else if (arg0 == -1) {
        lbl_801FFC34 = 0xB0;
    } else if (lbl_801FFC3C != 0) {
        lbl_801FFC34 = 0xA1;
    } else {
        *fn_80116200(2, 4, 0) = arg0;
        if (fn_801162C4(1, 0) != 0) {
            p = fn_80116408(3, 1);
            if (p != 0) {
                lbl_801FFC34 = *p;
                return 1;
            }
        }
    }
    return 0;
}

s32 fn_80115BF8(s32 arg0, u32 arg1, u32 arg2) {
    extern u8 lbl_801FFC34;
    extern s32 lbl_801FFC3C;
    extern s32 fn_8011657C();
    volatile u32 sp18;
    u32 pad;
    s32 r;

    sp18 = arg2;
    if (arg0 == 0) {
        lbl_801FFC34 = 0xB0;
    } else if (arg0 == -1) {
        lbl_801FFC34 = 0xB0;
    } else if (arg1 == 0) {
        lbl_801FFC34 = 0xB0;
    } else if (arg2 == 0) {
        return 0;
    } else if (lbl_801FFC3C != 0) {
        lbl_801FFC34 = 0xA1;
    } else {
        r = fn_8011657C(arg0, arg1, sp18, 0);
        sp18 -= r;
        if (r < 0) {
            lbl_801FFC34 = 0x84;
            return -1;
        }
        lbl_801FFC34 = 0;
        return arg2 - sp18;
    }
    return -1;
}

s32 fn_80115CD0(s32 arg0, u32 arg1, u32 arg2) {
    extern u8 lbl_801FFC34;
    extern s32 lbl_801FFC3C;
    extern s32 fn_80116640();
    volatile u32 sp18;
    u32 pad;
    s32 r;

    sp18 = arg2;
    if (arg0 == 0) {
        lbl_801FFC34 = 0xB0;
    } else if (arg0 == -1) {
        lbl_801FFC34 = 0xB0;
    } else if (arg1 == 0) {
        lbl_801FFC34 = 0xB0;
    } else if (arg2 == 0) {
        return 0;
    } else if (lbl_801FFC3C != 0) {
        lbl_801FFC34 = 0xA1;
    } else {
        r = fn_80116640(arg0, arg1, sp18, 0);
        sp18 -= r;
        if (r < 0) {
            lbl_801FFC34 = 0x83;
            return -1;
        }
        lbl_801FFC34 = 0;
        return arg2 - sp18;
    }
    return -1;
}

#pragma push
#pragma peephole on
s32 fn_80115DA8(s32 arg0, void *arg1) {
    extern u8 lbl_801FFC34;
    extern s32 lbl_801FFC3C;
    extern s32 fn_801162C4();
    extern s32 *fn_80116200(s32, s32, s32);
    extern u32 *fn_80116408(s32, s32);
    extern void *memcpy(void *, const void *, u32);
    u32 *p;

    if (arg0 == 0) {
        lbl_801FFC34 = 0xB0;
        goto end;
    }
    if (arg0 == -1) {
        lbl_801FFC34 = 0xB0;
        goto end;
    }
    if (arg1 == 0) {
        lbl_801FFC34 = 0xB0;
        goto end;
    }
    if (lbl_801FFC3C != 0) {
        lbl_801FFC34 = 0xA1;
        goto end;
    }
    *fn_80116200(0xC, 4, 0) = arg0;
    if (fn_801162C4(1, 0) != 0) {
        p = fn_80116408(0xD, 1);
        if (p != 0) {
            if (arg1 != 0) {
                memcpy(arg1, p + 1, 0x24);
            }
            if (*p != 0) {
                lbl_801FFC34 = *p;
                goto end;
            }
            lbl_801FFC34 = 0;
            return 1;
        }
    }
end:
    return 0;
}
#pragma pop
s32 fn_80115EA8(char *arg0, void *arg1) {
    extern u8 lbl_801FFC34;
    extern s32 lbl_801FFC3C;
    extern s32 fn_801162C4();
    extern char *fn_80116200(s32, s32, s32);
    extern u32 *fn_80116408(s32, s32);
    extern int strlen(const char *);
    extern void *memcpy(void *, const void *, u32);
    extern char *fn_800EF0E8(char *, const char *);
    u32 *r;
    if (arg0 == NULL) {
        lbl_801FFC34 = 0xB0;
    } else if (arg1 == NULL) {
        lbl_801FFC34 = 0xB0;
    } else if (lbl_801FFC3C != 0) {
        lbl_801FFC34 = 0xA1;
    } else {
        fn_800EF0E8(fn_80116200(0x10, strlen(arg0) + 1, 0), arg0);
        if (fn_801162C4(1, 0) != 0) {
            r = fn_80116408(0x11, 1);
            if (r != NULL) {
                if (arg1 != NULL) {
                    memcpy(arg1, r + 1, 0x124);
                }
                if (r[0] != 0) {
                    lbl_801FFC34 = r[0];
                } else {
                    lbl_801FFC34 = 0;
                    return 1;
                }
            }
        }
    }
    return 0;
}

#pragma scheduling off
s32 fn_80115FA0(void *arg0) {
    extern u8 lbl_801FFC34;
    extern s32 lbl_801FFC3C;
    extern s32 fn_801162C4();
    extern s32 *fn_80116200();
    extern u32 *fn_80116408();
    extern void *memcpy(void *, const void *, u32);
    u32 *r;
    if (arg0 == 0) {
        lbl_801FFC34 = 0xB0;
    } else if (lbl_801FFC3C != 0) {
        lbl_801FFC34 = 0xA1;
    } else {
        s32 *p = fn_80116200(0x12, 4, 0);
        *p = 0;
        if (fn_801162C4(1, 0) != 0) {
            r = fn_80116408(0x13, 1);
            if (r != 0) {
                if (arg0 != 0) {
                    memcpy(arg0, r + 1, 0x124);
                }
                if (*r != 0) {
                    lbl_801FFC34 = *r;
                } else {
                    lbl_801FFC34 = 0;
                    return 1;
                }
            }
        }
    }
    return 0;
}
#pragma scheduling reset
s32 fn_80116078(void) {
    extern u8 lbl_801FEFB1;
    extern s32 lbl_801FFC24;
    if ((s32) lbl_801FFC24 == 0) {
        return 0;
    }
    return (lbl_801FEFB1 << 0xD) - 0x18;
}

s32 fn_8011609C(s32 arg0, u32 arg1, u32 arg2) {
    extern u8 lbl_801FFC34;
    extern s32 lbl_801FFC24;
    extern u8 lbl_801FEFB1;
    extern s32 lbl_801FFC38;
    extern s32 lbl_801FFC3C;
    extern s32 lbl_801FFC40;
    extern s32 fn_80116640();
    if (arg0 == 0) {
        lbl_801FFC34 = 0xB0;
    } else if (arg0 == -1) {
        lbl_801FFC34 = 0xB0;
    } else if (arg1 == 0) {
        lbl_801FFC34 = 0xB0;
    } else if (arg2 != 0) {
        u32 lim;
        if (lbl_801FFC24 == 0) {
            lim = 0;
        } else {
            lim = (lbl_801FEFB1 << 13) - 0x18;
        }
        if (arg2 > lim) {
            lbl_801FFC34 = 0xA0;
        } else if (lbl_801FFC3C != 0) {
            lbl_801FFC34 = 0xA1;
        } else {
            lbl_801FFC40 = arg1;
            lbl_801FFC3C = 1;
            lbl_801FFC38 = 0;
            if (fn_80116640(arg0, arg1, arg2, 1) >= 0) {
                return 1;
            }
        }
    }
    return 0;
}

s32 fn_80116178(s32 *arg0) {
    s32 fn_8011670C(s32, s32);
    s32 fn_80116970(s32, s32);
    extern s32 lbl_801FFC38;
    extern s32 lbl_801FFC3C;
    extern s32 lbl_801FFC40;
    extern s32 lbl_801FFC44;
    if ((s32) lbl_801FFC3C != 0) {
        if ((s32) lbl_801FFC38 != 0) {
            if (arg0 != NULL) {
                *arg0 = fn_8011670C(lbl_801FFC40, lbl_801FFC44);
            }
        } else if (arg0 != NULL) {
            *arg0 = fn_80116970(lbl_801FFC40, lbl_801FFC44);
        }
        lbl_801FFC3C = 0;
        return 1;
    }
    return 0;
}

char *fn_80116200(s32 arg0, s32 arg1, s32 arg2) {
    extern char lbl_801D1340[];
    extern s32 lbl_801FFC48;
    u32 *p;
    u32 v;
    lbl_801FFC48 += 1;
    p = (u32 *)(lbl_801D1340 + 8);
    *(s32 *)(lbl_801D1340 + 8) = arg0;
    *(s32 *)(lbl_801D1340 + 0xC) = lbl_801FFC48;
    *(s32 *)(lbl_801D1340 + 0) = arg1 + 0x10;
    *(s16 *)(lbl_801D1340 + 4) = 0;
    *(s16 *)(lbl_801D1340 + 6) = 0x120;
    if (arg2 != 0) {
        v = p[0];
        p[0] = (((((v & 0xFFFF) << 8) & 0xFF00) | ((v & 0xFFFF) >> 8)) << 16) | ((((v >> 16) & 0xFF) << 8) | ((v >> 24) & 0xFF));
        v = p[1];
        p[1] = (((((v & 0xFFFF) << 8) & 0xFF00) | ((v & 0xFFFF) >> 8)) << 16) | ((((v >> 16) & 0xFF) << 8) | ((v >> 24) & 0xFF));
        v = *(u32 *)lbl_801D1340;
        *(u32 *)lbl_801D1340 = (((((v & 0xFFFF) << 8) & 0xFF00) | ((v & 0xFFFF) >> 8)) << 16) | ((((v >> 16) & 0xFF) << 8) | ((v >> 24) & 0xFF));
        __sthbrx(*(u16 *)(lbl_801D1340 + 6), lbl_801D1340 + 6, 0);
    }
    return (char *)(p + 2);
}

s32 fn_801162C4(u8 arg0, char* arg1) {
    extern char lbl_801A1560[];
    extern char lbl_801D1340[];
    extern volatile s32 lbl_801FEFB4;
    extern s32 lbl_801FFC24;
    extern volatile s32 lbl_801FFC2C;
    extern u8 lbl_801FFC34;
    extern s32 fn_801151B4();
    extern s32 fn_80114960();
    extern void OSReport(const char*, ...);
    extern void* memcpy(void*, const void*, unsigned long);
    char* str = lbl_801A1560;
    s32 temp;
    u8 i;

    temp = fn_80114960(lbl_801FFC24, 0xA0);
    while (lbl_801FFC2C != 0) {}
    while (lbl_801FEFB4 == 0) {}
    lbl_801FEFB4 = 0;
    lbl_801FFC2C = 1;
    for (i = 0; i < arg0; i++) {
        if (fn_801151B4(lbl_801FFC24, (u8)i << 13, lbl_801D1340, 0x2000, 0) == 0) {
            lbl_801FFC34 = 0x83;
            fn_80114960(lbl_801FFC24, temp);
            OSReport(str + 0x90, str + 0xA4);
            return 0;
        }
        if (arg0 > 1) {
            memcpy(lbl_801D1340, arg1, 0x2000);
            arg1 += 0x2000;
        }
    }
    fn_80114960(lbl_801FFC24, temp);
    if (fn_80114884(lbl_801FFC24, 0xF00000) == 0) {
        lbl_801FFC34 = 0x87;
        OSReport(str + 0x90, str + 0xC4);
        return 0;
    }
    lbl_801FFC34 = 0;
    return 1;
}

extern s32 fn_80114E68(s32, s32, void *, s32, s32);
void fn_80116570(void);
#pragma opt_common_subs off
void *fn_80116408(u32 arg0, s32 arg1) {
    extern char lbl_801A1560[];
    extern char lbl_801D1340[];
    extern s32 lbl_801FEFB4;
    extern s32 lbl_801FFC24;
    extern u8 lbl_801FFC34;
    extern s32 lbl_801FFC48;
    extern s32 fn_80114960();
    s32 tick;
    s32 rem;
    s32 saved;
    u32 div;
    u32 *p;
    u32 *ret;
    s32 ok;
    u32 elapsed;

    tick = OSGetTick();
    rem = 0x80000000 - tick;
    while (div = *(u32 *)0x800000F8 >> 2, lbl_801FEFB4 != 1) {
        elapsed = OSGetTick() - tick;
        if (elapsed & 0x80000000) {
            elapsed = rem + OSGetTick();
        }
        if (elapsed / div >= 10) {
            OSReport(lbl_801A1560);
            ok = 0;
            goto done;
        }
    }
    ok = 1;
done:
    if (ok == 0) {
        lbl_801FFC34 = 0x88;
        goto fail;
    }
    saved = fn_80114960(lbl_801FFC24, 0x50);
    if (fn_80114E68(lbl_801FFC24, 0, lbl_801D1340, 0x2000, 0) == 0) {
        lbl_801FFC34 = 0x84;
        fn_80114960(lbl_801FFC24, saved);
        goto fail;
    }
    p = (u32 *)(lbl_801D1340 + 8);
    ret = p + 2;
    fn_80114960(lbl_801FFC24, saved);
    if (p[0] != arg0) {
        lbl_801FFC34 = 0x81;
        goto fail;
    }
    if (p[1] != lbl_801FFC48) {
        lbl_801FFC34 = 0x82;
        goto fail;
    }
    if (arg1 != 0) {
        fn_80116570();
    }
    lbl_801FFC34 = 0;
    return ret;
fail:
    fn_80116570();
    return 0;
}
#pragma opt_common_subs reset
void fn_80116570(void) {
    extern s32 lbl_801FFC2C;
    lbl_801FFC2C = 0;
}

#pragma scheduling on
s32 fn_8011657C(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    extern s32 fn_801162C4();
    extern s32 fn_8011670C(s32, s32);
    typedef struct { s32 a; s16 b; s16 c; s32 d; s32 e; s32 f; s32 g; } Hdr;
    extern Hdr lbl_801D1340;
    extern s32 lbl_801FFC30;
    extern s32 lbl_801FFC44;
    extern s32 lbl_801FFC48;
    s32 pad[15];
    lbl_801FFC48 += 1;
    lbl_801D1340.d = 4;
    lbl_801D1340.e = lbl_801FFC48;
    lbl_801D1340.a = 0x18;
    lbl_801D1340.b = 0;
    lbl_801D1340.c = 0x120;
    lbl_801D1340.f = arg0;
    lbl_801D1340.g = arg2;
    lbl_801FFC30 = 0;
    if (fn_801162C4(1, 0) != 0) {
        if (arg3 == 0) {
            return fn_8011670C(arg1, arg2);
        }
        lbl_801FFC44 = arg2;
        return 0;
    }
    return -1;
}
#pragma scheduling on
s32 fn_80116640(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    extern s32 fn_801162C4();
    extern s32 fn_80116970(s32, s32);
    extern struct { s32 a; s16 b; s16 c; s32 d; s32 e; s32 f; s32 g; } lbl_801D1340;
    extern s32 lbl_801FFC30;
    extern s32 lbl_801FFC44;
    extern s32 lbl_801FFC48;
    s32 pad[14];
    pad[0] = 0;
    lbl_801FFC48 += 1;
    lbl_801D1340.d = 6;
    lbl_801D1340.e = lbl_801FFC48;
    lbl_801D1340.a = 0x1C;
    lbl_801D1340.b = 0;
    lbl_801D1340.c = 0x120;
    lbl_801D1340.f = arg0;
    lbl_801D1340.g = arg2;
    if (fn_801162C4(1, 0) != 0) {
        lbl_801FFC30 = 0;
        if (arg3 == 0) {
            return fn_80116970(arg1, arg2);
        }
        lbl_801FFC44 = arg2;
        return 0;
    }
    return -1;
}
#pragma scheduling reset
s32 fn_8011670C(s32 arg0, u32 arg1) {
    extern char lbl_801A1560[];
    extern u8 lbl_801FEFB0;
    extern s32 lbl_801FFC20;
    extern s32 lbl_801FFC24;
    extern s32 lbl_801FFC2C;
    extern s32 lbl_801FFC30;
    extern u8 lbl_801FFC34;
    extern void fn_80115734(void);
    extern s32 fn_80114E68(s32, s32, s32, s32, s32);
    extern s32 fn_80114960(s32, s32);
    extern s32 fn_80114C8C(s32);
    extern void fn_801147C4(s32, s32 *);
    extern s32 fn_80113328(s32, u8);
    extern u32 fn_801135B8(s32, s32);
    extern u8 fn_801146EC(void);
    extern void fn_800ED4AC(char *, char *, ...);
    extern s32 fn_801133A0(s32);
    extern s32 fn_80114A70(s32, u8, void *);
    extern u32 *fn_80116408(s32, s32);
    extern void OSReport(char *, ...);
    s32 sp118;
    char sp14[0x104];
    s32 sp10;
    s32 ok = 1;
    s32 q = lbl_801FFC20;
    u8 b = lbl_801FEFB0;
    u32 blk = b << 13;
    u32 n = arg1 / blk;
    s32 rem = ((arg1 - n * blk) + 0x1F) & ~0x1F;
    char *strs = lbl_801A1560;
    s32 p = arg0;
    s32 t;
    u32 *r;
    u8 e;

    if (rem != 0) {
        while ((u32)lbl_801FFC30 != 0x20) {
        }
        fn_80114E68(q, 0, p, rem, 0);
        p += rem;
    }
    if (n != 0) {
        t = fn_80114960(q, 0);
        fn_80114960(q, t);
        if (fn_80114C8C(q) == 0) {
            OSReport(strs + 0x90, strs + 0xE8);
            ok = 0;
        } else {
            do {
                fn_801147C4(q, &sp118);
            } while (sp118 != 0);
            if (fn_80113328(q, b) == 0) {
                OSReport(strs + 0x90, strs + 0x108);
                ok = 0;
            } else {
                do {
                    fn_801147C4(q, &sp118);
                } while (sp118 != 3);
                if (n * b != fn_801135B8(q, p)) {
                    e = fn_801146EC();
                    fn_800ED4AC(sp14, strs + 0x130, e);
                    OSReport(strs + 0x90, sp14);
                    ok = 0;
                }
                if (fn_801133A0(q) == 0) {
                    OSReport(strs + 0x160);
                    ok = 0;
                } else {
                    do {
                        fn_801147C4(q, &sp10);
                    } while (sp10 != 0);
                    if (fn_80114A70(q, b, fn_80115734) == 0) {
                        OSReport(strs + 0x180);
                        ok = 0;
                    } else {
                        do {
                            fn_801147C4(q, &sp10);
                        } while (sp10 != 3);
                    }
                }
            }
        }
        fn_80114960(lbl_801FFC24, t);
    }
    r = fn_80116408(5, 0);
    if (r == 0) {
        ok = 0;
    } else {
        if (*r != 0) {
            lbl_801FFC34 = *r;
            ok = 0;
        } else {
            lbl_801FFC34 = 0;
        }
    }
    lbl_801FFC2C = 0;
    if (ok == 1) {
        return arg1;
    }
    return -1;
}

s32 fn_80116970(s32 arg0, s32 arg1) {
    extern char lbl_801A1560[];
    extern u8 lbl_801FEFB0;
    extern s32 lbl_801FFC20;
    extern s32 lbl_801FFC24;
    extern u8 lbl_801FFC34;
    extern s32 fn_801133D8(s32, s32, u32);
    extern s32 fn_801147C4(s32, s32 *);
    extern s32 fn_80114960();
    extern u32 *fn_80116408(s32, s32);
    s32 sp18;
    s32 sp14;
    s32 sp10;
    u32 *p;
    char *str = lbl_801A1560;
    s32 a = lbl_801FFC20;
    s32 b = lbl_801FEFB0;
    u32 blocks = (u32)(arg1 + 0x1FFF) >> 13;
    s32 t;
    t = fn_80114960(a, 0);
    fn_80114960(a, t);
    if (fn_80114C8C(a) == 0) {
        OSReport(str + 0x90, str + 0x198);
    } else {
        while (1) {
            fn_801147C4(a, &sp18);
            if (sp18 != 0) continue;
            if (fn_80113328(a, b) != 0) break;
            OSReport(str + 0x90, str + 0x1BC);
        }
        do {
            fn_801147C4(a, &sp18);
        } while (sp18 != 3);
        if (fn_801133D8(a, arg0, blocks) == 0) {
            OSReport(str + 0x90, str + 0x1E4);
        }
        do {
            fn_801147C4(a, &sp10);
        } while (sp10 == 3);
        if (fn_801133A0(a) == 0) {
            OSReport(str + 0x160);
        } else {
            do {
                fn_801147C4(a, &sp10);
            } while (sp10 == 0);
            if (fn_80114A70(a, b, fn_80115734) == 0) {
                OSReport(str + 0x180);
            }
        }
    }
    fn_80114960(lbl_801FFC24, t);
    p = fn_80116408(7, 1);
    if (p != 0) {
        if (*p != 0) {
            lbl_801FFC34 = *p;
        } else {
            lbl_801FFC34 = 0;
            return p[1];
        }
    }
    return -1;
}

#pragma peephole off
s32 fn_80116B30(void) {
    typedef struct { u8 d[16]; } E;
    typedef struct { u8 pad0[0x208]; E a[8]; E b[4]; u32 ca; u32 cb; } G;
    extern void *gx;
    extern s32 fn_8011B3A4();
    s32 t = fn_8011B3A4();
    G *g;
    u32 n;
    s32 i;
    if (t != 8 && t != 9 && t != 0xA) {
        g = (G *)gx;
        n = g->ca;
        i = n & 7;
        g->ca = n + 1;
        return (s32)&g->a[i];
    }
    g = (G *)gx;
    n = g->cb;
    i = n & 3;
    g->cb = n + 1;
    return (s32)&g->b[i];
}
s32 fn_80116BAC(u32 arg0) {
    extern void *gx;
    if (arg0 >= 0x14) {
        return 0;
    }
    return (s32)((u8 *)gx + 0x2D0 + (arg0 << 4));
}
#pragma peephole reset
extern void PPCMtwpar(u32);
extern void __GXInitGX(void);
void *GXInit(void *base, u32 size) {
    u32 i;
    u32 hid2;
    u32 t;
    u8 *d = gxData_801D3340;
    *((u8 *)gx + 0x4F0) = 0;
    *((u8 *)gx + 0x4F1) = 1;
    GXW(0x4DC) = 0;
    GXW(0x4E0) = 0;
    *(u16 *)((u8 *)gx + 4) = 0;
    __piReg = (void *)0xCC003000;
    __cpReg = (void *)0xCC000000;
    __peReg = (void *)0xCC001000;
    __memReg = (void *)0xCC004000;
    __GXFifoInit();
    GXInitFifoBase((GXFifoObjTmp *)(d + 0x4F8), base, size);
    GXSetCPUFifo((GXFifoObjTmp *)(d + 0x4F8));
    GXSetGPFifo((GXFifoObjTmp *)(d + 0x4F8));
    __GXPEInit();
    hid2 = PPCMfhid2();
    PPCMtwpar(0x0C008000);
    PPCMthid2(hid2 | 0x40000000);
    GXW(0x204) = 0;
    GXTOP(0x204, 0);
    GXW(0x124) = 0xFF;
    GXTOP(0x124, 0xF);
    GXW(0x7C) = 0;
    GXTOP(0x7C, 0x22);
    for (i = 0; i < 16; i++) {
        GXW(0x130 + i * 4) = 0;
        GXW(0x170 + i * 4) = 0;
        GXW(0x100 + (i >> 1) * 4) = 0;
        GXW(0x49C + i * 4) = 0xFF;
        GXTOP(0x130 + i * 4, 0xC0 + i * 2);
        GXTOP(0x170 + i * 4, 0xC1 + i * 2);
        GXTOP(0x1B0 + (i >> 1) * 4, 0xF6 + (i >> 1));
        GXTOP(0x100 + (i >> 1) * 4, 0x28 + (i >> 1));
    }
    GXW(0x120) = 0;
    GXTOP(0x120, 0x27);
    for (i = 0; i < 8; i++) {
        GXW(0xB8 + i * 4) = 0;
        GXW(0xD8 + i * 4) = 0;
        GXTOP(0xB8 + i * 4, 0x30 + i * 2);
        GXTOP(0xD8 + i * 4, 0x31 + i * 2);
    }
    GXTOP(0xF8, 0x20);
    GXTOP(0xFC, 0x21);
    GXTOP(0x1D0, 0x41);
    GXTOP(0x1D4, 0x42);
    GXTOP(0x1D8, 0x40);
    GXTOP(0x1DC, 0x43);
    GXW(0x1FC) &= 0xFFFFFE7F;
    GXW(0x4F4) = 0;
    *((u8 *)gx + 0x4F2) = 0;
    t = *(u32 *)0x800000F8 / 500;
    __GXFlushTextureState();
    WG8(0x61);
    WG32((t >> 11) | 0x69000400);
    __GXFlushTextureState();
    WG8(0x61);
    WG32((t / 4224) | 0x46000200);
    for (i = 0; i < 8; i++) {
        GXW(0x1C + i * 4) = (GXW(0x1C + i * 4) & 0xBFFFFFFF) | 0x40000000;
        GXW(0x3C + i * 4) = (GXW(0x3C + i * 4) & 0x7FFFFFFF) | 0x80000000;
        WG8(8);
        WG8(0x80 | i);
        WG32(GXW(0x3C + i * 4));
    }
    WG8(0x10);
    WG32(0x1000);
    WG32(0x3F);
    WG8(0x10);
    WG32(0x1012);
    WG32(1);
    WG8(0x61);
    WG32(0x5800000F);
    for (i = 0; i < 8; i++) {
        GXInitTexCacheRegion((GXTexRegion_ *)((u8 *)gx + 0x208 + i * 16), 0, i << 15, 0, (i << 15) + 0x80000, 0);
    }
    for (i = 0; i < 4; i++) {
        GXInitTexCacheRegion((GXTexRegion_ *)((u8 *)gx + 0x288 + i * 16), 0, (8 + i * 2) << 15, 0, (9 + i * 2) << 15, 0);
    }
    for (i = 0; i < 16; i++) {
        GXInitTlutRegion((s32 *)((u8 *)gx + 0x2D0 + i * 16), 0xC0000 + i * 0x2000, 0x10);
    }
    for (i = 0; i < 4; i++) {
        GXInitTlutRegion((s32 *)((u8 *)gx + 0x2D0 + (i + 16) * 16), 0xE0000 + i * 0x8000, 0x40);
    }
    *(u16 *)((u8 *)__cpReg + 6) = 0;
    GXW(0x4EC) &= 0xFFFFFF0F;
    WG8(8);
    WG8(0x20);
    WG32(GXW(0x4EC));
    WG8(0x10);
    WG32(0x1006);
    WG32(0);
    WG8(0x61);
    WG32(0x23000000);
    WG8(0x61);
    WG32(0x24000000);
    WG8(0x61);
    WG32(0x67000000);
    __GXSetTmemConfig(0);
    __GXInitGX();
    return d + 0x4F8;
}

extern s32 lbl_802017F8;
extern s32 lbl_802017FC;
extern s32 lbl_80201800;
extern f32 lbl_80201804;
extern f32 lbl_80201808;
extern f32 lbl_8020180C;
extern u8 lbl_801A1980[];
extern u8 lbl_801A1AAC[];
extern u8 lbl_801A1AE8[];
extern u8 lbl_801A1B24[];
void __GXInitGX(void) {
    struct C { u8 r, g, b, a; };
    extern void fn_80118960(void);
    extern void fn_80118DA4(s32, u32, u8);
    extern void fn_80118E30(void);
    extern void fn_80118E40(u32, s32, s32, u32, u8, u32);
    extern void fn_80119110(u8);
    extern void fn_801192A4(u32, u32);
    extern void fn_801192B8(s32);
    extern void fn_801192CC(s32);
    extern void fn_801192E8(s32, s32, s32, s32);
    extern void fn_80119370(s32);
    extern void fn_8011938C(u8, s32);
    extern void fn_801193A0(s32);
    extern void fn_801193BC(u8, s32, s32);
    extern void fn_801197CC(u32, u32);
    extern void fn_80119824(u32, u32);
    extern void fn_80119878(s32, u32, u32);
    extern void fn_801198DC(s32);
    extern void fn_8011992C(u8);
    extern void fn_80119994(u16, u16, u16, u16);
    extern void fn_80119B14(u16, u16);
    extern u32 fn_80119D70(f32);
    extern void fn_80119CC8(s32);
    extern void fn_80119CF4(u32);
    extern void fn_80119E44(u8 *, u32);
    extern void fn_80119EAC(u8, u8 *, u8, u8 *);
    extern void fn_8011A0D4(s32);
    extern void fn_8011A3F0(void);
    extern void fn_8011A830(s32, u8 *);
    extern void fn_8011A998(s32, u8 *);
    extern void fn_8011AB00(u8);
    extern void fn_8011AB4C(s32, u8, s32, s32, u32, s32, s32);
    extern void fn_8011B7F4(void);
    extern s32 fn_8011B83C(s32);
    extern s32 fn_8011B850(s32);
    extern void fn_8011BEE8(s32, s32, s32);
    extern void fn_8011C1F4(u8);
    extern void fn_8011C220(s32);
    extern void fn_8011C3BC(s32, s32);
    extern void fn_8011C940(s32, s32);
    extern void fn_8011C9AC(s32, s32);
    extern void fn_8011CA18(s32, s32, s32);
    extern void fn_8011CA70(s32, s32, s32, s32, s32);
    extern void fn_8011CB10(s32, s32, s32, s32, s32);
    extern void fn_8011CB60(s32, s32, u32);
    extern void fn_8011CBE4(s32, s32, s32, s32);
    extern void fn_8011CDC0(u8);
    extern void fn_8011CDF4(s32, u8 *, f32, f32, f32, f32);
    extern void fn_8011D16C(u8, u16, u16 *);
    extern void fn_8011D26C(s32, s32, s32, s32);
    extern void fn_8011D370(u32);
    extern void fn_8011D3B0(u32);
    extern void fn_8011D3F0(u32, u32, u32);
    extern void fn_8011D468(u32);
    extern void fn_8011D4A8(s32, u32);
    extern void fn_8011D5B8(u32);
    extern void fn_8011D5F8(u32, u32);
    extern void fn_8011D64C(u8, u8);
    extern void fn_8011D684(u8, u8);
    extern void fn_8011DC60(void *, s32, f32);
    extern void fn_8011DC9C(void *, s32);
    extern void fn_8011DCDC(u32);
    extern void fn_8011DD18(void *, u32, s32);
    extern void fn_8011DEB8(f32, f32, f32, f32, f32, f32);
    extern void fn_8011DF28(s32, s32, s32, s32);
    extern void fn_8011E028(s32, s32);
    extern void fn_8011E06C(s32);
    extern void fn_8011E118(s32, s32);
    extern void fn_8011E9B0(void);
    extern void *gx;
    f32 m[12];
    struct C clear = *(struct C *)&lbl_802017F8;
    struct C black = *(struct C *)&lbl_802017FC;
    struct C white = *(struct C *)&lbl_80201800;
    struct C t1, t2, t3, t4, t5, t6;
    s32 i;
    u8 *fmt;
    u8 dbl;
    switch (VIGetTvFormat()) {
    case 0: fmt = lbl_801A1980; break;
    case 1: fmt = lbl_801A1AE8; break;
    case 5: fmt = lbl_801A1B24; break;
    case 2: fmt = lbl_801A1AAC; break;
    default: fmt = lbl_801A1980; break;
    }
    t1 = clear;
    fn_80119E44((u8 *)&t1, 0xFFFFFF);
    fn_80118E40(0, 1, 4, 0x3C, 0, 0x7D);
    fn_80118E40(1, 1, 5, 0x3C, 0, 0x7D);
    fn_80118E40(2, 1, 6, 0x3C, 0, 0x7D);
    fn_80118E40(3, 1, 7, 0x3C, 0, 0x7D);
    fn_80118E40(4, 1, 8, 0x3C, 0, 0x7D);
    fn_80118E40(5, 1, 9, 0x3C, 0, 0x7D);
    fn_80118E40(6, 1, 0xA, 0x3C, 0, 0x7D);
    fn_80118E40(7, 1, 0xB, 0x3C, 0, 0x7D);
    fn_80119110(1);
    fn_80118960();
    fn_80118E30();
    for (i = 9; (u32)i <= 0x18; i++) {
        fn_80118DA4(i, (u32)gx, 0);
    }
    fn_801197CC(6, 0);
    fn_80119824(6, 0);
    fn_80119878(0, 0, 0);
    fn_80119878(1, 0, 0);
    fn_80119878(2, 0, 0);
    fn_80119878(3, 0, 0);
    fn_80119878(4, 0, 0);
    fn_80119878(5, 0, 0);
    fn_80119878(6, 0, 0);
    fn_80119878(7, 0, 0);
    m[0] = lbl_80201804;
    m[1] = lbl_80201808;
    m[2] = lbl_80201808;
    m[3] = lbl_80201808;
    m[4] = lbl_80201808;
    m[5] = lbl_80201804;
    m[6] = lbl_80201808;
    m[7] = lbl_80201808;
    m[8] = lbl_80201808;
    m[9] = lbl_80201808;
    m[10] = lbl_80201804;
    m[11] = lbl_80201808;
    fn_8011DC60(m, 0, lbl_80201804);
    fn_8011DC9C(m, 0);
    fn_8011DCDC(0);
    fn_8011DD18(m, 0x3C, 0);
    fn_8011DD18(m, 0x7D, 0);
    fn_8011DEB8(lbl_80201808, lbl_80201808, (f32)*(u16 *)(fmt + 4), (f32)*(u16 *)(fmt + 8), lbl_80201808, lbl_80201804);
    fn_8011992C(0);
    fn_801198DC(2);
    fn_8011E06C(0);
    fn_8011DF28(0, 0, *(u16 *)(fmt + 4), *(u16 *)(fmt + 6));
    fn_8011E028(0, 0);
    fn_8011AB00(0);
    fn_8011AB4C(4, 0, 0, 1, 0, 0, 2);
    t2 = black;
    fn_8011A830(4, (u8 *)&t2);
    t3 = white;
    fn_8011A998(4, (u8 *)&t3);
    fn_8011AB4C(5, 0, 0, 1, 0, 0, 2);
    t4 = black;
    fn_8011A830(5, (u8 *)&t4);
    t5 = white;
    fn_8011A998(5, (u8 *)&t5);
    fn_8011B7F4();
    i = 0;
    *(s32 *)((u8 *)gx + 0x2C8) = 0;
    *(s32 *)((u8 *)gx + 0x2CC) = 0;
    fn_8011B83C((s32)fn_80116B30);
    fn_8011B850((s32)fn_80116BAC);
    fn_8011CBE4(0, 0, 0, 4);
    fn_8011CBE4(1, 1, 1, 4);
    fn_8011CBE4(2, 2, 2, 4);
    fn_8011CBE4(3, 3, 3, 4);
    fn_8011CBE4(4, 4, 4, 4);
    fn_8011CBE4(5, 5, 5, 4);
    fn_8011CBE4(6, 6, 6, 4);
    fn_8011CBE4(7, 7, 7, 4);
    fn_8011CBE4(8, 0xFF, 0xFF, 0xFF);
    fn_8011CBE4(9, 0xFF, 0xFF, 0xFF);
    fn_8011CBE4(0xA, 0xFF, 0xFF, 0xFF);
    fn_8011CBE4(0xB, 0xFF, 0xFF, 0xFF);
    fn_8011CBE4(0xC, 0xFF, 0xFF, 0xFF);
    fn_8011CBE4(0xD, 0xFF, 0xFF, 0xFF);
    fn_8011CBE4(0xE, 0xFF, 0xFF, 0xFF);
    fn_8011CBE4(0xF, 0xFF, 0xFF, 0xFF);
    fn_8011CDC0(1);
    fn_8011C3BC(0, 3);
    fn_8011CB10(7, 0, 0, 7, 0);
    fn_8011CB60(0, 0x11, 0);
    for (; (u32)i < 0x10; i++) {
        fn_8011C940(i, 6);
        fn_8011C9AC(i, 0);
        fn_8011CA18(i, 0, 0);
    }
    fn_8011CA70(0, 0, 1, 2, 3);
    fn_8011CA70(1, 0, 0, 0, 3);
    fn_8011CA70(2, 1, 1, 1, 3);
    fn_8011CA70(3, 2, 2, 2, 3);
    for (i = 0; (u32)i < 0x10; i++) {
        fn_8011C220(i);
    }
    fn_8011C1F4(0);
    fn_8011BEE8(0, 0, 0);
    fn_8011BEE8(1, 0, 0);
    fn_8011BEE8(2, 0, 0);
    fn_8011BEE8(3, 0, 0);
    t6 = black;
    fn_8011CDF4(0, (u8 *)&t6, lbl_80201808, lbl_80201804, lbl_8020180C, lbl_80201804);
    fn_8011D16C(0, 0, 0);
    fn_8011D26C(0, 4, 5, 0);
    fn_8011D370(1);
    fn_8011D3B0(1);
    fn_8011D3F0(1, 3, 1);
    fn_8011D468(1);
    fn_8011D5B8(1);
    fn_8011D5F8(0, 0);
    fn_8011D4A8(0, 0);
    fn_8011D64C(1, 1);
    if (*(u16 *)(fmt + 0x10) == *(u16 *)(fmt + 8) * 2) {
        dbl = 1;
    } else {
        dbl = 0;
    }
    fn_8011D684(fmt[0x18], dbl);
    fn_80119994(0, 0, *(u16 *)(fmt + 4), *(u16 *)(fmt + 6));
    fn_80119B14(*(u16 *)(fmt + 4), *(u16 *)(fmt + 6));
    fn_80119D70((f32)*(u16 *)(fmt + 8) / (f32)*(u16 *)(fmt + 6));
    fn_80119CF4(3);
    fn_80119EAC(fmt[0x19], fmt + 0x1A, 1, fmt + 0x32);
    fn_8011A0D4(0);
    fn_80119CC8(0);
    fn_8011A3F0();
    fn_80119370(1);
    fn_801192CC(1);
    fn_801193A0(0);
    fn_801192E8(0, 0, 1, 0xF);
    fn_801192A4(7, 0);
    fn_801192B8(1);
    fn_8011938C(0, 0);
    fn_801193BC(1, 7, 1);
    fn_8011E118(0x23, 0x16);
    fn_8011E9B0();
}

extern s32 fn_800FCED4(s32);
extern void fn_801182A0(u8 arg0, u8 arg1);
extern void fn_801182EC(u8 arg0, u8 arg1);
extern void (*lbl_801FFC74)(void);
extern s32 lbl_801FFC78;
extern s32 lbl_801FFC68, lbl_801FFC70;
void fn_80117C1C(s16 arg0, OSCtx *arg1) {
    FullCtx ctx;
    u8 *g;
    u32 v;
    u32 *p;
    *(u32 *)((u8 *)gx + 0xC) = *(u16 *)__cpReg;
    if (((*(u32 *)((u8 *)gx + 8) >> 3) & 1) && ((*(u32 *)((u8 *)gx + 0xC) >> 1) & 1)) {
        fn_800FCED4(lbl_801FFC68);
        lbl_801FFC70 = 0;
        fn_801182EC(1, 1);
        fn_801182A0(1, 0);
    }
    if (((*(u32 *)((u8 *)gx + 8) >> 2) & 1) && (*(u32 *)((u8 *)gx + 0xC) & 1)) {
        lbl_801FFC78++;
        fn_801182A0(0, 1);
        fn_801182EC(1, 0);
        lbl_801FFC70 = 1;
        fn_800FD15C((char *)lbl_801FFC68);
    }
    g = gx;
    p = (u32 *)(g + 8);
    v = *p;
    if (((v >> 5) & 1) && ((*(u32 *)(g + 0xC) >> 4) & 1)) {
        *p = v & ~0x20;
        *(u16 *)((u8 *)__cpReg + 2) = *(u32 *)((u8 *)gx + 8);
        if (lbl_801FFC74 != 0) {
            OSClearContext(&ctx.c);
            OSSetCurrentContext(&ctx.c);
            lbl_801FFC74();
            OSClearContext(&ctx.c);
            OSSetCurrentContext(arg1);
        }
    }
}

void fn_80117DC4(s32 *arg0, s32 arg1, s32 arg2);
void fn_80117E34(void *arg0, s32 arg1, s32 arg2);
#pragma scheduling off
void GXInitFifoBase(GXFifoObjTmp *fifo, void *base, u32 size) {
    fifo->base = base;
    fifo->end = (u8 *)base + size - 4;
    fifo->size = size;
    fifo->dist = 0;
    fn_80117E34(fifo, size - 0x4000, (size >> 1) & 0x7FFFFFE0);
    fn_80117DC4((s32 *)fifo, (s32)base, (s32)base);
}
#pragma scheduling reset
void fn_80117DC4(s32 *arg0, s32 arg1, s32 arg2) {
    s32 en = OSDisableInterrupts();
    arg0[5] = arg1;
    arg0[6] = arg2;
    arg0[7] = arg2 - arg1;
    if (arg0[7] < 0) {
        arg0[7] += arg0[2];
    }
    OSRestoreInterrupts(en);
}
#pragma scheduling reset
void fn_80117E34(void *arg0, s32 arg1, s32 arg2) {
    M2C_FIELD(arg0, s32 *, 0xC) = arg1;
    M2C_FIELD(arg0, s32 *, 0x10) = arg2;
}

#pragma peephole off
void GXSetCPUFifo(GXFifoObjTmp *fifo) {
    s32 en = OSDisableInterrupts();
    u32 *f = (u32 *)fifo;
    u32 v;
    lbl_801FFC60 = (s32)fifo;
    if ((u32)fifo == (u32)lbl_801FFC64) {
        ((u32 *)__piReg)[3] = f[0] & 0x3FFFFFFF;
        ((u32 *)__piReg)[4] = f[1] & 0x3FFFFFFF;
        v = f[6] & 0x3FFFFFE0;
        v = v & ~(1 << 26);
        ((u32 *)__piReg)[5] = v;
        lbl_801FFC6C = 1;
        fn_801182EC(1, 1);
        fn_801182A0(1, 0);
        fn_8011825C(1);
    } else {
        if (lbl_801FFC6C != 0) {
            fn_8011825C(0);
            lbl_801FFC6C = 0;
        }
        fn_801182A0(0, 0);
        ((u32 *)__piReg)[3] = f[0] & 0x3FFFFFFF;
        ((u32 *)__piReg)[4] = f[1] & 0x3FFFFFFF;
        v = f[6] & 0x3FFFFFE0;
        v = v & ~(1 << 26);
        ((u32 *)__piReg)[5] = v;
    }
    __sync();
    OSRestoreInterrupts(en);
}
#pragma peephole reset
void GXSetGPFifo(GXFifoObjTmp *fifo) {
    s32 en = OSDisableInterrupts();
    fn_80118238();
    fn_801182A0(0, 0);
    lbl_801FFC64 = (s32)fifo;
    CPR(0x20) = FIFO(0);
    CPR(0x24) = FIFO(4);
    CPR(0x30) = FIFO(0x1C);
    CPR(0x34) = FIFO(0x18);
    CPR(0x38) = FIFO(0x14);
    CPR(0x28) = FIFO(0xC);
    CPR(0x2C) = FIFO(0x10);
    CPR(0x22) = (FIFO(0) >> 16) & 0x3FFF;
    CPR(0x26) = (FIFO(4) >> 16) & 0x3FFF;
    CPR(0x32) = (s32)FIFO(0x1C) >> 16;
    CPR(0x36) = (FIFO(0x18) >> 16) & 0x3FFF;
    CPR(0x3A) = (FIFO(0x14) >> 16) & 0x3FFF;
    CPR(0x2A) = FIFO(0xC) >> 16;
    CPR(0x2E) = FIFO(0x10) >> 16;
    __sync();
    if ((u32)lbl_801FFC60 == (u32)lbl_801FFC64) {
        lbl_801FFC6C = 1;
        fn_801182A0(1, 0);
        fn_8011825C(1);
    } else {
        lbl_801FFC6C = 0;
        fn_801182A0(0, 0);
        fn_8011825C(0);
    }
    fn_801182EC(1, 1);
    fn_80118210();
    OSRestoreInterrupts(en);
}

void fn_801180C8(arg0)
s32 arg0;
{
    M2C_UNK fn_801180E8();
    fn_801180E8();
}

#pragma scheduling off
void fn_801180E8(s32 *a) {
    extern void *__piReg;
    extern u8 lbl_801FFC6C;
    extern void fn_80119158(void);
    s32 en = OSDisableInterrupts();
    fn_80119158();
    a[0] = *(u32 *)((u8 *)__piReg + 0xC) + 0x80000000;
    a[1] = *(u32 *)((u8 *)__piReg + 0x10) + 0x80000000;
    a[6] = (*(u32 *)((u8 *)__piReg + 0x14) & 0xFBFFFFFF) + 0x80000000;
    if (lbl_801FFC6C != 0) {
        a[5] = (*(u16 *)((u8 *)__cpReg + 0x38) | ((u32)*(u16 *)((u8 *)__cpReg + 0x3A) << 16)) + 0x80000000;
        a[7] = *(u16 *)((u8 *)__cpReg + 0x30) | ((u32)*(u16 *)((u8 *)__cpReg + 0x32) << 16);
    } else {
        a[7] = a[6] - a[5];
        if (a[7] < 0) {
            a[7] = a[7] + a[2];
        }
    }
    OSRestoreInterrupts(en);
}
#pragma scheduling reset
extern void fn_80117C1C(s16 arg0, OSCtx *arg1);
extern s32 lbl_801FFC60, lbl_801FFC64, lbl_801FFC68, lbl_801FFC70;
void __GXFifoInit(void) {
    __OSSetInterruptHandler(0x11, fn_80117C1C);
    __OSUnmaskInterrupts(0x4000);
    lbl_801FFC68 = fn_800FC5A4();
    lbl_801FFC70 = 0;
    lbl_801FFC60 = 0;
    lbl_801FFC64 = 0;
}

void fn_80118210(void) {
    u32 *p = (u32 *)((u8 *)gx + 8);
    *p = (*p & ~1) | 1;
    *(u16 *)((u8 *)__cpReg + 2) = *(u32 *)((u8 *)gx + 8);
}

void fn_80118238(void) {
    u32 *p = (u32 *)((u8 *)gx + 8);
    *p = *p & ~1;
    *(u16 *)((u8 *)__cpReg + 2) = *(u32 *)((u8 *)gx + 8);
}

void fn_8011825C(u8 arg0) {
    u32 v;
    u32 *p;
    if (arg0) {
        v = 1;
    } else {
        v = 0;
    }
    p = (u32 *)((u8 *)gx + 8);
    *p = (*p & ~0x10) | (v << 4);
    *(u16 *)((u8 *)__cpReg + 2) = *(u32 *)((u8 *)gx + 8);
}

void fn_801182A0(u8 arg0, u8 arg1) {
    u32 *p = (u32 *)((u8 *)gx + 8);
    *p = (*p & ~4) | (arg0 << 2);
    p = (u32 *)((u8 *)gx + 8);
    *p = (*p & ~8) | (arg1 << 3);
    *(u16 *)((u8 *)__cpReg + 2) = *(u32 *)((u8 *)gx + 8);
}

void fn_801182EC(u8 arg0, u8 arg1) {
    u32 *p = (u32 *)((u8 *)gx + 0x10);
    *p = (*p & ~1) | arg0;
    p = (u32 *)((u8 *)gx + 0x10);
    *p = (*p & ~2) | (arg1 << 1);
    *(u16 *)((u8 *)__cpReg + 4) = *(u32 *)((u8 *)gx + 0x10);
}

s32 fn_80118338() {
    extern s32 lbl_801FFC60;
    return lbl_801FFC60;
}

void fn_80118340(void) {
    u8 *g = gx;
    u32 a = *(u32 *)(g + 0x14);
    u32 b;
    s32 v0, v1, v2, t, s, c;
    v0 = ((a >> 13) & 3) ? 1 : 0;
    v1 = ((a >> 15) & 3) ? 1 : 0;
    t = v0 + v1;
    v2 = g[0x41D] ? 2 : (g[0x41C] ? 1 : 0);
    b = *(u32 *)(g + 0x18);
    s = (b & 3) ? 1 : 0;
    c = ((b >> 2) & 3) ? 1 : 0;
    s += c;
    c = ((b >> 4) & 3) ? 1 : 0;
    s += c;
    c = ((b >> 6) & 3) ? 1 : 0;
    s += c;
    c = ((b >> 8) & 3) ? 1 : 0;
    s += c;
    c = ((b >> 10) & 3) ? 1 : 0;
    s += c;
    c = ((b >> 12) & 3) ? 1 : 0;
    s += c;
    c = ((b >> 14) & 3) ? 1 : 0;
    s += c;
    GXWGFifo.u8 = 0x10;
    GXWGFifo.u32 = 0x1008;
    GXWGFifo.u32 = (s << 4) | (t | (v2 << 2));
    *(u16 *)((u8 *)gx + 2) = 1;
}

void fn_80118498(u32 which, s32 val) {
    u32 *p;
    switch (which) {
    case 0: p = (u32 *)((u8 *)gx + 0x14); SETF(*p, 1, 0, val); break;
    case 1: p = (u32 *)((u8 *)gx + 0x14); SETF(*p, 1, 1, val); break;
    case 2: p = (u32 *)((u8 *)gx + 0x14); SETF(*p, 1, 2, val); break;
    case 3: p = (u32 *)((u8 *)gx + 0x14); SETF(*p, 1, 3, val); break;
    case 4: p = (u32 *)((u8 *)gx + 0x14); SETF(*p, 1, 4, val); break;
    case 5: p = (u32 *)((u8 *)gx + 0x14); SETF(*p, 1, 5, val); break;
    case 6: p = (u32 *)((u8 *)gx + 0x14); SETF(*p, 1, 6, val); break;
    case 7: p = (u32 *)((u8 *)gx + 0x14); SETF(*p, 1, 7, val); break;
    case 8: p = (u32 *)((u8 *)gx + 0x14); SETF(*p, 1, 8, val); break;
    case 9: p = (u32 *)((u8 *)gx + 0x14); SETF(*p, 2, 9, val); break;
    case 10:
        if (val != 0) {
            *(u8 *)((u8 *)gx + 0x41C) = 1;
            *(u8 *)((u8 *)gx + 0x41D) = 0;
            *(u32 *)((u8 *)gx + 0x418) = val;
        } else {
            *(u8 *)((u8 *)gx + 0x41C) = 0;
        }
        break;
    case 11:
        if (val != 0) {
            *(u8 *)((u8 *)gx + 0x41D) = 1;
            *(u8 *)((u8 *)gx + 0x41C) = 0;
            *(u32 *)((u8 *)gx + 0x418) = val;
        } else {
            *(u8 *)((u8 *)gx + 0x41D) = 0;
        }
        break;
    case 12: p = (u32 *)((u8 *)gx + 0x14); SETF(*p, 2, 13, val); break;
    case 13: p = (u32 *)((u8 *)gx + 0x14); SETF(*p, 2, 15, val); break;
    case 14: p = (u32 *)((u8 *)gx + 0x18); SETF(*p, 2, 0, val); break;
    case 15: p = (u32 *)((u8 *)gx + 0x18); SETF(*p, 2, 2, val); break;
    case 16: p = (u32 *)((u8 *)gx + 0x18); SETF(*p, 2, 4, val); break;
    case 17: p = (u32 *)((u8 *)gx + 0x18); SETF(*p, 2, 6, val); break;
    case 18: p = (u32 *)((u8 *)gx + 0x18); SETF(*p, 2, 8, val); break;
    case 19: p = (u32 *)((u8 *)gx + 0x18); SETF(*p, 2, 10, val); break;
    case 20: p = (u32 *)((u8 *)gx + 0x18); SETF(*p, 2, 12, val); break;
    case 21: p = (u32 *)((u8 *)gx + 0x18); SETF(*p, 2, 14, val); break;
    case 22: case 23: case 24: case 25: break;
    }
    if (*(u8 *)((u8 *)gx + 0x41C) != 0 || *(u8 *)((u8 *)gx + 0x41D) != 0) {
        p = (u32 *)((u8 *)gx + 0x14);
        SETF(*p, 2, 11, *(u32 *)((u8 *)gx + 0x418));
    } else {
        p = (u32 *)((u8 *)gx + 0x14);
        SETF(*p, 2, 11, 0);
    }
    *(u32 *)((u8 *)gx + 0x4F4) |= 8;
}

extern u8 lbl_801FEFC0[4], lbl_801FEFC4[4], lbl_801FEFC8[4];
void fn_801187F8(void) {
    s32 vlm;
    u32 b;
    u32 a;
    u8 unused[16];
    GXWGFifo.u8 = 8;
    GXWGFifo.u8 = 0x50;
    GXWGFifo.u32 = *(u32 *)((u8 *)gx + 0x14);
    GXWGFifo.u8 = 8;
    GXWGFifo.u8 = 0x60;
    GXWGFifo.u32 = *(u32 *)((u8 *)gx + 0x18);
    fn_80118340();
    if (*(u16 *)((u8 *)gx + 4) != 0) {
        a = *(u32 *)((u8 *)gx + 0x14);
        b = *(u32 *)((u8 *)gx + 0x18);
        vlm = a & 1;
        vlm += (a >> 1) & 1;
        vlm += (a >> 2) & 1;
        vlm += (a >> 3) & 1;
        vlm += (a >> 4) & 1;
        vlm += (a >> 5) & 1;
        vlm += (a >> 6) & 1;
        vlm += (a >> 7) & 1;
        vlm += (a >> 8) & 1;
        vlm += lbl_801FEFC8[(a >> 9) & 3];
        vlm += lbl_801FEFC8[(a >> 11) & 3] * (*((u8 *)gx + 0x41D) * 2 + 1);
        vlm += lbl_801FEFC0[(a >> 13) & 3];
        vlm += lbl_801FEFC0[(a >> 15) & 3];
        vlm += lbl_801FEFC4[b & 3];
        vlm += lbl_801FEFC4[(b >> 2) & 3];
        vlm += lbl_801FEFC4[(b >> 4) & 3];
        vlm += lbl_801FEFC4[(b >> 6) & 3];
        vlm += lbl_801FEFC4[(b >> 8) & 3];
        vlm += lbl_801FEFC4[(b >> 10) & 3];
        vlm += lbl_801FEFC4[(b >> 12) & 3];
        vlm += lbl_801FEFC4[(b >> 14) & 3];
        *(u16 *)((u8 *)gx + 6) = vlm;
    }
}

void fn_80118960(void) {
    u32 *p;
    *(u32 *)((u8 *)gx + 0x14) = 0;
    p = (u32 *)((u8 *)gx + 0x14);
    *p = (*p & 0xFFFFF9FF) | 0x200;
    *(u32 *)((u8 *)gx + 0x18) = 0;
    *(u8 *)((u8 *)gx + 0x41C) = 0;
    *(u8 *)((u8 *)gx + 0x41D) = 0;
    *(u32 *)((u8 *)gx + 0x4F4) |= 8;
}

void fn_801189AC(u32 fmt, s32 attr, s32 cnt, s32 type, u8 frac) {
    u32 *a = (u32 *)((u8 *)gx + fmt * 4 + 0x1C);
    u32 *b = (u32 *)((u8 *)gx + fmt * 4 + 0x3C);
    u32 *c = (u32 *)((u8 *)gx + fmt * 4 + 0x5C);
    switch (attr) {
    case 9:
        SETF(*a, 1, 0, cnt);
        SETF(*a, 3, 1, type);
        SETF(*a, 5, 4, frac);
        break;
    case 10:
        SETF(*a, 3, 10, type);
        if (cnt == 2) {
            SETF(*a, 1, 9, 1);
            SETF(*a, 1, 31, 1);
        } else {
            SETF(*a, 1, 9, cnt);
            SETF(*a, 1, 31, 0);
        }
        break;
    case 11:
        SETF(*a, 1, 13, cnt);
        SETF(*a, 3, 14, type);
        break;
    case 12:
        SETF(*a, 1, 17, cnt);
        SETF(*a, 3, 18, type);
        break;
    case 13:
        SETF(*a, 1, 21, cnt);
        SETF(*a, 3, 22, type);
        SETF(*a, 5, 25, frac);
        break;
    case 14:
        SETF(*b, 1, 0, cnt);
        SETF(*b, 3, 1, type);
        SETF(*b, 5, 4, frac);
        break;
    case 15:
        SETF(*b, 1, 9, cnt);
        SETF(*b, 3, 10, type);
        SETF(*b, 5, 13, frac);
        break;
    case 16:
        SETF(*b, 1, 18, cnt);
        SETF(*b, 3, 19, type);
        SETF(*b, 5, 22, frac);
        break;
    case 17:
        SETF(*b, 1, 27, cnt);
        SETF(*b, 3, 28, type);
        SETF(*c, 5, 0, frac);
        break;
    case 18:
        SETF(*c, 1, 5, cnt);
        SETF(*c, 3, 6, type);
        SETF(*c, 5, 9, frac);
        break;
    case 19:
        SETF(*c, 1, 14, cnt);
        SETF(*c, 3, 15, type);
        SETF(*c, 5, 18, frac);
        break;
    case 20:
        SETF(*c, 1, 23, cnt);
        SETF(*c, 3, 24, type);
        SETF(*c, 5, 27, frac);
        break;
    case 21:
    case 22:
    case 23:
    case 24:
    case 25:
        break;
    }
    *(u32 *)((u8 *)gx + 0x4F4) |= 0x10;
    *(u8 *)((u8 *)gx + 0x4F2) |= (u8)(1 << (u8)fmt);
}

#pragma peephole on
void fn_80118D08(void) {
    u8 i;
    s32 off = 0;
    u8 *g = gx;
    for (i = 0; i < 8; i++, off += 4) {
        if (g[0x4F2] & (1 << i)) {
            *(volatile u8 *)0xCC008000 = 8;
            *(volatile u8 *)0xCC008000 = i | 0x70;
            *(volatile u32 *)0xCC008000 = *(u32 *)(g + (off + 0x1C));
            *(volatile u8 *)0xCC008000 = 8;
            *(volatile u8 *)0xCC008000 = i | 0x80;
            *(volatile u32 *)0xCC008000 = *(u32 *)(g + (off + 0x3C));
            *(volatile u8 *)0xCC008000 = 8;
            *(volatile u8 *)0xCC008000 = i | 0x90;
            *(volatile u32 *)0xCC008000 = *(u32 *)(g + (off + 0x5C));
        }
    }
    *(u8 *)((u8 *)gx + 0x4F2) = 0;
}
#pragma peephole reset
void fn_80118DA4(s32 arg0, u32 arg1, u8 arg2) {
    s32 r;
    s32 i;
    if (arg0 == 0x19) {
        arg0 = 0xA;
    }
    r = arg0 - 9;
    arg1 &= 0x3FFFFFFF;
    GXWGFifo.u8 = 8;
    GXWGFifo.u8 = r | 0xA0;
    GXWGFifo.u32 = arg1;
    i = r - 0xC;
    if (i >= 0 && i < 4) {
        ((u32 *)((u8 *)gx + 0x88))[i] = arg1;
    }
    arg1 = arg2;
    GXWGFifo.u8 = 8;
    GXWGFifo.u8 = r | 0xB0;
    GXWGFifo.u32 = arg1;
    i = r - 0xC;
    if (i >= 0 && i < 4) {
        ((u32 *)((u8 *)gx + 0x98))[i] = arg1;
    }
}

void fn_80118E30(void) {
    *(s8 *)0xCC008000 = 0x48;
}

void fn_80118E40(u32 dst, s32 type, s32 src, u32 mtx, u8 norm, u32 pt) {
    u32 reg = 0;
    u32 row;
    u32 form = 0;
    u32 *p;
    row = 5;
    switch (src) {
    case 0: row = 0; form = 1; break;
    case 1: row = 1; form = 1; break;
    case 2: row = 3; form = 1; break;
    case 3: row = 4; form = 1; break;
    case 19: row = 2; break;
    case 20: row = 2; break;
    case 4: row = 5; break;
    case 5: row = 6; break;
    case 6: row = 7; break;
    case 7: row = 8; break;
    case 8: row = 9; break;
    case 9: row = 10; break;
    case 10: row = 11; break;
    case 11: row = 12; break;
    }
    switch (type) {
    case 1:
        SETF(reg, 1, 2, form);
        SETF(reg, 3, 4, 0);
        SETF(reg, 5, 7, row);
        break;
    case 0:
        SETF(reg, 1, 1, 1);
        SETF(reg, 1, 2, form);
        SETF(reg, 3, 4, 0);
        SETF(reg, 5, 7, row);
        break;
    case 2: case 3: case 4: case 5: case 6: case 7: case 8: case 9:
        SETF(reg, 1, 2, form);
        SETF(reg, 3, 4, 1);
        SETF(reg, 5, 7, row);
        SETF(reg, 3, 12, src - 12);
        SETF(reg, 3, 15, type - 2);
        break;
    case 10:
        SETF(reg, 1, 2, form);
        if (src == 19) {
            SETF(reg, 3, 4, 2);
        } else {
            SETF(reg, 3, 4, 3);
        }
        SETF(reg, 5, 7, 2);
        break;
    }
    GXWGFifo.u8 = 0x10;
    GXWGFifo.u32 = dst + 0x1040;
    GXWGFifo.u32 = reg;
    reg = 0;
    SETF(reg, 8, 0, pt - 0x40);
    SETF(reg, 1, 8, norm);
    GXWGFifo.u8 = 0x10;
    GXWGFifo.u32 = dst + 0x1050;
    GXWGFifo.u32 = reg;
    switch (dst) {
    case 0: p = (u32 *)((u8 *)gx + 0x80); SETF(*p, 6, 6, mtx); break;
    case 1: p = (u32 *)((u8 *)gx + 0x80); SETF(*p, 6, 12, mtx); break;
    case 2: p = (u32 *)((u8 *)gx + 0x80); SETF(*p, 6, 18, mtx); break;
    case 3: p = (u32 *)((u8 *)gx + 0x80); SETF(*p, 6, 24, mtx); break;
    case 4: p = (u32 *)((u8 *)gx + 0x84); SETF(*p, 6, 0, mtx); break;
    case 5: p = (u32 *)((u8 *)gx + 0x84); SETF(*p, 6, 6, mtx); break;
    case 6: p = (u32 *)((u8 *)gx + 0x84); SETF(*p, 6, 12, mtx); break;
    default: p = (u32 *)((u8 *)gx + 0x84); SETF(*p, 6, 18, mtx); break;
    }
    fn_8011E094(dst + 1);
}

void fn_80119110(u8 arg0) {
    u32 *p = (u32 *)((u8 *)gx + 0x204);
    u32 v = arg0;
    *p = (*p & 0xFFFFFFF0) | v;
    GXWGFifo.u8 = 0x10;
    GXWGFifo.u32 = 0x103F;
    GXWGFifo.u32 = v;
    *(u32 *)((u8 *)gx + 0x4F4) |= 4;
}

extern void fn_800F6458();
void fn_80119158(void) {
    if (*(u32 *)((u8 *)gx + 0x4F4) != 0) {
        fn_801195DC();
    }
    *(u32 *)0xCC008000 = 0;
    *(u32 *)0xCC008000 = 0;
    *(u32 *)0xCC008000 = 0;
    *(u32 *)0xCC008000 = 0;
    *(u32 *)0xCC008000 = 0;
    *(u32 *)0xCC008000 = 0;
    *(u32 *)0xCC008000 = 0;
    *(u32 *)0xCC008000 = 0;
    fn_800F6458();
}

void fn_801191B4(void) {
    extern u8 lbl_801FFC88;
    extern u8 lbl_801FFC8C;
    s32 en = OSDisableInterrupts();
    while (lbl_801FFC88 == 0) {
        fn_800FD2CC(&lbl_801FFC8C);
    }
    OSRestoreInterrupts(en);
}

void fn_80119200(void) {
    extern u8 lbl_801FFC88;
    extern u8 lbl_801FFC8C;
    extern void fn_80119158(void);
    s32 en = OSDisableInterrupts();
    u8 pad[4];
    GXWGFifo.u8 = 0x61;
    GXWGFifo.u32 = 0x45000002;
    fn_80119158();
    lbl_801FFC88 = 0;
    OSRestoreInterrupts(en);
    en = OSDisableInterrupts();
    while (lbl_801FFC88 == 0) {
        fn_800FD2CC(&lbl_801FFC8C);
    }
    OSRestoreInterrupts(en);
    pad[0] = 0;
}

void fn_80119280(void) {
    GXWGFifo.u8 = 0x61;
    GXWGFifo.u32 = *(u32 *)((u8 *)gx + 0x1DC);
    *(u16 *)((u8 *)gx + 2) = 0;
}

void fn_801192A4(s32 arg0, u8 arg1) {
    M2C_FIELD(__peReg, u16 *, 6) = (u16) ((arg0 << 8) | arg1);
}

void fn_801192B8(s32 arg0) {
    M2C_FIELD(__peReg, u16 *, 8) = (u16) ((arg0 & ~4) | 4);
}

void fn_801192CC(s32 arg0) {
    extern void *__peReg;
    M2C_FIELD(__peReg, u16 *, 2) = (u16) ((M2C_FIELD(__peReg, u16 *, 2) & 0xFFFFFFEF) | ((arg0 * 0x10) & 0xFF0));
}

void fn_801192E8(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    u16 *p = (u16 *)((u8 *)__peReg + 2);
    u32 v = *p;
    u32 a = (arg0 == 1 || arg0 == 3);
    v = (v & ~1) | a;
    v = (v & ~0x800) | ((__cntlzw(3 - arg0) << 6) & 0xFFFFF800);
    v = (v & ~2) | ((__cntlzw(2 - arg0) >> 4) & 0x0FFFFFFE);
    v = (v & ~0xF000) | (arg3 << 12);
    v = (v & ~0x700) | (arg1 << 8);
    v = (v & ~0xE0) | (arg2 << 5);
    v = (v & ~0xFF000000) | (0x41 << 24);
    *p = v;
}

void fn_80119370(s32 arg0) {
    M2C_FIELD(__peReg, u16 *, 2) = (u16) ((M2C_FIELD(__peReg, u16 *, 2) & 0xFFFFFFF7) | ((arg0 * 8) & 0x7F8));
}

void fn_8011938C(u8 arg0, s32 arg1) {
    M2C_FIELD(__peReg, u16 *, 4) = (u16) ((arg1 & 0xFF) | (arg0 << 8));
}

void fn_801193A0(s32 arg0) {
    M2C_FIELD(__peReg, u16 *, 2) = (u16) ((M2C_FIELD(__peReg, u16 *, 2) & 0xFFFFFFFB) | ((arg0 * 4) & 0x3FC));
}

void fn_801193BC(u8 arg0, s32 arg1, s32 arg2) {
    M2C_FIELD(__peReg, u16 *, 0) = (u16) ((((arg0 & 0xFFFFFFF1) | (arg1 * 2)) & 0xFFFFFFEF) | ((arg2 * 0x10) & 0xFF0));
}

void fn_801193E4(u32 arg0, u32 arg1, u32 *arg2) {
    u32 v = ((arg0 * 4) & 0x3FFFC) | 0xC8000000;
    v = (v & 0xFFC00FFF) | ((arg1 << 0xC) & 0x0FFFF000);
    v = (v & 0xFF3FFFFF) | 0x400000;
    *arg2 = *(u32 *)v;
}

#pragma peephole off
void fn_8011940C(u32 unused, void *arg1) {
    extern void *__peReg;
    extern void (*lbl_801FFC80)(u16);
    u8 ctx[0x2C8];
    u16 temp;
    void OSClearContext(void *);
    void OSSetCurrentContext(void *);
    temp = M2C_FIELD(__peReg, u16 *, 0xE);
    if (lbl_801FFC80 != 0) {
        OSClearContext(ctx);
        OSSetCurrentContext(ctx);
        lbl_801FFC80(temp);
        OSClearContext(ctx);
        OSSetCurrentContext(arg1);
    }
    M2C_FIELD(__peReg, u16 *, 0xA) = (u16) ((M2C_FIELD(__peReg, u16 *, 0xA) & 0xFFFFFFFB) | 4);
}
#pragma peephole reset
extern s32 lbl_801FFC84;
#pragma scheduling off
s32 fn_80119494(s32 arg0) {
    s32 old;
    s32 en;
    old = lbl_801FFC84;
    en = OSDisableInterrupts();
    lbl_801FFC84 = arg0;
    OSRestoreInterrupts(en);
    return old;
}
#pragma scheduling reset
void fn_801194D8(u32 unused, void *arg1) {
    extern void *__peReg;
    extern void (*lbl_801FFC84_f)(void);
    extern s8 lbl_801FFC88;
    extern u8 lbl_801FFC8C;
    u8 ctx[0x2C8];
    void OSClearContext(void *);
    void OSSetCurrentContext(void *);
    M2C_UNK fn_800FD3B8(void *);
    M2C_FIELD(__peReg, u16 *, 0xA) = (u16) ((M2C_FIELD(__peReg, u16 *, 0xA) & 0xFFFFFFF7) | 8);
    lbl_801FFC88 = 1;
    if (lbl_801FFC84_f != 0) {
        OSClearContext(ctx);
        OSSetCurrentContext(ctx);
        lbl_801FFC84_f();
        OSClearContext(ctx);
        OSSetCurrentContext(arg1);
    }
    fn_800FD3B8(&lbl_801FFC8C);
}

void __GXPEInit(void) {
    extern void fn_8011940C();
    extern void fn_801194D8();
    extern u8 lbl_801FFC8C;
    void OSInitThreadQueue(void *arg0);
    u16 *p;
    __OSSetInterruptHandler(0x12, fn_8011940C);
    __OSSetInterruptHandler(0x13, fn_801194D8);
    OSInitThreadQueue(&lbl_801FFC8C);
    __OSUnmaskInterrupts(0x2000);
    __OSUnmaskInterrupts(0x1000);
    p = (u16 *)((u8 *)__peReg + 0xA);
    *p = (u16)((((((((*p & 0xFFFFFFFB) | 4) & 0xFFFFFFF7) | 8) & 0xFFFFFFFE) | 1) & 0xFFFFFFFD) | 2);
}

void fn_801195DC(void) {
    if (*(u32 *)((u8 *)gx + 0x4F4) & 1) fn_8011B930();
    if (*(u32 *)((u8 *)gx + 0x4F4) & 2) fn_8011C2CC();
    if (*(u32 *)((u8 *)gx + 0x4F4) & 4) fn_80119970();
    if (*(u32 *)((u8 *)gx + 0x4F4) & 8) fn_801187F8();
    if (*(u32 *)((u8 *)gx + 0x4F4) & 0x10) fn_80118D08();
    *(u32 *)((u8 *)gx + 0x4F4) = 0;
}

void fn_8011B930(void);
void fn_8011C2CC(void);
void fn_80119970(void);
void fn_801187F8(void);
void fn_80118D08(void);
void fn_80119744(void);
void fn_80119668(u32 arg0, u32 arg1, u16 arg2) {
    u32 f = *(u32 *)((u8 *)gx + 0x4F4);
    if (f != 0) {
        if (f & 1) fn_8011B930();
        if (*(u32 *)((u8 *)gx + 0x4F4) & 2) fn_8011C2CC();
        if (*(u32 *)((u8 *)gx + 0x4F4) & 4) fn_80119970();
        if (*(u32 *)((u8 *)gx + 0x4F4) & 8) fn_801187F8();
        if (*(u32 *)((u8 *)gx + 0x4F4) & 0x10) fn_80118D08();
        *(u32 *)((u8 *)gx + 0x4F4) = 0;
    }
    if (*(u32 *)gx == 0) fn_80119744();
    GXWGFifo.u8 = arg1 | arg0;
    GXWGFifo.u16 = arg2;
}

void fn_80119744(void) {
    u32 i;
    u32 n;
    u16 w;
    n = *(u16 *)((u8 *)gx + 4) * *(u16 *)((u8 *)gx + 6);
    w = *(u16 *)((u8 *)gx + 4);
    GXWGFifo.u8 = 0x98;
    GXWGFifo.u16 = w;
    for (i = 0; i < n; i += 4) {
        GXWGFifo.u32 = 0;
    }
    *(u16 *)((u8 *)gx + 2) = 1;
}

void fn_801197CC(u32 arg0, u32 arg1) {
    u32 *p = (u32 *)((u8 *)gx + 0x7C);
    *p = (*p & ~0xFF) | (arg0 & 0xFF);
    p = (u32 *)((u8 *)gx + 0x7C);
    *p = (*p & 0xFFF8FFFF) | (arg1 << 16);
    GXWGFifo.u8 = 0x61;
    GXWGFifo.u32 = *(u32 *)((u8 *)gx + 0x7C);
    *(u16 *)((u8 *)gx + 2) = 0;
}

void fn_80119824(u32 arg0, u32 arg1) {
    u32 *p = (u32 *)((u8 *)gx + 0x7C);
    *p = (*p & 0xFFFF00FF) | ((arg0 & 0xFF) << 8);
    p = (u32 *)((u8 *)gx + 0x7C);
    *p = (*p & 0xFFC7FFFF) | (arg1 << 19);
    GXWGFifo.u8 = 0x61;
    GXWGFifo.u32 = *(u32 *)((u8 *)gx + 0x7C);
    *(u16 *)((u8 *)gx + 2) = 0;
}

void fn_80119878(s32 arg0, u32 arg1, u32 arg2) {
    u32 *p = (u32 *)((u8 *)gx + 0xB8) + arg0;
    *p = (*p & 0xFFFBFFFF) | ((arg1 & 0xFF) << 18);
    p = (u32 *)((u8 *)gx + 0xB8) + arg0;
    *p = (*p & 0xFFF7FFFF) | ((arg2 & 0xFF) << 19);
    GXWGFifo.u8 = 0x61;
    GXWGFifo.u32 = *((u32 *)((u8 *)gx + 0xB8) + arg0);
    *(u16 *)((u8 *)gx + 2) = 0;
}

void fn_801198DC(s32 arg0) {
    u32 *p;
    switch (arg0) {
    case 1: arg0 = 2; break;
    case 2: arg0 = 1; break;
    }
    p = (u32 *)((u8 *)gx + 0x204);
    *p = (*p & 0xFFFF3FFF) | (arg0 << 14);
    p = (u32 *)((u8 *)gx + 0x4F4);
    *p |= 4;
}

void fn_8011992C(u32 arg0) {
    u32 *p = (u32 *)((u8 *)gx + 0x204);
    *p = (*p & 0xFFF7FFFF) | ((arg0 & 0xFF) << 19);
    GXWGFifo.u8 = 0x61;
    GXWGFifo.u32 = 0xFE080000;
    GXWGFifo.u8 = 0x61;
    GXWGFifo.u32 = *(u32 *)((u8 *)gx + 0x204);
}
#pragma scheduling reset
void fn_80119970(void) {
    GXWGFifo.u8 = 0x61;
    GXWGFifo.u32 = *(u32 *)((u8 *)gx + 0x204);
    *(u16 *)((u8 *)gx + 2) = 0;
}

void fn_80119994(u16 arg0, u16 arg1, u16 arg2, u16 arg3) {
    u32 *p;
    *(u32 *)((u8 *)gx + 0x1E0) = 0;
    p = (u32 *)((u8 *)gx + 0x1E0);
    *p = (*p & 0xFFFFFC00) | arg0;
    p = (u32 *)((u8 *)gx + 0x1E0);
    *p = (*p & 0xFFF003FF) | (arg1 << 10);
    p = (u32 *)((u8 *)gx + 0x1E0);
    *p = (*p & 0xFFFFFF) | 0x49000000;
    *(u32 *)((u8 *)gx + 0x1E4) = 0;
    p = (u32 *)((u8 *)gx + 0x1E4);
    *p = (*p & 0xFFFFFC00) | (arg2 - 1);
    p = (u32 *)((u8 *)gx + 0x1E4);
    *p = (*p & 0xFFF003FF) | ((arg3 - 1) << 10);
    p = (u32 *)((u8 *)gx + 0x1E4);
    *p = (*p & 0xFFFFFF) | 0x4A000000;
}

void fn_80119A54(u16 arg0, u16 arg1, u16 arg2, u16 arg3) {
    u32 *p;
    *(u32 *)((u8 *)gx + 0x1F0) = 0;
    p = (u32 *)((u8 *)gx + 0x1F0);
    *p = (*p & 0xFFFFFC00) | arg0;
    p = (u32 *)((u8 *)gx + 0x1F0);
    *p = (*p & 0xFFF003FF) | (arg1 << 10);
    p = (u32 *)((u8 *)gx + 0x1F0);
    *p = (*p & 0xFFFFFF) | 0x49000000;
    *(u32 *)((u8 *)gx + 0x1F4) = 0;
    p = (u32 *)((u8 *)gx + 0x1F4);
    *p = (*p & 0xFFFFFC00) | (arg2 - 1);
    p = (u32 *)((u8 *)gx + 0x1F4);
    *p = (*p & 0xFFF003FF) | ((arg3 - 1) << 10);
    p = (u32 *)((u8 *)gx + 0x1F4);
    *p = (*p & 0xFFFFFF) | 0x4A000000;
}

void fn_80119B14(u16 arg0, u16 arg1) {
    u32 *p;
    *(u32 *)((u8 *)gx + 0x1E8) = 0;
    p = (u32 *)((u8 *)gx + 0x1E8);
    *p = (*p & 0xFFFFFC00) | (s32)((arg0 * 2) & 0xFFFE) >> 5;
    p = (u32 *)((u8 *)gx + 0x1E8);
    *p = (*p & 0xFFFFFF) | 0x4D000000;
}

void fn_8011AE8C(s32 arg0, u16 arg1, u16 arg2, s32 *arg3, s32 *arg4, s32 *arg5);
void fn_80119B58(u16 arg0, u16 arg1, s32 arg2, u8 arg3) {
    u32 *p;
    s32 a, b, c;
    s32 v = arg2 & 0xF;
    u32 m;
    *(u8 *)((u8 *)gx + 0x200) = 0;
    if (arg2 == 0x13) {
        v = 0xB;
    }
    switch (arg2) {
    case 0: case 1: case 2: case 3: case 0x26:
        p = (u32 *)((u8 *)gx + 0x1FC);
        *p = (*p & 0xFFFE7FFF) | 0x18000;
        break;
    default:
        p = (u32 *)((u8 *)gx + 0x1FC);
        *p = (*p & 0xFFFE7FFF) | 0x10000;
        break;
    }
    m = arg2 & 0x10;
    *(u8 *)((u8 *)gx + 0x200) = (m - 0x10) == 0;
    p = (u32 *)((u8 *)gx + 0x1FC);
    *p = (*p & 0xFFFFFFF7) | ((v << 0) & 8);
    v &= 7;
    fn_8011AE8C(arg2, arg0, arg1, &a, &b, &c);
    *(u32 *)((u8 *)gx + 0x1F8) = 0;
    p = (u32 *)((u8 *)gx + 0x1F8);
    *p = (*p & 0xFFFFFC00) | (a * c);
    p = (u32 *)((u8 *)gx + 0x1F8);
    *p = (*p & 0xFFFFFF) | 0x4D000000;
    p = (u32 *)((u8 *)gx + 0x1FC);
    *p = (*p & 0xFFFFFDFF) | (arg3 << 9);
    p = (u32 *)((u8 *)gx + 0x1FC);
    *p = (*p & 0xFFFFFF8F) | (v << 4);
}

void fn_80119CC8(s32 arg0) {
    u32 *p;
    p = (u32 *)((u8 *)gx + 0x1EC);
    *p = (*p & 0xFFFFCFFF) | (arg0 << 12);
    p = (u32 *)((u8 *)gx + 0x1FC);
    *p = (*p & 0xFFFFCFFF);
}

void fn_80119CF4(u32 arg0) {
    u32 *p;
    u8 a = (arg0 & 1) == 1;
    u8 t = (arg0 & 2) == 2;
    u32 b = t << 1;
    p = (u32 *)((u8 *)gx + 0x1EC);
    *p = (*p & 0xFFFFFFFE) | a;
    p = (u32 *)((u8 *)gx + 0x1EC);
    *p = (*(u32 *)((u8 *)gx + 0x1EC) & 0xFFFFFFFD) | b;
    p = (u32 *)((u8 *)gx + 0x1FC);
    *p = (*p & 0xFFFFFFFE) | a;
    p = (u32 *)((u8 *)gx + 0x1FC);
    *p = (*p & 0xFFFFFFFD) | b;
}

#pragma scheduling off
u32 fn_80119D70(f32 farg0) {
    extern s32 fn_800EC0A0(f32);
    extern f32 lbl_80201818;
    u32 var_r4;
    u32 w;
    u32 reg;
    u32 var_r3;
    u32 temp_r6;

    temp_r6 = fn_800EC0A0(lbl_80201818 / farg0) & 0x1FF;
    var_r4 = temp_r6;
    GXWGFifo.u8 = 0x61;
    GXWGFifo.u32 = temp_r6 | 0x4E000000;
    *(u16 *)((u8 *)gx + 2) = 0;
    *(u32 *)((u8 *)gx + 0x1EC) = (*(u32 *)((u8 *)gx + 0x1EC) & 0xFFFFFBFF) | (((temp_r6 != 0x100) << 10) & 0x3FC00);
    reg = *(u32 *)((u8 *)gx + 0x1E4);
    w = ((reg >> 10) & 0x3FF) + 1;
    var_r3 = ((reg >> 2) & 0x3FF00) / temp_r6 + 1;
    if (temp_r6 > 0x80U && temp_r6 < 0x100U) {
        while (!(var_r4 & 1)) {
            var_r4 >>= 1;
        }
        if (w % var_r4 == 0) {
            var_r3 += 1;
        }
    }
    if (var_r3 > 0x400U) {
        var_r3 = 0x400U;
    }
    return var_r3;
}
#pragma scheduling reset
extern s32 fn_800EC0A0(f32);
extern f32 lbl_80201818;
void fn_80119E44(u8 *arg0, u32 arg1) {
    u8 *g = gx;
    u32 r1, r2, r3;
    r1 = 0;
    r1 = (r1 & ~0xFF) | arg0[0];
    r1 = (r1 & ~0xFF00) | (arg0[3] << 8);
    r1 = (r1 & 0xFFFFFF) | 0x4F000000;
    *(u8 *)0xCC008000 = 0x61;
    *(u32 *)0xCC008000 = r1;
    r3 = (arg1 & 0xFFFFFF) | 0x51000000;
    r2 = 0;
    r2 = (r2 & ~0xFF) | arg0[2];
    r2 = (r2 & ~0xFF00) | (arg0[1] << 8);
    r2 = (r2 & 0xFFFFFF) | 0x50000000;
    *(u8 *)0xCC008000 = 0x61;
    *(u32 *)0xCC008000 = r2;
    *(u8 *)0xCC008000 = 0x61;
    *(u32 *)0xCC008000 = r3;
    *(u16 *)(g + 2) = 0;
}

#pragma scheduling on
#pragma peephole off
void fn_80119EAC(u8 aa, u8 *sp, u8 vf, u8 *vp) {
    u32 msLoc[4];
    u32 f1, f0;
    if (aa) {
        msLoc[0] = 0; SETF(msLoc[0], 4, 0, sp[0]); SETF(msLoc[0], 4, 4, sp[1]); SETF(msLoc[0], 4, 8, sp[2]); SETF(msLoc[0], 4, 12, sp[3]); SETF(msLoc[0], 4, 16, sp[4]); SETF(msLoc[0], 4, 20, sp[5]); SETF(msLoc[0], 8, 24, 1);
        msLoc[1] = 0; SETF(msLoc[1], 4, 0, sp[6]); SETF(msLoc[1], 4, 4, sp[7]); SETF(msLoc[1], 4, 8, sp[8]); SETF(msLoc[1], 4, 12, sp[9]); SETF(msLoc[1], 4, 16, sp[10]); SETF(msLoc[1], 4, 20, sp[11]); SETF(msLoc[1], 8, 24, 2);
        msLoc[2] = 0; SETF(msLoc[2], 4, 0, sp[12]); SETF(msLoc[2], 4, 4, sp[13]); SETF(msLoc[2], 4, 8, sp[14]); SETF(msLoc[2], 4, 12, sp[15]); SETF(msLoc[2], 4, 16, sp[16]); SETF(msLoc[2], 4, 20, sp[17]); SETF(msLoc[2], 8, 24, 3);
        msLoc[3] = 0; SETF(msLoc[3], 4, 0, sp[18]); SETF(msLoc[3], 4, 4, sp[19]); SETF(msLoc[3], 4, 8, sp[20]); SETF(msLoc[3], 4, 12, sp[21]); SETF(msLoc[3], 4, 16, sp[22]); SETF(msLoc[3], 4, 20, sp[23]); SETF(msLoc[3], 8, 24, 4);
    } else {
        msLoc[0] = 0x01666666; msLoc[1] = 0x02666666; msLoc[2] = 0x03666666; msLoc[3] = 0x04666666;
    }
    *(u8 *)0xCC008000 = 0x61; *(u32 *)0xCC008000 = msLoc[0];
    *(u8 *)0xCC008000 = 0x61; *(u32 *)0xCC008000 = msLoc[1];
    *(u8 *)0xCC008000 = 0x61; *(u32 *)0xCC008000 = msLoc[2];
    *(u8 *)0xCC008000 = 0x61; *(u32 *)0xCC008000 = msLoc[3];
    if (vf) {
        f0 = 0x53000000; f1 = 0x54000000;
        SETF(f0, 6, 0, vp[0]); SETF(f0, 6, 6, vp[1]); SETF(f0, 6, 12, vp[2]); SETF(f0, 6, 18, vp[3]);
        SETF(f1, 6, 0, vp[4]); SETF(f1, 6, 6, vp[5]); SETF(f1, 6, 12, vp[6]);
    } else {
        f0 = 0x53595000; f1 = 0x54000015;
    }
    {
        u8 *g = (u8 *)gx;
        *(u8 *)0xCC008000 = 0x61; *(u32 *)0xCC008000 = f0;
        *(u8 *)0xCC008000 = 0x61; *(u32 *)0xCC008000 = f1;
        *(u16 *)(g + 2) = 0;
    }
}
#pragma peephole reset
#pragma scheduling reset
extern s32 fn_800EC0A0(f32);
extern f32 lbl_80201818;
void fn_8011A0D4(s32 arg0) {
    u32 *p = (u32 *)((u8 *)gx + 0x1EC);
    *p = (*p & 0xFFFFFE7F) | (arg0 << 7);
}

#pragma scheduling off
void fn_8011A0F0(u32 arg0, u8 arg1) {
    u8 flag;
    u32 *p;
    u32 v;
    u32 t;
    if (arg1 != 0) {
        u8 *g = gx;
        t = (((*(u32 *)(g + 0x1D8) & ~1) | 1) & ~0xE) | 0xE;
        *(u8 *)0xCC008000 = 0x61;
        *(u32 *)0xCC008000 = t;
        t = *(u32 *)(g + 0x1D0) & ~3;
        *(u8 *)0xCC008000 = 0x61;
        *(u32 *)0xCC008000 = t;
    }
    flag = 0;
    if (arg1 != 0 || (*(u32 *)((u8 *)gx + 0x1DC) & 7) == 3) {
        v = *(u32 *)((u8 *)gx + 0x1DC);
        if (((v >> 6) & 1) == 1) {
            *(u8 *)0xCC008000 = 0x61;
            flag = 1;
            *(u32 *)0xCC008000 = v & ~0x40;
        }
    }
    {
        u8 *g = gx;
        *(u8 *)0xCC008000 = 0x61;
        *(u32 *)0xCC008000 = *(u32 *)(g + 0x1E0);
        *(u8 *)0xCC008000 = 0x61;
        *(u32 *)0xCC008000 = *(u32 *)(g + 0x1E4);
        *(u8 *)0xCC008000 = 0x61;
        *(u32 *)0xCC008000 = *(u32 *)(g + 0x1E8);
        *(u8 *)0xCC008000 = 0x61;
        *(u32 *)0xCC008000 = ((arg0 >> 5) & 0xFFFFFF) | 0x4B000000;
        *(u32 *)(g + 0x1EC) = (*(u32 *)(g + 0x1EC) & ~0x800) | (arg1 << 11);
    }
    p = (u32 *)((u8 *)gx + 0x1EC);
    *p = (*(u32 *)((u8 *)gx + 0x1EC) & ~0x4000) | 0x4000;
    p = (u32 *)((u8 *)gx + 0x1EC);
    *p = (*(u32 *)((u8 *)gx + 0x1EC) & 0xFFFFFF) | 0x52000000;
    *(u8 *)0xCC008000 = 0x61;
    {
        u8 *g = gx;
        *(u32 *)0xCC008000 = *(u32 *)(g + 0x1EC);
        if (arg1 != 0) {
            *(u8 *)0xCC008000 = 0x61;
            *(u32 *)0xCC008000 = *(u32 *)(g + 0x1D8);
            *(u8 *)0xCC008000 = 0x61;
            *(u32 *)0xCC008000 = *(u32 *)(g + 0x1D0);
        }
    }
    if (flag != 0) {
        u8 *g = gx;
        *(u8 *)0xCC008000 = 0x61;
        *(u32 *)0xCC008000 = *(u32 *)(g + 0x1DC);
    }
    *(u16 *)((u8 *)gx + 2) = 0;
}
#pragma scheduling reset
void fn_8011A260(u32 arg0, u8 arg1) {
    u32 b;
    u8 chg;
    u8 *g;
    if (arg1) {
        u32 t;
        g = gx;
        t = *(u32 *)(g + 0x1D8);
        GXWGFifo.u8 = 0x61;
        GXWGFifo.u32 = (((t & ~1) | 1) & ~0xE) | 0xE;
        t = *(u32 *)(g + 0x1D0);
        GXWGFifo.u8 = 0x61;
        GXWGFifo.u32 = t & ~3;
    }
    g = gx;
    chg = 0;
    b = *(u32 *)(g + 0x1DC);
    if (*(u8 *)(g + 0x200) != 0 && (b & 7) != 3) {
        b = (b & ~7) | 3;
        chg = 1;
    }
    if ((arg1 != 0 || (b & 7) == 3) && ((b >> 6) & 1) == 1) {
        chg = 1;
        b &= ~0x40;
    }
    if (chg) {
        GXWGFifo.u8 = 0x61;
        GXWGFifo.u32 = b;
    }
    g = gx;
    GXWGFifo.u8 = 0x61;
    GXWGFifo.u32 = *(u32 *)(g + 0x1F0);
    GXWGFifo.u8 = 0x61;
    GXWGFifo.u32 = *(u32 *)(g + 0x1F4);
    GXWGFifo.u8 = 0x61;
    GXWGFifo.u32 = *(u32 *)(g + 0x1F8);
    GXWGFifo.u8 = 0x61;
    GXWGFifo.u32 = ((arg0 >> 5) & 0xFFFFFF) | 0x4B000000;
    *(u32 *)(g + 0x1FC) = (*(u32 *)(g + 0x1FC) & ~0x800) | (arg1 << 11);
    *(u32 *)((u8 *)gx + 0x1FC) = *(u32 *)((u8 *)gx + 0x1FC) & ~0x4000;
    *(u32 *)((u8 *)gx + 0x1FC) = (*(u32 *)((u8 *)gx + 0x1FC) & 0xFFFFFF) | 0x52000000;
    GXWGFifo.u8 = 0x61;
    g = gx;
    GXWGFifo.u32 = *(u32 *)(g + 0x1FC);
    if (arg1) {
        GXWGFifo.u8 = 0x61;
        GXWGFifo.u32 = *(u32 *)(g + 0x1D8);
        GXWGFifo.u8 = 0x61;
        GXWGFifo.u32 = *(u32 *)(g + 0x1D0);
    }
    if (chg) {
        GXWGFifo.u8 = 0x61;
        GXWGFifo.u32 = *(u32 *)((u8 *)gx + 0x1DC);
    }
    *(u16 *)((u8 *)gx + 2) = 0;
}

void fn_8011A3F0(void) {
    GXWGFifo.u8 = 0x61;
    GXWGFifo.u32 = 0x550003FF;
    GXWGFifo.u8 = 0x61;
    GXWGFifo.u32 = 0x560003FF;
    *(u16 *)((u8 *)gx + 2) = 0;
}

#pragma scheduling reset

void fn_8011A428(void *arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5) {
    M2C_FIELD(arg0, f32 *, 0x10) = farg0;
    M2C_FIELD(arg0, f32 *, 0x14) = farg1;
    M2C_FIELD(arg0, f32 *, 0x18) = farg2;
    M2C_FIELD(arg0, f32 *, 0x1C) = farg3;
    M2C_FIELD(arg0, f32 *, 0x20) = farg4;
    M2C_FIELD(arg0, f32 *, 0x24) = farg5;
}

void fn_8011A444(f32 *p, u32 type, f32 t) {
    f32 a, b, c, d;
    if (t <= 0.0f || t > 90.0f) {
        type = 0;
    }
    t = fn_800F0344(3.14159274f * t / 180.0f);
    switch (type) {
    case 0:
        a = -1000.0f * t; b = 1000.0f; c = 0.0f;
        break;
    case 1:
        a = -t / (1.0f - t); b = 1.0f / (1.0f - t); c = 0.0f;
        break;
    case 2:
        a = 0.0f; b = -t / (1.0f - t); c = 1.0f / (1.0f - t);
        break;
    case 3:
        d = (1.0f - t) * (1.0f - t);
        b = 2.0f / d; a = (t * (t - 2.0f)) / d; c = -1.0f / d;
        break;
    case 4:
        d = (1.0f - t) * (1.0f - t);
        a = (-4.0f * t) / d; b = (4.0f * (1.0f + t)) / d; c = -4.0f / d;
        break;
    case 5:
        d = (1.0f - t) * (1.0f - t);
        a = 1.0f - (2.0f * t * t) / d; b = (4.0f * t) / d; c = -2.0f / d;
        break;
    case 6:
    default:
        b = 0.0f; a = 1.0f; c = b;
        break;
    }
    p[4] = a; p[5] = b; p[6] = c;
}

extern f32 lbl_80201820;
extern f32 lbl_80201838;
extern f32 lbl_80201850;
void fn_8011A5C4(u8 *arg0, s32 arg1, f32 farg0, f32 farg1) {
    f32 var_f3;
    f32 var_f4;
    f32 one;
    f32 temp;

    if (farg0 < 0.0f) {
        arg1 = 0;
    }
    if (farg1 <= 0.0f || farg1 >= 1.0f) {
        arg1 = 0;
    }
    switch (arg1) {
    case 1:
        one = 1.0f;
        var_f4 = 0.0f;
        var_f3 = (one - farg1) / (farg1 * farg0);
        break;
    case 2:
        one = 1.0f;
        temp = farg1 * farg0;
        var_f3 = (2.0f * (one - farg1)) / temp;
        var_f4 = (2.0f * (one - farg1)) / (farg0 * temp);
        break;
    case 3:
        one = 1.0f;
        var_f3 = 0.0f;
        var_f4 = (one - farg1) / (farg0 * (farg1 * farg0));
        break;
    case 0:
    default:
        one = 1.0f;
        var_f3 = 0.0f;
        var_f4 = var_f3;
        break;
    }
    *(f32 *)(arg0 + 0x1C) = one;
    *(f32 *)(arg0 + 0x20) = var_f3;
    *(f32 *)(arg0 + 0x24) = var_f4;
}

void fn_8011A694(void *arg0, f32 farg0, f32 farg1, f32 farg2) {
    M2C_FIELD(arg0, f32 *, 0x28) = farg0;
    M2C_FIELD(arg0, f32 *, 0x2C) = farg1;
    M2C_FIELD(arg0, f32 *, 0x30) = farg2;
}

void fn_8011A6A4(void *arg0, f32 farg0, f32 farg1, f32 farg2) {
    M2C_FIELD(arg0, f32 *, 0x34) = (f32) -farg0;
    M2C_FIELD(arg0, f32 *, 0x38) = (f32) -farg1;
    M2C_FIELD(arg0, f32 *, 0x3C) = (f32) -farg2;
}

void fn_8011A6C0(u8 *arg0, u8 *arg1) {
    *(u32 *)(arg0 + 0xC) = (arg1[0] << 24) | (arg1[1] << 16) | (arg1[2] << 8) | arg1[3];
}

void fn_8011A6E8(u8 *arg0, s32 arg1) {
    s32 r;
    switch (arg1) {
    case 0x1: r = 0; break;
    case 0x2: r = 1; break;
    case 0x4: r = 2; break;
    case 0x8: r = 3; break;
    case 0x10: r = 4; break;
    case 0x20: r = 5; break;
    case 0x40: r = 6; break;
    case 0x80: r = 7; break;
    default: r = 0; break;
    }
    GXWGFifo.u8 = 0x10;
    GXWGFifo.u32 = ((r << 4) + 0x600) | 0xF0000;
    GXWGFifo.u32 = 0;
    GXWGFifo.u32 = 0;
    GXWGFifo.u32 = 0;
    GXWGFifo.u32 = *(u32 *)(arg0 + 0xC);
    GXWGFifo.f32 = *(f32 *)(arg0 + 0x10);
    GXWGFifo.f32 = *(f32 *)(arg0 + 0x14);
    GXWGFifo.f32 = *(f32 *)(arg0 + 0x18);
    GXWGFifo.f32 = *(f32 *)(arg0 + 0x1C);
    GXWGFifo.f32 = *(f32 *)(arg0 + 0x20);
    GXWGFifo.f32 = *(f32 *)(arg0 + 0x24);
    GXWGFifo.f32 = *(f32 *)(arg0 + 0x28);
    GXWGFifo.f32 = *(f32 *)(arg0 + 0x2C);
    GXWGFifo.f32 = *(f32 *)(arg0 + 0x30);
    GXWGFifo.f32 = *(f32 *)(arg0 + 0x34);
    GXWGFifo.f32 = *(f32 *)(arg0 + 0x38);
    GXWGFifo.f32 = *(f32 *)(arg0 + 0x3C);
    *(u16 *)((u8 *)gx + 2) = 1;
}

void fn_8011A830(s32 arg0, u8 *arg1) {
    u32 reg;
    s32 idx;
    switch (arg0) {
    case 0:
        idx = 0;
        reg = (u8)*(u32 *)((u8 *)gx + 0xA8);
        reg = (reg & 0xFFFF00FF) | ((arg1[2] << 8) & 0xFF00);
        reg = (reg & 0xFFFF) | (arg1[1] << 16);
        reg = (reg & 0xFFFFFF) | (arg1[0] << 24);
        break;
    case 1:
        idx = 1;
        reg = (u8)*(u32 *)((u8 *)gx + 0xAC);
        reg = (reg & 0xFFFF00FF) | ((arg1[2] << 8) & 0xFF00);
        reg = (reg & 0xFFFF) | (arg1[1] << 16);
        reg = (reg & 0xFFFFFF) | (arg1[0] << 24);
        break;
    case 2:
        idx = 0;
        reg = arg1[3] | (*(u32 *)((u8 *)gx + 0xA8) & 0xFFFFFF00);
        break;
    case 3:
        idx = 1;
        reg = arg1[3] | (*(u32 *)((u8 *)gx + 0xAC) & 0xFFFFFF00);
        break;
    case 4:
        idx = 0;
        reg = (arg1[2] << 8) & 0xFFFFFF00;
        reg = (reg & 0xFFFFFF00) | (arg1[3] & 0xFF);
        reg = (reg & 0xFFFF) | (arg1[1] << 16);
        reg = (reg & 0xFFFFFF) | (arg1[0] << 24);
        break;
    case 5:
        idx = 1;
        reg = (arg1[2] << 8) & 0xFFFFFF00;
        reg = (reg & 0xFFFFFF00) | (arg1[3] & 0xFF);
        reg = (reg & 0xFFFF) | (arg1[1] << 16);
        reg = (reg & 0xFFFFFF) | (arg1[0] << 24);
        break;
    default:
        return;
    }
    GXWGFifo.u8 = 0x10;
    GXWGFifo.u32 = idx + 0x100A;
    GXWGFifo.u32 = reg;
    *(u16 *)((u8 *)gx + 2) = 1;
    ((u32 *)((u8 *)gx + 0xA8))[idx] = reg;
}

void fn_8011A998(s32 arg0, u8 *arg1) {
    u32 reg;
    s32 idx;
    switch (arg0) {
    case 0:
        idx = 0;
        reg = (u8)*(u32 *)((u8 *)gx + 0xB0);
        reg = (reg & 0xFFFF00FF) | ((arg1[2] << 8) & 0xFF00);
        reg = (reg & 0xFFFF) | (arg1[1] << 16);
        reg = (reg & 0xFFFFFF) | (arg1[0] << 24);
        break;
    case 1:
        idx = 1;
        reg = (u8)*(u32 *)((u8 *)gx + 0xB4);
        reg = (reg & 0xFFFF00FF) | ((arg1[2] << 8) & 0xFF00);
        reg = (reg & 0xFFFF) | (arg1[1] << 16);
        reg = (reg & 0xFFFFFF) | (arg1[0] << 24);
        break;
    case 2:
        idx = 0;
        reg = arg1[3] | (*(u32 *)((u8 *)gx + 0xB0) & 0xFFFFFF00);
        break;
    case 3:
        idx = 1;
        reg = arg1[3] | (*(u32 *)((u8 *)gx + 0xB4) & 0xFFFFFF00);
        break;
    case 4:
        idx = 0;
        reg = (arg1[2] << 8) & 0xFFFFFF00;
        reg = (reg & 0xFFFFFF00) | (arg1[3] & 0xFF);
        reg = (reg & 0xFFFF) | (arg1[1] << 16);
        reg = (reg & 0xFFFFFF) | (arg1[0] << 24);
        break;
    case 5:
        idx = 1;
        reg = (arg1[2] << 8) & 0xFFFFFF00;
        reg = (reg & 0xFFFFFF00) | (arg1[3] & 0xFF);
        reg = (reg & 0xFFFF) | (arg1[1] << 16);
        reg = (reg & 0xFFFFFF) | (arg1[0] << 24);
        break;
    default:
        return;
    }
    GXWGFifo.u8 = 0x10;
    GXWGFifo.u32 = idx + 0x100C;
    GXWGFifo.u32 = reg;
    *(u16 *)((u8 *)gx + 2) = 1;
    ((u32 *)((u8 *)gx + 0xB0))[idx] = reg;
}

void fn_8011AB00(u8 arg0) {
    u32 *p = (u32 *)((u8 *)gx + 0x204);
    u32 v = arg0;
    *p = (*p & 0xFFFFFF8F) | (v << 4);
    GXWGFifo.u8 = 0x10;
    GXWGFifo.u32 = 0x1009;
    GXWGFifo.u32 = v;
    *(u32 *)((u8 *)gx + 0x4F4) |= 4;
}

void fn_8011AB4C(s32 chan, u8 enable, s32 amb, s32 mat, u32 mask, s32 diff, s32 attn) {
    u32 reg;
    s32 idx;
    if (chan == 4) {
        idx = 0;
    } else if (chan == 5) {
        idx = 1;
    } else {
        idx = chan;
    }
    reg = (enable << 1) | mat;
    SETF(reg, 1, 6, amb);
    SETF(reg, 1, 2, (mask & 1) != 0);
    SETF(reg, 1, 3, (mask & 2) != 0);
    SETF(reg, 1, 4, (mask & 4) != 0);
    SETF(reg, 1, 5, (mask & 8) != 0);
    SETF(reg, 1, 11, (mask & 0x10) != 0);
    SETF(reg, 1, 12, (mask & 0x20) != 0);
    SETF(reg, 1, 13, (mask & 0x40) != 0);
    SETF(reg, 1, 14, (mask & 0x80) != 0);
    SETF(reg, 2, 7, attn == 0 ? 0 : diff);
    SETF(reg, 1, 9, attn != 2);
    SETF(reg, 1, 10, attn != 0);
    GXWGFifo.u8 = 0x10;
    GXWGFifo.u32 = idx + 0x100E;
    GXWGFifo.u32 = reg;
    *(u16 *)((u8 *)gx + 2) = 1;
    if (chan == 4) {
        GXWGFifo.u8 = 0x10;
        GXWGFifo.u32 = 0x1010;
        GXWGFifo.u32 = reg;
    } else if (chan == 5) {
        GXWGFifo.u8 = 0x10;
        GXWGFifo.u32 = 0x1011;
        GXWGFifo.u32 = reg;
    }
}

u32 fn_8011AD30(u16 width, u16 height, u32 format, u8 mipmap, u8 max_lod) {
    u32 size;
    u32 i;
    s32 nx, ny;
    switch (format) {
    case 0: case 8: case 14: case 0x20: case 0x30:
        nx = 3; ny = 3; break;
    case 1: case 2: case 9: case 0x11: case 0x22: case 0x27: case 0x28: case 0x29: case 0x2A: case 0x39: case 0x3A:
        nx = 3; ny = 2; break;
    case 3: case 4: case 5: case 6: case 10: case 0x13: case 0x16: case 0x23: case 0x2B: case 0x2C: case 0x3C:
        nx = 2; ny = 2; break;
    default:
        ny = 0; nx = 0; break;
    }
    if (format == 6 || format == 0x16) {
        format = 64;
    } else {
        format = 32;
    }
    if (mipmap == 1) {
        size = 0;
        for (i = 0; i < max_lod; i++) {
            int w = width, h = height;
            size += format * (((w + (1 << nx) - 1) >> nx) * ((h + (1 << ny) - 1) >> ny));
            if (width == 1 && height == 1) break;
            width = (width > 1) ? (width >> 1) : 1;
            height = (height > 1) ? (height >> 1) : 1;
        }
    } else {
        size = format * (((width + (1 << nx) - 1) >> nx) * ((height + (1 << ny) - 1) >> ny));
    }
    return size;
}

void fn_8011AE8C(s32 arg0, u16 arg1, u16 arg2, s32 *arg3, s32 *arg4, s32 *arg5) {
    s32 sw, sh;
    switch (arg0) {
    case 0: case 8: case 14:
        sw = 3; sh = 3; break;
    case 1: case 2: case 9: case 17:
        sw = 3; sh = 2; break;
    case 3: case 4: case 5: case 6: case 10: case 19: case 22:
        sw = 2; sh = 2; break;
    case 7: case 11: case 12: case 13: case 15: case 16: case 18: case 20: case 21: case 23:
    case 24: case 25: case 26: case 27: case 28: case 29: case 30: case 31: case 32: case 33:
    case 34: case 35: case 36: case 37: case 38: case 39: case 40: case 41: case 42: case 43:
    case 44: case 45: case 46: case 47: case 48: case 49: case 50: case 51: case 52: case 53:
    case 54: case 55: case 56: case 57: case 58: case 59: case 60:
    default:
        sh = 0; sw = 0; break;
    }
    if (arg1 == 0) {
        arg1 = 1;
    }
    if (arg2 == 0) {
        arg2 = 1;
    }
    *arg3 = (arg1 + (1 << sw) - 1) >> sw;
    *arg4 = (arg2 + (1 << sh) - 1) >> sh;
    *arg5 = (arg0 == 6 || arg0 == 0x16) ? 2 : 1;
}

void fn_8011AF54(obj, image, width, height, fmt, wrap_s, wrap_t, mipmap)
TexObjX *obj; u32 image; u16 width; u16 height; u32 fmt; u32 wrap_s; u32 wrap_t; u8 mipmap;
{
    u32 imageBase;
    u32 maxLOD;
    f32 lmax;
    u16 rowT, colT;
    memset(obj, 0, 0x20);
    obj->mode0 = (obj->mode0 & ~3) | wrap_s;
    obj->mode0 = (obj->mode0 & ~0xC) | (wrap_t << 2);
    obj->mode0 = (obj->mode0 & ~0x10) | 0x10;
    if (mipmap) {
        obj->flags |= 1;
        if (fmt - 8 <= 2) {
            obj->mode0 = (obj->mode0 & ~0xE0) | 0xA0;
        } else {
            obj->mode0 = (obj->mode0 & ~0xE0) | 0xC0;
        }
        if (width > height) {
            maxLOD = 31 - __cntlzw(width);
        } else {
            maxLOD = 31 - __cntlzw(height);
        }
        lmax = 16.0f * (f32)maxLOD;
        obj->mode1 = (obj->mode1 & ~0xFF00) | ((u8)lmax << 8);
    } else {
        obj->mode0 = (obj->mode0 & ~0xE0) | 0x80;
    }
    obj->fmt = fmt;
    imageBase = (image >> 5) & 0x1FFFFFF;
    obj->image0 = (obj->image0 & ~0x3FF) | (u16)(width - 1);
    obj->image0 = (obj->image0 & ~0xFFC00) | ((u16)(height - 1) << 10);
    obj->image0 = (obj->image0 & ~0xF00000) | ((fmt & 0xF) << 20);
    obj->image3 = (obj->image3 & ~0x1FFFFFF) | imageBase;
    switch (fmt & 0xF) {
    case 0: case 8: colT = 3; rowT = 3; obj->loadFmt = 1; break;
    case 1: case 2: case 9: colT = 3; rowT = 2; obj->loadFmt = 2; break;
    case 3: case 4: case 5: case 10: colT = 2; rowT = 2; obj->loadFmt = 2; break;
    case 6: colT = 2; rowT = 2; obj->loadFmt = 3; break;
    case 14: colT = 3; rowT = 3; obj->loadFmt = 0; break;
    default: colT = 2; rowT = 2; obj->loadFmt = 2; break;
    }
    obj->loadCnt = (((width + (1 << colT) - 1) >> colT) * ((height + (1 << rowT) - 1) >> rowT)) & 0x7FFF;
    obj->flags |= 2;
}

extern void fn_8011AF54();
extern void fn_8011B3AC();
void fn_8011B1C8(u8 *arg0, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7, s32 arg8) {
    fn_8011AF54();
    arg0[0x1F] &= ~2;
    *(s32 *)(arg0 + 0x18) = arg8;
}

extern u8 lbl_801FF008;
extern f32 lbl_80201858;
extern f32 lbl_80201868;
extern f32 lbl_8020186C;
extern f32 lbl_80201870;
extern f32 lbl_80201874;
extern f32 lbl_80201878;
extern f32 lbl_8020187C;
#pragma opt_common_subs off
#pragma scheduling off
void fn_8011B210(u32 *reg, s32 arg1, s32 arg2, u8 arg3, u8 arg4, u32 arg5, f32 f1, f32 f2, f32 f3) {
    s32 i1, i2;
    if (f3 < lbl_80201868) {
        f3 = lbl_80201868;
    } else if (f3 >= lbl_8020186C) {
        f3 = lbl_80201870;
    }
    reg[0] = (reg[0] & ~0x1FE00) | (((s32)(lbl_80201874 * f3) & 0xFF) << 9);
    reg[0] = (reg[0] & ~0x10) | ((arg2 == 1 ? 1 : 0) << 4);
    reg[0] = (reg[0] & ~0xE0) | (*(u8 *)((u32)&lbl_801FF008 + arg1) << 5);
    reg[0] = (reg[0] & ~0x100) | ((arg4 != 0 ? 0 : 1) << 8);
    reg[0] = reg[0] & ~0x20000;
    reg[0] = reg[0] & ~0x40000;
    reg[0] = (reg[0] & ~0x180000) | (arg5 << 19);
    reg[0] = (reg[0] & ~0x200000) | (arg3 << 21);
    if (f1 < lbl_80201878) {
        f1 = lbl_80201878;
    } else if (f1 > lbl_8020187C) {
        f1 = lbl_8020187C;
    }
    i1 = (s32)(lbl_80201858 * f1);
    if (f2 < lbl_80201878) {
        f2 = lbl_80201878;
    } else if (f2 > lbl_8020187C) {
        f2 = lbl_8020187C;
    }
    reg[1] = (reg[1] & ~0xFF) | (i1 & 0xFF);
    i2 = (s32)(lbl_80201858 * f2);
    reg[1] = (reg[1] & ~0xFF00) | ((i2 & 0xFF) << 8);
}
#pragma scheduling reset
#pragma opt_common_subs reset
s32 fn_8011B3A4(void *arg0) {
    return M2C_FIELD(arg0, s32 *, 0x14);
}

extern u8 lbl_801FEFD0[8];
extern u8 lbl_801FEFD8[8];
extern u8 lbl_801FEFE0[8];
extern u8 lbl_801FEFE8[8];
extern u8 lbl_801FEFF0[8];
extern u8 lbl_801FEFF8[8];
extern u8 lbl_801FF000[8];
typedef struct GXOff8011B { u8 pad[0x45C]; u32 a; u8 pad2[0x1C]; u32 b; } GXOff8011B;
typedef struct GXTail8011B { u8 pad[0x45C]; u32 a[8]; u32 b[8]; } GXTail8011B;

void fn_8011B3AC(u32 *arg0, u32 *arg1, s32 arg2) {
    arg0[0] = (arg0[0] & 0xFFFFFF) | (lbl_801FEFD0[arg2] << 24);
    arg0[1] = (arg0[1] & 0xFFFFFF) | (lbl_801FEFD8[arg2] << 24);
    arg0[2] = (arg0[2] & 0xFFFFFF) | (lbl_801FEFE0[arg2] << 24);
    arg1[0] = (arg1[0] & 0xFFFFFF) | (lbl_801FEFE8[arg2] << 24);
    arg1[1] = (arg1[1] & 0xFFFFFF) | (lbl_801FEFF0[arg2] << 24);
    arg0[3] = (arg0[3] & 0xFFFFFF) | (lbl_801FEFF8[arg2] << 24);
    *(u8 *)0xCC008000 = 0x61;
    *(u32 *)0xCC008000 = arg0[0];
    *(u8 *)0xCC008000 = 0x61;
    *(u32 *)0xCC008000 = arg0[1];
    *(u8 *)0xCC008000 = 0x61;
    *(u32 *)0xCC008000 = arg0[2];
    *(u8 *)0xCC008000 = 0x61;
    *(u32 *)0xCC008000 = arg1[0];
    *(u8 *)0xCC008000 = 0x61;
    *(u32 *)0xCC008000 = arg1[1];
    *(u8 *)0xCC008000 = 0x61;
    *(u32 *)0xCC008000 = arg0[3];
    if (!(((u8 *)arg0)[0x1F] & 2)) {
        u32 *r = ((u32 *(*)(u32))(*(u32 *)((u8 *)gx + 0x414)))(arg0[6]);
        r[1] = (r[1] & 0xFFFFFF) | (lbl_801FF000[arg2] << 24);
        *(u8 *)0xCC008000 = 0x61;
        *(u32 *)0xCC008000 = r[1];
    }
    ((u32 *)((u8 *)gx + 0x45C))[arg2] = arg0[2];
    ((u32 *)((u8 *)gx + 0x47C))[arg2] = arg0[0];
    *(u32 *)((u8 *)gx + 0x4F4) |= 1;
    *(u16 *)((u8 *)gx + 2) = 0;
}

extern void fn_8011AF54();
extern void fn_8011B3AC();
#pragma peephole off
#pragma scheduling off
void fn_8011B554(s32 arg0, s32 arg1) {
    fn_8011B3AC(arg0, ((s32 (*)(void))*(void **)((u8 *)gx + 0x410))(), arg1);
}
#pragma scheduling reset
#pragma peephole reset
void fn_8011B5A8(void *arg0, u32 arg1, s32 arg2, s16 arg3) {
    M2C_FIELD(arg0, s32 *, 0) = 0;
    M2C_FIELD(arg0, s32 *, 0) = (s32) ((M2C_FIELD(arg0, s32 *, 0) & 0xFFFFF3FF) | (arg2 << 0xA));
    M2C_FIELD(arg0, s32 *, 4) = (s32) ((M2C_FIELD(arg0, s32 *, 4) & 0xFFE00000) | ((arg1 >> 5U) & 0x01FFFFFF));
    M2C_FIELD(arg0, s32 *, 4) = (s32) ((M2C_FIELD(arg0, s32 *, 4) & 0xFFFFFF) | 0x64000000);
    M2C_FIELD(arg0, s16 *, 8) = arg3;
}

#pragma peephole off
void fn_8011B5F0(u32 *arg0, s32 arg1) {
    u32 *r = ((u32 *(*)(s32))M2C_FIELD(gx, void **, 0x414))(arg1);
    u32 t, u;
    __GXFlushTextureState();
    *(u8 *)0xCC008000 = 0x61;
    *(u32 *)0xCC008000 = arg0[1];
    *(u8 *)0xCC008000 = 0x61;
    *(u32 *)0xCC008000 = r[0];
    __GXFlushTextureState();
    arg0[0] = (arg0[0] & 0xFFFFFC00) | (r[0] & 0x3FF);
    t = arg0[0];
    u = arg0[1];
    r[1] = t;
    r[2] = u;
    r[3] = arg0[2];
}
#pragma peephole reset
void GXInitTexCacheRegion(GXTexRegion_* region, u8 is32bit, u32 tmemEven, s32 sizeEven, u32 tmemOdd, s32 sizeOdd) {
    u32 size;
    switch (sizeEven) {
    case 0: size = 3; break;
    case 1: size = 4; break;
    case 2: size = 5; break;
    }
    region->image1 = 0;
    region->image1 = (region->image1 & ~0x7FFF) | (tmemEven >> 5);
    region->image1 = (region->image1 & ~0x38000) | (size << 15);
    region->image1 = (region->image1 & ~0x1C0000) | (size << 18);
    region->image1 = region->image1 & ~0x200000;
    switch (sizeOdd) {
    case 0: size = 3; break;
    case 1: size = 4; break;
    case 2: size = 5; break;
    case 3: size = 0; break;
    }
    region->image2 = 0;
    region->image2 = (region->image2 & ~0x7FFF) | (tmemOdd >> 5);
    region->image2 = (region->image2 & ~0x38000) | (size << 15);
    region->image2 = (region->image2 & ~0x1C0000) | (size << 18);
    region->is32bit = is32bit;
    region->isCached = 1;
}

void GXInitTlutRegion(s32 *arg0, s32 arg1, s32 arg2) {
    *arg0 = 0;
    *arg0 = (*arg0 & 0xFFFFFC00) | ((u32) (arg1 + 0xFFF80000) >> 9U);
    *arg0 = (*arg0 & 0xFFE003FF) | (arg2 << 0xA);
    *arg0 = (*arg0 & 0xFFFFFF) | 0x65000000;
}

void fn_8011B7F4(void) {
    __GXFlushTextureState();
    *(u8 *)0xCC008000 = 0x61;
    *(u32 *)0xCC008000 = 0x66001000;
    *(u8 *)0xCC008000 = 0x61;
    *(u32 *)0xCC008000 = 0x66001100;
    __GXFlushTextureState();
}

s32 fn_8011B83C(s32 arg0) {
    extern void *gx;
    s32 temp_r0;

    temp_r0 = M2C_FIELD(gx, s32 *, 0x410);
    M2C_FIELD(gx, s32 *, 0x410) = arg0;
    return temp_r0;
}

s32 fn_8011B850(s32 arg0) {
    s32 temp_r0;
    temp_r0 = M2C_FIELD(gx, s32 *, 0x414);
    M2C_FIELD(gx, s32 *, 0x414) = arg0;
    return temp_r0;
}

void fn_8011B864(s32 a, s32 b) {
    u32 v = M2C_FIELD(gx, u32 *, 0x45C + a * 4);
    u32 w;
    u32 *p;
    p = (u32 *)((u8 *)gx + b * 4);
    p[0xB8 / 4] = (p[0xB8 / 4] & 0xFFFF0000 & ~0x3FF) | (v & 0x3FF);
    p = (u32 *)((u8 *)gx + b * 4);
    p[0xD8 / 4] = (p[0xD8 / 4] & 0xFFFF0000 & ~0x3FF) | ((v >> 10) & 0x3FF);
    w = M2C_FIELD(gx, u32 *, 0x47C + a * 4);
    p = (u32 *)((u8 *)gx + b * 4);
    p[0xD8 / 4] = (p[0xD8 / 4] & 0xFFFEFFFF) | ((((w >> 2) & 3) == 1) << 16);
    p = (u32 *)((u8 *)gx + b * 4);
    p[0xB8 / 4] = (p[0xB8 / 4] & 0xFFFEFFFF) | (((w & 3) == 1) << 16);
    *(u8 *)0xCC008000 = 0x61;
    p = (u32 *)((u8 *)gx + b * 4);
    *(u32 *)0xCC008000 = p[0xB8 / 4];
    *(u8 *)0xCC008000 = 0x61;
    *(u32 *)0xCC008000 = p[0xD8 / 4];
    *(u16 *)((u8 *)gx + 2) = 0;
}

void fn_8011B864(s32 a, s32 b);
void fn_8011B930(void) {
    u32 a, b;
    u32 n, m, i;
    if (M2C_FIELD(gx, u32 *, 0x4DC) != 0xFF) {
        u32 r = M2C_FIELD(gx, u32 *, 0x204);
        m = ((r >> 10) & 0xF) + 1;
        n = (r >> 16) & 7;
        for (i = 0; i < n; i++) {
            switch (i) {
            case 0: {
                u32 t = M2C_FIELD(gx, u32 *, 0x120);
                a = t & 7; b = (t >> 3) & 7; break; }
            case 1: {
                u32 t = M2C_FIELD(gx, u32 *, 0x120);
                a = (t >> 6) & 7; b = (t >> 9) & 7; break; }
            case 2: {
                u32 t = M2C_FIELD(gx, u32 *, 0x120);
                a = (t >> 12) & 7; b = (t >> 15) & 7; break; }
            case 3: {
                u32 t = M2C_FIELD(gx, u32 *, 0x120);
                a = (t >> 18) & 7; b = (t >> 21) & 7; break; }
            }
            if (!(M2C_FIELD(gx, u32 *, 0x4DC) & (1 << b))) {
                fn_8011B864(a, b);
            }
        }
        for (i = 0, n = 0; i < m; i++, n += 4) {
            u32 *q = (u32 *)((u8 *)gx + ((i >> 1) * 4 + 0x100));
            u32 w = *(u32 *)((u8 *)gx + (n + 0x49C));
            a = w & ~0x100;
            if (i & 1) {
                b = (*q >> 15) & 7;
            } else {
                b = (*q >> 3) & 7;
            }
            if (a != 0xFF && !(M2C_FIELD(gx, u32 *, 0x4DC) & (1 << b)) && (M2C_FIELD(gx, u32 *, 0x4E0) & (1 << i))) {
                fn_8011B864(a, b);
            }
        }
    }
}

void __GXSetTmemConfig(s32 arg0) {
    switch (arg0) {
    case 1:
        GX_BP(0x8C0D8000); GX_BP(0x900DC000);
        GX_BP(0x8D0D8800); GX_BP(0x910DC800);
        GX_BP(0x8E0D9000); GX_BP(0x920DD000);
        GX_BP(0x8F0D9800); GX_BP(0x930DD800);
        GX_BP(0xAC0DA000); GX_BP(0xB00DE000);
        GX_BP(0xAD0DA800); GX_BP(0xB10DE800);
        GX_BP(0xAE0DB000); GX_BP(0xB20DF000);
        GX_BP(0xAF0DB800); GX_BP(0xB30DF800);
        break;
    case 0:
    default:
        GX_BP(0x8C0D8000); GX_BP(0x900DC000);
        GX_BP(0x8D0D8400); GX_BP(0x910DC400);
        GX_BP(0x8E0D8800); GX_BP(0x920DC800);
        GX_BP(0x8F0D8C00); GX_BP(0x930DCC00);
        GX_BP(0xAC0D9000); GX_BP(0xB00DD000);
        GX_BP(0xAD0D9400); GX_BP(0xB10DD400);
        GX_BP(0xAE0D9800); GX_BP(0xB20DD800);
        GX_BP(0xAF0D9C00); GX_BP(0xB30DDC00);
        break;
    }
}

#pragma scheduling off
void fn_8011BCEC(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g, u32 h, u8 i, u32 j) {
    u32 v = b;
    v = (v & ~0xC) | (c << 2);
    v = (v & ~0x70) | (d << 4);
    v = (v & ~0x180) | (j << 7);
    v = (v & ~0x1E00) | (e << 9);
    v = (v & ~0xE000) | (f << 13);
    v = (v & ~0x70000) | (g << 16);
    v = (v & ~0x80000) | (i << 19);
    v = (v & ~0x100000) | ((h << 20) & 0x0FF00000);
    v = (v & 0xFFFFFF) | ((a + 0x10) << 24);
    GXWGFifo.u8 = 0x61;
    GXWGFifo.u32 = v;
    *(u16 *)((u8 *)gx + 2) = 0;
}
#pragma scheduling reset
extern f32 lbl_80201880;
void fn_8011BD88(s32 id, f32 *offset, s32 scaleExp) {
    s32 mtxId;
    s32 sc;
    u32 a, b, c;
    switch (id) {
    case 1: case 2: case 3:
        mtxId = id - 1; break;
    case 5: case 6: case 7:
        mtxId = id - 5; break;
    case 9: case 10: case 11:
        mtxId = id - 9; break;
    default:
        mtxId = 0; break;
    }
    sc = (s8)(scaleExp + 17);
    a = ((s32)(lbl_80201880 * offset[3]) << 11) & 0x3FF800;
    a = (a & ~0x7FF) | ((s32)(lbl_80201880 * offset[0]) & 0x7FF);
    a = (a & ~0xC00000) | ((sc << 22) & 0xC00000);
    a = (a & 0xFFFFFF) | ((mtxId * 3 + 6) << 24);
    *(volatile u8 *)0xCC008000 = 0x61;
    *(volatile u32 *)0xCC008000 = a;
    b = ((s32)(lbl_80201880 * offset[4]) << 11) & 0x3FF800;
    b = (b & ~0x7FF) | ((s32)(lbl_80201880 * offset[1]) & 0x7FF);
    b = (b & ~0xC00000) | ((sc << 20) & 0xC00000);
    b = (b & 0xFFFFFF) | ((mtxId * 3 + 7) << 24);
    *(volatile u8 *)0xCC008000 = 0x61;
    *(volatile u32 *)0xCC008000 = b;
    c = ((s32)(lbl_80201880 * offset[5]) << 11) & 0x3FF800;
    c = (c & ~0x7FF) | ((s32)(lbl_80201880 * offset[2]) & 0x7FF);
    c = (c & ~0xC00000) | ((sc << 18) & 0xC00000);
    c = (c & 0xFFFFFF) | ((mtxId * 3 + 8) << 24);
    *(volatile u8 *)0xCC008000 = 0x61;
    *(volatile u32 *)0xCC008000 = c;
    *(u16 *)((u8 *)gx + 2) = 0;
}

void fn_8011BEE8(s32 arg0, s32 arg1, s32 arg2) {
    u32 *p;
    switch (arg0) {
    case 0:
        p = (u32 *)((u8 *)gx + 0x128);
        *p = (*p & 0xFFFFFFF0) | arg1;
        p = (u32 *)((u8 *)gx + 0x128);
        *p = (*p & 0xFFFFFF0F) | (arg2 << 4);
        p = (u32 *)((u8 *)gx + 0x128);
        *p = (*p & 0xFFFFFF) | 0x25000000;
        *(u8 *)0xCC008000 = 0x61;
        *(u32 *)0xCC008000 = *(u32 *)((u8 *)gx + 0x128);
        break;
    case 1:
        p = (u32 *)((u8 *)gx + 0x128);
        *p = (*p & 0xFFFFF0FF) | (arg1 << 8);
        p = (u32 *)((u8 *)gx + 0x128);
        *p = (*p & 0xFFFF0FFF) | (arg2 << 12);
        p = (u32 *)((u8 *)gx + 0x128);
        *p = (*p & 0xFFFFFF) | 0x25000000;
        *(u8 *)0xCC008000 = 0x61;
        *(u32 *)0xCC008000 = *(u32 *)((u8 *)gx + 0x128);
        break;
    case 2:
        p = (u32 *)((u8 *)gx + 0x12C);
        *p = (*p & 0xFFFFFFF0) | arg1;
        p = (u32 *)((u8 *)gx + 0x12C);
        *p = (*p & 0xFFFFFF0F) | (arg2 << 4);
        p = (u32 *)((u8 *)gx + 0x12C);
        *p = (*p & 0xFFFFFF) | 0x26000000;
        *(u8 *)0xCC008000 = 0x61;
        *(u32 *)0xCC008000 = *(u32 *)((u8 *)gx + 0x12C);
        break;
    case 3:
        p = (u32 *)((u8 *)gx + 0x12C);
        *p = (*p & 0xFFFFF0FF) | (arg1 << 8);
        p = (u32 *)((u8 *)gx + 0x12C);
        *p = (*p & 0xFFFF0FFF) | (arg2 << 12);
        p = (u32 *)((u8 *)gx + 0x12C);
        *p = (*p & 0xFFFFFF) | 0x26000000;
        *(u8 *)0xCC008000 = 0x61;
        *(u32 *)0xCC008000 = *(u32 *)((u8 *)gx + 0x12C);
        break;
    }
    *(u16 *)((u8 *)gx + 2) = 0;
}

void fn_8011C0BC(s32 arg0, s32 arg1, s32 arg2) {
    switch (arg0) {
    case 0:
        *(u32 *)((u8 *)gx + 0x120) = (*(u32 *)((u8 *)gx + 0x120) & 0xFFFFFFF8) | arg2;
        *(u32 *)((u8 *)gx + 0x120) = (*(u32 *)((u8 *)gx + 0x120) & 0xFFFFFFC7) | (arg1 << 3);
        break;
    case 1:
        *(u32 *)((u8 *)gx + 0x120) = (*(u32 *)((u8 *)gx + 0x120) & 0xFFFFFE3F) | (arg2 << 6);
        *(u32 *)((u8 *)gx + 0x120) = (*(u32 *)((u8 *)gx + 0x120) & 0xFFFFF1FF) | (arg1 << 9);
        break;
    case 2:
        *(u32 *)((u8 *)gx + 0x120) = (*(u32 *)((u8 *)gx + 0x120) & 0xFFFF8FFF) | (arg2 << 12);
        *(u32 *)((u8 *)gx + 0x120) = (*(u32 *)((u8 *)gx + 0x120) & 0xFFFC7FFF) | (arg1 << 15);
        break;
    case 3:
        *(u32 *)((u8 *)gx + 0x120) = (*(u32 *)((u8 *)gx + 0x120) & 0xFFE3FFFF) | (arg2 << 18);
        *(u32 *)((u8 *)gx + 0x120) = (*(u32 *)((u8 *)gx + 0x120) & 0xFF1FFFFF) | (arg1 << 21);
        break;
    }
    GXWGFifo.u8 = 0x61;
    GXWGFifo.u32 = *(u32 *)((u8 *)gx + 0x120);
    *(u32 *)((u8 *)gx + 0x4F4) |= 3;
    *(u16 *)((u8 *)gx + 2) = 0;
}

void fn_8011C1F4(u8 arg0) {
    u32 *p = (u32 *)((u8 *)gx + 0x204);
    *p = (*p & 0xFFF8FFFF) | (arg0 << 16);
    p = (u32 *)((u8 *)gx + 0x4F4);
    *p |= 6;
}

void fn_8011C220(s32 a) {
    fn_8011BCEC(a, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void fn_8011C268(s32 a, s32 b, u8 c, u8 d, s32 e) {
    s32 x = d ? 6 : 0;
    fn_8011BCEC(a, b, 0, c ? 7 : 0, e, x, x, 0, 0, 0);
}

void fn_8011C2CC(void) {
    u8 *g = gx;
    s32 i = 0;
    u32 r5;
    u32 mask = 0;
    u32 n = (*(u32 *)(g + 0x204) >> 16) & 7;
    for (; i < n; i++) {
        switch (i) {
        case 0: r5 = *(u32 *)(g + 0x120) & 7; break;
        case 1: r5 = (*(u32 *)(g + 0x120) >> 6) & 7; break;
        case 2: r5 = (*(u32 *)(g + 0x120) >> 12) & 7; break;
        case 3: r5 = (*(u32 *)(g + 0x120) >> 18) & 7; break;
        }
        mask |= 1 << r5;
    }
    if ((u8)*(u32 *)(g + 0x124) != mask) {
        *(u32 *)(g + 0x124) = (*(u32 *)(g + 0x124) & ~0xFF) | mask;
        *(u8 *)0xCC008000 = 0x61;
        *(u32 *)0xCC008000 = M2C_FIELD(gx, u32 *, 0x124);
        *(u16 *)((u8 *)gx + 2) = 0;
    }
}

void __GXFlushTextureState(void) {
    GXWGFifo.u8 = 0x61;
    GXWGFifo.u32 = *(u32 *)((u8 *)gx + 0x124);
    *(u16 *)((u8 *)gx + 2) = 0;
}

void fn_8011C560(u32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
void fn_8011C5E0(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
void fn_8011C664(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);
void fn_8011C724(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);
#pragma scheduling off
extern void fn_8011C560();
extern void fn_8011C5E0();
extern void fn_8011C664();
extern void fn_8011C724();
void fn_8011C3BC(s32 arg0, s32 arg1) {
    s32 var_r31;
    s32 var_r6;

    var_r6 = 0xA;
    var_r31 = 5;
    if (arg0 != 0) {
        var_r6 = 0;
        var_r31 = 0;
    }
    switch (arg1) {
    case 0:
        fn_8011C560(arg0, 0xF, 8, var_r6, 0xF);
        fn_8011C5E0(arg0, 7, 4, var_r31, 7);
        break;
    case 1:
        fn_8011C560(arg0, var_r6, 8, 9, 0xF);
        fn_8011C5E0(arg0, 7, 7, 7, var_r31);
        break;
    case 2:
        fn_8011C560(arg0, var_r6, 0xC, 8, 0xF);
        fn_8011C5E0(arg0, 7, 4, var_r31, 7);
        break;
    case 3:
        fn_8011C560(arg0, 0xF, 0xF, 0xF, 8);
        fn_8011C5E0(arg0, 7, 7, 7, 4);
        break;
    case 4:
        fn_8011C560(arg0, 0xF, 0xF, 0xF, var_r6);
        fn_8011C5E0(arg0, 7, 7, 7, var_r31);
        break;
    }
    fn_8011C664(arg0, 0, 0, 0, 1, 0);
    fn_8011C724(arg0, 0, 0, 0, 1, 0);
}
#pragma scheduling reset
void fn_8011C560(u32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    u32 *p = (u32 *)gx + arg0 + 0x4C;
    *p = (*p & 0xFFFF0FFF) | (arg1 << 12);
    *p = (*p & 0xFFFFF0FF) | (arg2 << 8);
    *p = (*p & 0xFFFFFF0F) | (arg3 << 4);
    *p = (*p & 0xFFFFFFF0) | arg4;
    GXWGFifo.u8 = 0x61;
    GXWGFifo.u32 = *p;
    *(u16 *)((u8 *)gx + 2) = 0;
}

void fn_8011C5E0(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    u32 *p = (u32 *)gx + (u32)arg0 + 0x5C;
    *p = (*p & 0xFFFF1FFF) | (arg1 << 13);
    *p = (*p & 0xFFFFE3FF) | (arg2 << 10);
    *p = (*p & 0xFFFFFC7F) | (arg3 << 7);
    *p = (*p & 0xFFFFFF8F) | (arg4 << 4);
    GXWGFifo.u8 = 0x61;
    GXWGFifo.u32 = *p;
    *(u16 *)((u8 *)gx + 2) = 0;
}

void fn_8011C664(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    u32 *p = (u32 *)((u8 *)gx + arg0 * 4 + 0x130);
    *p = (*p & 0xFFFBFFFF) | ((arg1 << 18) & 0x40000);
    if (arg1 <= 1) {
        *p = (*p & 0xFFCFFFFF) | (arg3 << 20);
        *p = (*p & 0xFFFCFFFF) | (arg2 << 16);
    } else {
        *p = (*p & 0xFFCFFFFF) | ((arg1 << 19) & 0x300000);
        *p = (*p & 0xFFFCFFFF) | 0x30000;
    }
    *p = (*p & 0xFFF7FFFF) | ((arg4 << 19) & 0x07F80000);
    *p = (*p & 0xFF3FFFFF) | (arg5 << 22);
    GXWGFifo.u8 = 0x61;
    GXWGFifo.u32 = *p;
    *(u16 *)((u8 *)gx + 2) = 0;
}

void fn_8011C724(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    u32 *p = (u32 *)((u8 *)gx + arg0 * 4 + 0x170);
    *p = (*p & 0xFFFBFFFF) | ((arg1 << 18) & 0x40000);
    if (arg1 <= 1) {
        *p = (*p & 0xFFCFFFFF) | (arg3 << 20);
        *p = (*p & 0xFFFCFFFF) | (arg2 << 16);
    } else {
        *p = (*p & 0xFFCFFFFF) | ((arg1 << 19) & 0x300000);
        *p = (*p & 0xFFFCFFFF) | 0x30000;
    }
    *p = (*p & 0xFFF7FFFF) | ((arg4 << 19) & 0x07F80000);
    *p = (*p & 0xFF3FFFFF) | (arg5 << 22);
    GXWGFifo.u8 = 0x61;
    GXWGFifo.u32 = *p;
    *(u16 *)((u8 *)gx + 2) = 0;
}

void fn_8011C7E4(s32 arg0, u8 *arg1) {
    u32 reg = 0;
    u32 reg2 = 0;
    reg = (reg & ~0xFF) | arg1[0];
    reg = (reg & ~(0xFF << 12)) | (arg1[3] << 12);
    reg = (reg & 0xFFFFFF) | ((arg0 * 2 + 0xE0) << 24);
    reg2 = (reg2 & ~0xFF) | arg1[2];
    reg2 = (reg2 & ~(0xFF << 12)) | (arg1[1] << 12);
    reg2 = (reg2 & 0xFFFFFF) | ((arg0 * 2 + 0xE1) << 24);
    GXWGFifo.u8 = 0x61;
    GXWGFifo.u32 = reg;
    GXWGFifo.u8 = 0x61;
    GXWGFifo.u32 = reg2;
    GXWGFifo.u8 = 0x61;
    GXWGFifo.u32 = reg2;
    GXWGFifo.u8 = 0x61;
    GXWGFifo.u32 = reg2;
    *(u16 *)((u8 *)gx + 2) = 0;
}

void fn_8011C858(s32 arg0, s16 *arg1) {
    u32 reg = 0;
    u32 reg2 = 0;
    reg = (reg & ~0x7FF) | (arg1[0] & 0x7FF);
    reg = (reg & ~(0x7FF << 12)) | ((arg1[3] & 0x7FF) << 12);
    reg = (reg & 0xFFFFFF) | ((arg0 * 2 + 0xE0) << 24);
    reg2 = (reg2 & ~0x7FF) | (arg1[2] & 0x7FF);
    reg2 = (reg2 & ~(0x7FF << 12)) | ((arg1[1] & 0x7FF) << 12);
    reg2 = (reg2 & 0xFFFFFF) | ((arg0 * 2 + 0xE1) << 24);
    GXWGFifo.u8 = 0x61;
    GXWGFifo.u32 = reg;
    GXWGFifo.u8 = 0x61;
    GXWGFifo.u32 = reg2;
    GXWGFifo.u8 = 0x61;
    GXWGFifo.u32 = reg2;
    GXWGFifo.u8 = 0x61;
    GXWGFifo.u32 = reg2;
    *(u16 *)((u8 *)gx + 2) = 0;
}

void fn_8011C8CC(s32 arg0, u8 *arg1) {
    u32 reg = 0;
    u32 reg2 = 0;
    reg = (reg & ~0xFF) | arg1[0];
    reg = (reg & ~(0xFF << 12)) | (arg1[3] << 12);
    reg = (reg & ~(0xF << 20)) | (8 << 20);
    reg = (reg & 0xFFFFFF) | ((arg0 * 2 + 0xE0) << 24);
    reg2 = (reg2 & ~0xFF) | arg1[2];
    reg2 = (reg2 & ~(0xFF << 12)) | (arg1[1] << 12);
    reg2 = (reg2 & ~(0xF << 20)) | (8 << 20);
    reg2 = (reg2 & 0xFFFFFF) | ((arg0 * 2 + 0xE1) << 24);
    GXWGFifo.u8 = 0x61;
    GXWGFifo.u32 = reg;
    GXWGFifo.u8 = 0x61;
    GXWGFifo.u32 = reg2;
    *(u16 *)((u8 *)gx + 2) = 0;
}

void fn_8011C940(s32 arg0, s32 arg1) {
    u32 *p = (u32 *)((u8 *)gx + (arg0 >> 1) * 4 + 0x1B0);
    if (arg0 & 1) {
        *p = (*p & ~0x7C000) | (arg1 << 14);
    } else {
        *p = (*p & ~0x1F0) | (arg1 << 4);
    }
    GXWGFifo.u8 = 0x61;
    GXWGFifo.u32 = *p;
    *(u16 *)((u8 *)gx + 2) = 0;
}

void fn_8011C9AC(s32 arg0, s32 arg1) {
    u32 *p = (u32 *)((u8 *)gx + (arg0 >> 1) * 4 + 0x1B0);
    if (arg0 & 1) {
        *p = (*p & ~0xF80000) | (arg1 << 19);
    } else {
        *p = (*p & ~0x3E00) | (arg1 << 9);
    }
    GXWGFifo.u8 = 0x61;
    GXWGFifo.u32 = *p;
    *(u16 *)((u8 *)gx + 2) = 0;
}

void fn_8011CA18(s32 arg0, s32 arg1, s32 arg2) {
    u32 *p = (u32 *)((u8 *)gx + arg0 * 4 + 0x170);
    *p = (*p & ~3) | arg1;
    *p = (*p & ~0xC) | (arg2 << 2);
    GXWGFifo.u8 = 0x61;
    GXWGFifo.u32 = *p;
    *(u16 *)((u8 *)gx + 2) = 0;
}

#pragma scheduling off
void fn_8011CA70(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    u32 *k = (u32 *)((u8 *)gx + 0x1B0 + arg0 * 8);
    *k = (*k & ~3) | arg1;
    *k = (*k & ~0xC) | (arg2 << 2);
    GXWGFifo.u8 = 0x61;
    GXWGFifo.u32 = *k;
    k = (u32 *)((u8 *)gx + 0x1B0 + (arg0 * 2 + 1) * 4);
    *k = (*k & ~3) | arg3;
    *k = (*k & ~0xC) | (arg4 << 2);
    GXWGFifo.u8 = 0x61;
    GXWGFifo.u32 = *k;
    *(u16 *)((u8 *)gx + 2) = 0;
}
#pragma scheduling reset
void fn_8011CB10(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    u32 v = (u8)arg1;
    v = (v & 0xFFFF00FF) | (((u8)arg4) << 8);
    v = (v & 0xFFFF) | (arg0 << 16);
    v = (v & 0xFFC7FFFF) | (arg3 << 19);
    v = (v & 0xFF3FFFFF) | (arg2 << 22);
    v = (v & 0xFFFFFF) | 0xF3000000;
    GXWGFifo.u8 = 0x61;
    GXWGFifo.u32 = v;
    *(u16 *)((u8 *)gx + 2) = 0;
}

void fn_8011CB60(s32 arg0, s32 arg1, u32 arg2) {
    u32 v;
    u32 r7 = (arg2 & 0xFFFFFF) | 0xF4000000;
    switch (arg1) {
    case 17: v = 0; break;
    case 19: v = 1; break;
    case 22: v = 2; break;
    default: v = 2; break;
    }
    *(u8 *)0xCC008000 = 0x61;
    *(u32 *)0xCC008000 = r7;
    v = (v & 0xFFFFFFF3) | (arg0 << 2);
    *(u8 *)0xCC008000 = 0x61;
    *(u32 *)0xCC008000 = (v & 0xFFFFFF) | 0xF5000000;
    M2C_FIELD(gx, u16 *, 2) = 0;
}

extern u32 lbl_801A1DA8[];
void fn_8011CBE4(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    typedef struct { u8 pad0[0x100]; u32 r100[0x14]; u8 pad1[0x49C - 0x150]; u32 r49c[8]; } GXS;
    u32 *p;
    u32 *q;
    u32 a;
    s32 c;
    s32 d;
    GXS *g = (GXS *)gx;
    u32 m;
    p = &g->r100[arg0 / 2];
    g->r49c[arg0] = arg2;
    m = arg2 & ~0x100;
    a = (m >= 8) ? 0 : m;
    if (arg1 >= 8) {
        arg1 = 0;
        q = (u32 *)((u8 *)gx + 0x4E0);
        *q = *q & ~(1 << arg0);
    } else {
        q = (u32 *)((u8 *)gx + 0x4E0);
        *q = *q | (1 << arg0);
    }
    if (arg0 & 1) {
        *p = (*p & 0xFFFF8FFF) | (a << 12);
        *p = (*p & 0xFFFC7FFF) | (arg1 << 15);
        c = (arg3 == 0xFF) ? 7 : lbl_801A1DA8[arg3];
        *p = (*p & 0xFFC7FFFF) | (c << 19);
        d = 0;
        if (arg2 != 0xFF && !(arg2 & 0x100)) {
            d = 1;
        }
        *p = (*p & 0xFFFBFFFF) | (d << 18);
    } else {
        *p = (*p & 0xFFFFFFF8) | a;
        *p = (*p & 0xFFFFFFC7) | (arg1 << 3);
        c = (arg3 == 0xFF) ? 7 : lbl_801A1DA8[arg3];
        *p = (*p & 0xFFFFFC7F) | (c << 7);
        d = 0;
        if (arg2 != 0xFF && !(arg2 & 0x100)) {
            d = 1;
        }
        *p = (*p & 0xFFFFFFBF) | (d << 6);
    }
    GXWGFifo.u8 = 0x61;
    GXWGFifo.u32 = *p;
    *(u16 *)((u8 *)gx + 2) = 0;
    *(u32 *)((u8 *)gx + 0x4F4) |= 1;
}

void fn_8011CDC0(u8 arg0) {
    u32 *p = (u32 *)((u8 *)gx + 0x204);
    *p = (*p & 0xFFFFC3FF) | ((arg0 - 1) << 10);
    p = (u32 *)((u8 *)gx + 0x4F4);
    *p |= 4;
}

void fn_8011CDF4(s32 arg0, u8 *arg1, f32 farg0, f32 farg1, f32 farg2, f32 farg3) {
    extern s32 fn_800EC0A0(f32);
    extern f32 lbl_80201888;
    extern f32 lbl_8020188C;
    extern f64 lbl_80201890;
    extern f32 lbl_80201898;
    extern f64 lbl_802018A0;
    extern f32 lbl_802018A8;
    f32 a, b, c;
    f32 sp28;
    f32 sp2C;
    s32 e, bm;
    u32 r0, r1, r2, r3, r4;
    u32 ia, ib;
    u8 *g;
    u32 t, u;

    if (farg3 == farg2 || farg1 == farg0) {
        c = a = lbl_80201888;
        b = lbl_8020188C;
    } else {
        f32 d = farg3 - farg2;
        f32 d2 = farg1 - farg0;
        b = farg3 / d;
        c = farg0 / d2;
        a = (farg3 * farg2) / (d * d2);
    }
    e = 0;
    while (b > lbl_80201890) {
        b *= lbl_8020188C;
        e++;
    }
    while (b > lbl_80201888 && b < lbl_802018A0) {
        b *= lbl_80201898;
        e--;
    }
    bm = e + 1;
    sp28 = c;
    sp2C = a / (f32)(1 << bm);
    r1 = fn_800EC0A0(lbl_802018A8 * b);
    ib = *(u32 *)&sp2C;
    ia = *(u32 *)&sp28;
    t = (ib >> 12) & 0x7FF;
    t |= ((ib >> 23) & 0xFF) << 11;
    t |= (ib >> 31) << 19;
    r0 = (t & 0xFFFFFF) | 0xEE000000;
    r1 = (r1 & 0xFFFFFF) | 0xEF000000;
    r2 = ((u32)bm & 0xFFFFFF) | 0xF0000000;
    u = (ia >> 12) & 0x7FF;
    u |= ((ia >> 23) & 0xFF) << 11;
    u |= (ia >> 31) << 19;
    u |= (u32)arg0 << 21;
    r3 = (u & 0xFFFFFF) | 0xF1000000;
    r4 = (arg1[0] << 16) | (arg1[1] << 8) | arg1[2];
    r4 = (r4 & 0xFFFFFF) | 0xF2000000;
    g = (u8 *)gx;
    *(u8 *)0xCC008000 = 0x61;
    *(u32 *)0xCC008000 = r0;
    *(u8 *)0xCC008000 = 0x61;
    *(u32 *)0xCC008000 = r1;
    *(u8 *)0xCC008000 = 0x61;
    *(u32 *)0xCC008000 = r2;
    *(u8 *)0xCC008000 = 0x61;
    *(u32 *)0xCC008000 = r3;
    *(u8 *)0xCC008000 = 0x61;
    *(u32 *)0xCC008000 = r4;
    *(u16 *)(g + 2) = 0;
}

extern f32 lbl_80201888;
extern f64 lbl_802018A0;
extern f64 lbl_802018C8;
static inline f32 rsqrt8011CFA4(f32 x) {
    volatile f32 y;
    if (x > lbl_80201888) {
        f64 guess = __frsqrte((f64)x);
        guess = lbl_802018A0 * guess * (lbl_802018C8 - guess * guess * x);
        guess = lbl_802018A0 * guess * (lbl_802018C8 - guess * guess * x);
        guess = lbl_802018A0 * guess * (lbl_802018C8 - guess * guess * x);
        y = (f32)(x * guess);
        return y;
    }
    return x;
}
#pragma fp_contract off
void fn_8011CFA4(s16 *arg0, u16 arg1, void *arg2) {
    extern s32 fn_800EC0A0(f32);
    extern f32 lbl_80201888;
    extern f32 lbl_80201898;
    extern f64 lbl_802018A0;
    extern f64 lbl_802018B8;
    extern f32 lbl_802018C0;
    extern f64 lbl_802018C8;
    extern f32 lbl_802018D0;
    f64 c4, c3;
    f32 c2, c1;
    f32 bb;
    f32 step;
    f32 a;
    f32 b;
    f32 c5;
    u32 i;
    s16 *p;
    s32 pad[2];
    if (lbl_802018B8 == M2C_FIELD(arg2, f32 *, 0x3C)) {
        b = M2C_FIELD(arg2, f32 *, 0x2C) / (M2C_FIELD(arg2, f32 *, 0x28) - lbl_802018C0);
        a = (b * (lbl_802018C0 + M2C_FIELD(arg2, f32 *, 8))) / M2C_FIELD(arg2, f32 *, 0);
    } else {
        b = (lbl_802018C0 + M2C_FIELD(arg2, f32 *, 0x2C)) / M2C_FIELD(arg2, f32 *, 0x28);
        a = -(M2C_FIELD(arg2, f32 *, 0xC) - lbl_802018C0) / M2C_FIELD(arg2, f32 *, 0);
    }
    bb = b * b;
    c1 = lbl_802018C0;
    c2 = lbl_80201888;
    c3 = lbl_802018A0;
    c4 = lbl_802018C8;
    c5 = lbl_802018D0;
    p = arg0;
    step = lbl_80201898 / (f32) arg1;
    for (i = 0; i < 10; i++) {
        f32 t;
        f32 d;
        t = (f32) ((i + 1) << 5) * step;
        t = t * a;
        d = c1 + ((t * t) / bb);
        if (d > c2) {
            volatile f32 s;
            f64 r = __frsqrte(d);
            r = c3 * r * (c4 - ((f64) d * (r * r)));
            r = c3 * r * (c4 - ((f64) d * (r * r)));
            r = c3 * r * (c4 - ((f64) d * (r * r)));
            s = (f32) ((f64) d * r);
            d = s;
        }
        *p++ = fn_800EC0A0(c5 * d) & 0xFFF;
    }
}
#pragma fp_contract on
void fn_8011D16C(u8 arg0, u16 arg1, u16 *arg2) {
    u32 i;
    u32 reg;
    if (arg0 != 0) {
        for (i = 0; i < 10; i += 2) {
            u32 w = 0;
            w = (w & ~0xFFF) | (arg2[i] & 0xFFF);
            w = (w & ~0xFFF000) | (arg2[i + 1] << 12);
            w = (w & 0xFFFFFF) | ((0xE9 + (i >> 1)) << 24);
            GXWGFifo.u8 = 0x61;
            GXWGFifo.u32 = w;
        }
    }
    reg = ((arg1 + 0x156) & 0xFFFFFBFF) | ((arg0 << 10) & 0x3FC00);
    reg = (reg & 0xFFFFFF) | 0xE8000000;
    GXWGFifo.u8 = 0x61;
    GXWGFifo.u32 = reg;
    *(u16 *)((u8 *)gx + 2) = 0;
}

void fn_8011D26C(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    u32 v = 1;
    u8 *g;
    u32 *p;
    if (arg0 != 1 && arg0 != 3) {
        v = 0;
    }
    p = (u32 *)((u8 *)gx + 0x1D0);
    *p = (*p & 0xFFFFFFFE) | v;
    p = (u32 *)((u8 *)gx + 0x1D0);
    *p = (*p & 0xFFFFF7FF) | ((__cntlzw(3 - arg0) << 6) & 0xFFFFF800);
    p = (u32 *)((u8 *)gx + 0x1D0);
    *p = (*p & 0xFFFFFFFD) | ((__cntlzw(2 - arg0) >> 4) & 0x0FFFFFFE);
    p = (u32 *)((u8 *)gx + 0x1D0);
    *p = (*p & 0xFFFF0FFF) | (arg3 << 12);
    p = (u32 *)((u8 *)gx + 0x1D0);
    *p = (*p & 0xFFFFF8FF) | (arg1 << 8);
    p = (u32 *)((u8 *)gx + 0x1D0);
    *p = (*p & 0xFFFFFF1F) | (arg2 << 5);
    p = (u32 *)((u8 *)gx + 0x1D0);
    *p = (*p & 0xFFFFFF) | 0x41000000;
    GXWGFifo.u8 = 0x61;
    g = gx;
    GXWGFifo.u32 = *(u32 *)(g + 0x1D0);
    *(u16 *)(g + 2) = 0;
}

void fn_8011D370(u32 arg0) {
    u32 *p = (u32 *)((u8 *)gx + 0x1D0);
    *p = (*p & ~8) | ((arg0 & 0xFF) << 3);
    GXWGFifo.u8 = 0x61;
    GXWGFifo.u32 = *(u32 *)((u8 *)gx + 0x1D0);
    *(u16 *)((u8 *)gx + 2) = 0;
}

void fn_8011D3B0(u32 arg0) {
    u32 *p = (u32 *)((u8 *)gx + 0x1D0);
    *p = (*p & ~0x10) | ((arg0 & 0xFF) << 4);
    GXWGFifo.u8 = 0x61;
    GXWGFifo.u32 = *(u32 *)((u8 *)gx + 0x1D0);
    *(u16 *)((u8 *)gx + 2) = 0;
}

void fn_8011D3F0(u32 arg0, u32 arg1, u32 arg2) {
    u32 *p = (u32 *)((u8 *)gx + 0x1D8);
    *p = (*p & ~1) | (arg0 & 0xFF);
    p = (u32 *)((u8 *)gx + 0x1D8);
    *p = (*p & ~0xE) | (arg1 << 1);
    p = (u32 *)((u8 *)gx + 0x1D8);
    *p = (*p & ~0x10) | ((arg2 & 0xFF) << 4);
    GXWGFifo.u8 = 0x61;
    GXWGFifo.u32 = *(u32 *)((u8 *)gx + 0x1D8);
    *(u16 *)((u8 *)gx + 2) = 0;
}

void fn_8011D468(u32 arg0) {
    u32 *p = (u32 *)((u8 *)gx + 0x1DC);
    *p = (*p & ~0x40) | ((arg0 & 0xFF) << 6);
    GXWGFifo.u8 = 0x61;
    GXWGFifo.u32 = *(u32 *)((u8 *)gx + 0x1DC);
    *(u16 *)((u8 *)gx + 2) = 0;
}

extern u32 lbl_801A1DD0[];
void fn_8011D4A8(s32 arg0, u32 arg1) {
    u32 *p = (u32 *)((u8 *)gx + 0x1DC);
    u32 old = *p;
    u32 *tbl = &lbl_801A1DD0[arg0];
    u32 new_;
    u32 v;
    *p = (old & ~7) | *tbl;
    p = (u32 *)((u8 *)gx + 0x1DC);
    *p = (*p & ~0x38) | (arg1 << 3);
    new_ = *(u32 *)((u8 *)gx + 0x1DC);
    if (old != new_) {
        GXWGFifo.u8 = 0x61;
        GXWGFifo.u32 = new_;
        if (arg0 == 2) {
            v = 1;
        } else {
            v = 0;
        }
        p = (u32 *)((u8 *)gx + 0x204);
        *p = (*p & ~0x200) | ((v & 0xFF) << 9);
        *(u32 *)((u8 *)gx + 0x4F4) |= 4;
    }
    if (*tbl == 4) {
        u32 t = (arg0 - 4) << 9;
        p = (u32 *)((u8 *)gx + 0x1D4);
        *p = (*p & ~0x600) | (t & 0x600);
        p = (u32 *)((u8 *)gx + 0x1D4);
        *p = (*p & 0xFFFFFF) | 0x42000000;
        GXWGFifo.u8 = 0x61;
        GXWGFifo.u32 = *(u32 *)((u8 *)gx + 0x1D4);
    }
    *(u16 *)((u8 *)gx + 2) = 0;
}

void fn_8011D5B8(u32 arg0) {
    u32 *p = (u32 *)((u8 *)gx + 0x1D0);
    *p = (*p & ~4) | ((arg0 & 0xFF) << 2);
    GXWGFifo.u8 = 0x61;
    GXWGFifo.u32 = *(u32 *)((u8 *)gx + 0x1D0);
    *(u16 *)((u8 *)gx + 2) = 0;
}

void fn_8011D5F8(u32 arg0, u32 arg1) {
    u32 *p = (u32 *)((u8 *)gx + 0x1D4);
    *p = (*p & ~0xFF) | (arg1 & 0xFF);
    p = (u32 *)((u8 *)gx + 0x1D4);
    *p = (*p & ~0x100) | ((arg0 & 0xFF) << 8);
    GXWGFifo.u8 = 0x61;
    GXWGFifo.u32 = *(u32 *)((u8 *)gx + 0x1D4);
    *(u16 *)((u8 *)gx + 2) = 0;
}

void fn_8011D64C(u8 arg0, u8 arg1) {
    u32 v = arg1;
    v = (v & ~2) | (arg0 << 1);
    v = (v & 0xFFFFFF) | 0x44000000;
    GXWGFifo.u8 = 0x61;
    GXWGFifo.u32 = v;
    *(u16 *)((u8 *)gx + 2) = 0;
}

#pragma push
#pragma peephole reset
void fn_8011D684(u32 arg0, u32 arg1) {
    u32 *p = (u32 *)((u8 *)gx + 0x7C);
    *p = (*p & ~0x400000) | ((arg1 & 0xFF) << 22);
    GXWGFifo.u8 = 0x61;
    GXWGFifo.u32 = *(u32 *)((u8 *)gx + 0x7C);
    __GXFlushTextureState();
    GXWGFifo.u8 = 0x61;
    GXWGFifo.u32 = (arg0 & 0xFF) | 0x68000000;
    __GXFlushTextureState();
}
#pragma pop
void fn_8011D704(f32 arg0, f32 arg1) {

}

#pragma scheduling off
void fn_8011D708(u32 arg0, u32 arg1) {
    extern void *gx;
    extern Fifo8011 lbl_801D38B8;
    extern s32 lbl_801FFC98;
    extern void fn_801195DC();
    extern void GXSetCPUFifo();
    extern void *memcpy(void *, const void *, u32);
    Fifo8011 *f = &lbl_801D38B8;
    s32 r = fn_80118338();
    if (*(u32 *)((u8 *)gx + 0x4F4) != 0) {
        fn_801195DC();
    }
    if (*(u8 *)((u8 *)gx + 0x4F1) != 0) {
        memcpy(f->saved, gx, 0x4F8);
    }
    f->base = arg0;
    f->end = arg1 - 4 + arg0;
    f->size = arg1;
    f->cnt = 0;
    f->rdPtr = arg0;
    f->wrPtr = arg0;
    *(u8 *)((u8 *)gx + 0x4F0) = 1;
    fn_801180C8(r);
    lbl_801FFC98 = r;
    GXSetCPUFifo(f);
}
#pragma scheduling reset
s32 fn_8011D7D0(void) {
    extern void *gx;
    extern void *__piReg;
    extern Fifo8011 lbl_801D38B8;
    extern s32 lbl_801FFC98;
    extern void fn_801195DC();
    extern void fn_801180E8();
    extern void GXSetCPUFifo();
    extern s32 OSDisableInterrupts();
    extern void *memcpy(void *, const void *, u32);
    Fifo8011 *f = &lbl_801D38B8;
    u32 pi;
    s32 en;
    s32 save;
    s32 pad[2];
    if (*(u32 *)((u8 *)gx + 0x4F4) != 0) {
        fn_801195DC();
    }
    pi = (*(u32 *)((u8 *)__piReg + 0x14) >> 26) & 1;
    fn_801180E8(f);
    GXSetCPUFifo(lbl_801FFC98);
    if (*(u8 *)((u8 *)gx + 0x4F1) != 0) {
        en = OSDisableInterrupts();
        save = *(s32 *)((u8 *)gx + 8);
        memcpy(gx, f->saved, 0x4F8);
        *(s32 *)((u8 *)gx + 8) = save;
        OSRestoreInterrupts(en);
    }
    *(u8 *)((u8 *)gx + 0x4F0) = 0;
    if (pi == 0) {
        return f->cnt;
    }
    return 0;
}
#pragma scheduling reset
void fn_8011D8A4(u32 arg0, u32 arg1) {
    extern void *gx;
    extern void fn_801195DC();
    extern void fn_80119744();
    if (*(u32 *)((u8 *)gx + 0x4F4) != 0) {
        fn_801195DC();
    }
    if (*(u32 *)gx == 0) {
        fn_80119744();
    }
    *(u8 *)0xCC008000 = 0x40;
    *(u32 *)0xCC008000 = arg0;
    *(u32 *)0xCC008000 = arg1;
}

extern f32 lbl_802018E0;
extern f32 lbl_802018E4;
extern f32 lbl_802018E8;
#pragma fp_contract off
void fn_8011D914(f32 *m, f32 *p, f32 *q, f32 *out0, f32 *out1, f32 *out2, f32 x, f32 y, f32 z) {
    f32 a, b, c;
    f32 k, u, v, w;
    f32 h = 0.5f;
    f32 t0, t1;

    a = m[3] + (m[2] * z + (m[0] * x + m[1] * y));
    b = m[7] + (m[6] * z + (m[4] * x + m[5] * y));
    c = m[11] + (m[10] * z + (m[8] * x + m[9] * y));
    if (0.0f == p[0]) {
        k = 1.0f / -c;
        u = a * p[1] + c * p[2];
        v = b * p[3] + c * p[4];
        w = p[6] + c * p[5];
    } else {
        u = p[2] + a * p[1];
        v = p[4] + b * p[3];
        k = 1.0f;
        w = p[6] + c * p[5];
    }
    t0 = q[2] * h;
    *out0 = t0 + (q[0] + k * ((u * q[2]) * h));
    t1 = q[3] * h;
    *out1 = t1 + (q[1] + k * ((-v * q[3]) * h));
    *out2 = q[5] + k * (w * (q[5] - q[4]));
}
#pragma fp_contract on
extern volatile f32 __GXFifoF[] : 0xCC008000;
void fn_8011DA88(f32 *arg0, s32 arg1) {
    M2C_FIELD(gx, s32 *, 0x420) = arg1;
    M2C_FIELD(gx, f32 *, 0x424) = arg0[0];
    M2C_FIELD(gx, f32 *, 0x42C) = arg0[5];
    M2C_FIELD(gx, f32 *, 0x434) = arg0[10];
    M2C_FIELD(gx, f32 *, 0x438) = arg0[11];
    if (arg1 == 1) {
        M2C_FIELD(gx, f32 *, 0x428) = arg0[3];
        M2C_FIELD(gx, f32 *, 0x430) = arg0[7];
    } else {
        M2C_FIELD(gx, f32 *, 0x428) = arg0[2];
        M2C_FIELD(gx, f32 *, 0x430) = arg0[6];
    }
    GXWGFifo.u8 = 0x10;
    GXWGFifo.u32 = 0x61020;
    GXWGFifo.f32 = M2C_FIELD(gx, f32 *, 0x424);
    GXWGFifo.f32 = M2C_FIELD(gx, f32 *, 0x428);
    GXWGFifo.f32 = M2C_FIELD(gx, f32 *, 0x42C);
    GXWGFifo.f32 = M2C_FIELD(gx, f32 *, 0x430);
    GXWGFifo.f32 = M2C_FIELD(gx, f32 *, 0x434);
    GXWGFifo.f32 = M2C_FIELD(gx, f32 *, 0x438);
    GXWGFifo.u32 = M2C_FIELD(gx, u32 *, 0x420);
    M2C_FIELD(gx, u16 *, 2) = 1;
}

#pragma scheduling off
#pragma opt_common_subs off
void fn_8011DB5C(f32 *arg0) {
    arg0[0] = M2C_FIELD(gx, u32 *, 0x420);
    arg0[1] = M2C_FIELD(gx, f32 *, 0x424);
    arg0[2] = M2C_FIELD(gx, f32 *, 0x428);
    arg0[3] = M2C_FIELD(gx, f32 *, 0x42C);
    arg0[4] = M2C_FIELD(gx, f32 *, 0x430);
    arg0[5] = M2C_FIELD(gx, f32 *, 0x434);
    arg0[6] = M2C_FIELD(gx, f32 *, 0x438);
}

void fn_8011DC08(void *arg0, void *arg1) {
    *(f32 *)arg1 = *(f32 *)((char *)arg0 + 8);
    *(f32 *)arg1 = *(f32 *)((char *)arg0 + 0x18);
    *(f32 *)arg1 = *(f32 *)((char *)arg0 + 0x28);
}

#pragma opt_common_subs reset
#pragma scheduling reset
void fn_8011DBD4(void *, void *);
void fn_8011DC08(void *, void *);
#pragma scheduling off
extern volatile u8 __GXFifoB : 0xCC008000;
extern volatile u32 __GXFifoW : 0xCC008000;
void fn_8011DC60(void *p, s32 n) {
    u32 v = (n << 2) | 0xB0000;
    *(u8 *)0xCC008000 = 0x10;
    *(u32 *)0xCC008000 = v;
    fn_8011DBD4(p, (void *)0xCC008000);
}
#pragma scheduling reset
extern volatile u8 __FifoB[] : 0xCC008000;
extern volatile u32 __FifoW[] : 0xCC008000;
extern volatile u8 gx8011DC9C8[] : 0xCC008000;
extern volatile u32 gx8011DC9C32[] : 0xCC008000;
void fn_8011DC9C(void *p, s32 arg1) {
    *(u8 *)0xCC008000 = 0x10;
    *(u32 *)0xCC008000 = (arg1 * 3 + 0x400) | 0x80000;
    fn_8011DC08(p, (void *)0xCC008000);
}

void fn_8011E094();
#pragma peephole off
void fn_8011DCDC(u32 arg0) {
    u32 *p = (u32 *)((u8 *)gx + 0x80);
    SETF(*p, 6, 0, arg0);
    fn_8011E094(0);
}
#pragma peephole reset
void fn_8011DD18(void *p, u32 arg1, s32 arg2) {
    s32 r4;
    s32 r7;
    if (arg1 >= 0x40) {
        r7 = (arg1 - 0x40) * 4 + 0x500;
    } else {
        r7 = arg1 * 4;
    }
    if (arg2 == 1) {
        r4 = 8;
    } else {
        r4 = 0xC;
    }
    GXWGFifo.u8 = 0x10;
    GXWGFifo.u32 = r7 | ((r4 - 1) << 16);
    if (arg2 == 0) {
        fn_8011DBD4(p, (void *)0xCC008000);
    } else {
        fn_8011DC3C(p, (void *)0xCC008000);
    }
}
#pragma fp_contract off
void fn_8011DD9C(s32 arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6) {
    f32 a, b, c, d, e, f;
    if (arg0 == 0) {
        arg2 -= 0.5f;
    }
    a = arg3 * 0.5f;
    M2C_FIELD(gx, f32 *, 0x43C) = arg1;
    f = 16777215.0f * arg6;
    M2C_FIELD(gx, f32 *, 0x440) = arg2;
    c = -arg4 * 0.5f;
    d = 342.0f + (arg1 + a);
    M2C_FIELD(gx, f32 *, 0x444) = arg3;
    e = 342.0f + (arg2 + arg4 * 0.5f);
    b = f - 16777215.0f * arg5;
    M2C_FIELD(gx, f32 *, 0x448) = arg4;
    M2C_FIELD(gx, f32 *, 0x44C) = arg5;
    M2C_FIELD(gx, f32 *, 0x450) = arg6;
    if (M2C_FIELD(gx, u8 *, 0x454) != 0) {
        fn_8011D704(arg5, M2C_FIELD(gx, f32 *, 0x458));
    }
    *(u8 *)0xCC008000 = 0x10;
    *(u32 *)0xCC008000 = 0x5101A;
    *(f32 *)0xCC008000 = a;
    *(f32 *)0xCC008000 = c;
    *(f32 *)0xCC008000 = b;
    *(f32 *)0xCC008000 = d;
    *(f32 *)0xCC008000 = e;
    *(f32 *)0xCC008000 = f;
    M2C_FIELD(gx, u16 *, 2) = 1;
}
#pragma fp_contract reset
void fn_8011E094();
#pragma scheduling off
void fn_8011DEB8(f32 a, f32 b, f32 c, f32 d, f32 e, f32 f) {
    fn_8011DD9C(1, a, b, c, d, e, f);
}
#pragma scheduling reset
void fn_8011DEDC(f32 *arg0) {
    arg0[0] = M2C_FIELD(gx, f32 *, 0x43C);
    arg0[1] = M2C_FIELD(gx, f32 *, 0x440);
    arg0[2] = M2C_FIELD(gx, f32 *, 0x444);
    arg0[3] = M2C_FIELD(gx, f32 *, 0x448);
    arg0[4] = M2C_FIELD(gx, f32 *, 0x44C);
    arg0[5] = M2C_FIELD(gx, f32 *, 0x450);
}

extern void *gx;
void fn_8011DF28(u32 left, u32 top, u32 wd, u32 ht) {
    u32 *p;
    u32 lf = left + 0x156;
    u32 rt = lf + (wd - 1);
    top += 0x156;
    p = &GXW(0xF8);
    *p = (*p & ~0x7FF) | top;
    p = &GXW(0xF8);
    *p = (*p & ~0x7FF000) | (lf << 12);
    ht = top + (ht - 1);
    rt <<= 12;
    p = &GXW(0xFC);
    *p = (*p & ~0x7FF) | ht;
    p = &GXW(0xFC);
    *p = (*p & ~0x7FF000) | rt;
    *(u8 *)0xCC008000 = 0x61;
    *(u32 *)0xCC008000 = GXW(0xF8);
    *(u8 *)0xCC008000 = 0x61;
    *(u32 *)0xCC008000 = GXW(0xFC);
    *(u16 *)((u8 *)gx + 2) = 0;
}

#pragma peephole off
void fn_8011DFD8(s32 *arg0, s32 *arg1, s32 *arg2, s32 *arg3) {
    u32 tp = *(u32 *)((u8 *)gx + 0xF8);
    u32 br = *(u32 *)((u8 *)gx + 0xFC);
    u32 nlf = (tp & 0x7FF000) >> 12;
    u32 ntp = tp & 0x7FF;
    u32 nrt = (br & 0x7FF000) >> 12;
    u32 nbm = br & 0x7FF;
    *arg0 = nlf - 0x156;
    *arg1 = ntp - 0x156;
    *arg2 = nrt - nlf + 1;
    *arg3 = nbm - ntp + 1;
}
#pragma peephole reset
void fn_8011E028(s32 arg0, s32 arg1) {
    u32 reg = (u32)(arg0 + 0x156) >> 1;
    u32 v = (u32)(arg1 + 0x156) >> 1;
    reg = (reg & 0xFFF003FF) | (v << 10);
    reg = (reg & 0xFFFFFF) | 0x59000000;
    GXWGFifo.u8 = 0x61;
    GXWGFifo.u32 = reg;
    *(u16 *)((u8 *)gx + 2) = 0;
}

void fn_8011E06C(s32 arg0) {
    GXWGFifo.u8 = 0x10;
    GXWGFifo.u32 = 0x1005;
    GXWGFifo.u32 = arg0;
    *(u16 *)((u8 *)gx + 2) = 1;
}

void fn_8011E094(s32 arg0) {
    u32 v;
    if (arg0 < 5) {
        GXWGFifo.u8 = 8;
        GXWGFifo.u8 = 0x30;
        v = *(u32 *)((u8 *)gx + 0x80);
        GXWGFifo.u32 = v;
        GXWGFifo.u8 = 0x10;
        GXWGFifo.u32 = 0x1018;
        GXWGFifo.u32 = v;
    } else {
        GXWGFifo.u8 = 8;
        GXWGFifo.u8 = 0x40;
        v = *(u32 *)((u8 *)gx + 0x84);
        GXWGFifo.u32 = v;
        GXWGFifo.u8 = 0x10;
        GXWGFifo.u32 = 0x1019;
        GXWGFifo.u32 = v;
    }
    *(u16 *)((u8 *)gx + 2) = 1;
}

void fn_8011E118(u32 a, u32 b) {
    switch (GXW(0x4E4)) {
    case 0x22: case 0: case 1: case 2: case 3: case 4: case 5: case 6: case 7: case 8: case 9: case 10:
        WG8(0x10); WG32(0x1006); WG32(0); break;
    case 11: case 12: case 13: case 14: case 15: case 16: case 17: case 18: case 19: case 20: case 21: case 22: case 23: case 24: case 25: case 26:
        WG8(0x61); WG32(0x23000000); break;
    case 27: case 28: case 29: case 30: case 31: case 32: case 33:
        WG8(0x61); WG32(0x24000000); break;
    case 0x23: break;
    }
    switch (GXW(0x4E8)) {
    case 0x15: case 0: case 1: case 2: case 3: case 4: case 5: case 6: case 7: case 8:
        WG8(0x61); WG32(0x67000000); break;
    case 9: case 10: case 11: case 12: case 13: case 14: case 15: case 16:
        GXW(0x4EC) &= 0xFFFFFF0F;
        WG8(8); WG8(0x20); WG32(GXW(0x4EC)); break;
    case 17: case 18: case 19: case 20:
        *(u16 *)((u8 *)__cpReg + 6) = 0; break;
    case 0x16: break;
    }
    GXW(0x4E4) = a;
    switch (GXW(0x4E4)) {
    case 0: WG8(0x10); WG32(0x1006); WG32(0x273); break;
    case 1: WG8(0x10); WG32(0x1006); WG32(0x14A); break;
    case 2: WG8(0x10); WG32(0x1006); WG32(0x16B); break;
    case 3: WG8(0x10); WG32(0x1006); WG32(0x84); break;
    case 4: WG8(0x10); WG32(0x1006); WG32(0xC6); break;
    case 5: WG8(0x10); WG32(0x1006); WG32(0x210); break;
    case 6: WG8(0x10); WG32(0x1006); WG32(0x252); break;
    case 7: WG8(0x10); WG32(0x1006); WG32(0x231); break;
    case 8: WG8(0x10); WG32(0x1006); WG32(0x1AD); break;
    case 9: WG8(0x10); WG32(0x1006); WG32(0x1CE); break;
    case 0x22: WG8(0x10); WG32(0x1006); WG32(0x21); break;
    case 10: WG8(0x10); WG32(0x1006); WG32(0x153); break;
    case 11: WG8(0x61); WG32(0x2300AE7F); break;
    case 12: WG8(0x61); WG32(0x23008E7F); break;
    case 13: WG8(0x61); WG32(0x23009E7F); break;
    case 14: WG8(0x61); WG32(0x23001E7F); break;
    case 15: WG8(0x61); WG32(0x2300AC3F); break;
    case 16: WG8(0x61); WG32(0x2300AC7F); break;
    case 17: WG8(0x61); WG32(0x2300ACBF); break;
    case 18: WG8(0x61); WG32(0x2300ACFF); break;
    case 19: WG8(0x61); WG32(0x2300AD3F); break;
    case 20: WG8(0x61); WG32(0x2300AD7F); break;
    case 21: WG8(0x61); WG32(0x2300ADBF); break;
    case 22: WG8(0x61); WG32(0x2300ADFF); break;
    case 23: WG8(0x61); WG32(0x2300AE3F); break;
    case 24: WG8(0x61); WG32(0x2300A27F); break;
    case 25: WG8(0x61); WG32(0x2300A67F); break;
    case 26: WG8(0x61); WG32(0x2300AA7F); break;
    case 27: WG8(0x61); WG32(0x2402C0C6); break;
    case 28: WG8(0x61); WG32(0x2402C16B); break;
    case 29: WG8(0x61); WG32(0x2402C0E7); break;
    case 30: WG8(0x61); WG32(0x2402C108); break;
    case 31: WG8(0x61); WG32(0x2402C129); break;
    case 32: WG8(0x61); WG32(0x2402C14A); break;
    case 33: WG8(0x61); WG32(0x2402C1AD); break;
    case 0x23: break;
    }
    GXW(0x4E8) = b;
    switch (GXW(0x4E8)) {
    case 0: WG8(0x61); WG32(0x67000042); break;
    case 1: WG8(0x61); WG32(0x67000084); break;
    case 2: WG8(0x61); WG32(0x67000063); break;
    case 3: WG8(0x61); WG32(0x67000129); break;
    case 8: WG8(0x61); WG32(0x67000252); break;
    case 0x15: WG8(0x61); WG32(0x67000021); break;
    case 4: WG8(0x61); WG32(0x6700014B); break;
    case 5: WG8(0x61); WG32(0x6700018D); break;
    case 6: WG8(0x61); WG32(0x670001CF); break;
    case 7: WG8(0x61); WG32(0x67000211); break;
    case 9: GXW(0x4EC) = (GXW(0x4EC) & 0xFFFFFF0F) | 0x20; WG8(8); WG8(0x20); WG32(GXW(0x4EC)); break;
    case 10: GXW(0x4EC) = (GXW(0x4EC) & 0xFFFFFF0F) | 0x30; WG8(8); WG8(0x20); WG32(GXW(0x4EC)); break;
    case 11: GXW(0x4EC) = (GXW(0x4EC) & 0xFFFFFF0F) | 0x40; WG8(8); WG8(0x20); WG32(GXW(0x4EC)); break;
    case 12: GXW(0x4EC) = (GXW(0x4EC) & 0xFFFFFF0F) | 0x50; WG8(8); WG8(0x20); WG32(GXW(0x4EC)); break;
    case 13: GXW(0x4EC) = (GXW(0x4EC) & 0xFFFFFF0F) | 0x60; WG8(8); WG8(0x20); WG32(GXW(0x4EC)); break;
    case 14: GXW(0x4EC) = (GXW(0x4EC) & 0xFFFFFF0F) | 0x70; WG8(8); WG8(0x20); WG32(GXW(0x4EC)); break;
    case 15: GXW(0x4EC) = (GXW(0x4EC) & 0xFFFFFF0F) | 0x80; WG8(8); WG8(0x20); WG32(GXW(0x4EC)); break;
    case 16: GXW(0x4EC) = (GXW(0x4EC) & 0xFFFFFF0F) | 0x90; WG8(8); WG8(0x20); WG32(GXW(0x4EC)); break;
    case 17: *(u16 *)((u8 *)__cpReg + 6) = 1; break;
    case 18: *(u16 *)((u8 *)__cpReg + 6) = 2; break;
    case 19: *(u16 *)((u8 *)__cpReg + 6) = 3; break;
    case 20: *(u16 *)((u8 *)__cpReg + 6) = 4; break;
    case 0x16: break;
    }
}

void fn_8011E9B0(void) {
    extern void *__cpReg;
    M2C_FIELD(__cpReg, s16 *, 4) = 4;
}

void fn_8011E9C0(LH *h) {
    LN *z = 0;
    LH *h2 = (LH *)((u8 *)h + 4);
    LN *p;
    LN *q;
    if ((p = h->head[0]) != 0) {
        while ((q = p->next) != 0) p = q;
        if (lbl_801FFCA4 != 0) {
            p->next = lbl_801FFCA4;
            lbl_801FFCA4->prev = p;
        }
        lbl_801FFCA4 = h->head[0];
        h->head[0] = z;
    }
    if ((p = h->head[1]) != 0) {
        while ((q = p->next) != 0) p = q;
        if (lbl_801FFCA4 != 0) {
            p->next = lbl_801FFCA4;
            lbl_801FFCA4->prev = p;
        }
        lbl_801FFCA4 = h2->head[0];
        h2->head[0] = z;
    }
    if ((p = h->head[2]) != 0) {
        while ((q = p->next) != 0) p = q;
        if (lbl_801FFCA4 != 0) {
            p->next = lbl_801FFCA4;
            lbl_801FFCA4->prev = p;
        }
        lbl_801FFCA4 = h->head[2];
        h->head[2] = 0;
    }
}

LN *fn_8011EA9C(s32 arg0, u8 arg1) {
    LN *cur;
    LN *prev;
    LN *n;
    if ((n = lbl_801FFCA4) != 0) {
        if ((lbl_801FFCA4 = n->next) != 0) lbl_801FFCA4->prev = 0;
        n->key = arg0;
        n->type = arg1;
        prev = 0;
        n->idx = lbl_801FFCA0->tbl[arg1].b30;
        cur = lbl_801FFCA0->head[n->idx];
        while (cur != 0) {
            if (cur->key > n->key) {
                n->next = cur;
                n->prev = prev;
                if (prev != 0) prev->next = n;
                else lbl_801FFCA0->head[n->idx] = n;
                cur->prev = n;
                return n;
            }
            prev = cur;
            cur = cur->next;
        }
        n->prev = prev;
        if (prev != 0) prev->next = n;
        else lbl_801FFCA0->head[n->idx] = n;
        n->next = 0;
    }
    return n;
}

extern char lbl_801A0C10[];
void OSDumpContext(void *);
void PPCHalt(void);
typedef struct ThreadQ2 {
    u8 q0[8];
    u8 q1[8];
    s32 a;
    s32 b;
    s32 c;
    s32 d;
} ThreadQ2;
extern volatile u16 __VIRegs[] : 0xCC002000;
