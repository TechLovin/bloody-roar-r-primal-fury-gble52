// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"
typedef struct Ent801281F0 {
    u16 id;
    u16 count;
    u8 *data;
} Ent801281F0;

extern Ent801281F0 lbl_801EE130[];
extern u16 lbl_801FFD12;
void fn_80137D80(void);
void fn_80137D48(void);

s32 fn_801281F0(u16 arg0) {
    s32 i = 0;
    s32 j;

    while (i < lbl_801FFD12 && arg0 != lbl_801EE130[i].id) {
        i++;
    }
    if (i != lbl_801FFD12) {
        fn_80137D80();
        for (j = i + 1; j < lbl_801FFD12; j++) {
            lbl_801EE130[j - 1] = lbl_801EE130[j];
        }
        lbl_801FFD12--;
        fn_80137D48();
        return 1;
    }
    return 0;
}
