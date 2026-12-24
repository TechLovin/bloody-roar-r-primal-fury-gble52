/* 0x8015933C-0x8015A92C. File name from an assert. */
#include "common.h"
#include <math.h>

#define DEG_TO_RAD (M_PI / 180)
#define RAD_TO_DEG (180 / M_PI)

#define HSD_ASSERT(line, cond) if (!(cond)) __assert("bytecode.c", line, #cond)
/* Operators with two operands need both on the stack. */
#define HSD_ASSERT2(line) HSD_ASSERT(line, stack); HSD_ASSERT(line, stack->next)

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
    ByteCodeStack *list;
    int nb_operand = 0;
    u32 operand;
    u8 opcode;
    u32 i;
    s32 d, e;
    ByteCodeValue val;
    ByteCodeValue top;

    if (bytecode == NULL) {
        return 0.0f;
    }
    while (TRUE) {
        if (nb_operand > 0) {
            operand = (operand << 8) | *bytecode++;
            if (--nb_operand == 0) {
                switch (opcode) {
                case 0x02:
                    HSD_ASSERT(0x119, operand < nb_args);
                    stack = HSD_SListAllocAndPrepend(stack, ((s32 *)args)[operand]);
                    break;
                case 0x05:
                    for (d = 0; d < operand; d++) {
                        stack = HSD_SListRemove(stack);
                    }
                    break;
                case 0x3C:
                    list = stack;
                    for (i = 0; list != NULL && i < operand; i++) {
                        list = list->next;
                    }
                    if (list == NULL) {
                        OSReport("specified stack doesn't exist (%d).\n", operand);
                        HSD_Panic("bytecode.c", 0x12B, "");
                    } else {
                        stack = HSD_SListAllocAndPrepend(stack, list->data.d);
                    }
                    break;
                case 0x03:
                    HSD_ASSERT(0x133, stack);
                    if (stack->data.d != 0) {
                        bytecode += operand;
                    }
                    stack = HSD_SListRemove(stack);
                    break;
                case 0x04:
                    bytecode += operand;
                    break;
                case 0x06:
                    stack = HSD_SListAllocAndPrepend(stack, operand);
                    break;
                case 0xFF:
                    HSD_Panic("bytecode.c", 0x143, "not yet implemented.\n");
                default:
                    HSD_Panic("bytecode.c", 0x146, "unexpected byte code.\n");
                    break;
                }
            }
        } else {
            opcode = *bytecode++;
            switch (opcode) {
            case 0x00:
                break;
            case 0x01:
                HSD_ASSERT(0x153, stack);
                top.f = stack->data.f;
                while (stack != NULL) {
                    stack = HSD_SListRemove(stack);
                }
                return top.f;
            case 0x05:
            case 0x3C:
            case 0xFF:
                nb_operand = 1;
                operand = 0;
                break;
            case 0x02:
            case 0x03:
            case 0x04:
                nb_operand = 2;
                operand = 0;
                break;
            case 0x06:
                nb_operand = 4;
                operand = 0;
                break;
            case 0x07:
                HSD_ASSERT(0x178, stack);
                stack->data.d = stack->data.f;
                break;
            case 0x08:
                HSD_ASSERT(0x17D, stack);
                val.f = stack->data.d;
                stack->data.d = val.d;
                break;
            case 0x09:
                HSD_ASSERT(0x183, stack);
                val.f = -stack->data.f;
                stack->data.d = val.d;
                break;
            case 0x0A:
                HSD_ASSERT(0x189, stack);
                stack->data.d = -stack->data.d;
                break;
            case 0x0B:
                HSD_ASSERT(0x18F, stack);
                stack->data.d = HSD_Randi(2);
                break;
            case 0x0C:
                HSD_ASSERT(0x195, stack);
                val.f = HSD_Randf();
                stack->data.d = val.d;
                break;
            case 0x0D:
                HSD_ASSERT(0x19B, stack);
                val.f = sin(DEG_TO_RAD * stack->data.f);
                stack->data.d = val.d;
                break;
            case 0x0E:
                HSD_ASSERT(0x1A1, stack);
                val.f = cos(DEG_TO_RAD * stack->data.f);
                stack->data.d = val.d;
                break;
            case 0x0F:
                HSD_ASSERT(0x1A7, stack);
                val.f = tanf(DEG_TO_RAD * stack->data.f);
                stack->data.d = val.d;
                break;
            case 0x10:
                HSD_ASSERT(0x1AD, stack);
                val.f = RAD_TO_DEG * asinf(stack->data.f);
                stack->data.d = val.d;
                break;
            case 0x11:
                HSD_ASSERT(0x1B3, stack);
                val.f = RAD_TO_DEG * acosf(stack->data.f);
                stack->data.d = val.d;
                break;
            case 0x12:
                HSD_ASSERT(0x1B9, stack);
                val.f = RAD_TO_DEG * atan(stack->data.f);
                stack->data.d = val.d;
                break;
            case 0x13:
                HSD_ASSERT(0x1BF, stack);
                val.f = logf(stack->data.f);
                stack->data.d = val.d;
                break;
            case 0x14:
                HSD_ASSERT(0x1C5, stack);
                val.f = expf(stack->data.f);
                stack->data.d = val.d;
                break;
            case 0x15:
                HSD_ASSERT(0x1CB, stack);
                if (stack->data.f < 0.0f) {
                    val.f = -stack->data.f;
                    stack->data.d = val.d;
                }
                break;
            case 0x28:
                HSD_ASSERT(0x1D3, stack);
                if (stack->data.d < 0) {
                    stack->data.d = -stack->data.d;
                }
                break;
            case 0x16:
                HSD_ASSERT(0x1DA, stack);
                val.f = sqrtf(stack->data.f);
                stack->data.d = val.d;
                break;
            case 0x31:
                HSD_ASSERT(0x1E0, stack);
                stack->data.d = !stack->data.d;
                break;
            case 0x17:
                HSD_ASSERT2(0x1F5);
                top.f = stack->data.f;
                stack = HSD_SListRemove(stack);
                val.f = stack->data.f + top.f;
                stack->data.d = val.d;
                break;
            case 0x18:
                HSD_ASSERT2(0x1FB);
                top.f = stack->data.f;
                stack = HSD_SListRemove(stack);
                val.f = stack->data.f - top.f;
                stack->data.d = val.d;
                break;
            case 0x19:
                HSD_ASSERT2(0x201);
                top.f = stack->data.f;
                stack = HSD_SListRemove(stack);
                val.f = stack->data.f * top.f;
                stack->data.d = val.d;
                break;
            case 0x1A:
                HSD_ASSERT2(0x207);
                top.f = stack->data.f;
                stack = HSD_SListRemove(stack);
                val.f = stack->data.f / top.f;
                stack->data.d = val.d;
                break;
            case 0x1B:
                HSD_ASSERT2(0x20D);
                top.f = stack->data.f;
                stack = HSD_SListRemove(stack);
                val.f = fmodf(stack->data.f, top.f);
                stack->data.d = val.d;
                break;
            case 0x1C:
                HSD_ASSERT2(0x213);
                d = stack->data.d;
                stack = HSD_SListRemove(stack);
                stack->data.d = stack->data.d + d;
                break;
            case 0x1D:
                HSD_ASSERT2(0x218);
                d = stack->data.d;
                stack = HSD_SListRemove(stack);
                stack->data.d = stack->data.d - d;
                break;
            case 0x1E:
                HSD_ASSERT2(0x21D);
                d = stack->data.d;
                stack = HSD_SListRemove(stack);
                stack->data.d = stack->data.d * d;
                break;
            case 0x1F:
                HSD_ASSERT2(0x222);
                d = stack->data.d;
                stack = HSD_SListRemove(stack);
                stack->data.d = stack->data.d / d;
                break;
            case 0x20:
                HSD_ASSERT2(0x227);
                d = stack->data.d;
                stack = HSD_SListRemove(stack);
                stack->data.d = stack->data.d % d;
                break;
            case 0x21:
                HSD_ASSERT2(0x22C);
                top.f = stack->data.f;
                stack = HSD_SListRemove(stack);
                val.f = powf(stack->data.f, top.f);
                stack->data.d = val.d;
                break;
            case 0x22:
                HSD_ASSERT2(0x232);
                top.f = stack->data.f;
                stack = HSD_SListRemove(stack);
                if (stack->data.f > top.f) {
                    stack->data.d = top.d;
                }
                break;
            case 0x23:
                HSD_ASSERT2(0x239);
                top.f = stack->data.f;
                stack = HSD_SListRemove(stack);
                if (stack->data.f < top.f) {
                    stack->data.d = top.d;
                }
                break;
            case 0x24:
                HSD_ASSERT2(0x240);
                d = stack->data.d;
                stack = HSD_SListRemove(stack);
                if (stack->data.d > d) {
                    stack->data.d = d;
                }
                break;
            case 0x25:
                HSD_ASSERT2(0x247);
                d = stack->data.d;
                stack = HSD_SListRemove(stack);
                if (stack->data.d < d) {
                    stack->data.d = d;
                }
                break;
            case 0x26:
                HSD_ASSERT2(0x24E);
                top.f = stack->data.f;
                stack = HSD_SListRemove(stack);
                val.f = RAD_TO_DEG * atan2f(stack->data.f, top.f);
                stack->data.d = val.d;
                break;
            case 0x33:
                HSD_ASSERT2(0x254);
                top.f = stack->data.f;
                stack = HSD_SListRemove(stack);
                stack->data.d = stack->data.f < top.f;
                break;
            case 0x34:
                HSD_ASSERT2(0x259);
                top.f = stack->data.f;
                stack = HSD_SListRemove(stack);
                stack->data.d = stack->data.f > top.f;
                break;
            case 0x35:
                HSD_ASSERT2(0x25E);
                top.f = stack->data.f;
                stack = HSD_SListRemove(stack);
                stack->data.d = stack->data.f <= top.f;
                break;
            case 0x36:
                HSD_ASSERT2(0x263);
                top.f = stack->data.f;
                stack = HSD_SListRemove(stack);
                stack->data.d = stack->data.f >= top.f;
                break;
            case 0x37:
                HSD_ASSERT2(0x268);
                top.f = stack->data.f;
                stack = HSD_SListRemove(stack);
                stack->data.d = stack->data.f == top.f;
                break;
            case 0x38:
                HSD_ASSERT2(0x26D);
                top.f = stack->data.f;
                stack = HSD_SListRemove(stack);
                stack->data.d = stack->data.f != top.f;
                break;
            case 0x29:
                HSD_ASSERT2(0x272);
                d = stack->data.d;
                stack = HSD_SListRemove(stack);
                stack->data.d = stack->data.d < d;
                break;
            case 0x2A:
                HSD_ASSERT2(0x277);
                d = stack->data.d;
                stack = HSD_SListRemove(stack);
                stack->data.d = stack->data.d > d;
                break;
            case 0x2B:
                HSD_ASSERT2(0x27C);
                d = stack->data.d;
                stack = HSD_SListRemove(stack);
                stack->data.d = stack->data.d <= d;
                break;
            case 0x2C:
                HSD_ASSERT2(0x281);
                d = stack->data.d;
                stack = HSD_SListRemove(stack);
                stack->data.d = stack->data.d >= d;
                break;
            case 0x2D:
                HSD_ASSERT2(0x286);
                d = stack->data.d;
                stack = HSD_SListRemove(stack);
                stack->data.d = stack->data.d == d;
                break;
            case 0x2E:
                HSD_ASSERT2(0x28B);
                d = stack->data.d;
                stack = HSD_SListRemove(stack);
                stack->data.d = stack->data.d != d;
                break;
            case 0x2F:
                HSD_ASSERT2(0x290);
                d = stack->data.d;
                stack = HSD_SListRemove(stack);
                stack->data.d = stack->data.d && d;
                break;
            case 0x30:
                HSD_ASSERT2(0x295);
                d = stack->data.d;
                stack = HSD_SListRemove(stack);
                stack->data.d = stack->data.d || d;
                break;
            case 0x32:
                HSD_ASSERT2(0x29A);
                d = stack->data.d;
                stack = HSD_SListRemove(stack);
                stack->data.d = (!stack->data.d && d) || (stack->data.d && !d);
                break;
            case 0x39:
                HSD_ASSERT2(0x29F);
                d = stack->data.d;
                stack = HSD_SListRemove(stack);
                stack->data.d = stack->data.d & d;
                break;
            case 0x3A:
                HSD_ASSERT2(0x2A4);
                d = stack->data.d;
                stack = HSD_SListRemove(stack);
                stack->data.d = stack->data.d | d;
                break;
            case 0x3B:
                HSD_ASSERT2(0x2A9);
                d = stack->data.d;
                stack = HSD_SListRemove(stack);
                stack->data.d = stack->data.d ^ d;
                break;
            case 0x27:
                HSD_ASSERT2(0x2AF);
                d = stack->data.d;
                stack = HSD_SListRemove(stack);
                e = stack->data.d;
                stack->data.d = e + HSD_Randi(d - e + 1);
                break;
            default:
                OSReport("unexpected opcode 0x%x.\n", opcode);
                HSD_Panic("bytecode.c", 0x2B5, "");
                break;
            }
        }
    }
}
