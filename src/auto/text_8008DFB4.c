/* 0x8008DFB4-0x8008FAB4. Original file name unknown; boundaries from constant pools. */
#include "common.h"

s32 fn_8008ED30(void);
void fn_8008E238(s32 arg0);
void fn_8008E818(s32 arg0);
typedef struct Node161 { struct Node161 *next; s32 id; u16 key; } Node161;
extern s32 lbl_801FF634;
s32 sndFXStartPara(s32, ...);
void fn_8014D92C(void *);
typedef struct Unk911F8 { struct Unk911F8 *prev; struct Unk911F8 *next; s32 a; u32 flags; s32 (*cb)(void); } Unk911F8;
s32 fn_8008F5E8(s32, s32, s32, s32);
extern s32 lbl_801FF610;
void fn_8008F7F0(void);
s32 fn_8008E274(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
s32 fn_8008F5B4(s32 arg0);
extern s32 fn_8008E470();
extern char lbl_801A8760[];
extern s16 lbl_801AA12C[];
void fn_800077F8();
s32 fn_8008F05C(void);
s32 fn_8008F084(void);
s32 fn_8000BB98(s32 arg0);
s32 fn_8000BE30(char *arg0);
void fn_8000C85C(s32 arg0, s32 arg1);
extern s32 fn_8000BB98(s32);
extern void fn_800077F8(void *, s32);
extern s16 lbl_801AA12C[];
s32 fn_8008F5C0(s32 arg0);
s32 fn_8008F5D4(s32 arg0);
s32 sprintf(char *s, const char *fmt, ...);
void fn_80036D40(char *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, char *arg5);
void fn_8008E818(s32 arg0);
int fn_8008E740(int v);
int fn_8008E7AC(int v);
s32 fn_8008ECA8(s32 arg0, s32 arg1, s32 arg2);
s32 fn_8008ED30(void);
s32 fn_8008DFB4(s32 arg0, s32 arg1) {
    extern char lbl_801A8760[];
    extern char lbl_801FEA40[8], lbl_801FEA48[8], lbl_801FEA50[8], lbl_801FEA58[8];
    extern s32 *lbl_801FF63C;
    extern s32 lbl_801FF640, lbl_801FF644;
    s32 a, b, c, d;
    s32 *node;
    s32 r27;
    char sp20[200];
    char pad[16];

    lbl_801FF640 += 1;
    lbl_801FF644 += 1;
    sprintf(sp20, lbl_801FEA40, arg0);
    a = fn_8000BE30(sp20);
    if (a == 0) {
        return 0;
    }
    sprintf(sp20, lbl_801FEA48, arg0);
    b = fn_8000BE30(sp20);
    if (b == 0) {
        return 0;
    }
    sprintf(sp20, lbl_801FEA50, arg0);
    c = fn_8000BE30(sp20);
    if (c == 0) {
        return 0;
    }
    sprintf(sp20, lbl_801FEA58, arg0);
    d = fn_8000BB98((s32)sp20);
    if (d == 0) {
        return 0;
    }
    r27 = sndPushGroup(b, arg1, d, c, a);
    fn_800077F8(lbl_801A8760, d);
    node = (s32 *)HSD_AudioMalloc(0x10);
    node[1] = a;
    node[2] = b;
    node[3] = c;
    node[0] = (s32)lbl_801FF63C;
    lbl_801FF63C = node;
    return r27;
}

extern Node161 **lbl_801FFFC4;
extern Node161 *lbl_801FFFC0;
s32 sndFXCheck(s32);
void fn_8008E0FC(void) {
    Node161 *n = *lbl_801FFFC4;
    while (n != NULL) {
        Node161 *next = n->next;
        if ((u32)(sndFXCheck(n->id) + 0x10000) == 0xffff) {
            Node161 **pp = lbl_801FFFC4;
            while (*pp != NULL) {
                if (*pp == n) {
                    *pp = n->next;
                    n->next = lbl_801FFFC0;
                    lbl_801FFFC0 = n;
                    break;
                }
                pp = (Node161 **)*pp;
            }
        }
        n = next;
    }
}

void fn_8008E190(s32 arg0) {
    s32 r = sndFXStartPara(arg0 + 0x80, 0xFF, 0x40, 0, 2, 0x5B, lbl_801FF634, 0x5D, 0);
    if (lbl_801FFFC0 != NULL || (fn_8008E0FC(), lbl_801FFFC0 != NULL)) {
        Node161 *t = lbl_801FFFC0;
        lbl_801FFFC0 = t->next;
        t->id = r;
        t->key = arg0;
        t->next = *lbl_801FFFC4;
        *lbl_801FFFC4 = t;
    }
}

void fn_8008E238(s32 arg0) {
    if (arg0 < 0) {
        fn_8014D92C(NULL);
        return;
    }
    fn_8014D92C(fn_8008E190);
}

s32 fn_8008E274(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    extern void ARInit(void *, s32);
    extern void ARQInit(void);
    extern void AIInit(s32);
    extern s32 ARAlloc(s32);
    extern void fn_80161768(s32, s32, s32, s32);
    extern s32 fn_8008E870(void);
    extern void fn_8008F7F0(void);
    extern void fn_80091180(void);
    extern int fn_8008E740(int);
    extern int fn_8008E7AC(int);
    extern char lbl_801ACE50[];
    extern u8 lbl_801ACD50[0x100];
    extern s32 lbl_801FF614, lbl_801FF618, lbl_801FF61C, lbl_801FF620;
    extern s32 lbl_801FF628, lbl_801FF62C, lbl_801FF630;
    u32 i;

    if (arg3 == 0) {
        ARInit(lbl_801ACE50, 8);
        ARQInit();
        AIInit(0);
        ARAlloc(0x500000);
        {
            s32 base = ARAlloc(0x100000);
            fn_8000C85C(base, 0x1000000 - base);
        }
    }
    fn_80161768(0x20, 0, 0x20, 0x500000);
    fn_80091180();
    lbl_801FF618 = 0;
    lbl_801FF61C = 0;
    lbl_801FF620 = -1;
    lbl_801FF628 = 0;
    lbl_801FF62C = 0x2000;
    lbl_801FF630 = 0;
    lbl_801FF614 = 0;
    fn_8008E740(arg1);
    fn_8008E7AC(arg2);
    fn_8008E870();
    fn_8008F7F0();
    fn_8014D92C(fn_8008E190);
    for (i = 0; i < 0x100; i++) {
        lbl_801ACD50[i] = 0;
    }
    return 0;
}

s32 fn_8008E470(void) {
    M2C_UNK fn_8008E4C8();
    M2C_UNK fn_8008E870();
    M2C_UNK fn_8008ECA8(M2C_UNK, M2C_UNK, M2C_UNK);
    fn_8008E870();
    fn_8008ECA8(0, 0, 0);
    fn_8008ECA8(0, 1, 0);
    fn_8008ECA8(0, 5, 0);
    fn_8008E4C8();
    return 0;
}

extern char lbl_801AC908[];
extern f32 lbl_80200E70;
extern f32 lbl_80200E74;
extern f32 lbl_80200E78;
extern f32 lbl_80200E7C;
extern f32 lbl_80200E80;
extern f32 lbl_80200E84;
extern void sndAuxCallbackPrepareReverbHI(void *);
extern void sndAuxCallbackPrepareDelay(void *);
extern void sndAuxCallbackReverbHI(void);
extern void sndAuxCallbackDelay(void);
extern void sndSetAuxProcessingCallbacks(s32, void *, void *, s32, s32, void *, void *, s32, s32);
extern void fn_80091570(u8, u8);
extern void fn_80161BF8(u8, s32);
void fn_8008E4C8(void) {
    extern s32 lbl_801FF638;
    char *p = lbl_801AC908;
    lbl_801FF634 = 0;
    lbl_801FF638 = 0;
    *(u8 *)(p + 0x72C) = 0;
    *(f32 *)(p + 0x738) = lbl_80200E70;
    *(f32 *)(p + 0x740) = lbl_80200E74;
    *(f32 *)(p + 0x73C) = lbl_80200E78;
    *(f32 *)(p + 0x730) = lbl_80200E7C;
    *(f32 *)(p + 0x744) = lbl_80200E80;
    *(f32 *)(p + 0x734) = lbl_80200E84;
    *(s32 *)(p + 0x974) = 0xFA;
    *(s32 *)(p + 0x978) = 0xFA;
    *(s32 *)(p + 0x97C) = 0xA;
    *(s32 *)(p + 0x980) = 0x2D;
    *(s32 *)(p + 0x984) = 0x2D;
    *(s32 *)(p + 0x988) = 0;
    *(s32 *)(p + 0x98C) = 0x1E;
    *(s32 *)(p + 0x990) = 0x1E;
    *(s32 *)(p + 0x994) = 0;
    sndAuxCallbackPrepareReverbHI(p + 0x568);
    sndAuxCallbackPrepareDelay(p + 0x938);
    sndSetAuxProcessingCallbacks(0, sndAuxCallbackReverbHI, p + 0x568, 0xFF, 0, sndAuxCallbackDelay, p + 0x938, 0xFF, 0);
}

void fn_8008E5B0(void) {
    extern s32 lbl_801FF634;
    extern s32 lbl_801FF638;
    lbl_801FF634 = 0;
    lbl_801FF638 = 0;
}

extern f32 lbl_80200E88;
extern f32 lbl_80200E8C;
extern f32 lbl_80200E90;
extern f32 lbl_80200E94;
extern f32 lbl_80200E98;
extern f32 lbl_80200E9C;
extern f32 lbl_80200EA0;
extern f32 lbl_80200EA4;
extern f32 lbl_80200EA8;
extern void sndAuxCallbackUpdateSettingsReverbHI(void *);
void fn_8008E5C0(s32 arg0, s32 arg1, s32 arg2) {
    extern s32 lbl_801FF638;
    char *p = lbl_801AC908;
    f32 t;
    switch (arg0) {
    case 0:
    default:
        lbl_801FF634 = 0;
        lbl_801FF638 = 0;
        return;
    case 1:
        *(f32 *)(p + 0x738) = lbl_80200E88;
        *(f32 *)(p + 0x740) = lbl_80200E8C;
        *(f32 *)(p + 0x73C) = lbl_80200E90;
        *(f32 *)(p + 0x730) = lbl_80200E94;
        *(f32 *)(p + 0x744) = lbl_80200E98;
        *(f32 *)(p + 0x734) = lbl_80200E9C;
        break;
    case 2:
        t = lbl_80200E84;
        *(f32 *)(p + 0x738) = t;
        *(f32 *)(p + 0x740) = lbl_80200E8C;
        *(f32 *)(p + 0x73C) = t;
        t = lbl_80200E9C;
        *(f32 *)(p + 0x730) = t;
        *(f32 *)(p + 0x744) = lbl_80200EA0;
        *(f32 *)(p + 0x734) = t;
        break;
    case 3:
        t = lbl_80200E9C;
        *(f32 *)(p + 0x738) = t;
        *(f32 *)(p + 0x740) = lbl_80200EA4;
        *(f32 *)(p + 0x73C) = t;
        *(f32 *)(p + 0x730) = t;
        *(f32 *)(p + 0x744) = lbl_80200E80;
        *(f32 *)(p + 0x734) = lbl_80200EA8;
        break;
    case 4:
        t = lbl_80200E9C;
        *(f32 *)(p + 0x738) = t;
        *(f32 *)(p + 0x740) = lbl_80200E8C;
        *(f32 *)(p + 0x73C) = lbl_80200E84;
        *(f32 *)(p + 0x730) = lbl_80200E94;
        *(f32 *)(p + 0x744) = lbl_80200E98;
        *(f32 *)(p + 0x734) = t;
        break;
    }
    *(s32 *)(p + 0x974) = 0xAA;
    *(s32 *)(p + 0x978) = 0xB9;
    *(s32 *)(p + 0x97C) = 0xBE;
    *(s32 *)(p + 0x980) = 0x41;
    *(s32 *)(p + 0x984) = 0x3C;
    *(s32 *)(p + 0x988) = 0x3C;
    *(s32 *)(p + 0x98C) = 0x46;
    *(s32 *)(p + 0x990) = 0x46;
    *(s32 *)(p + 0x994) = 0x28;
    sndAuxCallbackUpdateSettingsReverbHI(p + 0x568);
    lbl_801FF634 = arg1;
    lbl_801FF638 = arg2;
}

int fn_8008E740(int v) {
    if (v < 0) {
        v = lbl_801AA12C[6];
    }
    v = (((v * 0x64) / 100) * 0x78) / 100;
    fn_80091570((u8)v, (u8)v);
}

extern void fn_80161BF8(u8, s32);
int fn_8008E7AC(int v) {
    if (v < 0) {
        v = lbl_801AA12C[5];
    }
    v = (((v * 0x64) / 100) * 0x7A) / 100;
    fn_80161BF8((u8)v, 0);
}

void fn_8008E818(s32 arg0) {
    M2C_UNK OSSetSoundMode(M2C_UNK);
    M2C_UNK sndOutputMode(M2C_UNK);
    switch (arg0) {                                 /* irregular */
    case 0:
        sndOutputMode(0);
        OSSetSoundMode(0);
        return;
    case 1:
        sndOutputMode(1);
        OSSetSoundMode(1);
        return;
    }
}

s32 fn_8008E870(void) {
    s32 *p = (s32 *)lbl_801AC908;
    p[0x430 / 4] = -1;
    p[0x434 / 4] = -1;
    p[0x438 / 4] = -1;
    p[0x43C / 4] = -1;
    p[0x440 / 4] = -1;
    p[0x444 / 4] = -1;
    p[0x418 / 4] = 0;
    p[0x41C / 4] = 0;
    p[0x420 / 4] = 0;
    p[0x424 / 4] = 0;
    p[0x428 / 4] = 0;
    p[0x42C / 4] = 0;
    return 0;
}

s32 fn_8008E8B8(void *arg0, s32 arg1, s32 arg2) {
    extern void fn_80036D40(void *, s32, s32, s32, s32, void *);
    extern char lbl_801AC908[];
    extern s32 lbl_801FF648;
    extern char lbl_801FEA60;
    char *p = lbl_801AC908;
    s32 i4 = arg2 * 4;
    s32 off = 0;
    lbl_801FF648 = -1;
    *(s32 *)(p + 0x430 + i4) = arg1;
    switch (arg2) {
    case 0:
        switch (arg1) {
        case 0:
            lbl_801FF648 = 0;
            off = 0;
            fn_80036D40(arg0, 0, 0, 0x1e, 0, &lbl_801FEA60);
            break;
        }
        break;
    case 5:
        lbl_801FF648 = 1;
        off = 0x10;
        fn_80036D40(arg0, 4, 0, 0x1e, 1, &lbl_801FEA60);
        break;
    case 1:
        switch (arg1) {
        case 0:
            lbl_801FF648 = 2;
            off = 0xc0;
            fn_80036D40(arg0, 4, 0, 0x1e, 0, &lbl_801FEA60);
            break;
        }
        break;
    case 4: {
        s32 x;
        switch (arg1) {
        case 1: lbl_801FF648 = 0x14; off = 0x980; x = 1; break;
        case 2: lbl_801FF648 = 0x15; off = 0x9a0; x = 2; break;
        case 3: lbl_801FF648 = 0x16; off = 0x9c0; x = 3; break;
        case 4: lbl_801FF648 = 0x17; off = 0x9e0; x = 4; break;
        case 5: lbl_801FF648 = 0x18; off = 0xa00; x = 5; break;
        case 6: lbl_801FF648 = 0x19; off = 0xa20; x = 6; break;
        case 7: lbl_801FF648 = 0x1a; off = 0xa40; x = 7; break;
        case 8: lbl_801FF648 = 0x1b; off = 0xa60; x = 8; break;
        case 9: lbl_801FF648 = 0x1c; off = 0xa80; x = 9; break;
        case 10: lbl_801FF648 = 0x1c; off = 0xa80; x = 10; break;
        case 0:
        default: lbl_801FF648 = 0x1c; off = 0xa80; x = 9; break;
        }
        fn_80036D40(arg0, 2, x, 0x1e, 0, &lbl_801FEA60);
        break;
    }
    case 2:
    case 3: {
        s32 x;
        switch (arg1) {
        case 11: lbl_801FF648 = 3; off = 0x100; x = 0xb; break;
        case 16: lbl_801FF648 = 4; off = 0x180; x = 0x10; break;
        case 17: lbl_801FF648 = 5; off = 0x200; x = 0x11; break;
        case 13: lbl_801FF648 = 6; off = 0x280; x = 0xd; break;
        case 8: lbl_801FF648 = 7; off = 0x300; x = 8; break;
        case 14: lbl_801FF648 = 8; off = 0x380; x = 0xe; break;
        case 10: lbl_801FF648 = 9; off = 0x400; x = 0xa; break;
        case 12: lbl_801FF648 = 10; off = 0x480; x = 0xc; break;
        case 3: lbl_801FF648 = 11; off = 0x500; x = 3; break;
        case 1: lbl_801FF648 = 12; off = 0x580; x = 1; break;
        case 2: lbl_801FF648 = 13; off = 0x600; x = 2; break;
        case 6: lbl_801FF648 = 14; off = 0x680; x = 6; break;
        case 7: lbl_801FF648 = 15; off = 0x700; x = 7; break;
        case 4: lbl_801FF648 = 16; off = 0x780; x = 4; break;
        case 9: lbl_801FF648 = 17; off = 0x800; x = 9; break;
        case 15: lbl_801FF648 = 18; off = 0x880; x = 0xf; break;
        case 5: lbl_801FF648 = 19; off = 0x900; x = 5; break;
        case 0:
        default: lbl_801FF648 = 7; off = 0x300; x = 0x11; break;
        }
        fn_80036D40(arg0, 1, x, 0x1e, 0, &lbl_801FEA60);
        break;
    }
    }
    if (arg2 == 3) {
        off += 0x40;
    }
    ((s32 *)(p + 0x418))[arg2] = off;
    (p + 0x448)[lbl_801FF648] = 1;
    return 1;
}

s32 fn_8008ECA8(s32 arg0, s32 arg1, s32 arg2) {
    s32 fn_8008DFB4(void *, u16);
    s32 fn_8008E8B8(void *, s32, s32, s32);
    extern s32 lbl_801FF630;
    extern s32 lbl_801FF648;
    char sp14[0x100];
    s32 temp_r3;

    temp_r3 = fn_8008E8B8(&sp14, arg0, arg1, arg2);
    if (temp_r3 < 0) {
        return arg1;
    }
    if (temp_r3 == 0) {
        return -1;
    }
    if (fn_8008DFB4(&sp14, (u16) lbl_801FF648) == 0) {
        return 0;
    }
    lbl_801FF630 += 1;
    return arg1;
}

extern s32 sndPopGroup(s32);
extern void HSD_AudioFree(void *);
extern s32 lbl_801FF630;
extern void **lbl_801FF63C;
extern s32 lbl_801FF640;
extern void fn_80091314(s32);
extern void fn_80091378(s32);
extern s32 fn_80091380(s32);
extern s32 fn_80091560(void);
extern s32 fn_800911F8(s32 arg0, Unk911F8 *arg1, u32 arg2, s32 (*arg3)(void));
s32 fn_8008ED30(void) {
    extern s32 sndPopGroup(s32);
    extern void HSD_AudioFree(void *);
    extern s32 lbl_801FF630;
    extern void **lbl_801FF63C;
    extern s32 lbl_801FF640;
    void **p;
    s32 r;
    s32 pad[4];
    if (lbl_801FF630 <= 1) {
        return 1;
    }
    r = sndPopGroup(lbl_801FF640--);
    p = lbl_801FF63C;
    HSD_AudioFree(p[1]);
    HSD_AudioFree(p[2]);
    HSD_AudioFree(p[3]);
    lbl_801FF63C = (void **)p[0];
    HSD_AudioFree(p);
    lbl_801FF630 = lbl_801FF630 - 1;
    return r;
}

s32 fn_8008EDC0(u32 arg0) {
    extern char lbl_801FEA64[4], lbl_801FEA68[4], lbl_801FEA6C[4], lbl_801FEA70[4], lbl_801FEA74[4], lbl_801FEA78[4];
    extern char lbl_801FEA7C[4], lbl_801FEA80[4], lbl_801FEA84[4], lbl_801FEA88[4], lbl_801FEA8C[4], lbl_801FEA90[4];
    extern char lbl_801FEA94[4], lbl_801FEA98[4], lbl_801FEA9C[4], lbl_801FEAA0[4], lbl_801FEAA4[4], lbl_801FEAA8[4];
    extern char lbl_801FEAAC[4], lbl_801FEAB0[4], lbl_801FEAB4[4], lbl_801FEAB8[4], lbl_801FEABC[4], lbl_801FEAC0[4];
    extern char lbl_801886EC[];
    extern Unk911F8 lbl_801AD2A0[];
    extern s32 lbl_801FF618, lbl_801FF61C, lbl_801FF620, lbl_801FF624;
    extern s32 sprintf(char *s, const char *fmt, ...);
    char buf[0xFC];
    char pad[4];
    char *name = NULL;

    if ((u32)fn_80091560() == 3U) {
        return 0;
    }
    if ((u32)fn_80091560() != 0U) {
        fn_80091314(0);
        return 0;
    }
    lbl_801FF620 = arg0;
    lbl_801FF624 = 0;
    lbl_801FF618 = 0;
    lbl_801FF61C = 0;
    switch (arg0) {
    case 0: lbl_801FF624 = 0; name = lbl_801FEA64; break;
    case 1: lbl_801FF624 = 1; name = lbl_801FEA68; break;
    case 2: lbl_801FF624 = 1; name = lbl_801FEA6C; break;
    case 3: lbl_801FF624 = 1; name = lbl_801FEA70; break;
    case 4: lbl_801FF624 = 1; name = lbl_801FEA74; break;
    case 5: lbl_801FF624 = 1; name = lbl_801FEA78; break;
    case 6: lbl_801FF624 = 1; name = lbl_801FEA7C; break;
    case 7: lbl_801FF624 = 1; name = lbl_801FEA80; break;
    case 8: lbl_801FF624 = 1; name = lbl_801FEA84; break;
    case 9: lbl_801FF624 = 1; name = lbl_801FEA88; break;
    case 10: lbl_801FF624 = 1; name = lbl_801FEA8C; break;
    case 11: lbl_801FF624 = 1; name = lbl_801FEA90; break;
    case 12: lbl_801FF624 = 0; name = lbl_801FEA94; break;
    case 13: lbl_801FF624 = 0; name = lbl_801FEA98; break;
    case 14: lbl_801FF624 = 1; name = lbl_801FEA9C; break;
    case 15: lbl_801FF624 = 0; name = lbl_801FEAA0; break;
    case 16: lbl_801FF624 = 0; name = lbl_801FEAA4; break;
    case 17: lbl_801FF624 = 0; name = lbl_801FEAA8; break;
    case 18: lbl_801FF624 = 0; name = lbl_801FEAAC; break;
    case 19: lbl_801FF624 = 0; name = lbl_801FEAB0; break;
    case 20: lbl_801FF624 = 0; name = lbl_801FEAB4; break;
    case 21: lbl_801FF624 = 1; name = lbl_801FEAB8; break;
    case 22: lbl_801FF624 = 0; name = lbl_801FEABC; break;
    case 23: name = lbl_801FEAC0; lbl_801FF624 = 0; break;
    }
    if (name != NULL) {
        sprintf(buf, lbl_801886EC, name);
        fn_800911F8((s32)buf, lbl_801AD2A0, 0, 0);
        if (lbl_801FF624 == 0) {
            fn_80091378(0);
        } else {
            fn_80091378(2);
        }
        fn_80091380(1);
    }
    return 1;
}

extern void fn_80091314(s32);
extern s32 fn_80091380(s32);
int fn_8008F00C(void) {
    u32 fn_80091560();
    void fn_80091314(s32);
    if (fn_80091560() == 0U) {
        return 1;
    }
    if (fn_80091560() == 3U) {
        return 0;
    }
    fn_80091314(0);
    return 0;
}

s32 fn_8008F05C(void) {
    M2C_UNK fn_80091380(M2C_UNK);
    fn_80091380(0);
    return 1;
}

s32 fn_8008F084(void) {
    fn_80091380(1);
    return 1;
}

extern u32 lbl_801ACD20[];
extern s32 lbl_801FF634;
extern s32 lbl_801FF638;
s32 fn_8008F0AC(void) {
    return 1;
}

s32 fn_8008F0B4(s32 arg0, s32 arg1) {
    u32 base = lbl_801ACD20[arg0 >> 8];
    u32 key = arg0 & 0xFF;
    s32 id;
    Node161 *t;
    key += base;
    switch (arg1) {
    case 0:
        id = sndFXStartPara((u16)key, 0xFF, 0x40, 0, 2, 0x5B, lbl_801FF634, 0x5D, 0);
        if (lbl_801FFFC0 != NULL || (fn_8008E0FC(), lbl_801FFFC0 != NULL)) {
            t = lbl_801FFFC0;
            lbl_801FFFC0 = t->next;
            t->id = id;
            t->key = key;
            t->next = *lbl_801FFFC4;
            *lbl_801FFFC4 = t;
        }
        break;
    case 1:
        id = sndFXStartPara((u16)key, 0xFF, 0x40, 0, 2, 0x5B, lbl_801FF634, 0x5D, lbl_801FF638);
        if (lbl_801FFFC0 != NULL || (fn_8008E0FC(), lbl_801FFFC0 != NULL)) {
            t = lbl_801FFFC0;
            lbl_801FFFC0 = t->next;
            t->id = id;
            t->key = key;
            t->next = *lbl_801FFFC4;
            *lbl_801FFFC4 = t;
        }
        break;
    case 2:
        id = sndFXStartPara((u16)key, 0xFF, 0x40, 0, 2, 0x5B, lbl_801FF634, 0x5D, 0);
        if (lbl_801FFFC0 != NULL || (fn_8008E0FC(), lbl_801FFFC0 != NULL)) {
            t = lbl_801FFFC0;
            lbl_801FFFC0 = t->next;
            t->id = id;
            t->key = key;
            t->next = *lbl_801FFFC4;
            *lbl_801FFFC4 = t;
        }
        break;
    case 3:
        id = sndFXStartPara((u16)key, 0xFF, 0x40, 0, 2, 0x5B, 0, 0x5D, lbl_801FF638);
        if (lbl_801FFFC0 != NULL || (fn_8008E0FC(), lbl_801FFFC0 != NULL)) {
            t = lbl_801FFFC0;
            lbl_801FFFC0 = t->next;
            t->id = id;
            t->key = key;
            t->next = *lbl_801FFFC4;
            *lbl_801FFFC4 = t;
        }
        break;
    }
    return 1;
}

s32 fn_8008F0B4(s32, s32);
s32 fn_8008F318(u32 op, s32 arg, s32 a, s32 b) {
    extern s32 lbl_801FF614;
    extern void fn_80161AA0(s32);
    s32 hi;
    switch (op) {
    case 0:
        if (lbl_801FF614 & 4) return 1;
        hi = arg / 256;
        if (hi != 0 && !(lbl_801FF614 & 2)) return 1;
        if (hi == 0 && !(lbl_801FF614 & 1)) return 1;
        fn_8008F0B4(arg, 0);
        break;
    case 3:
        if (arg < 0) {
            fn_80161B58();
        } else {
            fn_80161AA0((u16)((arg & 0xFF) + lbl_801ACD20[arg >> 8]));
        }
        break;
    case 8:
        if (lbl_801FF614 & 4) return 1;
        hi = arg / 256;
        if (hi != 0 && !(lbl_801FF614 & 2)) return 1;
        if (hi == 0 && !(lbl_801FF614 & 1)) return 1;
        fn_8008F0B4(arg, 1);
        break;
    case 9:
        if (lbl_801FF614 & 4) return 1;
        hi = arg / 256;
        if (hi != 0 && !(lbl_801FF614 & 2)) return 1;
        if (hi == 0 && !(lbl_801FF614 & 1)) return 1;
        fn_8008F0B4(arg, 2);
        break;
    case 10:
        if (lbl_801FF614 & 4) return 1;
        hi = arg / 256;
        if (hi != 0 && !(lbl_801FF614 & 2)) return 1;
        if (hi == 0 && !(lbl_801FF614 & 1)) return 1;
        fn_8008F0B4(arg, 3);
        break;
    }
    return 1;
}

extern s32 fn_80091560(void);
s32 fn_8008F4F0(u32 arg0) {
    s32 v;
    switch (arg0) {
    case 1: v = 6; break;
    case 2: v = 2; break;
    case 3: v = 7; break;
    case 4: v = 3; break;
    case 5: v = 4; break;
    case 6: v = 5; break;
    case 7: v = 1; break;
    case 8: v = 8; break;
    case 9: v = 9; break;
    case 10: v = 0x15; break;
    case 0:
    default: v = 9; break;
    }
    fn_8008F5E8(0x203, v, 0, 0);
    fn_8008F5E8(0x200, v, 0, 0);
    return 1;
}

s32 fn_8008F5B4(s32 arg0) {
    extern volatile s32 lbl_801FF614;
    lbl_801FF614 = arg0;
    return lbl_801FF614;
}

s32 fn_8008F5C0(s32 arg0) {
    extern s32 lbl_801FF614;
    lbl_801FF614 |= arg0;
    return lbl_801FF614;
}

s32 fn_8008F5D4(s32 arg0) {
    extern s32 lbl_801FF614;
    lbl_801FF614 = ~arg0 & lbl_801FF614;
    return lbl_801FF614;
}

s32 fn_8008F5E8(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 key;
    s32 i;
    s16 *p;
    if ((arg0 & 0xFF) == 0 && arg1 < 0) {
        return 0;
    }
    if (arg0 == 0) {
        fn_8008F7F0();
    } else if (arg0 & 0x1000) {
        key = arg0 & 0xFFF;
        p = (s16 *)lbl_801AC908;
        for (i = 0; i < 64; i++, p += 8) {
            if ((p[0] & 0xFFF) == key && p[1] == arg1) {
                p[0] = 0;
                lbl_801FF610--;
            }
        }
    } else if (lbl_801FF610 < 0x40) {
        p = (s16 *)lbl_801AC908;
        for (i = 0; i < 64; i++, p += 8) {
            if (p[0] == 0) break;
        }
        p[0] = arg0;
        p[1] = arg1;
        p[3] = arg3;
        p[4] = arg2;
        lbl_801FF610++;
    }
    return 1;
}

extern s32 lbl_801FF610;
extern s32 lbl_801FF614;
void fn_8008F7F0(void) {
    s16 *p = (s16 *)lbl_801AC908;
    lbl_801FF610 = 0;
    p[0x000] = 0; p[0x008] = 0; p[0x010] = 0; p[0x018] = 0;
    p[0x020] = 0; p[0x028] = 0; p[0x030] = 0; p[0x038] = 0;
    p[0x040] = 0; p[0x048] = 0; p[0x050] = 0; p[0x058] = 0;
    p[0x060] = 0; p[0x068] = 0; p[0x070] = 0; p[0x078] = 0;
    p[0x080] = 0; p[0x088] = 0; p[0x090] = 0; p[0x098] = 0;
    p[0x0A0] = 0; p[0x0A8] = 0; p[0x0B0] = 0; p[0x0B8] = 0;
    p[0x0C0] = 0; p[0x0C8] = 0; p[0x0D0] = 0; p[0x0D8] = 0;
    p[0x0E0] = 0; p[0x0E8] = 0; p[0x0F0] = 0; p[0x0F8] = 0;
    p[0x100] = 0; p[0x108] = 0; p[0x110] = 0; p[0x118] = 0;
    p[0x120] = 0; p[0x128] = 0; p[0x130] = 0; p[0x138] = 0;
    p[0x140] = 0; p[0x148] = 0; p[0x150] = 0; p[0x158] = 0;
    p[0x160] = 0; p[0x168] = 0; p[0x170] = 0; p[0x178] = 0;
    p[0x180] = 0; p[0x188] = 0; p[0x190] = 0; p[0x198] = 0;
    p[0x1A0] = 0; p[0x1A8] = 0; p[0x1B0] = 0; p[0x1B8] = 0;
    p[0x1C0] = 0; p[0x1C8] = 0; p[0x1D0] = 0; p[0x1D8] = 0;
    p[0x1E0] = 0; p[0x1E8] = 0; p[0x1F0] = 0; p[0x1F8] = 0;
}

extern s32 fn_8008EDC0();
void fn_8008F900(void) {
    s32 pad[4];
    s32 i = 0;
    s32 done = 0;
    s16* e = (s16*)lbl_801AC908;
    s32 r;
    s16 arg;
    do {
        if (e[0] != 0) {
            if (e[3] != 0) {
                e[3]--;
            } else {
                switch (e[0] & 0xF00) {
                case 0x200:
                    if (done == 0) {
                        arg = e[1];
                        done++;
                        switch (e[0] & 0xFF) {
                        case 0:
                            if (lbl_801FF614 & 0x20) r = 1;
                            else if (!(lbl_801FF614 & 0x10)) r = 1;
                            else r = fn_8008EDC0(arg);
                            break;
                        case 1: fn_80091380(0); r = 1; break;
                        case 2: fn_80091380(1); r = 1; break;
                        case 3:
                            if ((u32)fn_80091560() == 0U) r = 1;
                            else if ((u32)fn_80091560() == 3U) r = 0;
                            else { fn_80091314(0); r = 0; }
                            break;
                        case 4: r = 1; break;
                        case 5: case 6: case 7: r = 1; break;
                        default: r = 1; break;
                        }
                        if (r != 0) { e[0] = 0; lbl_801FF610--; }
                    }
                    break;
                case 0x300:
                    if (done == 0) {
                        done++;
                        r = fn_8008F318(e[0] & 0xFF, e[1], 0, 0);
                        if (r != 0) { e[0] = 0; lbl_801FF610--; }
                    }
                    break;
                }
            }
        }
        i++;
        e += 8;
    } while (i < 0x40);
}
