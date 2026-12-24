// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

extern u8 lbl_801FFCC0;
extern u8 *lbl_801FFDC4;
extern u8 lbl_801FFDFD;
extern u8 lbl_801FFDFE;
extern u8 lbl_801FFDFF;
void fn_80125E98(void);
void fn_80137DB8(void);
void fn_80137B70(void);
void fn_80137C5C(void);
void fn_80137DD8(void);
void fn_80132318(void);
void fn_80136458(u8);
void fn_801215EC(s32);
void fn_80123B98(s32);
void fn_80133EA0(void);
void fn_8012562C(void);
void fn_80136234(void) {
    s32 d, c, b, a;
    s32 off;
    u8 j;
    u8 i;
    s32 pad[2];
    if (lbl_801FFCC0 != 0) {
        fn_80125E98();
        fn_80137DB8();
        fn_80137B70();
        fn_80137C5C();
        fn_80137DD8();
        fn_80137DB8();
        fn_80132318();
        fn_80137DD8();
        fn_80137DB8();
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
        fn_80137DD8();
        for (j = 0; j < 5; j++) {
            fn_80137DB8();
            fn_80136458(j);
            fn_801215EC(0x100);
            fn_80123B98(0x100);
            fn_80137DD8();
        }
        fn_80137DB8();
        fn_80136458(0);
        fn_80133EA0();
        fn_80137DD8();
        fn_80137DB8();
        fn_8012562C();
        fn_80137DD8();
    }
}
