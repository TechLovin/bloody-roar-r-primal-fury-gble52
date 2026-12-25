#ifndef AUTO_TEXT_80017E34_H
#define AUTO_TEXT_80017E34_H

#include "common.h"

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

s32 colTestSet(void *list_, s32 arg1, s32 *a2);
s32 colSphereSphere(u8 *a, u8 *b, f32 *out);
s32 colSphereBox(u8 *a, u8 *b, f32 *out);
s32 colSphereBox2(u8 *a, u8 *b, f32 *out);
s32 colCapsuleSphere(u8 *a, u8 *b, f32 *out);
s32 colCapsuleBox(u8 *a, u8 *b, f32 *out);
s32 colCapsuleBox2(u8 *a, u8 *b, f32 *out);
void fn_8001A3A4(void *unused0, s32 unused1, void *unused2);
s32 txgLoad(s32 arg0, s32 arg1);
void txgRelocate(RelocTable *tbl);

#endif
