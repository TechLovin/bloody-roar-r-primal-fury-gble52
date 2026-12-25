/* 0x8008FAB4-0x80090D44. Original file name unknown; boundaries from constant pools. */
#include "common.h"

s32 fn_8008ED30(void);
typedef struct Unk911F8 { struct Unk911F8 *prev; struct Unk911F8 *next; s32 a; u32 flags; s32 (*cb)(void); } Unk911F8;
s32 fn_8008F5E8(s32, s32, s32, s32);
s32 fn_8008FAE8();
extern u32 lbl_801A8C34[];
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
extern u8 lbl_801A8D78[];
extern s16 lbl_801AA12C[];
void fn_8000709C(void);
void fn_800070DC(void);
u8 fn_80007108(void);
void fn_800072EC(void);
void fn_80007420(void);
void fn_80007564(void);
void fn_80008310(s32 a, s32 b);
void fn_80009DF8(void);
void fn_8000A300(void *arg0, s32 arg1, s8 arg2);
void fn_8000A33C(ObjA3 *o);
void fn_8008FAB4(void);
s32 fn_8000D294(void);
u32 fn_8000E92C(s32 arg0);
extern s16 lbl_801AA12C[];
s32 fn_8008ED30(void);
void fn_8008E5B0(void);
extern s32 fn_80091560(void);
extern s32 fn_800911F8(s32 arg0, Unk911F8 *arg1, u32 arg2, s32 (*arg3)(void));
s32 fn_8008ED30(void);
int fn_8008F00C(void);
extern s32 fn_80091560(void);
extern s32 fn_80091568(void);
extern s32 DVDGetDriveStatus(void);
s32 fn_8008F5E8(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void fn_8008FAB4(void) {
    if (fn_80091560() != 0U) {
        fn_80091568();
        fn_8000E92C(DVDGetDriveStatus());
    }
}

s32 fn_8008FAE8() {
    extern s32 fn_80007108();
    extern void fn_80007420(s32);
    extern void fn_8000709C(void);
    extern void fn_800072EC(void);
    extern void fn_800070DC(void);
    extern void fn_80007564(void);
    extern void fn_80008310(s32, s32);
    extern void fn_80009DF8(void);
    extern void fn_8000D294(s32);
    extern void fn_8008FBD0(void *, s32);
    extern void fn_800A3C58(s32, s32);
    extern void fn_800A3EA8(void);
    extern void HSD_GObj_RunProcs(void);
    struct { s32 w[7]; s32 a; s32 tail[10]; } s;
    s32 pad;

    pad = 0;
    s.a = 0;
    fn_800A3C58(0x100, 0);
    fn_80007420(0);
    fn_8000709C();
    *(s32 *)(lbl_801A8D78 + 0x4C) = 0;
    *(s32 *)(lbl_801A8D78 + 0x50) = 0;
    while (*(s32 *)(lbl_801A8D78 + 0x4C) >= 0) {
        *(s32 *)(lbl_801A8D78 + 0x3C) = fn_80007108();
        fn_8000D294(0);
        while (*(u32 *)(lbl_801A8D78 + 0x3C) != 0) {
            fn_80009DF8();
            fn_8008FBD0(&s, 0);
            fn_80008310(0, 5);
            HSD_GObj_RunProcs();
            fn_80008310(5, 0x19);
            *(s32 *)(lbl_801A8D78 + 0x3C) = *(s32 *)(lbl_801A8D78 + 0x3C) - 1;
        }
        fn_800072EC();
    }
    fn_800070DC();
    fn_80007564();
    fn_800A3EA8();
    return *(s32 *)(lbl_801A8D78 + 0x4C);
}

/* The sound test's menu object; fn_8008FBD0 runs it, fn_8008FD74 handles its items. */
typedef struct SoundMenu {
    u8 pad0[0x1C];
    s32 state;       /* 0x1C */
    s32 result;      /* 0x20 */
    s16 stereo;      /* 0x24 */
    s16 bgmPaused;   /* 0x26 */
    s16 bank;        /* 0x28 */
    s16 sound;       /* 0x2A */
    s16 revMode;     /* 0x2C */
    s16 revVol[3];   /* 0x2E */
    s16 bgm;         /* 0x34 */
    s16 unk36;       /* 0x36 */
    s16 unk38;       /* 0x38 */
    s16 masterVol;   /* 0x3A */
    s16 bgmVol;      /* 0x3C */
    s16 seVol;       /* 0x3E */
    s16 unk40;       /* 0x40 */
    s16 movieVol;    /* 0x42 */
    s16 group;       /* 0x44 */
    s16 loadedBanks; /* 0x46 */
} SoundMenu;
s32 fn_8008FD74(SoundMenu *menu, u16 msg);

s32 fn_8000DE60(void *arg0, s32 flags);
s32 fn_8000E338(s32 arg0);
s32 fn_8008ECA8(s32 arg0, s32 arg1, s32 arg2);

/* Load a sound bank from a pack file and count it as loaded. */
static inline void loadBank(SoundMenu *menu, char *name, s32 bankNo, s32 kind) {
    s32 file = fn_8000DE60(name, 0);

    menu->group = fn_8008ECA8(bankNo, kind, 0);
    menu->loadedBanks++;
    fn_8000E338(file);
}


extern s32 lbl_801FEEE0;

static inline void setMovieVolume(s32 volume) {
    lbl_801FEEE0 = volume;
}

s32 fn_8008FBD0(u8 *arg0, u32 arg1) {
    if (arg1 != 0) {
        return 0;
    }
    switch (*(s32 *)(arg0 + 0x1C)) {
    case 0:
        *(s32 *)(arg0 + 0x20) = 0;
        fn_8008F00C();
        fn_8000A300(arg0, (s32)fn_8008FD74, 0xE);
        *(s16 *)(arg0 + 0x24) = 0;
        *(s16 *)(arg0 + 0x26) = 0;
        *(s16 *)(arg0 + 0x28) = 0;
        *(s16 *)(arg0 + 0x2A) = 0;
        *(s16 *)(arg0 + 0x2C) = 0;
        *(s16 *)(arg0 + 0x2E) = 0x40;
        *(s16 *)(arg0 + 0x30) = 0x40;
        *(s16 *)(arg0 + 0x32) = 0x40;
        *(s16 *)(arg0 + 0x34) = 0;
        *(s16 *)(arg0 + 0x36) = 0;
        *(s16 *)(arg0 + 0x38) = 0;
        *(s16 *)(arg0 + 0x3A) = lbl_801AA12C[4];
        *(s16 *)(arg0 + 0x3C) = lbl_801AA12C[6];
        *(s16 *)(arg0 + 0x3E) = lbl_801AA12C[5];
        *(s16 *)(arg0 + 0x44) = 0;
        *(s16 *)(arg0 + 0x46) = 0;
        *(s16 *)(arg0 + 0x42) = lbl_801FEEE0;
        *(s32 *)(arg0 + 0x1C) = *(s32 *)(arg0 + 0x1C) + 1;
        break;
    case 1:
        if (lbl_801A8C34[10] & 0x1000) {
            fn_8008F5E8(0x300, 6, 0x7F00, 0);
            *(s32 *)(arg0 + 0x1C) = 0xF0;
            *(s32 *)(arg0 + 0x20) = 0;
        }
        fn_8000A33C((ObjA3 *)arg0);
        break;
    case 0xF0:
        fn_8008E5B0();
        while (*(s16 *)(arg0 + 0x46)) {
            (*(s16 *)(arg0 + 0x46))--;
            fn_8008ED30();
        }
        lbl_801AA12C[4] = *(s16 *)(arg0 + 0x3A);
        lbl_801AA12C[6] = *(s16 *)(arg0 + 0x3C);
        lbl_801AA12C[5] = *(s16 *)(arg0 + 0x3E);
        *(s32 *)(arg0 + 0x1C) = -1;
        *(s32 *)(lbl_801A8D78 + 0x5C) = *(s32 *)(arg0 + 0x20);
        *(s32 *)(lbl_801A8D78 + 0x4C) = -1;
        break;
    }
    return 0;
}

extern s32 fn_80008924(const char *fmt, ...);
extern s32 fn_8000A720(s16 *arg0, s16 arg1, s16 arg2, s32 arg3);
extern s32 fn_8000DE60(void *arg0, s32 flags);
extern s32 fn_8000E338(s32 arg0);
extern void fn_8008E5C0(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
extern int fn_8008E740(int v);
extern int fn_8008E7AC(int v);
extern void fn_8008E818(s32 arg0);
extern s32 fn_8008ECA8(s32 arg0, s32 arg1, s32 arg2);
extern s32 fn_8008F05C(void);
extern s32 fn_8008F084(void);
extern s32 fn_8008F0AC(void);
s32 fn_8008FD74(SoundMenu *menu, u16 msg) {
    switch (msg) {
    case 0x100:
        fn_80008924("    SOUND MENU\n\n");
        break;
    case 0x1FF:
        break;
    case 1:
        break;
    case 0x101:
        fn_80008924("MST  VOL   %d\n", menu->masterVol);
        break;
    case 2:
        if (fn_8000A720(&menu->bgmVol, 0, 100, 1)) {
            fn_8008E740(menu->bgmVol);
        }
        break;
    case 0x102:
        fn_80008924("BGM  VOL   %d\n", menu->bgmVol);
        break;
    case 3:
        if (fn_8000A720(&menu->seVol, 0, 100, 1)) {
            fn_8008E7AC(menu->seVol);
        }
        break;
    case 0x103:
        fn_80008924("SE   VOL   %d\n", menu->seVol);
        break;
    case 4:
        if (fn_8000A720(&menu->stereo, 0, 1, 1)) {
            fn_8008E818(menu->stereo);
        }
        break;
    case 0x104:
        fn_80008924("STEREO     %d\n", menu->stereo);
        break;
    case 5:
        fn_8000A720(&menu->bgm, 0, 0xFF, 1);
        if (lbl_801A8C34[10] & 0x100) {
            fn_8008F5E8(0x203, menu->bgm, 0, 0);
            fn_8008F5E8(0x200, menu->bgm, 0, 0);
            menu->bgmPaused = 0;
        }
        if (lbl_801A8C34[10] & 0x200) {
            fn_8008F00C();
            menu->bgmPaused = 0;
        }
        break;
    case 0x105:
        fn_80008924("BGM  PLAY  %02X\n", menu->bgm);
        break;
    case 6:
        if (lbl_801A8C34[10] & 0x100) {
            switch (menu->bgmPaused) {
            case 0:
                menu->bgmPaused = 1;
                fn_8008F05C();
                break;
            case 1:
                menu->bgmPaused = 0;
                fn_8008F084();
                break;
            }
        }
        break;
    case 0x106:
        switch (menu->bgmPaused) {
        case 0:
            fn_80008924("BGM  PAUSE\n");
            break;
        case 1:
            fn_80008924("BGM  CONTINUE\n");
            break;
        }
        break;
    case 7:
        if (lbl_801A8C34[10] & 0x100) {
            fn_8008F0AC();
        }
        break;
    case 0x107:
        fn_80008924("BGM  FADE  OUT\n");
        break;
    case 8:
        fn_8000A720(&menu->bank, 0, 30, 0);
        if (lbl_801A8C34[10] & 0x100) {
            while (menu->loadedBanks) {
                menu->loadedBanks--;
                fn_8008ED30();
            }
            switch (menu->bank) {
            case 0: menu->group = 0; break;
            case 1: loadBank(menu, "fpack/game3000.fpk", 0, 1); break;
            case 2: loadBank(menu, "fpack/game3001.fpk", 0, 5); break;
            case 3: break;
            case 4: break;
            case 5: loadBank(menu, "fpack/stg/0010000.fpk", 1, 4); break;
            case 6: loadBank(menu, "fpack/stg/0020000.fpk", 2, 4); break;
            case 7: loadBank(menu, "fpack/stg/0030000.fpk", 3, 4); break;
            case 8: loadBank(menu, "fpack/stg/0040000.fpk", 4, 4); break;
            case 9: loadBank(menu, "fpack/stg/0050000.fpk", 5, 4); break;
            case 10: loadBank(menu, "fpack/stg/0060000.fpk", 6, 4); break;
            case 11: loadBank(menu, "fpack/stg/0070000.fpk", 7, 4); break;
            case 12: loadBank(menu, "fpack/stg/0080000.fpk", 8, 4); break;
            case 13: loadBank(menu, "fpack/stg/0090000.fpk", 9, 4); break;
            case 14: loadBank(menu, "fpack/chr/ali3000.fpk", 1, 2); break;
            case 15: loadBank(menu, "fpack/chr/bak3000.fpk", 2, 2); break;
            case 16: loadBank(menu, "fpack/chr/bus3000.fpk", 3, 2); break;
            case 17: loadBank(menu, "fpack/chr/gad3000.fpk", 6, 2); break;
            case 18: loadBank(menu, "fpack/chr/jen3000.fpk", 8, 2); break;
            case 19: loadBank(menu, "fpack/chr/lon3000.fpk", 10, 2); break;
            case 20: loadBank(menu, "fpack/chr/mar3000.fpk", 11, 2); break;
            case 21: loadBank(menu, "fpack/chr/she3000.fpk", 12, 2); break;
            case 22: loadBank(menu, "fpack/chr/yug3000.fpk", 17, 2); break;
            case 23: loadBank(menu, "fpack/chr/xio3000.fpk", 16, 2); break;
            case 24: loadBank(menu, "fpack/chr/stu3000.fpk", 13, 2); break;
            case 25: loadBank(menu, "fpack/chr/uli3000.fpk", 14, 2); break;
            case 26: loadBank(menu, "fpack/chr/koh3000.fpk", 9, 2); break;
            case 27: loadBank(menu, "fpack/chr/ura3000.fpk", 15, 2); break;
            case 28: loadBank(menu, "fpack/chr/gan3000.fpk", 7, 2); break;
            case 29: loadBank(menu, "fpack/chr/chr3000.fpk", 4, 2); break;
            case 30: loadBank(menu, "fpack/chr/fan3000.fpk", 5, 2); break;
            }
        }
        break;
    case 0x108:
        fn_80008924("SE   MODE  ");
        switch (menu->bank) {
        case 0: fn_80008924("[CMN     ]\n"); break;
        case 1: fn_80008924("[GAME    ]\n"); break;
        case 2: fn_80008924("[VOICE   ]\n"); break;
        case 3: fn_80008924("[--------]\n"); break;
        case 4: fn_80008924("[--------]\n"); break;
        case 5: fn_80008924("[STG01   ]\n"); break;
        case 6: fn_80008924("[STG02   ]\n"); break;
        case 7: fn_80008924("[STG03   ]\n"); break;
        case 8: fn_80008924("[STG04   ]\n"); break;
        case 9: fn_80008924("[STG05   ]\n"); break;
        case 10: fn_80008924("[STG06   ]\n"); break;
        case 11: fn_80008924("[STG07   ]\n"); break;
        case 12: fn_80008924("[STG08   ]\n"); break;
        case 13: fn_80008924("[STG09   ]\n"); break;
        case 14: fn_80008924("[ALI00   ]\n"); break;
        case 15: fn_80008924("[BAK00   ]\n"); break;
        case 16: fn_80008924("[BUS00   ]\n"); break;
        case 17: fn_80008924("[GAD00   ]\n"); break;
        case 18: fn_80008924("[JEN00   ]\n"); break;
        case 19: fn_80008924("[LON00   ]\n"); break;
        case 20: fn_80008924("[MAR00   ]\n"); break;
        case 21: fn_80008924("[SHE00   ]\n"); break;
        case 22: fn_80008924("[YUG00   ]\n"); break;
        case 23: fn_80008924("[XIO00   ]\n"); break;
        case 24: fn_80008924("[STU00   ]\n"); break;
        case 25: fn_80008924("[ULI00   ]\n"); break;
        case 26: fn_80008924("[KOH00   ]\n"); break;
        case 27: fn_80008924("[URA00   ]\n"); break;
        case 28: fn_80008924("[GAN00   ]\n"); break;
        case 29: fn_80008924("[CHR00   ]\n"); break;
        case 30: fn_80008924("[FAN00   ]\n"); break;
        }
        break;
    case 9:
        fn_8000A720(&menu->sound, 0, 0xFF, 0);
        if (lbl_801A8C34[8] & 0x100) {
            fn_8008F5E8(0x308, menu->sound + (menu->group << 8), 0x7F00, 0);
        }
        if (lbl_801A8C34[10] & 0x200) {
            fn_8008F5E8(0x303, menu->sound + (menu->group << 8), 0x7F00, 0);
        }
        break;
    case 0x109:
        fn_80008924("SE   PLAY  BANK%d %d(%02X)\n", menu->group, menu->sound, menu->sound);
        break;
    case 10:
        fn_8000A720(&menu->sound, 0, 0xFF, 0);
        if (lbl_801A8C34[10] & 0x100) {
            fn_8008F5E8(0x306, menu->sound + (menu->group << 8), 0x7F00, 0);
        }
        if (lbl_801A8C34[11] & 0x100) {
            fn_8008F5E8(0x307, menu->sound + (menu->group << 8), 0x7F00, 0);
        }
        if (lbl_801A8C34[10] & 0x200) {
            fn_8008F5E8(0x303, -1, 0x7F00, 0);
        }
        break;
    case 0x10A:
        fn_80008924("SE   KEYON BANK%d %d(%02X)\n", menu->group, menu->sound, menu->sound);
        break;
    case 11:
        if (fn_8000A720(&menu->revMode, 0, 4, 1)) {
            fn_8008E5C0(menu->revMode, menu->revVol[0], menu->revVol[1], menu->revVol[2]);
        }
        break;
    case 0x10B:
        fn_80008924("REV. MODE  ");
        switch (menu->revMode) {
        case 0: fn_80008924("OFF\n"); break;
        case 1: fn_80008924("small\n"); break;
        case 2: fn_80008924("mid1\n"); break;
        case 3: fn_80008924("mid2\n"); break;
        case 4: fn_80008924("long\n"); break;
        }
        break;
    case 12:
        if (fn_8000A720(&menu->revVol[0], 0, 0x7F, 1)) {
            fn_8008E5C0(menu->revMode, menu->revVol[0], menu->revVol[1], menu->revVol[2]);
        }
        break;
    case 0x10C:
        fn_80008924("REV. VOL_A %d\n", menu->revVol[0]);
        break;
    case 13:
        if (fn_8000A720(&menu->revVol[1], 0, 0x7F, 1)) {
            fn_8008E5C0(menu->revMode, menu->revVol[0], menu->revVol[1], menu->revVol[2]);
        }
        break;
    case 0x10D:
        fn_80008924("REV. VOL_B %d\n", menu->revVol[1]);
        break;
    case 14:
        if (fn_8000A720(&menu->movieVol, 0, 200, 1)) {
            setMovieVolume(menu->movieVol);
        }
        break;
    case 0x10E:
        fn_80008924("MOVIE VOL  %d\n", menu->movieVol);
        break;
    default:
        return 1;
    }
    return 0;
}

