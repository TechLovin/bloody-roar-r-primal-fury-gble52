/* Functions from 0x8012C878 to 0x8012CA0C, found by decomp-toolkit. */
#include "common.h"

typedef struct LN8012 {
    struct LN8012 *next;
    struct LN8012 *prev;
    u32 key;
    u32 pad;
} LN8012;

typedef struct E8012 {
    u8 pad0[0x34];
    u32 unk34;
    u8 pad38[0x4C - 0x38];
    u32 unk4C;
    u8 pad50[0xAA - 0x50];
    u16 unkAA;
    u8 pad_AC[0x408 - 0xAC];
} E8012;

typedef struct { u8 pad[0x210]; u8 cnt; } T801E19D8;

extern E8012 *lbl_801FFCE8;
extern u32 lbl_801FFD54, lbl_801FFD58, lbl_801FFD60, lbl_801FFD64;
extern T801E19D8 lbl_801E19D8;
extern LN8012 lbl_801EE588[];
extern LN8012 *lbl_801FFD78;
extern u32 lbl_801FFD70;
extern LN8012 *lbl_801FFD74;

#pragma scheduling off
void fn_8012C878(void) {
    u32 off;
    u32 i;
    lbl_801FFD64 = 0;
    off = 0;
    lbl_801FFD54 = 0;
    lbl_801FFD58 = 0;
    lbl_801FFD60 = 0;
    for (i = 0; i < lbl_801E19D8.cnt; i++) {
        *(u32 *)((u8 *)lbl_801FFCE8 + off + 0x34) = 0;
        *(u32 *)((u8 *)lbl_801FFCE8 + off + 0x4C) = 2;
        *(u16 *)((u8 *)lbl_801FFCE8 + off + 0xAA) = 0;
        off += 0x408;
    }
}
#pragma scheduling reset
void fn_8012C8E0(void) {
    int i;
    LN8012 *cur;
    LN8012 *prev;
    lbl_801FFD78 = lbl_801EE588;
    lbl_801FFD70 = 0;
    lbl_801FFD74 = 0;
    prev = 0;
    cur = lbl_801EE588;
    for (i = 0; i < 128; i++) {
        cur->prev = prev;
        if (prev != 0) {
            prev->next = cur;
        }
        prev = cur;
        cur++;
    }
    prev->next = 0;
}

void *fn_8012C9D8(u32 arg0) {
    LN8012 *n;
    for (n = lbl_801FFD74; n != 0; n = n->next) {
        if (n->key == arg0) {
            return n;
        }
        if (n->key > arg0) {
            break;
        }
    }
    return 0;
}
