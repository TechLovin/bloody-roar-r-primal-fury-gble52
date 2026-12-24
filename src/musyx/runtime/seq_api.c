/* musyx/runtime/seq_api.c: 0x80124D70-0x80124ED0. MusyX, the sound library; file and function names from the public MusyX source (AxioDL/musyx), whose compiled code matches (docs/library_functions.tsv). */
#include "common.h"

void sndSeqSpeed(s32 arg0, s32 arg1) {
    M2C_UNK seqSpeed(s32, s32);
    M2C_UNK hwEnableIrq();
    M2C_UNK hwDisableIrq();
    hwDisableIrq();
    seqSpeed(arg0, arg1);
    hwEnableIrq();
}

void sndSeqContinue(s32 arg0) {
    M2C_UNK seqContinue(s32);
    M2C_UNK hwEnableIrq();
    M2C_UNK hwDisableIrq();
    hwDisableIrq();
    seqContinue(arg0);
    hwEnableIrq();
}

void sndSeqMute(s32 arg0, s32 arg1, s32 arg2) {
    M2C_UNK seqMute(s32, s32, s32);
    M2C_UNK hwEnableIrq();
    M2C_UNK hwDisableIrq();
    hwDisableIrq();
    seqMute(arg0, arg1, arg2);
    hwEnableIrq();
}

void sndSeqVolume(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    M2C_UNK seqVolume(s32, s32, s32, s32);
    M2C_UNK hwEnableIrq();
    M2C_UNK hwDisableIrq();
    hwDisableIrq();
    seqVolume(arg0, arg1, arg2, arg3);
    hwEnableIrq();
}

extern u16 lbl_801E1518[][16];
u16 seqGetMIDIPriority(u8 a, u8 b) {
    return lbl_801E1518[a][b];
}
