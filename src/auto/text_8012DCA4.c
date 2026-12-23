// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"
typedef struct Obj408 {
    char pad0[0x34];
    u32 unk34;
    char pad38[0xCA];
    u16 unk102;
    char pad104[0xC];
    s32 unk110;
    u32 unk114;
    u32 unk118;
    u8 unk11C;
    char pad11D[0x408 - 0x11D];
} Obj408;

typedef struct Tbl { char pad[0x210]; u8 count; } Tbl;
extern Tbl lbl_801E19D8;
extern Obj408 *lbl_801FFCE8;
void fn_8012CA0C(void *);
void fn_8012D578(void *);
void fn_80125E9C(s32);
void fn_80136650(s32);

static inline void clear408(Obj408 *p, s32 i) {
    if (p->unk34 != 0) {
        fn_8012CA0C(p);
        *(u64 *)&p->unk114 &= ~3ULL;
        p->unk110 = 0;
        fn_8012D578(p);
    }
    if (p->unk11C != 0) {
        fn_80125E9C(i);
    }
    fn_80136650(i);
}

void fn_8012DCA4(u16 *arg0) {
    u32 i;
    Obj408 *p;
    s32 off;
    u16 k;
    u32 j;
    for (i = 0, off = 0; i < lbl_801E19D8.count; i++) {
        p = (Obj408 *)((char *)lbl_801FFCE8 + off);
        if (p->unk34 == 0 && p->unk11C == 0) {
            clear408(p, i);
        }
        off += 0x408;
    }
    while (*arg0 != 0xFFFF) {
        if (*arg0 & 0x8000) {
            for (k = *arg0 & 0x3FFF; k <= arg0[1]; k++) {
                for (j = 0, off = 0; j < lbl_801E19D8.count; j++) {
                    p = (Obj408 *)((char *)lbl_801FFCE8 + off);
                    if (p->unk34 != 0 && k == p->unk102) {
                        clear408(p, j);
                    }
                    off += 0x408;
                }
            }
            arg0 += 2;
        } else {
            for (j = 0, off = 0; j < lbl_801E19D8.count; j++) {
                p = (Obj408 *)((char *)lbl_801FFCE8 + off);
                if (p->unk34 != 0 && *arg0 == p->unk102) {
                    clear408(p, j);
                }
                off += 0x408;
            }
            arg0++;
        }
    }
}
