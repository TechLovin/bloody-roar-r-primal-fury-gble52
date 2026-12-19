// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"
typedef struct E8665C { u16 a; u16 b; u16 id; u16 cnt; } E8665C;
typedef struct B8665C { u16 n; u16 start; } B8665C;
typedef struct T8665C { u8 pad[0x5A00]; B8665C bk[0x200]; E8665C ents[1]; } T8665C;
extern char lbl_801E3F30[];
extern u16 lbl_801FFD10;
void fn_80137D80(void);
void fn_80137D48(void);

s32 fn_8012865C(u16 id) {
    B8665C *bk = (B8665C *)(lbl_801E3F30 + 0x5A00);
    E8665C *ents = (E8665C *)(lbl_801E3F30 + 0x6200);
    fn_80137D80();
    {
        B8665C *b = &bk[(id >> 6) & 0x3FF];
        if (b->n != 0) {
            s32 start = b->start;
            s32 n = b->n;
            s32 i;
            for (i = 0; i < n; i++) {
                if (id == ents[start + i].id) break;
            }
            if (i < n) {
                E8665C *e = &ents[start + i];
                if (--e->cnt == 0) {
                    s32 j;
                    for (j = start + i + 1; j < lbl_801FFD10; j++) {
                        ents[j - 1] = ents[j];
                    }
                    for (j = 0; j < 0x200; j++) {
                        if (bk[j].start > start) bk[j].start--;
                    }
                    b->n--;
                    lbl_801FFD10--;
                }
            }
        }
    }
    fn_80137D48();
    return 0;
}
