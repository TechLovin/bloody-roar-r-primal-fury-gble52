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

#define SWITCH_BODY \
    switch (a0) { \
    case 0x26: break; \
    case 6: \
        if (CHK == 0) { \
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
