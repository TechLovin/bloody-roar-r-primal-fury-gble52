// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

typedef struct { s32 a; s32 b; u16 n; u16 pad; } G801289AC;
typedef struct { u16 pad0; u16 id; s32 pad4; s32 unk8; s32 d0; u32 d1; s32 d2; s32 d3; s32 pad18; s32 unk1C; } R801289AC;
extern char lbl_801E3F30[];
extern u16 lbl_801FFD08;
extern R801289AC *lbl_801FFD28;
extern s32 *lbl_801FFD2C;
extern s32 fn_8012899C(u16 *, u16 *);
extern void *fn_8013613C(void *, void *, u16, s32, s32 (*)(u16 *, u16 *));
