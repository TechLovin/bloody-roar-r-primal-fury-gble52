/* Functions from 0x80132C10 to 0x80132CD4, found by decomp-toolkit. */
#include "common.h"
typedef struct NodeA80132C10 {
    struct NodeA80132C10 *next;
    u8 pad4[0xC];
    f32 x, y, z;
} NodeA80132C10;
typedef struct NodeB80132C10 {
    struct NodeB80132C10 *next;
    u8 pad4[0x8];
    f32 x, y, z;
    f32 avg;
    u8 flag;
} NodeB80132C10;
extern NodeA80132C10 *lbl_801FFDD8;
extern NodeB80132C10 *lbl_801FFDDC;
extern f32 lbl_802019E0;

void fn_80132C10(void) {
    NodeA80132C10 *a;
    NodeB80132C10 *b;
    u32 count = 0;
    for (a = lbl_801FFDD8; a != 0; a = a->next) count++;
    if (count != 0) {
        for (b = lbl_801FFDDC; b != 0; b = b->next) {
            if (b->flag != 0xFF) {
                f32 dz;
                f32 dx;
                f32 dy;
                f32 sum = lbl_802019E0;
                for (a = lbl_801FFDD8; a != 0; a = a->next) {
                    f32 d, e, f;
                    dx = b->x - a->x;
                    dy = b->y - a->y;
                    dz = b->z - a->z;
                    d = dx * dx;
                    e = dy * dy;
                    f = dz * dz;
                    sum += f + (d + e);
                }
                b->avg = sum / (f32)count;
            }
        }
    }
}
