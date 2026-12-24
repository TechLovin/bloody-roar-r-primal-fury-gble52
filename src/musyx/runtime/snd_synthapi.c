/* musyx/runtime/snd_synthapi.c: 0x80124ED0-0x80125560. MusyX, the sound library; file and function names from the public MusyX source (AxioDL/musyx), whose compiled code matches (docs/library_functions.tsv). */
#include "common.h"

s32 sndFXKeyOff(s32 arg0) {
    s32 synthSendKeyOff(s32);
    M2C_UNK hwEnableIrq();
    M2C_UNK hwDisableIrq();
    s32 temp_r31;

    hwDisableIrq();
    temp_r31 = synthSendKeyOff(arg0);
    hwEnableIrq();
    return temp_r31;
}

typedef struct {
    char gpr;
    char fpr;
    char reserved[2];
    char *input_arg_area;
    char *reg_save_area;
} __va_list_struct;
typedef __va_list_struct va_list[1];
#define va_start(ap, fmt) ((void)fmt, __builtin_va_info(&ap))
#define va_arg(ap, t) (*(t *)__va_arg(ap, 1))
#define va_end(ap) ((void)0)
extern void *__va_arg(__va_list_struct *ap, unsigned char type);
extern s32 synthFXStart(s32, s32, s32, s32, u8);
extern void synthFXSetCtrl(s32, u8, u8);
extern void synthFXSetCtrl14(s32, u8, u16);
s32 sndFXStartPara(s32 a, s32 b, s32 c, s32 d, u8 count, ...) {
    extern void hwDisableIrq(void);
    extern void hwEnableIrq(void);
    extern u8 lbl_801FFCC4[8];
    s32 h;
    u8 i;
    __va_list_struct ap;
    hwDisableIrq();
    h = synthFXStart(a, b, c, d, lbl_801FFCC4[(u8)d * 2 + 1]);
    if ((u32)(h + 0x10000) != 0xFFFF && count != 0) {
        __builtin_va_info(&ap);
        for (i = 0; i < count; i++) {
            u8 type = *(u32 *)__va_arg(&ap, 1);
            u32 val = *(u32 *)__va_arg(&ap, 1);
            if (type < 0x40 || type == 0x80 || type == 0x84) {
                synthFXSetCtrl14(h, type, (u16)val);
            } else {
                synthFXSetCtrl(h, type, (u8)val);
            }
        }
    }
    hwEnableIrq();
    return h;
}

s32 sndFXCheck(s32 arg0) {
    s32 vidGetInternalId();
    if ((u32) (vidGetInternalId() + 0x10000) != 0xFFFF) {
        return arg0;
    }
    return -1;
}

void sndVolume(s32 arg0, s32 arg1, s32 arg2) {
    extern void hwEnableIrq(void);
    extern void hwDisableIrq(void);
    extern void synthVolume(s32, s32, s32, s32, s32);
    hwDisableIrq();
    synthVolume(arg0, arg1, arg2, 0, -1);
    hwEnableIrq();
    return;
}

void sndMasterVolume(u8 arg0, u16 arg1, u8 arg2, u8 arg3) {
    extern void synthVolume(u8, u16, u8, s8, s32);
    extern void hwEnableIrq(void);
    extern void hwDisableIrq(void);
    hwDisableIrq();
    if (arg2) {
        synthVolume(arg0, arg1, 0x15, 0, -1);
    }
    if (arg3) {
        synthVolume(arg0, arg1, 0x16, 0, -1);
    }
    hwEnableIrq();
}

extern s8 lbl_801FFCE4;
extern s8 lbl_801FFCE5;
void hwDisableHRTF(void);
void sndOutputMode(s32 arg0) {
    switch (arg0) {
    case 0:
        lbl_801FFCE5 = 1;
        lbl_801FFCE4 = 0;
        hwDisableHRTF();
        return;
    case 1:
        lbl_801FFCE5 = 0;
        lbl_801FFCE4 = 0;
        hwDisableHRTF();
        return;
    case 2:
        lbl_801FFCE5 = 0;
        lbl_801FFCE4 = 1;
        hwDisableHRTF();
        return;
    }
}

extern s32 seqGetPrivateId(u32 arg0);
extern void hwSetAUXProcessingCallbacks(u8, u32, s32, u32, s32);
extern s32 lbl_801E222C[];
extern s32 lbl_801E224C[];
extern u8 lbl_801FFCCC[8];
extern u8 lbl_801FFCD0[8];
extern u8 lbl_801FFCD4[8];
extern u8 lbl_801FFCD8[8];
void sndSetAuxProcessingCallbacks(u8 arg0, u32 arg1, s32 arg2, u8 arg3, s32 arg4, u32 arg5, s32 arg6, u8 arg7, s32 arg8) {
    extern void hwEnableIrq(void);
    extern void hwDisableIrq(void);
    extern u32 lbl_801E223C[];
    extern u32 lbl_801E225C[];
    hwDisableIrq();
    if (arg1 != 0U) {
        lbl_801FFCD8[arg0] = arg3;
        if (arg3 != 0xFF) {
            lbl_801FFCD4[arg0] = seqGetPrivateId(arg4);
            lbl_801E223C[arg0] = arg1;
            lbl_801E222C[arg0] = arg2;
        }
    } else {
        lbl_801E223C[arg0] = 0;
        lbl_801FFCD8[arg0] = 0xFF;
    }
    if (arg5 != 0U) {
        lbl_801FFCD0[arg0] = arg7;
        if (arg7 != 0xFF) {
            lbl_801FFCCC[arg0] = seqGetPrivateId(arg8);
            lbl_801E225C[arg0] = arg5;
            lbl_801E224C[arg0] = arg6;
        }
    } else {
        lbl_801E225C[arg0] = 0;
        lbl_801FFCD0[arg0] = 0xFF;
    }
    hwSetAUXProcessingCallbacks(arg0, arg1, arg2, arg5, arg6);
    hwEnableIrq();
}

void hwActivateStudio(u8, s32, s32);
void synthActivateStudio(u8 arg0, s32 arg1, s32 arg2) {
    extern s32 lbl_801E223C[];
    extern s32 lbl_801E225C[];
    extern u8 lbl_801FFCC4[4][2];
    extern void hwDisableIrq(void);
    extern void hwEnableIrq(void);
    hwDisableIrq();
    lbl_801E223C[arg0] = 0;
    lbl_801E225C[arg0] = 0;
    lbl_801FFCD8[arg0] = 0xFF;
    lbl_801FFCD0[arg0] = 0xFF;
    lbl_801FFCC4[arg0][1] = 0;
    lbl_801FFCC4[arg0][0] = 0;
    hwEnableIrq();
    hwActivateStudio(arg0, arg1, arg2);
}

typedef struct {
    u8 pad[0x210];
    u8 cnt;
} T801E19D8;
extern T801E19D8 lbl_801E19D8;
extern char *lbl_801FFCE8;
void voiceKillSound(s32);
u32 hwIsActive(s32);
void hwOff(s32);
void hwDeactivateStudio(u8);
void synthDeactivateStudio(u8 arg0) {
    extern u32 lbl_801E223C[];
    extern u32 lbl_801E225C[];
    extern void hwDisableIrq(void);
    extern void hwEnableIrq(void);
    s32 off;
    u32 i;
    i = 0;
    off = 0;
    for (; i < lbl_801E19D8.cnt; i++) {
        char *p = lbl_801FFCE8 + off;
        if (arg0 == (u8)p[0x11F]) {
            if (*(u32 *)(p + 0xF4) + 0x10000 != 0xFFFF) {
                voiceKillSound(*(s32 *)(*(char **)(p + 0xF8) + 8));
            } else if (hwIsActive(i) != 0) {
                hwOff(i);
            }
        }
        off += 0x408;
    }
    hwDisableIrq();
    lbl_801E223C[arg0] = 0;
    lbl_801E225C[arg0] = 0;
    lbl_801FFCD8[arg0] = 0xFF;
    lbl_801FFCD0[arg0] = 0xFF;
    hwEnableIrq();
    hwDeactivateStudio(arg0);
}

void synthAddStudioInput(void) {
    M2C_UNK hwAddInput();
    hwAddInput();
}

void synthRemoveStudioInput(void) {
    M2C_UNK hwRemoveInput();
    hwRemoveInput();
}
