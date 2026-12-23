// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

extern s8 lbl_801FFCE4;
extern s8 lbl_801FFCE5;
void fn_80137178(void);
void fn_8012519C(s32 arg0) {
    switch (arg0) {
    case 0:
        lbl_801FFCE5 = 1;
        lbl_801FFCE4 = 0;
        fn_80137178();
        return;
    case 1:
        lbl_801FFCE5 = 0;
        lbl_801FFCE4 = 0;
        fn_80137178();
        return;
    case 2:
        lbl_801FFCE5 = 0;
        lbl_801FFCE4 = 1;
        fn_80137178();
        return;
    }
}
