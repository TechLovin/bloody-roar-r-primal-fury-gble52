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
    f32 sum;
    for (a = lbl_801FFDD8; a != 0; a = a->next) count++;
    if (count != 0) {
        for (b = lbl_801FFDDC; b != 0; b = b->next) {
            if (b->flag != 0xFF) {
                sum = lbl_802019E0;
                for (a = lbl_801FFDD8; a != 0; a = a->next) {
                    f32 dx = b->x - a->x;
                    f32 dy = b->y - a->y;
                    f32 dz = b->z - a->z;
                    sum += dx * dx + dy * dy + dz * dz;
                }
                b->avg = sum / (f32)count;
            }
        }
    }
}
