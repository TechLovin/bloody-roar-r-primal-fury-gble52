// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

typedef struct { char pad[0x210]; u8 cnt; } Hdr8013452C;
extern u8 lbl_801F0948[];
extern Hdr8013452C lbl_801E19D8;
extern u8 *lbl_801FFCE8;
extern void fn_80123A70(void *);

#define SETVAL(v) do { \
    u32 i; int off = 0; \
    for (i = 0; i < lbl_801E19D8.cnt; i++) { \
        u8 *e = lbl_801FFCE8 + off; \
        if (a2 == e[0x122] && a1 == e[0x121]) { \
            e[0x1DB] = v; \
            lbl_801FFCE8[off + 0x1DA] = v; \
        } \
        off += 0x408; \
    } } while (0)

#define CHK (u16)(lbl_801F0948[a2 * 0x860 + a1 * 0x86 + 0x124] | (lbl_801F0948[a2 * 0x860 + a1 * 0x86 + 0x125] << 8))

static inline void sw8013452C(u8 a0, u8 a1, u8 a2, u8 a3) {
    switch (a0) {
    case 0x26:
        break;
    case 6:
        if (CHK != 0) return;
        if (a3 > 0x18) a3 = 0x18;
        lbl_801F0948[a2 * 0x10 + a1 + 0x6800] = a3;
        SETVAL(a3);
        break;
    case 0x60:
        if (CHK != 0) return;
        a3 = lbl_801F0948[a2 * 0x10 + a1 + 0x6800];
        if (a3 != 0) a3--;
        lbl_801F0948[a2 * 0x10 + a1 + 0x6800] = a3;
        SETVAL(a3);
        break;
    case 0x61:
        if (CHK != 0) return;
        a3 = lbl_801F0948[a2 * 0x10 + a1 + 0x6800];
        if (a3 < 0x18) a3++;
        lbl_801F0948[a2 * 0x10 + a1 + 0x6800] = a3;
        SETVAL(a3);
        break;
    }
}

static inline void upd8013452C(u8 a1, u8 a2, u8 v) {
    u32 i;
    int off = 0;
    for (i = 0; i < lbl_801E19D8.cnt; i++) {
        u8 *e = lbl_801FFCE8 + off;
        if (a2 == e[0x122] && a1 == e[0x121]) {
            e[0x1DB] = v;
            lbl_801FFCE8[off + 0x1DA] = v;
        }
        off += 0x408;
    }
}
#define CHKB (u16)(B[a2 * 0x860 + a1 * 0x86 + 0x124] | (B[a2 * 0x860 + a1 * 0x86 + 0x125] << 8))
static inline void swb8013452C(u8 *B, u8 a0, u8 a1, u8 a2, u8 a3) {
    switch (a0) {
    case 0x26:
        break;
    case 6:
        if (CHKB == 0) {
            u32 v = a3;
            if (v > 0x18) v = 0x18;
            B[a2 * 0x10 + a1 + 0x6800] = v;
            SETVAL((u8)v);
        }
        break;
    case 0x60:
        if (CHKB == 0) {
            u8 v = B[a2 * 0x10 + a1 + 0x6800];
            if (v != 0) v--;
            B[a2 * 0x10 + a1 + 0x6800] = v;
            SETVAL(v);
        }
        break;
    case 0x61:
        if (CHKB == 0) {
            u8 v = B[a2 * 0x10 + a1 + 0x6800];
            if (v < 0x18) v++;
            B[a2 * 0x10 + a1 + 0x6800] = v;
            SETVAL(v);
        }
        break;
    }
}

#define SWITCH_BODY \
    switch (a0) { \
    case 0x26: break; \
    case 6: \
        if (CHK != 0) { \
        } else { \
            u8 v = a3; \
            if (v > 0x18) v = 0x18; \
            lbl_801F0948[a2 * 0x10 + a1 + 0x6800] = v; \
            SETVAL(v); \
        } \
        break; \
    case 0x60: \
        if (CHK == 0) { \
            u8 v = lbl_801F0948[a2 * 0x10 + a1 + 0x6800]; \
            if (v != 0) v--; \
            lbl_801F0948[a2 * 0x10 + a1 + 0x6800] = v; \
            SETVAL(v); \
        } \
        break; \
    case 0x61: \
        if (CHK == 0) { \
            u8 v = lbl_801F0948[a2 * 0x10 + a1 + 0x6800]; \
            if (v < 0x18) v++; \
            lbl_801F0948[a2 * 0x10 + a1 + 0x6800] = v; \
            SETVAL(v); \
        } \
        break; \
    }

void fn_8013452C(u8 a0, u8 a1, u8 a2, u8 a3) {
    u8 *B = lbl_801F0948;
    u32 i;
    int off;
    if (a1 != 0xFF) {
        if (a2 != 0xFF) {
            swb8013452C(B, a0, a1, a2, a3);
            B[a2 * 0x860 + a1 * 0x86 + a0 + 0xC0] = a3 & 0x7F;
            off = 0;
            for (i = 0; i < lbl_801E19D8.cnt; i++) {
                u8 *e = lbl_801FFCE8 + off;
                if (a2 == e[0x122] && a1 == e[0x121]) {
                    *(s32 *)(e + 0x218) = 0x1FFF;
                    fn_80123A70(lbl_801FFCE8 + off);
                }
                off += 0x408;
            }
            *(s32 *)(B + a2 * 0x40 + a1 * 4 + 0x6600) = 0xFF;
            return;
        }
        swb8013452C(B, a0, a1, a2, a3);
        B[a1 * 0x86 + a0 + 0x43C0] = a3 & 0x7F;
        off = 0;
        for (i = 0; i < lbl_801E19D8.cnt; i++) {
            u8 *e = lbl_801FFCE8 + off;
            if (a2 == e[0x122] && a1 == e[0x121]) {
                *(s32 *)(e + 0x218) = 0x1FFF;
                fn_80123A70(lbl_801FFCE8 + off);
            }
            off += 0x408;
        }
    }
}
