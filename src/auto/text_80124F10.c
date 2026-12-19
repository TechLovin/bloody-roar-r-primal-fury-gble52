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
extern u8 lbl_801FFCC4[];
