/* 0x8000E92C-0x8000EBC4. GUESS: file name from the content, the original is unknown; boundaries from constant pools. */
#include "common.h"
#include "game/dbg_menu.h"
#include "game/disc_error.h"
#include "game/util.h"
#include "game/d_put.h"
#include "sysdolphin/baselib/gobjobject.h"
#include "sysdolphin/baselib/video.h"

/* What the disc error screen says: one page for each error. */
static char *discErrorText[8][6] = {
    {
        "Please close the Disc Cover.\n",
        "\n",
        "\n",
        "\n",
        "\n",
        "\n",
    },
    {
        "Please insert the\n",
        "BLOODY ROAR: PRIMAL FURY Game Disc.\n",
        "\n",
        "\n",
        "\n",
        "\n",
    },
    {
        "This is not the\n",
        "BLOODY ROAR: PRIMAL FURY Game Disc.\n",
        "Please insert the\n",
        "BLOODY ROAR: PRIMAL FURY Game Disc.\n",
        "\n",
        "\n",
    },
    {
        "The Game Disc could not be read.\n",
        "\n",
        "Please read the NINTENDO GAMECUBE.\n",
        "Instruction Booklet for more information.\n",
        "\n",
        "\n",
    },
    {
        "An error has occurred.\n",
        "\n",
        "Turn the power OFF and check\n",
        "the NINTENDO GAMECUBE.\n",
        "Instruction Booklet for\n",
        "further instructions.\n",
    },
    {
        "\n",
        "\n",
        "\n",
        "Do you want to display the game\n",
        "in progressive mode?\n",
        "[Yes]  No \n",
    },
    {
        "\n",
        "\n",
        "\n",
        "Do you want to display the game\n",
        "in progressive mode?\n",
        " Yes [No]\n",
    },
    {
        "\n",
        "\n",
        "\n",
        "Game will now be displayed\n",
        "in progressive mode.\n",
        "Press the A Button.\n",
    },
};

static char *discErrorTextJp[8][6] = {
    {
        "\203f\203B\203X\203N\203J\203o\201[\202\360\225\302\202\337\202\304\202\255\202\276\202\263\202\242\201B\n", /* ディスクカバーを閉めてください。\n */
        "\n",
        "\n",
        "\n",
        "\n",
        "\n",
    },
    {
        "\203u\203\211\203b\203f\203B\203\215\203A\203G\203N\203X\203g\203\212\201[\203\200\202\314\203f\203B\203X\203N\202\360\n", /* ブラッディロアエクストリームのディスクを\n */
        "\203Z\203b\203g\202\265\202\304\202\255\202\276\202\263\202\242\201B\n", /* セットしてください。\n */
        "\n",
        "\n",
        "\n",
        "\n",
    },
    {
        "\202\261\202\314\203f\203B\203X\203N\202\315\203u\203\211\203b\203f\203B\203\215\203A\203G\203N\203X\203g\203\212\201[\203\200\202\314\n", /* このディスクはブラッディロアエクストリームの\n */
        "\203f\203B\203X\203N\202\305\202\315\202\240\202\350\202\334\202\271\202\361\201B\n", /* ディスクではありません。\n */
        "\203u\203\211\203b\203f\203B\203\215\203A\203G\203N\203X\203g\203\212\201[\203\200\202\314\203f\203B\203X\203N\202\360\n", /* ブラッディロアエクストリームのディスクを\n */
        "\203Z\203b\203g\202\265\202\304\202\255\202\276\202\263\202\242\201B\n", /* セットしてください。\n */
        "\n",
        "\n",
    },
    {
        "\203f\203B\203X\203N\202\360\223\307\202\335\215\236\202\337\202\334\202\271\202\361\202\305\202\265\202\275\201B\n", /* ディスクを読み込めませんでした。\n */
        "\n",
        "\202\255\202\355\202\265\202\255\202\315\201A\226{\221\314\202\314\216\346\210\265\220\340\226\276\217\221\202\360\202\250\223\307\202\335\202\255\202\276\202\263\202\242\201B\n", /* くわしくは、本体の取扱説明書をお読みください。\n */
        "\n",
        "\n",
        "\n",
    },
    {
        "\203G\203\211\201[\202\252\224\255\220\266\202\265\202\334\202\265\202\275\201B\n", /* エラーが発生しました。\n */
        "\n",
        "\226{\221\314\202\314\203p\203\217\201[\203{\203^\203\223\202\360\211\237\202\265\202\304\223d\214\271\202\360OFF\202\311\202\265\201A\n", /* 本体のパワーボタンを押して電源をOFFにし、\n */
        "\226{\221\314\202\314\216\346\210\265\220\340\226\276\217\221\202\314\216w\216\246\202\311\217]\202\301\202\304\202\255\202\276\202\263\202\242\201B\n", /* 本体の取扱説明書の指示に従ってください。\n */
        "\n",
        "\n",
    },
    {
        "\n",
        "\n",
        "\n",
        "\n",
        "\203v\203\215\203O\203\214\203b\203V\203u\203\202\201[\203h\202\311\202\265\202\334\202\267\202\251\201H\n", /* プログレッシブモードにしますか？\n */
        "\201m\202\315\202\242\201n\201@\202\242\202\242\202\246\201@\n", /* ［はい］　いいえ　\n */
    },
    {
        "\n",
        "\n",
        "\n",
        "\n",
        "\203v\203\215\203O\203\214\203b\203V\203u\203\202\201[\203h\202\311\202\265\202\334\202\267\202\251\201H\n", /* プログレッシブモードにしますか？\n */
        "\201@\202\315\202\242\201@\201m\202\242\202\242\202\246\201n\n", /* 　はい　［いいえ］\n */
    },
    {
        "\n",
        "\n",
        "\n",
        "\n",
        "\203v\203\215\203O\203\214\203b\203V\203u\203\202\201[\203h\202\311\202\253\202\350\202\251\202\246\202\334\202\265\202\275\201B\n", /* プログレッシブモードにきりかえました。\n */
        "\202`\203{\203^\203\223\202\360\211\237\202\265\202\304\202\255\202\276\202\263\202\242\201B\n", /* Ａボタンを押してください。\n */
    },
};

s32 discErrorCheck(s32 status) {
    u32 *p = &sysWork.flags;
    *p &= ~0xC1;
    switch (status) {
    case 2: *p |= 0x80; break;
    case 5: sysWork.discError = 0; *p |= 1; break;
    case 4: sysWork.discError = 1; *p |= 1; break;
    case 6: sysWork.discError = 2; *p |= 1; break;
    case 11: sysWork.discError = 3; *p |= 1; break;
    case -1: sysWork.discError = 4; *p |= 3; break;
    case 0: case 1: case 3: case 7: case 8: case 9: case 10: break;
    }
    return *p & 1;
}

void discErrorDraw(void) {
    drawSpritesAndText(gobjFind(0xB000), 2);
}

void discErrorBegin(void) {
    HSD_VISetBlack(0);
}

void discErrorPrint(s32 error, s32 noBack) {
    fadeSetFlags(1);
    switch (noBack) {
    case 1:
        break;
    case 0:
        textPutSprite(0, 0, 0, 0xFF, 0x280, 0x1E0, 0);
        break;
    }
    textPutPos(0x10, 0x96);
    textPutColor(-1);
    textPutFlagsOr(0x13);
    if (sysWork.country == 0) {
        textPutSize(0x18, 0x18);
        textPutString(discErrorTextJp[error][0]);
        textPutString(discErrorTextJp[error][1]);
        textPutString(discErrorTextJp[error][2]);
        textPutString(discErrorTextJp[error][3]);
        textPutString(discErrorTextJp[error][4]);
        textPutString(discErrorTextJp[error][5]);
    } else {
        textPutSize(0x18, 0x18);
        textPutString(discErrorText[error][0]);
        textPutString(discErrorText[error][1]);
        textPutString(discErrorText[error][2]);
        textPutString(discErrorText[error][3]);
        textPutString(discErrorText[error][4]);
        textPutString(discErrorText[error][5]);
    }
    textPutFlagsAnd(-4);
    textPutFlagsAnd(-0x31);
}

void discErrorEnd(void) {
    textPutFlagsOr(0x80);
}
