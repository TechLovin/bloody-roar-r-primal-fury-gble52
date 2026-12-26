/* 0x800E7A18-0x800E8D34. Original file name unknown; boundaries from constant pools. */
#include "common.h"
#include "auto/text_80006680.h"
#include "auto/text_8000709C.h"
#include "auto/text_80007778.h"
#include "auto/text_800086DC.h"
#include "auto/text_8000984C.h"
#include "auto/text_8000A300.h"
#include "auto/text_8000B108.h"
#include "auto/text_8000D294.h"
#include "auto/text_8000E92C.h"
#include "auto/text_80022F58.h"
#include "auto/text_8008DFB4.h"
#include "auto/text_800E7A18.h"
#include "game/d_put.h"
#include "game/exhvqm4read.h"
#include "game/hvqm_player.h"
#include "sysdolphin/baselib/controller.h"
#include "sysdolphin/baselib/gobj.h"
#include "sysdolphin/baselib/video.h"
#include "dolphin/ai.h"
#include "dolphin/dtk.h"
#include "dolphin/os.h"
#include "dolphin/vi.h"
#include "string.h"

s32 movieVolume = 80; /* percent */
static u32 movieFrameBuffers[2] = { 0, 0 };
static char movieReadBuffer[16384];
static s32 moviePlaying;
static s32 movieStreamLeft;
static s32 movieStreamRight;
static s32 movieBufferLeft;
static s32 movieBufferRight;
static AIDCallback movieOldDMACallback;
static u16 movieHeight;
static u16 movieWidth;
static s32 movieFlags;

s32 movieAudioStreamLeft(u16 *arg0, u32 arg1) {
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
    hvqmAudioCopyLeft((s16 *) buf, 0x3C0);
    sndStreamARAMUpdate(movieStreamLeft, off, 0x3C0, 0, 0);
    return 0;
}

s32 movieAudioStreamRight(u16 *arg0, u32 arg1) {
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
    hvqmAudioCopyRight((s16 *) buf, 0x3C0);
    sndStreamARAMUpdate(movieStreamRight, off, 0x3C0, 0, 0);
    return 0;
}

extern s32 sndStreamAllocEx(s32, void *, s32, s32, s32, u8, s32, s32, s32, s32, s32, void *, s32, s32);
extern void sndStreamMixParameterEx(s32, s32, u8, s32, s32, s32);
void movieAudioInit(void) {
    s32 ints;
    s32 v2, v1;
    s32 i;
    ints = OSDisableInterrupts();
    movieOldDMACallback = AIRegisterDMACallback(movieAudioDMACallback);
    OSRestoreInterrupts(ints);
    movieBufferLeft = (s32) heapAlloc(&mainHeap, 0x9600);
    movieBufferRight = (s32) heapAlloc(&mainHeap, 0x9600);
    memset((void *) movieBufferLeft, 0, 0x9600);
    memset((void *) movieBufferRight, 0, 0x9600);
    if (optionData.stereo != 0) { v1 = 0; v2 = 0x7F; } else { v1 = 0x40; v2 = 0x40; }
    movieStreamLeft = sndStreamAllocEx(0xFF, (void *) movieBufferLeft, 0x4B00, 0xBB80, 0, v1, 0, 0, 0, 0, 0x20000, movieAudioStreamLeft, 0, 0);
    movieStreamRight = sndStreamAllocEx(0xFF, (void *) movieBufferRight, 0x4B00, 0xBB80, 0, v2, 0, 0, 0, 0, 0x20000, movieAudioStreamRight, 1, 0);
    for (i = 0; i < 8; i++) VIWaitForRetrace();
    sndStreamMixParameterEx(movieStreamLeft, 0x7F, v1, 0, 0, 0);
    sndStreamMixParameterEx(movieStreamRight, 0x7F, v2, 0, 0, 0);
}

void movieAudioDMACallback(void) {
    hvqmAudioFreeBlock();
    movieOldDMACallback();
    hvqmAudioStartBlocks();
}

void movieRetraceCallback(s32 arg0) {
    hvqmRetrace();
    padRetraceCallback(arg0);
}

typedef struct MovieInfo {
    /* 0x00 */ char name[0x64];
    /* 0x64 */ s32 readBlockSize;
    /* 0x68 */ s32 readBlockCount;
    /* 0x6C */ s32 frameMax;
    /* 0x70 */ MovieOutputFunc output;
    /* 0x74 */ s32 flags;
    /* 0x78 */ s32 flip;
    /* 0x7C */ s32 unk7C;
} MovieInfo;

/* The 30 movies, twice: the second half uses the other callback. */
MovieInfo movieInfos[60] = {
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

static inline s32 currentBuffer(s32 *fb) {
    return fb[movieFlags];
}

/* Undoes movieAudioInit: frees the streams and their buffers, restores the DMA callback. */
static inline void stopMovieAudio(void) {
    s32 ints;

    sndStreamFree(movieStreamLeft);
    sndStreamFree(movieStreamRight);
    heapFree(&mainHeap, (void *) movieBufferLeft);
    heapFree(&mainHeap, (void *) movieBufferRight);
    ints = OSDisableInterrupts();
    AIRegisterDMACallback(movieOldDMACallback);
    OSRestoreInterrupts(ints);
    bgmSetVolume(-1);
    seSetVolume(-1);
}

/* Pauses or resumes the movie while the system is halted. */
static inline void updateMoviePause(u32 *flags) {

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

    for (;;) {
        bgmStop();
        frameWait();
        padUpdate();
        fileUpdate(0);
        if (fileReqLoadSize((s32) name, (s32) movieReadBuffer, 0, 0x4000) >= 0) {
            break;
        }
        frameDraw();
    }
}

/* Debug report, compiled out in the release build: only the arguments are evaluated. */
#define MOVIE_REPORT (void)

/* Plays a movie; returns 1 if the player skipped it. */
s32 moviePlay(s32 arg0, s32 arg1, s32 arg2) {
    extern s32 discErrorCheck(); /* takes the status, but with it the registers change */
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
        drawInit(0x100, 1);
        frameInit(0);
        frameLoopBegin();
    }
    HSD_VISetBlack(1);
    movie = &movieInfos[arg0];
    waitMovieFile(movie->name);
    HSD_VISetBlack(0);
    HSD_VISetUserPostRetraceCallback((HSD_VIRetraceCallback) movieRetraceCallback);
    for (i = 0; i < 2; i++) {
        fb[i] = (s32) HSD_VIData.xfb[i].buffer;
    }
    hvqmInit();
    started = 0;
    if (hvqmOpen(movie->name, movieInfos[arg0].readBlockSize, movieInfos[arg0].readBlockCount, movieInfos[arg0].frameMax, movieInfos[arg0].output, movieInfos[arg0].flags) == NULL) {
        /* GUESS: a report compiled out of the release build; without it the guard's lone branch goes. */
        MOVIE_REPORT(movie->name);
        goto end;
    }
    flip = movieInfos[(int)arg0].flip;
    movieAudioInit();
    drops = 0;
    movieFrameBuffers[1] = 0;
    movieFrameBuffers[0] = 0;
    fn_800EAD6C();
    hvqmResume();
    {
        f32 t = (((f32)movieVolume / 100.0f) * (f32)optionData.bgmVolume) / 100.0f;
        hvqmSetVolume(t, t);
    }
    movieFlags = 0;
    for (;;) {
        s32 result;

        bgmStop();
        result = hvqmUpdate((u8 *) currentBuffer(fb));
        hvqmReadGetStatus();
        if (discErrorCheck() != 0) {
            do {
                HSD_VISetBlack(0);
                VISetBlack(0);
                sysWork.padCount = 0;
                discErrorPrint(sysWork.discError, 0);
                frameDraw();
                frameWait();
                padUpdate();
                if (!(sysWork.flags & 2)) {
                    hvqmReadGetStatus();
                    discErrorCheck();
                    sysWork.flags |= 4;
                    if (sysWork.flags & 0x10) {
                        if (hvqmGetState() == 0) {
                            hvqmPause();
                            goto resume;
                        } else if (hvqmGetState() == 1 || hvqmGetState() == 2) {
                            sysWork.flags &= ~4;
                            goto resume;
                        }
                    }
                    sysCheckReset();
                }
            } while (sysWork.flags & 3);
            discErrorEnd();
        }
    resume:
        switch (result) {
        case 1:
            VISetNextFrameBuffer((void *) currentBuffer(fb));
            VIFlush();
            if (flip != 0) {
                movieFlags ^= 1;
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
        updateMoviePause(&sysWork.flags);
        sysWork.padCount = 1;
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
                if (padAll.pressed & 0x100) {
                    if (hvqmGetState() == 0) {
                        hvqmPause();
                    } else if (hvqmGetState() == 1) {
                        hvqmResume();
                        started = 0;
                    }
                }
                if (padAll.pressed & 0x1000) {
                    sndRequest(0x300, 6, 0x7F00, 0);
                    hvqmClose();
                    skipped = 1;
                    goto stop;
                }
                break;
            case 1:
                break;
            case 2: {
                PadInput *pad = &padAll;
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
    HSD_VISetUserPostRetraceCallback((HSD_VIRetraceCallback) padRetraceCallback);
    VIWaitForRetrace();
    frameWait();
    movieFlags |= 0x200;
    padUpdate();
    taskRunLists(0, 5);
    HSD_GObj_RunProcs();
    taskRunLists(5, 0x19);
    movieFlags = 0;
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
    sysWork.flags &= ~4;
    return skipped;
}

void *movieGetFrame(void) {
    return (void *) (movieFrameBuffers[(movieFlags ^ 1) & 1]);
}

u16 movieGetWidth(void) {
    return movieWidth;
}

u16 movieGetHeight(void) {
    return movieHeight;
}

void *movieGetInfo(s32 arg0) {
    if (arg0 < 0 || arg0 >= 0x3C) {
        return NULL;
    }
    return &movieInfos[arg0];
}

/* The tasks of a movie: one plays it, the other draws its pictures. */
typedef struct MovieTask {
    /* 0x00 */ s32 state;
    /* 0x04 */ u32 flags; /* the lowest byte tells which buttons end or pause it */
    /* 0x08 */ s16 wait;
    /* 0x0C */ s32 unkC[3];
    /* 0x18 */ s32 movie; /* index into movieInfos */
    /* 0x1C */ s32 shown; /* frames drawn */
    /* 0x20 */ s32 idle; /* updates since the last new picture */
    /* 0x24 */ s32 time;
    /* 0x28 */ s32 unk28[4];
} MovieTask; /* size 0x38 */

s32 movieDrawTask(MovieTask *task, u32 arg1) {
    s32 r;
    if (arg1 != 0) {
        if (arg1 & 1) {
            task->state = 0xF0;
            return 1;
        }
        return 0;
    }
    if (task->state < 0xF0 && (movieFlags & 0x200)) {
        task->state = 0xF0;
    }
    switch (task->state) {
    case 0:
        task->shown = 0;
        task->state = task->state + 1;
        break;
    case 1:
        r = hvqmGetState();
        if (r != 2 && r != 5 && (movieFlags & 0x100)) {
            if (pauseState.active == 0) {
                task->shown = task->shown + 1;
            }
            spriteBeginCentered(0, 0);
            spriteCurFlagsOr(6);
            spriteCurSetPos(0x140, 0xF0);
            spriteCurSetSize(0x280, 0x1E0);
            spriteCurSetColor(-1);
            if (task->movie == 0) {
                spriteCurSetTexFlags(0x40);
            } else {
                spriteCurSetTexFlags(0x30);
            }
            spriteCurClear();
        }
        break;
    case 0xF0:
        task->state = 0xF1;
    case 0xF1:
        taskDelete(task);
        break;
    }
    return 0;
}

s32 moviePlayTask(void *arg0, s32 arg1) {
    MovieTask *p = (MovieTask *) arg0;
    MovieInfo *base = movieInfos;
    MovieInfo *e;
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
    bgmStop();
    switch (p->state) {
    case 0:
        if (fileReqLoadSize((s32) (base + p->movie), (s32) movieReadBuffer, 0, 0x4000) < 0) {
            break;
        }
        moviePlaying = 1;
        if (p->movie < 12) {
            p->state = -1;
            break;
        }
        hvqmInit();
        e = base + p->movie;
        if (hvqmOpen(e->name, e->readBlockSize, e->readBlockCount, e->frameMax, e->output, e->flags) == 0) {
            p->state = -1;
            break;
        }
        p->state = 0xB;
    case 0xB:
        fn_800EAD6C();
        movieWidth = hvqmGetWidth();
        movieHeight = hvqmGetHeight();
        if (movieFrameBuffers[0] == 0) {
            movieFrameBuffers[0] = heapAlloc(&mainHeap, movieWidth * movieHeight + (movieWidth / 2) * (movieHeight / 2) * 2);
        }
        if (movieFrameBuffers[1] == 0) {
            movieFrameBuffers[1] = heapAlloc(&mainHeap, movieWidth * movieHeight + (movieWidth / 2) * (movieHeight / 2) * 2);
        }
        HSD_VISetUserPostRetraceCallback((HSD_VIRetraceCallback) movieRetraceCallback);
        VISetBlack(0);
        p->idle = 0;
        p->time = 0;
        movieFlags = 0;
        movieAudioInit();
        hvqmResume();
        {
            f32 t = (((f32)movieVolume / 100.0f) * (f32)optionData.bgmVolume) / 100.0f;
            hvqmSetVolume(t, t);
        }
        p->wait = base[p->movie].frameMax;
        p->state++;
    case 0xC:
        if (--p->wait >= 0) {
            break;
        }
        p->state++;
    case 0xD:
        gf = &sysWork.flags;
        *gf |= 4;
        if (*gf & 0x10) {
            if (hvqmGetState() == 0) {
                hvqmPause();
            } else if (hvqmGetState() == 1 || hvqmGetState() == 2) {
                *gf &= ~4;
            }
        }
        switch (hvqmUpdate((u8 *) movieFrameBuffers[movieFlags & 1])) {
        case 1:
            if (!(movieFlags & 0x100)) {
                movieFlags |= 0x100;
            }
            movieFlags ^= 1;
            p->idle = 0;
            break;
        case 0:
            p->idle++;
            break;
        case 2:
            p->idle++;
            break;
        default:
            p->idle++;
            break;
        }
        if (hvqmGetState() == 2) {
            p->state = 0xF0;
            break;
        }
        if (p->time > 10) {
            switch ((u8)p->flags) {
            default:
                if (pauseState.active == 0) {
                    if (hvqmGetState() == 1) {
                        hvqmResume();
                    }
                } else if (hvqmGetState() == 0 && p->time > 10 && !(p->time & 1)) {
                    hvqmPause();
                }
                if (padAll.pressed & 0x200) {
                    p->state = 0xF0;
                    return 0;
                }
                break;
            case 2:
                if (padAll.pressed & 0x1000) {
                    sndRequest(0x300, 6, 0x7F00, 0);
                    p->state = 0xF0;
                    return 0;
                }
                break;
            case 3:
                if (padAll.pressed & 0x800) {
                    p->state = 0xF0;
                    return 0;
                }
                break;
            case 4: {
                u32 *q = &padAll.pressed;
                if (*q & 0x1000) {
                    if (hvqmGetState() == 1) {
                        hvqmResume();
                    } else if (hvqmGetState() == 0 && p->time > 10 && !(p->time & 1)) {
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
                if (padStates[0].pressed & 0x1300) {
                    p->state = 0xF0;
                    return 0;
                }
                break;
            case 17:
                if (padStates[1].pressed & 0x1300) {
                    p->state = 0xF0;
                    return 0;
                }
                break;
            case 1:
                break;
            }
        }
        if (hvqmGetState() == 0) {
            p->time++;
        }
        break;
    case 0xF0:
        sndStreamFree(movieStreamLeft);
        sndStreamFree(movieStreamRight);
        heapFree(&mainHeap, (void *) movieBufferLeft);
        heapFree(&mainHeap, (void *) movieBufferRight);
        gf = (u32 *)OSDisableInterrupts();
        AIRegisterDMACallback(movieOldDMACallback);
        OSRestoreInterrupts((u32)gf);
        bgmSetVolume(-1);
        seSetVolume(-1);
        HSD_VISetUserPostRetraceCallback((HSD_VIRetraceCallback) padRetraceCallback);
        if (movieFrameBuffers[0] != 0) {
            heapFree(&mainHeap, (void *) movieFrameBuffers[0]);
            movieFrameBuffers[0] = 0;
        }
        if (movieFrameBuffers[1] != 0) {
            heapFree(&mainHeap, (void *) movieFrameBuffers[1]);
            movieFrameBuffers[1] = 0;
        }
        hvqmClose();
        p->state = 0xF1;
    case 0xF1:
        if (!(movieFlags & 0x200)) {
            sysWork.flags &= ~4;
            movieFlags = 0x200;
        } else {
            movieFlags = 0;
            if (p->flags & 0x100) {
                gameSend(3);
            }
            taskDelete(p);
        }
        moviePlaying = 0;
        break;
    }
    return 0;
}

s32 movieGetState(void) {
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
    return movieFlags;
}

void movieCheckDiscError(void) {
    if (movieGetState() != 0 && discErrorCheck(hvqmReadGetStatus()) != 0 && (sysWork.flags & 0x10)) {
        if (hvqmGetState() == 0) {
            hvqmPause();
            return;
        }
        if (hvqmGetState() != 1) {
            hvqmGetState();
        }
    }
}

void *movieStart(s32 arg0, s32 arg1) {
    MovieTask *play = NULL;
    s32 state;
    MovieTask *task;

    if (arg0 < 0x1E) {
        arg0 += 0x1E;
    }
    if (taskFind(moviePlayTask) != 0) {
        return NULL;
    }
    if (hvqmGetState() == 5) {
        state = 0;
    } else if (hvqmGetState() == 0) {
        state = 1;
    } else if (hvqmGetState() == 1) {
        state = -1;
    } else if (hvqmGetState() == 2) {
        state = 2;
    } else {
        state = 0;
    }
    if (state == 0) {
        if (!(arg0 & 0x100)) {
            task = (MovieTask *) taskCreate(0x13, movieDrawTask, sizeof(MovieTask));
            task->state = 0;
            task->flags = 0;
            task->movie = 0;
        }
        task = (MovieTask *) taskCreate(0, moviePlayTask, sizeof(MovieTask));
        task->state = 0;
        play = task;
        task->flags = arg1;
        task->movie = (u8)arg0;
    }
    return play;
}
