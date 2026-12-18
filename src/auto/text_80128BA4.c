/* Functions from 0x80128BA4 to 0x80128BB4, found by decomp-toolkit. */
#include "common.h"

s32 fn_80128BA4(void *arg0, void *arg1) {
    return M2C_FIELD(arg0, u16 *, 4) - M2C_FIELD(arg1, u16 *, 4);
}
