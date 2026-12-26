#ifndef AUTO_TEXT_80017E34_H
#define AUTO_TEXT_80017E34_H

#include "common.h"
#include "auto/text_80010120.h"

/* Images of the same size and format in a texture file. */
typedef struct TxgEntry {
    /* 0x00 */ u32 count;
    /* 0x04 */ u32 type;
    /* 0x08 */ u32 tlutFormat;
    /* 0x0C */ u32 width;
    /* 0x10 */ u32 height;
    /* 0x14 */ u16 paletteCount; /* 0: one for each image */
    /* 0x16 */ u16 flags;        /* 1: one palette for all */
    /* 0x18 */ u32 data[1];      /* the images, then the palettes; offsets until txgRelocate */
} TxgEntry;

/* A texture file (.txg). */
typedef struct Txg {
    /* 0x0 */ u32 count;
    /* 0x4 */ TxgEntry *entries[1];
} Txg;

s32 colTestSet(ColSet *set, ColSet *unused, ColShape *shape);
s32 colSphereSphere(ColShape *a, ColShape *b, f32 *out);
s32 colSphereBox(ColShape *a, ColShape *b, f32 *out);
s32 colSphereBox2(ColShape *a, ColShape *b, f32 *out);
s32 colCapsuleSphere(ColShape *a, ColShape *b, f32 *out);
s32 colCapsuleBox(ColShape *a, ColShape *b, f32 *out);
s32 colCapsuleBox2(ColShape *a, ColShape *b, f32 *out);
void colProjectPointSide(ColShape *obj, Vec *point, f32 *dst);
void fn_8001A3A4(ColShape *shape, Vec *point, Vec *dst);
Txg *txgLoad(char *path, s32 flags);
void txgRelocate(Txg *tbl, s32 unused1);

#endif
