// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"
typedef struct Chunk { s32 size; u16 id; u16 pad; } Chunk;

static Chunk *findChunk(s32 *hdr, s32 off, u16 id) {
    Chunk *p;
    if (hdr == NULL) return NULL;
    p = (Chunk *)((char *)hdr + *(s32 *)((char *)hdr + off));
    while (p->id != id) {
        p = (Chunk *)((char *)p + p->size);
        if (*(s32 *)p == -1) return NULL;
    }
    return p;
}
