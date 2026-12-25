#ifndef AUTO_TEXT_80017E34_H
#define AUTO_TEXT_80017E34_H

#include "common.h"
#include "auto/text_80010120.h"

typedef struct RelocEntry {
    u32 count;
    u32 type;
    u8 pad_08[0xC];
    u16 extra;
    u16 flags;
    u32 data[1];
} RelocEntry;
typedef struct RelocTable {
    u32 count;
    RelocEntry *entries[1];
} RelocTable;

s32 colTestSet(ColSet *set, ColSet *unused, ColShape *shape);
s32 colSphereSphere(ColShape *a, ColShape *b, f32 *out);
s32 colSphereBox(ColShape *a, ColShape *b, f32 *out);
s32 colSphereBox2(ColShape *a, ColShape *b, f32 *out);
s32 colCapsuleSphere(ColShape *a, ColShape *b, f32 *out);
s32 colCapsuleBox(ColShape *a, ColShape *b, f32 *out);
s32 colCapsuleBox2(ColShape *a, ColShape *b, f32 *out);
void fn_8001A3A4(ColShape *unused0, f32 *unused1, void *unused2);
s32 txgLoad(s32 arg0, s32 arg1);
void txgRelocate(RelocTable *tbl);

#endif
