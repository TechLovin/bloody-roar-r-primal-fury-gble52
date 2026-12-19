// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

typedef struct {
    char gpr;
    char fpr;
    char reserved[2];
    char *input_arg_area;
    char *reg_save_area;
} __va_list_struct;
typedef __va_list_struct va_list[1];
#define va_start(ap, fmt) ((void)fmt, __builtin_va_info(&ap))
#define va_arg(ap, t) (*(t *)__va_arg(ap, 1))
#define va_end(ap) ((void)0)
extern void *__va_arg(__va_list_struct *ap, unsigned char type);
extern void fn_80137D80(void);
extern void fn_80137D48(void);
extern s32 fn_80123EB0(s32, s32, s32, s32, u8);
extern void fn_801240B4(s32, u8, u8);
extern void fn_8012419C(s32, u8, u16);
extern u8 lbl_801FFCC4[8];

s32 fn_80124F10(s32 a, s32 b, s32 c, s32 d, u8 count, ...) {
    s32 h;
    u8 i;
    u8 type;
    s32 val;
    __va_list_struct ap;
    fn_80137D80();
    h = fn_80123EB0(a, b, c, d, lbl_801FFCC4[(u8)d * 2 + 1]);
    if ((u32)(h + 0x10000) != 0xFFFF && count != 0) {
        __builtin_va_info(&ap);
        for (i = 0; i < count; i++) {
            type = *(s32 *)__va_arg(&ap, 1);
            val = *(s32 *)__va_arg(&ap, 1);
            if (type < 0x40 || type == 0x80 || type == 0x84) {
                fn_8012419C(h, type, val);
            } else {
                fn_801240B4(h, type, val);
            }
        }
    }
    fn_80137D48();
    return h;
}
