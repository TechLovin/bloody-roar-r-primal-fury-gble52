// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

typedef struct { s32 a; s32 b; u16 n; u16 pad; } G801289AC;
typedef struct { u16 pad0; u16 id; s32 pad4; s32 unk8; s32 d0; u32 d1; s32 d2; s32 d3; s32 unk1C; } R801289AC;
typedef struct { G801289AC arr[3552]; u16 key; } T801289AC;
extern T801289AC lbl_801E3F30_t;
#define lbl_801E3F30_decl
extern char lbl_801E3F30[];
extern u16 lbl_801FFD08;
extern R801289AC *lbl_801FFD28;
extern s32 *lbl_801FFD2C;
extern s32 fn_8012899C(u16 *, u16 *);
extern void *fn_8013613C(void *, void *, u16, s32, s32 (*)(u16 *, u16 *));

s32 fn_801289AC(s16 arg0, s32 *out) {
    s32 i;
    G801289AC *g;
    *(s16 *)(lbl_801E3F30 + 0xA600) = arg0;
    g = (G801289AC *)lbl_801E3F30;
    for (i = 0; i < lbl_801FFD08; i++, g++) {
        lbl_801FFD28 = fn_8013613C(lbl_801E3F30 + 0xA600, (void *)g->a, g->n, 0x20, fn_8012899C);
        if (lbl_801FFD28 != NULL && lbl_801FFD28->id != 0xFFFF) {
            lbl_801FFD2C = &lbl_801FFD28->d0;
            out[0] = lbl_801FFD2C[0];
            out[1] = lbl_801FFD28->unk8;
            out[3] = 0;
            out[5] = lbl_801FFD2C[2];
            out[4] = lbl_801FFD2C[1] & 0xFFFFFF;
            out[6] = lbl_801FFD2C[3];
            *(u8 *)&out[7] = (u32)lbl_801FFD2C[1] >> 24;
            if (lbl_801FFD28->unk1C != 0) {
                out[2] = lbl_801FFD28->unk1C + ((G801289AC *)lbl_801E3F30)[i].a;
            }
            return 0;
        }
    }
    return -1;
}
