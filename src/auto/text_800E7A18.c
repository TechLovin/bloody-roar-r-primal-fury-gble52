/* 0x800E7A18-0x800E9068. Original file name unknown; boundaries from constant pools. */
#include "common.h"

extern void spriteCurSetColor(s32);
typedef struct Unk911F8 { struct Unk911F8 *prev; struct Unk911F8 *next; s32 a; u32 flags; s32 (*cb)(void); } Unk911F8;
s32 sndRequest(s32, s32, s32, s32);
extern s32 moviePlay(s32, s32, s32);
s32 movieMenuRun();
void spriteBeginCentered(s16 arg0, s32 arg1);
void spriteCurSetPos(s16 arg0, s16 arg1);
void spriteCurSetSize(s16 arg0, s16 arg1);
void spriteCurClear(void);
s32 movieGetState(void);
int OSDisableInterrupts();
int OSRestoreInterrupts();
extern char lbl_801A8760[];
extern int heapAlloc();
s32 *taskCreate(s32, void *, s32);
typedef struct ObjA3 {
    u8 pad0[2];
    u8 f2;
    u8 f3;
    u8 f4;
    u8 pad5;
    u8 f6;
    u8 f7;
    void (*f8)(void *, s32);
    u8 padC[4];
    void *f10;
} ObjA3;
extern s32 dbgPrintf(const char *, ...);
extern s16 lbl_801AA12C[];
extern s16 lbl_801AA1F8[];
void frameLoopBegin(void);
void frameLoopEnd(void);
u8 frameWait(void);
void frameDraw(void);
void frameInit(void);
void frameExit(void);
void *memset(void *, int, unsigned long);
void heapFree();
int heapAlloc();
s32 *taskCreate(s32 arg0, void *arg1, s32 arg2);
void taskRunLists(s32 a, s32 b);
void taskDelete();
void *taskFind(u32 arg0);
s32 dbgPrintf(const char *fmt, ...);
void padRetraceCallback(void);
void padUpdate(void);
void fn_8000A300(void *arg0, s32 arg1, s8 arg2);
void fn_8000A33C(ObjA3 *o);
s32 menuAdjustValue(s16 *arg0, s16 arg1, s16 arg2, s32 arg3);
void sysCheckReset(void);
extern void heapFree(void *, s32);
void discErrorEnd(void);
void movieCheckDiscError(void);
s32 fileUpdate(void);
s32 fileReqLoadSize(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
u32 discErrorCheck(s32 arg0);
void discErrorPrint(s32 arg0, s32 arg1);
void discErrorEnd(void);
extern s16 lbl_801AA12C[];
extern void *movieStart(s32, s32);
extern u8 lbl_801A8C74[];
void fn_80024D64(s32 arg0);
extern void *memset(void *, int, u32);
extern s32 menuAdjustValue(s16 *, s16, s16, s32);
int fn_8008E740(int v);
int fn_8008E7AC(int v);
int fn_8008E740(int v);
int fn_8008E7AC(int v);
extern s32 fn_800911F8(s32 arg0, Unk911F8 *arg1, u32 arg2, s32 (*arg3)(void));
void spriteBeginCentered(s16 arg0, s32 arg1);
void spriteCurFlagsOr(s32 a);
void spriteCurSetColor(s32 arg0);
int fn_8008F00C(void);
s32 sndRequest(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
extern s32 lbl_801FEEE0;
extern void taskDelete();
extern s32 *taskCreate(s32, void *, s32);
void fn_800A3C58(s32 arg0, s32 arg1);
void drawExit(void);
void spriteBeginCentered(s16 arg0, s32 arg1);
void spriteCurFlagsOr(s32 a);
void spriteCurSetTexFlags(s8 arg0);
void spriteCurSetPos(s16 arg0, s16 arg1);
void spriteCurSetSize(s16 arg0, s16 arg1);
void spriteCurSetColor(s32 arg0);
void spriteCurClear(void);
extern void *memset(void *, int, unsigned long);
s32 movieAudioStreamLeft(u16 *arg0, u32 arg1) {
    extern s32 lbl_801FF87C;
    void *memset(void *, int, u32);
    void hvqmAudioCopyLeft(void *, int);
    void sndStreamARAMUpdate(s32, u32, int, int, int);
    u16 *buf;
    u32 off;
    u32 pad[4];
    off = ((arg1 + 0x1E0) / 960) * 0x3C0;
    if (off >= 0x4B00) {
        off -= 0x4B00;
    }
    buf = arg0 + off;
    memset(buf, 0, 0x780);
    hvqmAudioCopyLeft(buf, 0x3C0);
    sndStreamARAMUpdate(lbl_801FF87C, off, 0x3C0, 0, 0);
    return 0;
}

s32 movieAudioStreamRight(u16 *arg0, u32 arg1) {
    extern s32 lbl_801FF880;
    void *memset(void *, int, u32);
    void hvqmAudioCopyRight(void *, int);
    void sndStreamARAMUpdate(s32, u32, int, int, int);
    u16 *buf;
    u32 off;
    u32 pad[4];
    off = ((arg1 + 0x1E0) / 960) * 0x3C0;
    if (off >= 0x4B00) {
        off -= 0x4B00;
    }
    buf = arg0 + off;
    memset(buf, 0, 0x780);
    hvqmAudioCopyRight(buf, 0x3C0);
    sndStreamARAMUpdate(lbl_801FF880, off, 0x3C0, 0, 0);
    return 0;
}

extern void (*AIRegisterDMACallback(void *))();
extern void VIWaitForRetrace(void);
extern s32 sndStreamAllocEx(s32, void *, s32, s32, s32, u8, s32, s32, s32, s32, s32, void *, s32, s32);
extern void sndStreamMixParameterEx(s32, s32, u8, s32, s32, s32);
void movieAudioDMACallback(void);
void movieAudioInit(void) {
    extern s32 lbl_801FF87C, lbl_801FF880;
    extern void (*lbl_801FF88C)();
    extern void *lbl_801FF884, *lbl_801FF888;
    extern char lbl_801A8760[];
    extern s16 lbl_801AA12C[];
    s32 ints;
    s32 v2, v1;
    s32 i;
    ints = OSDisableInterrupts();
    lbl_801FF88C = AIRegisterDMACallback(movieAudioDMACallback);
    OSRestoreInterrupts(ints);
    lbl_801FF884 = (void *)heapAlloc(lbl_801A8760, 0x9600);
    lbl_801FF888 = (void *)heapAlloc(lbl_801A8760, 0x9600);
    memset(lbl_801FF884, 0, 0x9600);
    memset(lbl_801FF888, 0, 0x9600);
    if (lbl_801AA12C[3] != 0) { v1 = 0; v2 = 0x7F; } else { v1 = 0x40; v2 = 0x40; }
    lbl_801FF87C = sndStreamAllocEx(0xFF, lbl_801FF884, 0x4B00, 0xBB80, 0, v1, 0, 0, 0, 0, 0x20000, movieAudioStreamLeft, 0, 0);
    lbl_801FF880 = sndStreamAllocEx(0xFF, lbl_801FF888, 0x4B00, 0xBB80, 0, v2, 0, 0, 0, 0, 0x20000, movieAudioStreamRight, 1, 0);
    for (i = 0; i < 8; i++) VIWaitForRetrace();
    sndStreamMixParameterEx(lbl_801FF87C, 0x7F, v1, 0, 0, 0);
    sndStreamMixParameterEx(lbl_801FF880, 0x7F, v2, 0, 0, 0);
}

void movieAudioDMACallback(void) {
    M2C_UNK hvqmAudioStartBlocks();
    M2C_UNK hvqmAudioFreeBlock();
    extern M2C_UNK (*lbl_801FF88C)();
    hvqmAudioFreeBlock();
    lbl_801FF88C();
    hvqmAudioStartBlocks();
}

void movieRetraceCallback(s32 arg0) {
    M2C_UNK padRetraceCallback(s32);
    M2C_UNK hvqmRetrace();
    hvqmRetrace();
    padRetraceCallback(arg0);
}

typedef struct MovieInfo {
    char name[0x64];
    s32 unk64;
    s32 unk68;
    s32 unk6C;
    void (*unk70)(char *, u8 *, u8 *);
    s32 unk74;
    s32 unk78;
    s32 unk7C;
} MovieInfo;

void hvqmDrawXFB(char *arg0, u8 *arg1, u8 *arg2);
void hvqmDrawTexture(char *arg0, u8 *arg1, u8 *arg2);

/* The 30 movies, twice: the second half uses the other callback. */
MovieInfo lbl_8019C438[60] = {
    { "movie/HUDSON_CI_NGC100S0308_33367.H4M", 0x18000, 0x10, 0xC, hvqmDrawXFB, 0x10, 1, 2 },
    { "movie/alicesnd.h4m", 0x18000, 0x10, 0xC, hvqmDrawXFB, 0x10, 1, 2 },
    { "movie/bakusnd.h4m", 0x18000, 0x10, 0xC, hvqmDrawXFB, 0x10, 1, 2 },
    { "movie/bususnd.h4m", 0x18000, 0x10, 0xC, hvqmDrawXFB, 0x10, 1, 2 },
    { "movie/crosnd.h4m", 0x18000, 0x10, 0xC, hvqmDrawXFB, 0x10, 1, 2 },
    { "movie/ronsnd.h4m", 0x18000, 0x10, 0xC, hvqmDrawXFB, 0x10, 1, 2 },
    { "movie/gadosnd.h4m", 0x18000, 0x10, 0xC, hvqmDrawXFB, 0x10, 1, 2 },
    { "movie/ganesnd.h4m", 0x18000, 0x10, 0xC, hvqmDrawXFB, 0x10, 1, 2 },
    { "movie/jensnd.h4m", 0x18000, 0x10, 0xC, hvqmDrawXFB, 0x10, 1, 2 },
    { "movie/ronsnd.h4m", 0x18000, 0x10, 0xC, hvqmDrawXFB, 0x10, 1, 2 },
    { "movie/ronsnd.h4m", 0x18000, 0x10, 0xC, hvqmDrawXFB, 0x10, 1, 2 },
    { "movie/shinasnd.h4m", 0x18000, 0x10, 0xC, hvqmDrawXFB, 0x10, 1, 2 },
    { "movie/sronsnd.h4m", 0x18000, 0x10, 0xC, hvqmDrawXFB, 0x10, 1, 2 },
    { "movie/stunsnd.h4m", 0x18000, 0x10, 0xC, hvqmDrawXFB, 0x10, 1, 2 },
    { "movie/urisnd.h4m", 0x18000, 0x10, 0xC, hvqmDrawXFB, 0x10, 1, 2 },
    { "movie/ronsnd.h4m", 0x18000, 0x10, 0xC, hvqmDrawXFB, 0x10, 1, 2 },
    { "movie/xionsnd.h4m", 0x18000, 0x10, 0xC, hvqmDrawXFB, 0x10, 1, 2 },
    { "movie/yugosnd.h4m", 0x18000, 0x10, 0xC, hvqmDrawXFB, 0x10, 1, 2 },
    { "movie/opsnd.h4m", 0x18000, 0x10, 0xC, hvqmDrawXFB, 0x10, 1, 2 },
    { "movie/opsnd.h4m", 0x18000, 0x10, 0xC, hvqmDrawXFB, 0x10, 1, 2 },
    { "movie/plsnd.h4m", 0x18000, 0x10, 0xC, hvqmDrawXFB, 0x10, 1, 2 },
    { "movie/end-rsnd.h4m", 0x18000, 0x10, 0xC, hvqmDrawXFB, 0x10, 1, 2 },
    { "movie/end-rsnd.h4m", 0x18000, 0x10, 0xC, hvqmDrawXFB, 0x10, 1, 2 },
    { "movie/ci-atvisnd.h4m", 0x18000, 0x10, 0xC, hvqmDrawXFB, 0x10, 1, 2 },
    { "movie/ronsnd.h4m", 0x18000, 0x10, 0xC, hvqmDrawXFB, 0x10, 1, 2 },
    { "movie/ronsnd.h4m", 0x18000, 0x10, 0xC, hvqmDrawXFB, 0x10, 1, 2 },
    { "movie/ronsnd.h4m", 0x18000, 0x10, 0xC, hvqmDrawXFB, 0x10, 1, 2 },
    { "movie/ronsnd.h4m", 0x18000, 0x10, 0xC, hvqmDrawXFB, 0x10, 1, 2 },
    { "movie/ronsnd.h4m", 0x18000, 0x10, 0xC, hvqmDrawXFB, 0x10, 1, 2 },
    { "movie/ronsnd.h4m", 0x18000, 0x10, 0xC, hvqmDrawXFB, 0x10, 1, 2 },
    { "movie/HUDSON_CI_NGC100S0308_33367.H4M", 0x18000, 0x10, 0xC, hvqmDrawTexture, 0x10, 1, 2 },
    { "movie/alicesnd.h4m", 0x18000, 0x10, 0xC, hvqmDrawTexture, 0x10, 1, 2 },
    { "movie/bakusnd.h4m", 0x18000, 0x10, 0xC, hvqmDrawTexture, 0x10, 1, 2 },
    { "movie/bususnd.h4m", 0x18000, 0x10, 0xC, hvqmDrawTexture, 0x10, 1, 2 },
    { "movie/crosnd.h4m", 0x18000, 0x10, 0xC, hvqmDrawTexture, 0x10, 1, 2 },
    { "movie/ronsnd.h4m", 0x18000, 0x10, 0xC, hvqmDrawTexture, 0x10, 1, 2 },
    { "movie/gadosnd.h4m", 0x18000, 0x10, 0xC, hvqmDrawTexture, 0x10, 1, 2 },
    { "movie/ganesnd.h4m", 0x18000, 0x10, 0xC, hvqmDrawTexture, 0x10, 1, 2 },
    { "movie/jensnd.h4m", 0x18000, 0x10, 0xC, hvqmDrawTexture, 0x10, 1, 2 },
    { "movie/ronsnd.h4m", 0x18000, 0x10, 0xC, hvqmDrawTexture, 0x10, 1, 2 },
    { "movie/ronsnd.h4m", 0x18000, 0x10, 0xC, hvqmDrawTexture, 0x10, 1, 2 },
    { "movie/shinasnd.h4m", 0x18000, 0x10, 0xC, hvqmDrawTexture, 0x10, 1, 2 },
    { "movie/sronsnd.h4m", 0x18000, 0x10, 0xC, hvqmDrawTexture, 0x10, 1, 2 },
    { "movie/stunsnd.h4m", 0x18000, 0x10, 0xC, hvqmDrawTexture, 0x10, 1, 2 },
    { "movie/urisnd.h4m", 0x18000, 0x10, 0xC, hvqmDrawTexture, 0x10, 1, 2 },
    { "movie/ronsnd.h4m", 0x18000, 0x10, 0xC, hvqmDrawTexture, 0x10, 1, 2 },
    { "movie/xionsnd.h4m", 0x18000, 0x10, 0xC, hvqmDrawTexture, 0x10, 1, 2 },
    { "movie/yugosnd.h4m", 0x18000, 0x10, 0xC, hvqmDrawTexture, 0x10, 1, 2 },
    { "movie/opsnd.h4m", 0x18000, 0x10, 0xC, hvqmDrawTexture, 0x10, 1, 2 },
    { "movie/opsnd.h4m", 0x18000, 0x10, 0xC, hvqmDrawTexture, 0x10, 1, 2 },
    { "movie/plsnd.h4m", 0x18000, 0x10, 0xC, hvqmDrawTexture, 0x10, 1, 2 },
    { "movie/end-rsnd.h4m", 0x18000, 0x10, 0xC, hvqmDrawTexture, 0x10, 1, 2 },
    { "movie/end-rsnd.h4m", 0x18000, 0x10, 0xC, hvqmDrawTexture, 0x10, 1, 2 },
    { "movie/ci-atvisnd.h4m", 0x18000, 0x10, 0xC, hvqmDrawTexture, 0x10, 1, 2 },
    { "movie/ronsnd.h4m", 0x18000, 0x10, 0xC, hvqmDrawTexture, 0x10, 1, 2 },
    { "movie/ronsnd.h4m", 0x18000, 0x10, 0xC, hvqmDrawTexture, 0x10, 1, 2 },
    { "movie/ronsnd.h4m", 0x18000, 0x10, 0xC, hvqmDrawTexture, 0x10, 1, 2 },
    { "movie/ronsnd.h4m", 0x18000, 0x10, 0xC, hvqmDrawTexture, 0x10, 1, 2 },
    { "movie/ronsnd.h4m", 0x18000, 0x10, 0xC, hvqmDrawTexture, 0x10, 1, 2 },
    { "movie/ronsnd.h4m", 0x18000, 0x10, 0xC, hvqmDrawTexture, 0x10, 1, 2 },
};

typedef struct SysWork {
    u8 pad0[0x3C];
    s32 unk3C;
    u8 pad40[0x136C - 0x40];
    s32 unk136C;
    u32 flags;
} SysWork;

typedef struct PadInput {
    u32 flags;
    f32 stickX;
    f32 stickY;
    f32 subStickX;
    f32 subStickY;
    f32 analogL;
    f32 analogR;
    u32 last;
    u32 repeat;
    u32 held;
    u32 pressed;
    u32 released;
    s32 stickLen;
    s32 unk34;
    s32 err;
    s32 resetTimer;
} PadInput;

static inline s32 currentBuffer(s32 *fb) {
    extern s32 lbl_801FF894;
    return fb[lbl_801FF894];
}

/* Undoes movieAudioInit: frees the streams and their buffers, restores the DMA callback. */
static inline void stopMovieAudio(void) {
    extern s32 lbl_801FF87C, lbl_801FF880, lbl_801FF884, lbl_801FF888, lbl_801FF88C;
    extern void sndStreamFree();
    s32 ints;

    sndStreamFree(lbl_801FF87C);
    sndStreamFree(lbl_801FF880);
    heapFree(lbl_801A8760, lbl_801FF884);
    heapFree(lbl_801A8760, lbl_801FF888);
    ints = OSDisableInterrupts();
    AIRegisterDMACallback((void *)lbl_801FF88C);
    OSRestoreInterrupts(ints);
    fn_8008E740(-1);
    fn_8008E7AC(-1);
}

/* Pauses or resumes the movie while the system is halted. */
static inline void updateMoviePause(u32 *flags) {
    extern s32 hvqmGetState();
    extern void hvqmPause();

    *flags |= 4;
    if (*flags & 0x10) {
        if (hvqmGetState() == 0) {
            hvqmPause();
        } else if (hvqmGetState() == 1 || hvqmGetState() == 2) {
            *flags &= ~4;
        }
    }
    sysCheckReset();
}

/* Reads the start of the movie file, retrying every frame until the disc is ready. */
static inline void waitMovieFile(char *name) {
    extern char lbl_801C6390[];
    extern void fileUpdate();
    extern s32 fileReqLoadSize();

    for (;;) {
        fn_8008F00C();
        frameWait();
        padUpdate();
        fileUpdate(0);
        if (fileReqLoadSize(name, lbl_801C6390, 0, 0x4000) >= 0) {
            break;
        }
        frameDraw();
    }
}

/* Debug report, compiled out in the release build: only the arguments are evaluated. */
#define MOVIE_REPORT (void)

/* Plays a movie; returns 1 if the player skipped it. */
s32 moviePlay(s32 arg0, s32 arg1, s32 arg2) {
    extern u8 lbl_801FAEA0[];
    extern SysWork lbl_801A8D78;
    extern PadInput lbl_801A8C34[];
    extern s32 lbl_801FEEE4[2];
    extern s32 lbl_801FF894;
    extern void HSD_VISetBlack(), VISetBlack(), VISetNextFrameBuffer(), VIFlush(), HSD_GObj_RunProcs();
    extern void HSD_VISetUserPostRetraceCallback(), frameInit();
    extern void fn_800EAD6C(), hvqmResume(), hvqmSetVolume(), hvqmInit(), hvqmReadGetStatus();
    extern void hvqmPause(), hvqmClose(), sndStreamFree();
    extern s32 hvqmGetState(), discErrorCheck(), hvqmUpdate();
    extern void *hvqmOpen();
    s32 flip;
    s32 drops;
    s32 started;
    s32 frame = 0;
    s32 skipped;
    s32 i;
    MovieInfo *movie;
    s32 fb[2];

    skipped = 0;
    if (!(arg2 & 1)) {
        fn_800A3C58(0x100, 1);
        frameInit(0);
        frameLoopBegin();
    }
    HSD_VISetBlack(1);
    movie = &lbl_8019C438[arg0];
    waitMovieFile(movie->name);
    HSD_VISetBlack(0);
    HSD_VISetUserPostRetraceCallback(movieRetraceCallback);
    for (i = 0; i < 2; i++) {
        fb[i] = *(s32 *)(lbl_801FAEA0 + i * 0x60 + 0x58);
    }
    hvqmInit();
    started = 0;
    if (hvqmOpen(movie->name, lbl_8019C438[arg0].unk64, lbl_8019C438[arg0].unk68, lbl_8019C438[arg0].unk6C, lbl_8019C438[arg0].unk70, lbl_8019C438[arg0].unk74) == NULL) {
        /* GUESS: a report compiled out of the release build; without it the guard's lone branch goes. */
        MOVIE_REPORT(movie->name);
        goto end;
    }
    flip = lbl_8019C438[(int)arg0].unk78;
    movieAudioInit();
    drops = 0;
    lbl_801FEEE4[1] = 0;
    lbl_801FEEE4[0] = 0;
    fn_800EAD6C();
    hvqmResume();
    {
        f32 t = (((f32)lbl_801FEEE0 / 100.0f) * (f32)lbl_801AA12C[6]) / 100.0f;
        hvqmSetVolume(t, t);
    }
    lbl_801FF894 = 0;
    for (;;) {
        s32 result;

        fn_8008F00C();
        result = hvqmUpdate(currentBuffer(fb));
        hvqmReadGetStatus();
        if (discErrorCheck() != 0) {
            do {
                HSD_VISetBlack(0);
                VISetBlack(0);
                lbl_801A8D78.unk3C = 0;
                discErrorPrint(lbl_801A8D78.unk136C, 0);
                frameDraw();
                frameWait();
                padUpdate();
                if (!(lbl_801A8D78.flags & 2)) {
                    hvqmReadGetStatus();
                    discErrorCheck();
                    lbl_801A8D78.flags |= 4;
                    if (lbl_801A8D78.flags & 0x10) {
                        if (hvqmGetState() == 0) {
                            hvqmPause();
                            goto resume;
                        } else if (hvqmGetState() == 1 || hvqmGetState() == 2) {
                            lbl_801A8D78.flags &= ~4;
                            goto resume;
                        }
                    }
                    sysCheckReset();
                }
            } while (lbl_801A8D78.flags & 3);
            discErrorEnd();
        }
    resume:
        switch (result) {
        case 1:
            VISetNextFrameBuffer(currentBuffer(fb));
            VIFlush();
            if (flip != 0) {
                lbl_801FF894 ^= 1;
            }
            drops = 0;
            if (started != 0) {
                started = 2;
            }
            break;
        case 0:
            VISetBlack(0);
            drops++;
            break;
        case 2:
            drops++;
            break;
        default:
            drops++;
            break;
        }
        VIWaitForRetrace();
        frameWait();
        updateMoviePause(&lbl_801A8D78.flags);
        lbl_801A8D78.unk3C = 1;
        padUpdate();
        taskRunLists(0, 5);
        HSD_GObj_RunProcs();
        taskRunLists(5, 0x19);
        if (hvqmGetState() == 2) {
            hvqmClose();
            break;
        }
        if (frame > 10) {
            switch (arg1) {
            case 0:
                if (lbl_801A8C34[0].pressed & 0x100) {
                    if (hvqmGetState() == 0) {
                        hvqmPause();
                    } else if (hvqmGetState() == 1) {
                        hvqmResume();
                        started = 0;
                    }
                }
                if (lbl_801A8C34[0].pressed & 0x1000) {
                    sndRequest(0x300, 6, 0x7F00, 0);
                    hvqmClose();
                    skipped = 1;
                    goto stop;
                }
                break;
            case 1:
                break;
            case 2: {
                PadInput *pad = lbl_801A8C34;
                if (pad->pressed & 0x1000) {
                    sndRequest(0x300, 6, 0x7F00, 0);
                    hvqmClose();
                    skipped = 1;
                    goto stop;
                }
                break;
            }
            }
        }
        frame++;
    }
stop:
    stopMovieAudio();
end:
    HSD_VISetUserPostRetraceCallback(padRetraceCallback);
    VIWaitForRetrace();
    frameWait();
    lbl_801FF894 |= 0x200;
    padUpdate();
    taskRunLists(0, 5);
    HSD_GObj_RunProcs();
    taskRunLists(5, 0x19);
    lbl_801FF894 = 0;
    for (i = 0; i < 4; i++) {
        frameWait();
        padUpdate();
        frameDraw();
    }
    if (!(arg2 & 1)) {
        frameLoopEnd();
        frameExit();
        drawExit();
    }
    lbl_801A8D78.flags &= ~4;
    return skipped;
}
extern u8 lbl_801A8D78[];
extern u32 lbl_801A8C34[];

void *movieGetFrame(void) {
    extern void *lbl_801FEEE4[2];
    extern s32 lbl_801FF894;
    return lbl_801FEEE4[(lbl_801FF894 ^ 1) & 1];
}

u16 movieGetWidth(void) {
    extern u16 lbl_801FF892;
    return lbl_801FF892;
}

u16 movieGetHeight(void) {
    extern u16 lbl_801FF890;
    return lbl_801FF890;
}

void *movieGetInfo(s32 arg0) {
    extern MovieInfo lbl_8019C438[];
    if (arg0 < 0 || arg0 >= 0x3C) {
        return NULL;
    }
    return &lbl_8019C438[arg0];
}

s32 movieDrawTask(s32 *arg0, u32 arg1) {
    extern s32 lbl_801FF894;
    s32 hvqmGetState();
    s32 r;
    if (arg1 != 0) {
        if (arg1 & 1) {
            arg0[0] = 0xF0;
            return 1;
        }
        return 0;
    }
    if (arg0[0] < 0xF0 && (lbl_801FF894 & 0x200)) {
        arg0[0] = 0xF0;
    }
    switch (arg0[0]) {
    case 0:
        arg0[7] = 0;
        arg0[0] = arg0[0] + 1;
        break;
    case 1:
        r = hvqmGetState();
        if (r != 2 && r != 5 && (lbl_801FF894 & 0x100)) {
            if (lbl_801AA1F8[0] == 0) {
                arg0[7] = arg0[7] + 1;
            }
            spriteBeginCentered(0, 0);
            spriteCurFlagsOr(6);
            spriteCurSetPos(0x140, 0xF0);
            spriteCurSetSize(0x280, 0x1E0);
            spriteCurSetColor(-1);
            if (arg0[6] == 0) {
                spriteCurSetTexFlags(0x40);
            } else {
                spriteCurSetTexFlags(0x30);
            }
            spriteCurClear();
        }
        break;
    case 0xF0:
        arg0[0] = 0xF1;
    case 0xF1:
        taskDelete(arg0);
        break;
    }
    return 0;
}

s32 moviePlayTask(void *arg0, s32 arg1) {
    typedef struct S { s32 state; u32 flags; s16 h; s16 pad; s32 pad2[3]; s32 idx; s32 pad3; s32 c20; s32 c24; } S;
    typedef struct E { s32 w[32]; } E;
    extern MovieInfo lbl_8019C438[];
    extern char lbl_801C6390[];
    extern u32 lbl_801FEEE4[2];
    extern u8 lbl_801A8D78[];
    extern u32 lbl_801A8C34[];
    extern u8 lbl_801A8C74[];
    extern s16 lbl_801AA1F8[];
    extern char lbl_801A8760[];
    extern s16 lbl_801AA12C[];
    extern s32 lbl_801FEEE0;
    extern s32 lbl_801FF894, lbl_801FF878;
    extern s32 lbl_801FF87C, lbl_801FF880, lbl_801FF884, lbl_801FF888;
    extern s32 lbl_801FF88C;
    extern u16 lbl_801FF890, lbl_801FF892;
    extern void padRetraceCallback();
    extern void movieRetraceCallback();
    extern void fn_8008F00C(), HSD_VISetUserPostRetraceCallback(), VISetBlack(), movieAudioInit(), hvqmResume();
    extern void hvqmSetVolume(), hvqmPause(), hvqmClose(), hvqmInit(), fn_800EAD6C();
    extern void sndStreamFree(), heapFree(), fn_8008E740(), fn_8008E7AC();
    extern void AIRegisterDMACallback(s32);
    extern void sndRequest(), fn_80024D64(), taskDelete();
    extern s32 fileReqLoadSize(), hvqmUpdate(), hvqmGetState(), heapAlloc();
    extern void *hvqmOpen();
    extern u16 hvqmGetWidth(), hvqmGetHeight();
    extern u32 OSDisableInterrupts(void);
    extern void OSRestoreInterrupts(u32);
    S *p = (S *)arg0;
    E *base = (E *)lbl_8019C438;
    E *e;
    u32 *gf;
    if ((u32)arg1 != 0) {
        if (arg1 & 1) {
            if (p->state == 0) {
                p->state = -1;
            } else {
                p->state = 0xF0;
            }
            return 1;
        }
        return 0;
    }
    fn_8008F00C();
    switch (p->state) {
    case 0:
        if (fileReqLoadSize(base + p->idx, lbl_801C6390, 0, 0x4000) < 0) {
            break;
        }
        lbl_801FF878 = 1;
        if (p->idx < 12) {
            p->state = -1;
            break;
        }
        hvqmInit();
        e = base + p->idx;
        if (hvqmOpen(e, e->w[0x19], e->w[0x1A], e->w[0x1B], e->w[0x1C], e->w[0x1D]) == 0) {
            p->state = -1;
            break;
        }
        p->state = 0xB;
    case 0xB:
        fn_800EAD6C();
        lbl_801FF892 = hvqmGetWidth();
        lbl_801FF890 = hvqmGetHeight();
        if (lbl_801FEEE4[0] == 0) {
            lbl_801FEEE4[0] = heapAlloc(lbl_801A8760, lbl_801FF892 * lbl_801FF890 + (lbl_801FF892 / 2) * (lbl_801FF890 / 2) * 2);
        }
        if (lbl_801FEEE4[1] == 0) {
            lbl_801FEEE4[1] = heapAlloc(lbl_801A8760, lbl_801FF892 * lbl_801FF890 + (lbl_801FF892 / 2) * (lbl_801FF890 / 2) * 2);
        }
        HSD_VISetUserPostRetraceCallback(movieRetraceCallback);
        VISetBlack(0);
        p->c20 = 0;
        p->c24 = 0;
        lbl_801FF894 = 0;
        movieAudioInit();
        hvqmResume();
        {
            f32 t = (((f32)lbl_801FEEE0 / 100.0f) * (f32)lbl_801AA12C[6]) / 100.0f;
            hvqmSetVolume(t, t);
        }
        p->h = base[p->idx].w[0x1B];
        p->state++;
    case 0xC:
        if (--p->h >= 0) {
            break;
        }
        p->state++;
    case 0xD:
        gf = (u32 *)(lbl_801A8D78 + 0x1370);
        *gf |= 4;
        if (*gf & 0x10) {
            if (hvqmGetState() == 0) {
                hvqmPause();
            } else if (hvqmGetState() == 1 || hvqmGetState() == 2) {
                *gf &= ~4;
            }
        }
        switch (hvqmUpdate(lbl_801FEEE4[lbl_801FF894 & 1])) {
        case 1:
            if (!(lbl_801FF894 & 0x100)) {
                lbl_801FF894 |= 0x100;
            }
            lbl_801FF894 ^= 1;
            p->c20 = 0;
            break;
        case 0:
            p->c20++;
            break;
        case 2:
            p->c20++;
            break;
        default:
            p->c20++;
            break;
        }
        if (hvqmGetState() == 2) {
            p->state = 0xF0;
            break;
        }
        if (p->c24 > 10) {
            switch ((u8)p->flags) {
            default:
                if (lbl_801AA1F8[0] == 0) {
                    if (hvqmGetState() == 1) {
                        hvqmResume();
                    }
                } else if (hvqmGetState() == 0 && p->c24 > 10 && !(p->c24 & 1)) {
                    hvqmPause();
                }
                if (lbl_801A8C34[10] & 0x200) {
                    p->state = 0xF0;
                    return 0;
                }
                break;
            case 2:
                if (lbl_801A8C34[10] & 0x1000) {
                    sndRequest(0x300, 6, 0x7F00, 0);
                    p->state = 0xF0;
                    return 0;
                }
                break;
            case 3:
                if (lbl_801A8C34[10] & 0x800) {
                    p->state = 0xF0;
                    return 0;
                }
                break;
            case 4: {
                u32 *q = &lbl_801A8C34[10];
                if (*q & 0x1000) {
                    if (hvqmGetState() == 1) {
                        hvqmResume();
                    } else if (hvqmGetState() == 0 && p->c24 > 10 && !(p->c24 & 1)) {
                        hvqmPause();
                    }
                }
                if (*q & 0x200) {
                    p->state = 0xF0;
                    return 0;
                }
                break;
            }
            case 16:
                if (*(u32 *)(lbl_801A8C74 + 0x28) & 0x1300) {
                    p->state = 0xF0;
                    return 0;
                }
                break;
            case 17:
                if (*(u32 *)(lbl_801A8C74 + 0x68) & 0x1300) {
                    p->state = 0xF0;
                    return 0;
                }
                break;
            case 1:
                break;
            }
        }
        if (hvqmGetState() == 0) {
            p->c24++;
        }
        break;
    case 0xF0:
        sndStreamFree(lbl_801FF87C);
        sndStreamFree(lbl_801FF880);
        heapFree(lbl_801A8760, lbl_801FF884);
        heapFree(lbl_801A8760, lbl_801FF888);
        gf = (u32 *)OSDisableInterrupts();
        AIRegisterDMACallback(lbl_801FF88C);
        OSRestoreInterrupts((u32)gf);
        fn_8008E740(-1);
        fn_8008E7AC(-1);
        HSD_VISetUserPostRetraceCallback(padRetraceCallback);
        if (lbl_801FEEE4[0] != 0) {
            heapFree(lbl_801A8760, lbl_801FEEE4[0]);
            lbl_801FEEE4[0] = 0;
        }
        if (lbl_801FEEE4[1] != 0) {
            heapFree(lbl_801A8760, lbl_801FEEE4[1]);
            lbl_801FEEE4[1] = 0;
        }
        hvqmClose();
        p->state = 0xF1;
    case 0xF1:
        if (!(lbl_801FF894 & 0x200)) {
            *(u32 *)(lbl_801A8D78 + 0x1370) &= ~4;
            lbl_801FF894 = 0x200;
        } else {
            lbl_801FF894 = 0;
            if (p->flags & 0x100) {
                fn_80024D64(3);
            }
            taskDelete(p);
        }
        lbl_801FF878 = 0;
        break;
    }
    return 0;
}

s32 movieGetState(void) {
    s32 hvqmGetState();
    if (hvqmGetState() == 5) {
        return 0;
    }
    if (hvqmGetState() == 0) {
        return 1;
    }
    if (hvqmGetState() == 1) {
        return -1;
    }
    if (hvqmGetState() == 2) {
        return 2;
    }
    return 0;
}

s32 movieGetFlags(void) {
    extern s32 lbl_801FF894;
    return lbl_801FF894;
}

void movieCheckDiscError(void) {
    s32 hvqmGetState();
    void hvqmPause();
    void hvqmReadGetStatus();
    s32 discErrorCheck();
    if (movieGetState() != 0 && (hvqmReadGetStatus(), discErrorCheck() != 0) && (*(u32 *)(lbl_801A8D78 + 0x1370) & 0x10)) {
        if (hvqmGetState() == 0) {
            hvqmPause();
            return;
        }
        if (hvqmGetState() != 1) {
            hvqmGetState();
        }
    }
}

void *taskFind(u32);
s32 hvqmGetState(void);
extern s32 movieDrawTask(s32 *, u32);
extern s32 moviePlayTask(void *, s32);
void *movieStart(s32 arg0, s32 arg1) {
    s32 *var_r31 = NULL;
    s32 var_r0;
    s32 *temp_r3;

    if (arg0 < 0x1E) {
        arg0 += 0x1E;
    }
    if (taskFind((u32)moviePlayTask) != 0) {
        return NULL;
    }
    if (hvqmGetState() == 5) {
        var_r0 = 0;
    } else if (hvqmGetState() == 0) {
        var_r0 = 1;
    } else if (hvqmGetState() == 1) {
        var_r0 = -1;
    } else if (hvqmGetState() == 2) {
        var_r0 = 2;
    } else {
        var_r0 = 0;
    }
    if (var_r0 == 0) {
        if (!(arg0 & 0x100)) {
            temp_r3 = taskCreate(0x13, movieDrawTask, 0x38);
            temp_r3[0] = 0;
            temp_r3[1] = 0;
            temp_r3[6] = 0;
        }
        temp_r3 = taskCreate(0, moviePlayTask, 0x38);
        temp_r3[0] = 0;
        var_r31 = temp_r3;
        temp_r3[1] = arg1;
        temp_r3[6] = (u8)arg0;
    }
    return var_r31;
}

s32 movieMenuRun() {
    extern s32 frameWait();
    extern void frameInit(s32);
    extern void frameLoopBegin(void);
    extern void frameDraw(void);
    extern void frameLoopEnd(void);
    extern void frameExit(void);
    extern void taskRunLists(s32, s32);
    extern void padUpdate(void);
    extern void fileUpdate(s32);
    extern u8 HSD_PadGetRawQueueCount(void);
    extern void movieMenuUpdate(void *, s32);
    extern void fn_800A3C58(s32, s32);
    extern void drawExit(void);
    extern void HSD_GObj_RunProcs(void);
    struct { s32 w[7]; s32 a; s32 tail[2]; } s;
    s32 pad;

    pad = 0;
    s.a = 0;
    fn_800A3C58(0x100, 0);
    frameInit(0);
    frameLoopBegin();
    *(s32 *)(lbl_801A8D78 + 0x4C) = 0;
    *(s32 *)(lbl_801A8D78 + 0x50) = 0;
    while (*(s32 *)(lbl_801A8D78 + 0x4C) >= 0) {
        *(s32 *)(lbl_801A8D78 + 0x3C) = HSD_PadGetRawQueueCount();
        while (*(u32 *)(lbl_801A8D78 + 0x3C) != 0) {
            padUpdate();
            taskRunLists(0, 5);
            HSD_GObj_RunProcs();
            taskRunLists(5, 0x19);
            *(s32 *)(lbl_801A8D78 + 0x3C) = *(s32 *)(lbl_801A8D78 + 0x3C) - 1;
        }
        frameWait();
        fileUpdate(0);
        *(s32 *)(lbl_801A8D78 + 0x3C) = 0;
        padUpdate();
        movieMenuUpdate(&s, 0);
        taskRunLists(0, 5);
        HSD_GObj_RunProcs();
        taskRunLists(5, 0x19);
        frameDraw();
    }
    frameLoopEnd();
    frameExit();
    drawExit();
    return *(s32 *)(lbl_801A8D78 + 0x4C);
}

s32 movieMenuUpdate(u8 *arg0, u32 arg1) {
    extern u32 lbl_801A8C34[];
    extern void movieMenuProc(void);
    void fn_8008F00C();
    s32 sndRequest(s32, s32, s32, s32);
    if (arg1 != 0) {
        return 0;
    }
    switch (*(s32 *)(arg0 + 0x1C)) {
    case 0:
        *(s32 *)(arg0 + 0x20) = 0;
        fn_8008F00C();
        fn_8000A300(arg0, (s32)movieMenuProc, 1);
        *(s16 *)(arg0 + 0x24) = 0;
        *(s32 *)(arg0 + 0x1C) = *(s32 *)(arg0 + 0x1C) + 1;
        break;
    case 1:
        if (lbl_801A8C34[10] & 0x1000) {
            sndRequest(0x300, 6, 0x7F00, 0);
            *(s32 *)(arg0 + 0x1C) = 0xF0;
            *(s32 *)(arg0 + 0x20) = 0;
        }
        fn_8000A33C((ObjA3 *)arg0);
        break;
    case 0xF0:
        *(s32 *)(arg0 + 0x1C) = -1;
        *(s32 *)(lbl_801A8D78 + 0x5C) = *(s32 *)(arg0 + 0x20);
        *(s32 *)(lbl_801A8D78 + 0x4C) = -1;
        break;
    }
    return 0;
}

typedef struct Arg800E8F4C { u8 pad[0x24]; s16 id; } Arg800E8F4C;

#pragma push
#pragma inline_depth(1000)
#pragma opt_strength_reduction on
#pragma auto_inline on
s32 movieMenuProc(Arg800E8F4C *arg0, u16 arg1) {
    extern char lbl_801FEEF0[8];
    extern void dbgPrintf(char *, ...);
    extern void menuAdjustValue(void *, s32, s32, s32);
    extern s32 moviePlay(s32, s32, s32);
    extern s32 sndRequest(s32, s32, s32, s32);
    extern void fn_8008F00C(void);
    s32 pad[2];
    switch (arg1) {
    case 0x100:
        dbgPrintf("    MOVIE MENU\n\n");
        break;
    case 0x1FF:
        break;
    case 1:
        menuAdjustValue(&arg0->id, 0, 0x63, 1);
        if (lbl_801A8C34[10] & 0x100) {
            moviePlay(arg0->id, 0, 1);
        }
        if (lbl_801A8C34[10] & 0x400) {
            sndRequest(0x203, arg0->id, 0, 0);
            sndRequest(0x200, arg0->id, 0, 0);
        }
        if (lbl_801A8C34[10] & 0x800) {
            fn_8008F00C();
        }
        break;
    case 0x101:
        dbgPrintf(lbl_801FEEF0, arg0->id);
        break;
    default:
        return 1;
    }
    return 0;
}
#pragma pop
