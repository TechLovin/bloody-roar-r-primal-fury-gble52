// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

typedef struct NodeB {
    struct NodeB *next;
    u8 pad4[8];
    u32 flags;
    f32 pos[3];
    u8 pad1C[4];
    f32 vel[3];
    u8 pad2C[0x24];
    f32 mtx[12];
    f32 m80, m84, m88, m8C;
} NodeB;
extern NodeB *lbl_801FFDD8;
extern f32 lbl_802019E0;
extern f32 lbl_802019F0;
extern f64 lbl_802019F8;
extern f32 lbl_80201A04;
extern f64 lbl_80201A08;
extern f32 lbl_80201A10;
void fn_801343A4(f32 *m, f32 *v, f32 *out);
void fn_80134450(f32 *v);

#define RSQ(res, d) do { \
    f64 r = __frsqrte(d); \
    r = lbl_802019F8 * r * (lbl_80201A08 - ((f64)(d) * (r * r))); \
    r = lbl_802019F8 * r * (lbl_80201A08 - ((f64)(d) * (r * r))); \
    r = lbl_802019F8 * r * (lbl_80201A08 - ((f64)(d) * (r * r))); \
    res = (f32)((f64)(d) * r); \
} while (0)
