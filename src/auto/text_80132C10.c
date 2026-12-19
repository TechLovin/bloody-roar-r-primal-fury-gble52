/* Functions from 0x80132C10 to 0x80132CD4, found by decomp-toolkit. */
#include "common.h"
typedef struct NodeA80132C10 {
    struct NodeA80132C10 *next;
    u8 pad4[0x8];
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
