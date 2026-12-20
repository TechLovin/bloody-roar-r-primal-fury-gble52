// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"
typedef struct StreamEntry {
    u32 unk0;
    u32 flags;
    u8 state;
    u8 type;
    u8 pad_A[2];
    u32 (*readCb)(void *, u32, u32, u32, u32);
    u8 *buf;
    u32 size;
    u32 size2;
    u32 pos;
    u8 pad_20[2];
    u8 unk22;
    u8 unk23;
    u8 pad_24[0x24];
    s32 handle;
    u32 user;
    u32 unk50;
    u8 pad_54;
    u8 unk55;
    u8 unk56;
    u8 unk57;
    u8 unk58;
    u8 unk59;
    u8 unk5A;
    u8 unk5B;
} StreamEntry;

typedef struct StreamHdr {
    u32 unk0;
    u8 pad_4[0x20C];
    u8 count;
} StreamHdr;

typedef struct StreamParams {
    u32 unk0;
    u32 unk4;
    u32 unk8;
    u32 unkC;
    u32 unk10;
    u8 unk14;
} StreamParams;

extern StreamHdr lbl_801E19D8;
extern StreamEntry lbl_801E2730[];
extern u8 lbl_801FFD00;
extern u8 lbl_801FFD01;
extern f32 lbl_80201940;
extern f32 lbl_80201944;
void DCInvalidateRange(void *, u32);
void fn_801364A4(s32, u32, void *, u32, s32, s32, u32, u32);
void fn_801368A4(s32, u32);
void fn_801368B8(s32, u8);
void fn_8013691C(s32, s32, f32);
void fn_80136A48(s32, u32, s32, s32, f32, f32, f32);
u32 fn_80136E14(s32);
void fn_80136EB8(void *, u32, u32, u8, u32, u32);
s32 fn_80136F80(u8);
void fn_8012562C(void) {
    StreamEntry *e;
    u32 total;
    u32 n;
    u32 start;
    u32 end;
    u32 newPos;
    u32 i;
    f32 f30;
    f32 f31;

    if (lbl_801FFD00 != 0) {
        lbl_801FFD00--;
        return;
    }
    lbl_801FFD00 = lbl_801FFD01;
    e = lbl_801E2730;
    f31 = lbl_80201944;
    f30 = lbl_80201940;
    for (i = 0; i < lbl_801E19D8.count; i++, e++) {
        switch (e->state) {
        case 1: {
            struct {
                u32 a;
                s32 b;
                void *c;
                u32 d;
                u32 f;
                u32 g;
                u32 h;
                s8 k;
            } p;
            f32 v;
            p.a = e->unk50 | 0x40000000;
            p.b = fn_80136F80(e->unk5B);
            p.d = 0;
            p.f = e->size;
            p.g = 0;
            p.h = e->size;
            e->unk23 = e->unk22 = *e->buf;
            DCInvalidateRange(e->buf, 1);
            switch (e->type) {
            case 0:
                p.k = 2;
                break;
            case 1:
                p.c = (u8 *)e + 0x20;
                p.k = 4;
                break;
            }
            fn_801364A4(e->handle, 0xFFFF, &p, 1, -1, -1, 1, 1);
            v = (f32)e->unk50;
            fn_8013691C(e->handle, (s32)(f30 * (v / (f32)lbl_801E19D8.unk0)), v);
            fn_80136A48(e->handle, 0, e->unk56 << 16, e->unk57 << 16, f31 * (f32)e->unk55, f31 * (f32)e->unk58, f31 * (f32)e->unk59);
            fn_801368B8(e->handle, e->unk5A);
            e->state = 2;
            if (!(e->flags & 0x20000)) {
                fn_80136EB8(e->buf, 0, e->size2, e->unk5B, 0, 0);
            }
            break;
        }
        case 2:
            total = fn_80136E14(e->handle);
            if (e->type == 1) {
                total = total / 14 * 14;
            }
            if (e->pos != total) {
                if (e->pos < total) {
                    switch (e->type) {
                    case 0:
                        n = e->readCb(e->buf + e->pos * 2, total - e->pos, 0, 0, e->user);
                        if (n != 0 && e->state == 2) {
                            start = e->pos;
                            newPos = (start + n) % e->size;
                            if (!(e->flags & 0x20000)) {
                                if (newPos != 0) {
                                    fn_80136EB8(e->buf, start * 2, (newPos - start) * 2, e->unk5B, 0, 0);
                                } else {
                                    fn_80136EB8(e->buf, start * 2, (e->size - start) * 2, e->unk5B, 0, 0);
                                }
                            }
                            e->pos = newPos;
                        }
                        break;
                    case 1:
                        start = e->pos / 14 * 8;
                        n = e->readCb(e->buf + start, total - e->pos, 0, 0, e->user);
                        if (n != 0 && e->state == 2) {
                            newPos = (e->pos + n) % e->size;
                            if (!(e->flags & 0x20000)) {
                                if (newPos != 0) {
                                    fn_80136EB8(e->buf, start, (newPos + 13) / 14 * 8 - start, e->unk5B, 0, 0);
                                } else {
                                    fn_80136EB8(e->buf, start, e->size2 - start, e->unk5B, 0, 0);
                                }
                            }
                            e->pos = newPos;
                        }
                        break;
                    }
                } else if (total == 0) {
                    switch (e->type) {
                    case 0:
                        n = e->readCb(e->buf + e->pos * 2, e->size - e->pos, 0, 0, e->user);
                        if (n != 0 && e->state == 2) {
                            start = e->pos;
                            newPos = (start + n) % e->size;
                            if (!(e->flags & 0x20000)) {
                                if (newPos == 0) {
                                    fn_80136EB8(e->buf, start * 2, e->size2 - start * 2, e->unk5B, 0, 0);
                                } else {
                                    fn_80136EB8(e->buf, start * 2, (newPos - start) * 2, e->unk5B, 0, 0);
                                }
                            }
                            e->pos = newPos;
                        }
                        break;
                    case 1:
                        start = e->pos / 14 * 8;
                        n = e->readCb(e->buf + start, e->size - e->pos, 0, 0, e->user);
                        if (n != 0 && e->state == 2) {
                            newPos = (e->pos + n) % e->size;
                            if (!(e->flags & 0x20000)) {
                                if (newPos == 0) {
                                    fn_80136EB8(e->buf, start, e->size2 - start, e->unk5B, 0, 0);
                                } else {
                                    fn_80136EB8(e->buf, start, (newPos + 13) / 14 * 8 - start, e->unk5B, 0, 0);
                                }
                            }
                            e->pos = newPos;
                        }
                        break;
                    }
                } else {
                    switch (e->type) {
                    case 0:
                        n = e->readCb(e->buf + e->pos * 2, e->size - e->pos, 0, 0, e->user);
                        if (n != 0 && e->state == 2) {
                            start = e->pos;
                            newPos = (start + n) % e->size;
                            if (!(e->flags & 0x20000)) {
                                if (n > e->size - start) {
                                    fn_80136EB8(e->buf, start * 2, e->size2 - start * 2, e->unk5B, 0, 0);
                                    fn_80136EB8(e->buf, 0, newPos * 2, e->unk5B, 0, 0);
                                } else if (newPos == 0) {
                                    fn_80136EB8(e->buf, start * 2, e->size2 - start * 2, e->unk5B, 0, 0);
                                } else {
                                    fn_80136EB8(e->buf, start * 2, (newPos - start) * 2, e->unk5B, 0, 0);
                                }
                            }
                            e->pos = newPos;
                        }
                        break;
                    case 1:
                        start = e->pos / 14 * 8;
                        n = e->readCb(e->buf + start, e->size - e->pos, 0, 0, e->user);
                        if (n != 0 && e->state == 2) {
                            end = e->pos;
                            newPos = (end + n) % e->size;
                            if (!(e->flags & 0x20000)) {
                                if (n > e->size - end) {
                                    fn_80136EB8(e->buf, start, e->size2 - start, e->unk5B, 0, 0);
                                    fn_80136EB8(e->buf, 0, newPos / 14 * 8, e->unk5B, 0, 0);
                                } else if (newPos == 0) {
                                    fn_80136EB8(e->buf, start, e->size2 - start, e->unk5B, 0, 0);
                                } else {
                                    fn_80136EB8(e->buf, start, (newPos + 13) / 14 * 8 - start, e->unk5B, 0, 0);
                                }
                            }
                            e->pos = newPos;
                        }
                        break;
                    }
                }
                if (e->state == 2 && !(e->flags & 0x20000) && e->type == 1) {
                    fn_801368A4(e->handle, *(u32 *)((u32)e->buf + 0x40000000) >> 24);
                }
            }
            break;
        }
    }
}
