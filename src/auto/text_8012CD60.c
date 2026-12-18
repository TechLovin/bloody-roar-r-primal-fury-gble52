/* Functions from 0x8012CD60 to 0x8012CFA0, found by decomp-toolkit. */
#include "common.h"

typedef struct Node {
    struct Node *next;
    struct Node *prev;
    u32 key;
    s32 val;
} Node;

s32 fn_8012CD60(void *arg0) {
    M2C_FIELD(arg0, void **, 0xFC) = (void *) M2C_FIELD(arg0, void **, 0xF8);
    return M2C_FIELD(M2C_FIELD(arg0, void **, 0xF8), s32 *, 8);
}
