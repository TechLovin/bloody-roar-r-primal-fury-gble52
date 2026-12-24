// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"
typedef struct { u8 pad[0x210]; u8 cnt; } H8012A864;
extern H8012A864 lbl_801E19D8;
extern char *lbl_801FFCE8;
extern void fn_8012BFE4();
extern void fn_8012DAF4(s32);

void fn_8012A864(char *arg0, u32 *arg1) {
    u32 off;
    u32 i;
    u32 v;
    u8 id;
    u32 flag;
    off = 0;
    arg0[0x104] = off;
    v = *arg1;
    id = (u8)(v >> 8);
    flag = (u8)(v >> 16) != 0;
    if (id != 0) {
        for (i = 0; i < lbl_801E19D8.cnt; i++) {
            char *p = lbl_801FFCE8 + off;
            if (*(u32 *)(p + 0x34) != 0 && (*(u64 *)(p + 0x114) & 2) == 0 && id == (u8)p[0x104]) {
                if (flag == 0) {
                    fn_8012BFE4(p);
                } else {
                    fn_8012DAF4(i);
                }
            }
            off += 0x408;
        }
        arg0[0x104] = id;
    }
}
