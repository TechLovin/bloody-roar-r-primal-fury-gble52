/* 0x8015933C-0x8015A92C. File name from an assert. */
#include "common.h"
#include <math.h>

#define DEG_TO_RAD (M_PI / 180)
#define RAD_TO_DEG (180 / M_PI)

#define HSD_ASSERT(line, cond) if (!(cond)) __assert("bytecode.c", line, #cond)
/* Operators with two operands need both on the stack. */
#define HSD_ASSERT2(line) HSD_ASSERT(line, stack); HSD_ASSERT(line, stack->next)
/* The stack holds raw words: the bits of a float, to store in one. */
#define FLOAT_BITS(x) (*(s32 *) &(x))

typedef union ByteCodeValue {
    f32 f;
    s32 d;
} ByteCodeValue;

typedef struct ByteCodeStack {
    struct ByteCodeStack *next;
    ByteCodeValue data;
} ByteCodeStack;

extern void OSReport(const char *, ...);
extern void __assert(const char *, int, const char *);
extern void HSD_Panic(const char *, int, const char *);
extern ByteCodeStack *HSD_SListAllocAndPrepend(ByteCodeStack *, s32);
extern ByteCodeStack *HSD_SListRemove(ByteCodeStack *);
extern s32 HSD_Randi(s32);
extern f32 HSD_Randf(void);
extern f32 sin(f32);
extern f32 cos(f32);
extern f32 asinf(f32);
extern f32 acosf(f32);
extern f32 atan(f32);
extern f32 atan2(f32, f32);
extern f32 expf(f32);

static inline f32 atan2f(f32 y, f32 x) {
    if (x == 0.0f) {
        return y >= 0.0f ? M_PI_2_F : -M_PI_2_F;
    }
    return atan2(y, x);
}

f32 HSD_ByteCodeEval(u8 *bytecode, f32 *args, u32 nb_args) {
    ByteCodeStack *stack = NULL;
    u8 opcode;
    ByteCodeValue val;
    ByteCodeValue top;

    if (bytecode == NULL) {
        return 0.0f;
    }
    while (TRUE) {
        opcode = *bytecode++;
        switch (opcode) {
        case 0x16:
            val.f = sqrtf(stack->data.f);
            stack->data.d = val.d;
            break;
        case 0x1B:
            top.f = stack->data.f;
            stack = HSD_SListRemove(stack);
            val.f = fmodf(stack->data.f, top.f);
            stack->data.d = val.d;
            break;
        case 0x26:
            top.f = stack->data.f;
            stack = HSD_SListRemove(stack);
            val.f = RAD_TO_DEG * atan2f(stack->data.f, top.f);
            stack->data.d = val.d;
            break;
        }
    }
}
