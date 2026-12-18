/* Functions from 0x8013218C to 0x80132318, found by decomp-toolkit. */
#include "common.h"
typedef struct Obj {
    u8 pad0[0xC];
    struct Obj *next;
    struct Obj *prev;
    u8 pad14[0xE8 - 0x14];
    u8 active;
    u8 padE9;
    u8 idx;
} Obj;

typedef struct Head {
    u8 pad[0x48];
    Obj *first;
    u8 pad2[0xBC - 0x4C];
} Head;
extern Head lbl_801EFB48[];

typedef struct Ent {
    u8 a;
    u8 pad1;
    u16 r;
    u16 g;
    u16 b;
    u8 *src;
} Ent;

typedef struct Buf {
    u8 pad0[0x52];
    u8 count;
    u8 pad53[5];
    Ent e[7];
} Buf;

typedef struct V {
    u8 pad[0x58];
    Ent cur;
    Ent next;
} V;

void fn_8013218C(Obj *o) {
    if (o->active != 0) {
        if (o->prev != 0) {
            o->prev->next = o->next;
        } else {
            lbl_801EFB48[o->idx].first = o->next;
        }
        if (o->next != 0) {
            o->next->prev = o->prev;
        }
        o->active = 0;
    }
}

s32 fn_801321EC(Buf *buf, u8 *src) {
    if (buf->count < 7) {
        buf->e[buf->count].a = src[3];
        buf->e[buf->count].r = (src[0] << 8) | (src[0] << 1);
        buf->e[buf->count].g = (src[1] << 8) | (src[1] << 1);
        buf->e[buf->count].b = (src[2] << 8) | (src[2] << 1);
        buf->e[buf->count].src = src;
        buf->count++;
        return 1;
    }
    return 0;
}

s32 fn_80132294(Buf *buf, u8 *src) {
    s32 i;
    u8 *p = (u8 *)buf;
    for (i = 0; i < buf->count; i++, p += 0xC) {
        if (*(u8 **)(p + 0x60) == src) {
            p = (u8 *)buf + i * 0xC;
            while (i <= buf->count - 2) {
                i++;
                *(u32 *)(p + 0x58) = *(u32 *)(p + 0x64);
                *(u32 *)(p + 0x5C) = *(u32 *)(p + 0x68);
                *(u32 *)(p + 0x60) = *(u32 *)(p + 0x6C);
                p += 0xC;
            }
            buf->count--;
            return 1;
        }
    }
    return 0;
}

