/* musyx/runtime/hardware.c: 0x80136234-0x80137184. MusyX, the sound library; file and function names from the public MusyX source (AxioDL/musyx), whose compiled code matches (docs/library_functions.tsv). */
#include "common.h"

extern u8 lbl_801FFCC0;
extern u8 lbl_801FFDFD;
void streamCorrectLoops(void);
void hwIRQEnterCritical(void);
void salAiGetDest(void);
void salCtrlDsp(void);
void hwIRQLeaveCritical(void);
void salHandleAuxProcessing(void);
void seqHandle(s32);
void synthHandle(s32);
void s3dHandle(void);
void streamHandle(void);
void snd_handle_irq(void) {
    extern u8 *lbl_801FFDC4;
    extern u8 lbl_801FFDFE;
    extern u8 lbl_801FFDFF;
    extern void hwSetTimeOffset(u8);
    s32 d, c, b, a;
    s32 off;
    u8 j;
    u8 i;
    s32 pad[2];
    if (lbl_801FFCC0 != 0) {
        streamCorrectLoops();
        hwIRQEnterCritical();
        salAiGetDest();
        salCtrlDsp();
        hwIRQLeaveCritical();
        hwIRQEnterCritical();
        salHandleAuxProcessing();
        hwIRQLeaveCritical();
        hwIRQEnterCritical();
        off = 0;
        lbl_801FFDFE = (lbl_801FFDFE + 1) % 3;
        lbl_801FFDFF ^= 1;
        j = off;
        a = off;
        b = off;
        c = off;
        d = off;
        for (i = 0; i < lbl_801FFDFD; i++) {
            *(s32 *)(lbl_801FFDC4 + off + 0x24) = j;
            *(s32 *)(lbl_801FFDC4 + off + 0x28) = a;
            *(s32 *)(lbl_801FFDC4 + off + 0x2C) = b;
            *(s32 *)(lbl_801FFDC4 + off + 0x30) = c;
            *(s32 *)(lbl_801FFDC4 + off + 0x34) = d;
            off += 0xF0;
        }
        hwIRQLeaveCritical();
        for (j = 0; j < 5; j++) {
            hwIRQEnterCritical();
            hwSetTimeOffset(j);
            seqHandle(0x100);
            synthHandle(0x100);
            hwIRQLeaveCritical();
        }
        hwIRQEnterCritical();
        hwSetTimeOffset(0);
        s3dHandle();
        hwIRQLeaveCritical();
        hwIRQEnterCritical();
        streamHandle();
        hwIRQLeaveCritical();
    }
}

s32 hwInit(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    u32 salInitDspCtrl(u8, u8, s32);
    u32 salInitAi(void *, s32, s32);
    void salStartAi(void);
    u32 salInitDsp(s32);
    void hwInitIrq(void);
    void hwEnableIrq(void);
    extern s32 lbl_801FFDC8;
    extern s8 lbl_801FFDFE;
    extern s8 lbl_801FFDFF;
    hwInitIrq();
    lbl_801FFDFF = 0;
    lbl_801FFDFE = 0;
    lbl_801FFDC8 = 0;
    if ((salInitAi(snd_handle_irq, arg3, arg0) != 0U) && (salInitDspCtrl(arg1, arg2, (arg3 & 1) != 0) != 0U) && (salInitDsp(arg3) != 0U)) {
        hwEnableIrq();
        salStartAi();
        return 0;
    }
    return -1;
}

typedef struct {
    u8 pad[0x1C];
    s32 f1C;
    u8 pad2[0xF0 - 0x20];
} Ent80136490;
void hwSetTimeOffset(s8 arg0) {
    extern s8 lbl_801FFDF0;
    lbl_801FFDF0 = arg0;
}

u8 hwGetTimeOffset(void) {
    extern u8 lbl_801FFDF0;
    return lbl_801FFDF0;
}

s32 hwIsActive(s32 arg0) {
    extern u8 *lbl_801FFDC4;
    return (lbl_801FFDC4 + arg0 * 0xF0)[0xE8] != 0;
}

void hwSetMesgCallback(s32 arg0) {
    extern s32 lbl_801FFDC8;
    lbl_801FFDC8 = arg0;
}

void hwSetPriority(s32 arg0, s32 arg1) {
    extern Ent80136490 *lbl_801FFDC4;
    lbl_801FFDC4[arg0].f1C = arg1;
}

typedef struct V8 { s32 a[8]; } V8;
typedef struct Ent801364A4 {
    u8 pad0[0x18];
    s32 f18;
    s32 f1C;
    u8 pad20[4];
    u32 flags[1];
    u8 pad28[0x48];
    s16 f70;
    u8 pad72[2];
    V8 v;
    u8 pad94[0x10];
    u8 fA4;
    u8 padA5[0x13];
    s32 fB8;
    s32 fBC;
    s16 fC0;
    u8 padC2[2];
    s32 fC4;
    u8 padC8[0x1C];
    u8 fE4, fE5, fE6, fE7;
    u8 padE8[4];
    s32 fEC;
} Ent801364A4;
void hwSetSRCType(s32, u8);
void hwSetPolyPhaseFilter(s32, u8);
void hwInitSamplePlayback(s32 arg0, s16 arg1, V8 *arg2, u32 arg3, s32 arg4, s32 arg5, u32 arg6, s32 arg7) {
    extern Ent801364A4 *lbl_801FFDC4;
    extern u8 lbl_801FFDF0;
    extern void hwSetITDMode(s32, s32);
    u8 i;
    u32 acc = 0;
    for (i = 0; i <= lbl_801FFDF0; i++) {
        acc |= lbl_801FFDC4[arg0].flags[i] & 0x20;
        lbl_801FFDC4[arg0].flags[i] = 0;
    }
    lbl_801FFDC4[arg0].flags[0] = acc;
    lbl_801FFDC4[arg0].f1C = arg4;
    lbl_801FFDC4[arg0].f18 = arg5;
    lbl_801FFDC4[arg0].fEC = 0;
    lbl_801FFDC4[arg0].f70 = arg1;
    lbl_801FFDC4[arg0].v = *arg2;
    if (arg3 != 0) {
        lbl_801FFDC4[arg0].fA4 = 0;
        lbl_801FFDC4[arg0].fB8 = 0;
        lbl_801FFDC4[arg0].fBC = 0;
        lbl_801FFDC4[arg0].fC0 = 0x7FFF;
        lbl_801FFDC4[arg0].fC4 = 0;
    }
    lbl_801FFDC4[arg0].fE4 = 0xFF;
    lbl_801FFDC4[arg0].fE5 = 0xFF;
    lbl_801FFDC4[arg0].fE6 = 0xFF;
    lbl_801FFDC4[arg0].fE7 = 0xFF;
    if (arg6 != 0) {
        hwSetSRCType(arg0, 0);
        hwSetPolyPhaseFilter(arg0, 1);
    }
    hwSetITDMode(arg0, arg7);
}

typedef struct {
    char pad0[0x24];
    u32 flags[0x80 / 4];
    u8 stateA4;
    char padA5[0xC4 - 0xA5];
    s32 unkC4;
    char padC8[0xF0 - 0xC8];
} Ent_80136650;
void hwRelease(s32 arg0) {
    extern Ent_80136650 *lbl_801FFDC4;
    extern u8 lbl_801FFDF0;
    Ent_80136650 *e = &lbl_801FFDC4[arg0];
    switch (e->stateA4) {
    case 0:
        e->unkC4 = 10;
        lbl_801FFDC4[arg0].flags[lbl_801FFDF0] |= 0x40;
        break;
    case 1:
        e->unkC4 = 10;
        lbl_801FFDC4[arg0].flags[lbl_801FFDF0] |= 0x40;
        break;
    }
}

void hwBreak(s32 arg0) {
    extern Ent_80136650 *lbl_801FFDC4;
    extern u8 lbl_801FFDF0;
    lbl_801FFDC4[arg0].flags[lbl_801FFDF0] |= 0x20;
}

typedef struct Ent801366F4 {
    u8 pad0[0x24];
    u32 flags;
    u8 pad28[0xA4 - 0x28];
    u8 fA4;
    u8 padA5[0xB8 - 0xA5];
    s32 fB8;
    s32 fBC;
    u16 fC0;
    s16 padC2;
    s32 fC4;
    u8 padC8[2];
    u8 fCA;
    u8 padCB[0xF0 - 0xCB];
} Ent801366F4;
extern u8 lbl_801A28FC[];
u16 adsrConvertTimeCents(s32 arg0);
void hwSetADSR(s32 arg0, u16 *arg1, u8 arg2) {
    extern Ent801366F4 *lbl_801FFDC4;
    switch (arg2) {
    case 0:
        lbl_801FFDC4[arg0].fA4 = 0;
        lbl_801FFDC4[arg0].fB8 = arg1[0];
        lbl_801FFDC4[arg0].fBC = arg1[1];
        lbl_801FFDC4[arg0].fC0 = ((u32)(arg1[2] << 3) > 0x7FFF) ? 0x7FFF : (arg1[2] << 3);
        lbl_801FFDC4[arg0].fC4 = arg1[3];
        break;
    case 1:
    case 2:
        lbl_801FFDC4[arg0].fA4 = 1;
        lbl_801FFDC4[arg0].fCA = 0;
        if (arg2 == 1) {
            lbl_801FFDC4[arg0].fB8 = adsrConvertTimeCents(*(s32 *)&arg1[0]);
            lbl_801FFDC4[arg0].fBC = adsrConvertTimeCents(*(s32 *)&arg1[2]);
            lbl_801FFDC4[arg0].fC0 = 0xC1 - lbl_801A28FC[((u32)((s32)arg1[4] >> 2) > 0x3FF) ? 0x3FF : ((s32)arg1[4] >> 2)];
        } else {
            lbl_801FFDC4[arg0].fB8 = (u16)*(s32 *)&arg1[0];
            lbl_801FFDC4[arg0].fBC = (u16)*(s32 *)&arg1[2];
            lbl_801FFDC4[arg0].fC0 = arg1[4];
        }
        lbl_801FFDC4[arg0].fC4 = arg1[5];
        break;
    }
    lbl_801FFDC4[arg0].flags |= 0x10;
}

void hwSetStreamLoopPS(s32 arg0, s8 arg1) {
    extern u8 *lbl_801FFDC4;
    (lbl_801FFDC4 + arg0 * 0xF0)[0xA0] = arg1;
}

typedef struct { u8 pad[0xD4]; u8 unk_D4; u8 pad2[0x1B]; } Ent801368B8;
void salActivateVoice(u8*);
void hwStart(s32 arg0) {
    extern u8* lbl_801FFDC4;
    extern u8 lbl_801FFDF0;
    s32 off = arg0 * 0xF0;
    (lbl_801FFDC4 + off)[0xD4] = lbl_801FFDF0;
    salActivateVoice(lbl_801FFDC4 + off);
}

typedef struct Ent801369EC {
    u8 pad0[0x24];
    u32 flags0[5];
    u32 unk38[(0xCC - 0x38) / 4];
    u16 unkCC;
    u16 unkCE;
    s16 f0;
    s16 f2;
    u8 pad2[0xE4 - 0xD4];
    u8 unkE4;
    u8 padE5[7];
    u32 flags;
} Ent801369EC;
extern u16 lbl_801FF018[4];
extern u16 lbl_801FF020[4];
void hwKeyOff(s32 arg0) {
    extern Ent801369EC *lbl_801FFDC4;
    extern u8 lbl_801FFDF0;
    lbl_801FFDC4[arg0].flags0[lbl_801FFDF0] |= 0x40;
}

void hwSetPitch(s32 arg0, u16 arg1) {
    extern Ent801369EC *lbl_801FFDC4;
    extern u8 lbl_801FFDF0;
    Ent801369EC *e = &lbl_801FFDC4[arg0];
    if (arg1 >= 0x4000) {
        arg1 = 0x3FFF;
    }
    if (e->unkE4 == 0xFF || e->unk38[e->unkE4] != ((arg1 << 4) & 0xFFFF0)) {
        e->unk38[lbl_801FFDF0] = (arg1 << 4) & 0xFFFF0;
        e->flags0[lbl_801FFDF0] |= 8;
        e->unkE4 = lbl_801FFDF0;
    }
}

void hwSetSRCType(s32 arg0, u8 arg1) {
    extern Ent801369EC *lbl_801FFDC4;
    Ent801369EC *e = &lbl_801FFDC4[arg0];
    e->unkCC = lbl_801FF018[arg1];
    e->flags0[0] |= 0x100;
}

void hwSetPolyPhaseFilter(s32 arg0, u8 arg1) {
    extern Ent801369EC *lbl_801FFDC4;
    Ent801369EC *e = &lbl_801FFDC4[arg0];
    e->unkCE = lbl_801FF020[arg1];
    e->flags0[0] |= 0x80;
}

void hwSetITDMode(s32 arg0, u8 arg1) {
    extern Ent801369EC *lbl_801FFDC4;
    if (arg1 == 0) {
        lbl_801FFDC4[arg0].flags |= 0x80000000;
        lbl_801FFDC4[arg0].f0 = 0x10;
        lbl_801FFDC4[arg0].f2 = 0x10;
        return;
    }
    lbl_801FFDC4[arg0].flags &= 0x7FFFFFFF;
}

#pragma push
typedef struct { u8 pad[0x54]; s32 f54; u8 pad2[0xBC - 0x58]; } Ent80136A48;
extern u16 lbl_8017B1D0[];
extern f32 lbl_80201A40;
extern f32 lbl_80201A44;
void salCalcVolume(s32, f32 *, u32, s32, s32, s32, f32, f32, f32);
static inline f32 clamp80136A48(f32 x) {
    if (x >= lbl_80201A40) x = lbl_80201A40;
    return x;
}

#pragma opt_common_subs off
void hwSetVolume(s32 arg0, s32 arg1, u32 arg2, s32 un, f32 f1, f32 f2, f32 f3) {
    extern u8 *lbl_801FFDC4;
    extern Ent80136A48 lbl_801EFB48[];
    f32 v[9];
    u8 *e = lbl_801FFDC4 + arg0 * 0xF0;
    if (f1 >= lbl_80201A40) f1 = lbl_80201A40;
    if (f2 >= lbl_80201A40) f2 = lbl_80201A40;
    if (f3 >= lbl_80201A40) f3 = lbl_80201A40;
    salCalcVolume(arg1, v, arg2, un, (*(u32 *)(e + 0xEC) & 0x80000000) != 0,
                lbl_801EFB48[e[0xEA]].f54 == 1, f1, f2, f3);
    {
        s32 a = lbl_80201A44 * v[0], b = lbl_80201A44 * v[1], c = lbl_80201A44 * v[2];
        if (e[0xE5] == 0xFF || *(u16 *)(e + 0x4C) != (u16)a || *(u16 *)(e + 0x4E) != (u16)b || *(u16 *)(e + 0x50) != (u16)c) {
            *(u16 *)(e + 0x4C) = a; *(u16 *)(e + 0x4E) = b; *(u16 *)(e + 0x50) = c;
            *(u32 *)(e + 0x24) |= 1;
            e[0xE5] = 0;
        }
    }
    {
        s32 a = lbl_80201A44 * v[3], b = lbl_80201A44 * v[4], c = lbl_80201A44 * v[5];
        if (e[0xE6] == 0xFF || *(u16 *)(e + 0x52) != (u16)a || *(u16 *)(e + 0x54) != (u16)b || *(u16 *)(e + 0x56) != (u16)c) {
            *(u16 *)(e + 0x52) = a; *(u16 *)(e + 0x54) = b; *(u16 *)(e + 0x56) = c;
            *(u32 *)(e + 0x24) |= 2;
            e[0xE6] = 0;
        }
    }
    {
        s32 a = lbl_80201A44 * v[6], b = lbl_80201A44 * v[7], c = lbl_80201A44 * v[8];
        if (e[0xE7] == 0xFF || *(u16 *)(e + 0x58) != (u16)a || *(u16 *)(e + 0x5A) != (u16)b || *(u16 *)(e + 0x5C) != (u16)c) {
            *(u16 *)(e + 0x58) = a; *(u16 *)(e + 0x5A) = b; *(u16 *)(e + 0x5C) = c;
            *(u32 *)(e + 0x24) |= 4;
            e[0xE7] = 0;
        }
    }
    if (*(u32 *)(e + 0xEC) & 0x80000000) {
        u16 *p = lbl_8017B1D0 + ((arg2 >> 16) & 0xFF);
        *(u16 *)(e + 0xD0) = *p;
        *(u16 *)(e + 0xD2) = 0x20 - *p;
        *(u32 *)(e + 0x24) |= 0x200;
    }
}

#pragma opt_common_subs reset
#pragma pop

void hwOff(s32 arg0) {
    M2C_UNK salDeactivateVoice(s32);
    extern s32 lbl_801FFDC4;
    salDeactivateVoice(lbl_801FFDC4 + (arg0 * 0xF0));
}

typedef struct { char pad[0xAC]; s32 a; s32 c; s32 b; s32 d; } Ent_80136D44;
void hwSetAUXProcessingCallbacks(u8 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    extern Ent_80136D44 lbl_801EFB48[];
    Ent_80136D44 *e = &lbl_801EFB48[arg0];
    e->a = arg1;
    e->b = arg2;
    e->c = arg3;
    e->d = arg4;
}

void hwActivateStudio(void) {
    M2C_UNK salActivateStudio();
    salActivateStudio();
}

void hwDeactivateStudio(void) {
    M2C_UNK salDeactivateStudio();
    salDeactivateStudio();
}

#pragma push
typedef struct { char b[0xBC]; } S_BC;
#pragma scheduling off
void hwAddInput(u8 arg0) {
    void salAddStudioInput(void *);
    extern char lbl_801EFB48[];
    salAddStudioInput(lbl_801EFB48 + arg0 * 0xBC);
}

#pragma scheduling reset
typedef struct { char d[0xBC]; } E80136DAC;
#pragma pop

void hwRemoveInput(u8 arg0) {
    extern void salRemoveStudioInput(void *);
    extern char lbl_801EFB48[];
    salRemoveStudioInput(lbl_801EFB48 + arg0 * 0xBC);
}

typedef struct Ent80136E14 {
    u8 pad0[0x20];
    u32 f20;
    u8 pad24[0x78 - 0x24];
    u32 f78;
    u8 pad7C[0x90 - 0x7C];
    u8 f90;
    u8 pad91[0xE8 - 0x91];
    u8 fE8;
    u8 padE9[0xF0 - 0xE9];
} Ent80136E14;
s32 hwGetPos(s32 arg0) {
    extern Ent80136E14 *lbl_801FFDC4;
    Ent80136E14 *e = &lbl_801FFDC4[arg0];
    if (e->fE8 != 2) {
        return 0;
    }
    switch (e->f90) {
    case 0:
    case 1:
    case 4:
    case 5: {
        u32 v = lbl_801FFDC4[arg0].f20;
        s32 base = ((v - lbl_801FFDC4[arg0].f78 * 2) >> 4) * 0xE;
        u32 r = v & 0xF;
        if (r >= 2) {
            base = r + base;
            base -= 2;
        }
        return base;
    }
    case 3:
        return e->f20 - e->f78;
    case 2:
        return e->f20 - (e->f78 >> 1);
    }
    return arg0;
}

extern void DCStoreRange(s32, s32);
extern void aramUploadData(s32, s32, s32, s32, s32, s32);
extern s32 aramGetStreamBufferAddress(s32, void *);
void hwFlushStream(s32 arg0, u32 arg1, u32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    u8 sp20[8];
    s32 d;
    s32 p;
    d = aramGetStreamBufferAddress(arg3, sp20);
    arg2 += arg1 & 0x1F;
    arg1 &= ~0x1F;
    arg2 = (arg2 + 0x1F) & ~0x1F;
    p = arg0 + arg1;
    DCStoreRange(p, arg2);
    aramUploadData(p, d + arg1, arg2, 1, arg4, arg5);
}

void hwInitStream(void) {
    M2C_UNK aramAllocateStreamBuffer();
    aramAllocateStreamBuffer();
}

void hwExitStream(void) {
    M2C_UNK aramFreeStreamBuffer();
    aramFreeStreamBuffer();
}

void hwGetStreamPlayBuffer(s32 commit) {
    extern void aramGetStreamBufferAddress(s32, s32);
    aramGetStreamBufferAddress(commit, 0);
}

void hwTransAddr(void) {

}

void hwFrq2Pitch(u32 arg0) {
    M2C_UNK __cvt_fp2unsigned(f32);
    extern u32 lbl_801E19D8[];
    extern f32 lbl_80201A48;
    __cvt_fp2unsigned((lbl_80201A48 * (f32) arg0) / (f32) lbl_801E19D8[0]);
}

void hwInitSampleMem(s32 arg0, s32 arg1) {
    M2C_UNK aramInit(s32);
    aramInit(arg1);
}

s32 aramStoreData(s32, s32);
void hwSaveSample(void **arg0, s32 *arg1) {
    u32 v = ((u32 *)*arg0)[1];
    s32 t = v >> 24;
    u32 n = v & 0xFFFFFF;
    switch (t) {
    case 0:
    case 1:
    case 4:
    case 5:
        n = (n + 13) / 7 * 4;
        n = n & ~7;
        break;
    case 2:
        n = n * 2;
        break;
    }
    *arg1 = aramStoreData(*arg1, n);
}

extern void aramRemoveData(s32, s32);
void hwRemoveSample(void *arg0, s32 arg1) {
    u32 v = ((u32 *)arg0)[1];
    s32 t = v >> 24;
    u32 n = v & 0xFFFFFF;
    switch (t) {
    case 0:
    case 1:
    case 4:
    case 5:
        n = (n + 13) / 7 * 4;
        n = n & ~7;
        break;
    case 2:
        n = n * 2;
        break;
    }
    aramRemoveData(arg1, n);
}

void hwSyncSampleMem(void) {
    M2C_UNK aramSyncTransferQueue();
    aramSyncTransferQueue();
}

void hwFrameDone(void) {

}

extern s32 lbl_801FFDF4;
extern s32 lbl_801FFDF8;
void sndSetHooks(void *arg0) {
    typedef struct { s32 a; s32 b; } P8;
    *(P8 *)&lbl_801FFDF4 = *(P8 *)arg0;
}

void hwDisableHRTF(void) {
    extern s32 lbl_801FFDB4;
    lbl_801FFDB4 = 0;
}
