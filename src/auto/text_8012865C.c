// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"
typedef struct E8665C { u16 a; u16 b; u16 id; u16 cnt; } E8665C;
typedef struct B8665C { u16 n; u16 start; } B8665C;
typedef struct T8665C { u8 pad[0x5A00]; B8665C bk[0x200]; E8665C ents[1]; } T8665C;
extern E8665C lbl_801E3F30[];
extern u16 lbl_801FFD10;
void fn_80137D80(void);
void fn_80137D48(void);

s32 fn_8012865C(u16 id) {
    char *t = (char *)&lbl_801E3F30;
    char *b;
    fn_80137D80();
    b = t + 0x5A00 + ((id >> 6) & 0x3FF) * 4;
    if (*(u16 *)b != 0) {
        s32 start = *(u16 *)(b + 2);
        s32 n = *(u16 *)b;
        s32 i = 0;
        while (i < n && id != *(u16 *)(t + 0x6204 + (start + i) * 8)) i++;
        if (i < n) {
            char *e = t + (start + i) * 8;
            if (--*(u16 *)(e + 0x6206) == 0) {
                s32 j;
                for (j = start + i + 1; j < lbl_801FFD10; j++) {
                    *(E8665C *)(t + 0x6200 + (j - 1) * 8) = *(E8665C *)(t + 0x6200 + j * 8);
                }
                for (j = 0; j < 0x200; j++) {
                    if (*(u16 *)(t + 0x5A02 + j * 4) > start) (*(u16 *)(t + 0x5A02 + j * 4))--;
                }
                (*(u16 *)b)--;
                lbl_801FFD10--;
            }
        }
    }
    fn_80137D48();
    return 0;
}
