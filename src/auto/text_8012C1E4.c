/* Functions from 0x8012C1E4 to 0x8012C288, found by decomp-toolkit. */
#include "common.h"

typedef struct QNode {
    u8 pad0[0x44];
    struct QNode *next;
    struct QNode *prev;
    u8 pad4C[0x98 - 0x4C];
    u64 key;
} QNode;

extern QNode *lbl_801FFD58;
