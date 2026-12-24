// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"
typedef struct Chunk { s32 size; u16 id; u16 pad; } Chunk;

static inline Chunk *findChunk(s32 *hdr, s32 off, u16 id) {
    Chunk *p = NULL;
    if (hdr != NULL) {
        p = (Chunk *)((char *)hdr + *(s32 *)((char *)hdr + off));
        while (p->id != id) {
            s32 w;
            p = (Chunk *)((char *)p + p->size);
            w = p->size;
            if ((u32)(w + 0x10000) == 0xffff) {
                p = NULL;
                break;
            }
        }
    }
    return p;
}

extern void fn_8012834C(void *);
extern void fn_8012865C();
extern void fn_80127028(void *);
extern void fn_80127218();
extern void fn_8012739C(void *, u16);
extern void fn_801275E4();
extern void fn_801277B0(void *);
extern void fn_801279A8();
extern void fn_80127F58();
extern void fn_80128030();
void fn_8012E9DC(u16 id, s32 *hdr, u8 type, u32 flag) {
    Chunk *c;
    switch (type) {
    case 0:
        if (flag == 0) {
            c = findChunk(hdr, 0, id);
            if (c != NULL) fn_8012834C((char *)c + 8); else fn_8012834C(NULL);
        } else fn_8012865C();
        break;
    case 2:
        id |= 0x4000;
        if (flag == 0) {
            c = findChunk(hdr, 8, id);
            if (c != NULL) fn_80127028((char *)c + 8); else fn_80127028(NULL);
        } else fn_80127218();
        break;
    case 3:
        id |= 0x8000;
        if (flag == 0) {
            c = findChunk(hdr, 12, id);
            if (c != NULL) fn_8012739C((char *)c + 12, (u16)*(s32 *)((char *)c + 8)); else fn_8012739C(NULL, 0);
        } else fn_801275E4();
        break;
    case 4:
        if (flag == 0) {
            c = findChunk(hdr, 4, id);
            if (c != NULL) fn_801277B0((char *)c + 8); else fn_801277B0(NULL);
        } else fn_801279A8();
        break;
    case 1:
        if (flag == 0) fn_80127F58(); else fn_80128030();
        break;
    }
}
