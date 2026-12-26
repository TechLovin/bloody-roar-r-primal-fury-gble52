/* 0x8015933C-0x8015A92C. File name from an assert. */
#include "common.h"

#include <math.h>
#include "sysdolphin/baselib/bytecode.h"
#include "sysdolphin/baselib/debug.h"
#include "sysdolphin/baselib/list.h"
#include "sysdolphin/baselib/random.h"
#include "dolphin/os.h"

#define DEG_TO_RAD (M_PI / 180)
#define RAD_TO_DEG (180 / M_PI)
#define DegToRad(a) ((a) * DEG_TO_RAD)
#define RadToDeg(a) ((a) * RAD_TO_DEG)

/* Operators with two operands need both on the stack. */
#define HSD_ASSERT2(line) HSD_ASSERT("bytecode.c", line, stack); HSD_ASSERT("bytecode.c", line, stack->next)
/* The stack holds raw words: the bits of a float, to store in one. */
#define FLOAT_BITS(x) (*(s32 *) &(x))

typedef union ByteCodeValue {
    f32 f;
    s32 d;
} ByteCodeValue;

typedef struct ByteCodeStack {
    /* 0x0 */ struct ByteCodeStack *next;
    /* 0x4 */ ByteCodeValue data;
} ByteCodeStack;


static inline f32 atan2f(f32 y, f32 x) {
    if (x == 0.0f) {
        if (y >= 0.0f) {
            return M_PI_2_F;
        } else {
            return -M_PI_2_F;
        }
    } else {
        return atan2(y, x);
    }
}

/* x modulo m; the modulus comes first, as it is popped first. */
static inline f32 bc_fmodf(f32 m, f32 x) {
    s64 i;
    if (fabsf(m) > fabsf(x)) {
        return x;
    }
    i = x / m;
    return x - m * (f32) i;
}

f32 HSD_ByteCodeEval(u8 *bytecode, f32 *args, u32 nb_args) {
    ByteCodeStack *stack = NULL;
    ByteCodeStack *list;
    int nb_operand = 0;
    u32 operand;
    u8 opcode;
    u32 i;
    s32 lo, hi;
    f32 arg;
    f32 val;
    f32 top;

    if (bytecode == NULL) {
        return 0.0f;
    }
    while (TRUE) {
        if (nb_operand > 0) {
            operand = (operand << 8) | *bytecode++;
            if (--nb_operand == 0) {
                switch (opcode) {
                case 0x02:
                    HSD_ASSERT("bytecode.c", 0x119, operand < nb_args);
                    stack = (ByteCodeStack *) (HSD_SListAllocAndPrepend((HSD_SList *) stack, (void *) (((s32 *)args)[operand])));
                    break;
                case 0x05: {
                    u32 n;
                    for (n = 0; n < operand; n++) {
                        stack = (ByteCodeStack *) HSD_SListRemove((HSD_SList *) stack);
                    }
                    break;
                }
                case 0x3C:
                    list = stack;
                    for (i = 0; list != NULL && i < operand; i++) {
                        list = list->next;
                    }
                    if (list == NULL) {
                        OSReport("specified stack doesn't exist (%d).\n", operand);
                        HSD_Panic("bytecode.c", 0x12B, "");
                    } else {
                        stack = (ByteCodeStack *) HSD_SListAllocAndPrepend((HSD_SList *) stack, (void *) list->data.d);
                    }
                    break;
                case 0x03:
                    HSD_ASSERT("bytecode.c", 0x133, stack);
                    if (stack->data.d != 0) {
                        bytecode += operand;
                    }
                    stack = (ByteCodeStack *) HSD_SListRemove((HSD_SList *) stack);
                    break;
                case 0x04:
                    bytecode += operand;
                    break;
                case 0x06:
                    stack = (ByteCodeStack *) HSD_SListAllocAndPrepend((HSD_SList *) stack, (void *) operand);
                    break;
                case 0xFF:
                    HSD_Panic("bytecode.c", 0x143, "not yet implemented.\n");
                default:
                    HSD_Panic("bytecode.c", 0x146, "unexpected byte code.\n");
                    break;
                }
            }
            continue;
        }
        opcode = *bytecode++;
        switch (opcode) {
        case 0x00:
            break;
        case 0x01:
            HSD_ASSERT("bytecode.c", 0x153, stack);
            top = stack->data.f;
            while (stack != NULL) {
                stack = (ByteCodeStack *) HSD_SListRemove((HSD_SList *) stack);
            }
            return top;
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
            HSD_ASSERT("bytecode.c", 0x178, stack);
            stack->data.d = stack->data.f;
            break;
        case 0x08:
            HSD_ASSERT("bytecode.c", 0x17D, stack);
            val = stack->data.d;
            stack->data.d = FLOAT_BITS(val);
            break;
        case 0x09:
            HSD_ASSERT("bytecode.c", 0x183, stack);
            val = -stack->data.f;
            stack->data.d = FLOAT_BITS(val);
            break;
        case 0x0A:
            HSD_ASSERT("bytecode.c", 0x189, stack);
            stack->data.d = -stack->data.d;
            break;
        case 0x0B:
            HSD_ASSERT("bytecode.c", 0x18F, stack);
            stack->data.d = HSD_Randi(2);
            break;
        case 0x0C:
            HSD_ASSERT("bytecode.c", 0x195, stack);
            val = HSD_Randf();
            stack->data.d = FLOAT_BITS(val);
            break;
        case 0x0D:
            HSD_ASSERT("bytecode.c", 0x19B, stack);
            arg = DegToRad(stack->data.f);
            val = sin(arg);
            stack->data.d = FLOAT_BITS(val);
            break;
        case 0x0E:
            HSD_ASSERT("bytecode.c", 0x1A1, stack);
            arg = DegToRad(stack->data.f);
            val = cos(arg);
            stack->data.d = FLOAT_BITS(val);
            break;
        case 0x0F:
            HSD_ASSERT("bytecode.c", 0x1A7, stack);
            arg = DegToRad(stack->data.f);
            val = tanf(arg);
            stack->data.d = FLOAT_BITS(val);
            break;
        case 0x10:
            HSD_ASSERT("bytecode.c", 0x1AD, stack);
            arg = stack->data.f;
            val = RadToDeg(asinf(arg));
            stack->data.d = FLOAT_BITS(val);
            break;
        case 0x11:
            HSD_ASSERT("bytecode.c", 0x1B3, stack);
            arg = stack->data.f;
            val = RadToDeg(acosf(arg));
            stack->data.d = FLOAT_BITS(val);
            break;
        case 0x12:
            HSD_ASSERT("bytecode.c", 0x1B9, stack);
            arg = stack->data.f;
            val = RadToDeg(atan(arg));
            stack->data.d = FLOAT_BITS(val);
            break;
        case 0x13:
            HSD_ASSERT("bytecode.c", 0x1BF, stack);
            val = logf(stack->data.f);
            stack->data.d = FLOAT_BITS(val);
            break;
        case 0x14:
            HSD_ASSERT("bytecode.c", 0x1C5, stack);
            val = expf(stack->data.f);
            stack->data.d = FLOAT_BITS(val);
            break;
        case 0x15:
            HSD_ASSERT("bytecode.c", 0x1CB, stack);
            if (stack->data.f < 0.0f) {
                val = -stack->data.f;
                stack->data.d = FLOAT_BITS(val);
            }
            break;
        case 0x28:
            HSD_ASSERT("bytecode.c", 0x1D3, stack);
            if (stack->data.d < 0) {
                stack->data.d = -stack->data.d;
            }
            break;
        case 0x16:
            HSD_ASSERT("bytecode.c", 0x1DA, stack);
            val = sqrtf(stack->data.f);
            stack->data.d = FLOAT_BITS(val);
            break;
        case 0x31:
            HSD_ASSERT("bytecode.c", 0x1E0, stack);
            stack->data.d = !stack->data.d;
            break;
        case 0x17:
            HSD_ASSERT2(0x1F5);
            top = stack->data.f;
            stack = (ByteCodeStack *) HSD_SListRemove((HSD_SList *) stack);
            val = stack->data.f + top;
            stack->data.d = FLOAT_BITS(val);
            break;
        case 0x18:
            HSD_ASSERT2(0x1FB);
            top = stack->data.f;
            stack = (ByteCodeStack *) HSD_SListRemove((HSD_SList *) stack);
            val = stack->data.f - top;
            stack->data.d = FLOAT_BITS(val);
            break;
        case 0x19:
            HSD_ASSERT2(0x201);
            top = stack->data.f;
            stack = (ByteCodeStack *) HSD_SListRemove((HSD_SList *) stack);
            val = stack->data.f * top;
            stack->data.d = FLOAT_BITS(val);
            break;
        case 0x1A:
            HSD_ASSERT2(0x207);
            top = stack->data.f;
            stack = (ByteCodeStack *) HSD_SListRemove((HSD_SList *) stack);
            val = stack->data.f / top;
            stack->data.d = FLOAT_BITS(val);
            break;
        case 0x1B:
            HSD_ASSERT2(0x20D);
            top = stack->data.f;
            stack = (ByteCodeStack *) HSD_SListRemove((HSD_SList *) stack);
            val = bc_fmodf(top, stack->data.f);
            stack->data.d = FLOAT_BITS(val);
            break;
        case 0x1C: {
            s32 d;
            HSD_ASSERT2(0x213);
            d = stack->data.d;
            stack = (ByteCodeStack *) HSD_SListRemove((HSD_SList *) stack);
            stack->data.d = stack->data.d + d;
            break;
        }
        case 0x1D: {
            s32 d;
            HSD_ASSERT2(0x218);
            d = stack->data.d;
            stack = (ByteCodeStack *) HSD_SListRemove((HSD_SList *) stack);
            stack->data.d = stack->data.d - d;
            break;
        }
        case 0x1E: {
            s32 d;
            HSD_ASSERT2(0x21D);
            d = stack->data.d;
            stack = (ByteCodeStack *) HSD_SListRemove((HSD_SList *) stack);
            stack->data.d = stack->data.d * d;
            break;
        }
        case 0x1F: {
            s32 d;
            HSD_ASSERT2(0x222);
            d = stack->data.d;
            stack = (ByteCodeStack *) HSD_SListRemove((HSD_SList *) stack);
            stack->data.d = stack->data.d / d;
            break;
        }
        case 0x20: {
            s32 d;
            HSD_ASSERT2(0x227);
            d = stack->data.d;
            stack = (ByteCodeStack *) HSD_SListRemove((HSD_SList *) stack);
            stack->data.d = stack->data.d % d;
            break;
        }
        case 0x21:
            HSD_ASSERT2(0x22C);
            top = stack->data.f;
            stack = (ByteCodeStack *) HSD_SListRemove((HSD_SList *) stack);
            val = powf(stack->data.f, top);
            stack->data.d = FLOAT_BITS(val);
            break;
        case 0x22:
            HSD_ASSERT2(0x232);
            top = stack->data.f;
            stack = (ByteCodeStack *) HSD_SListRemove((HSD_SList *) stack);
            if (stack->data.f > top) {
                stack->data.d = FLOAT_BITS(top);
            }
            break;
        case 0x23:
            HSD_ASSERT2(0x239);
            top = stack->data.f;
            stack = (ByteCodeStack *) HSD_SListRemove((HSD_SList *) stack);
            if (stack->data.f < top) {
                stack->data.d = FLOAT_BITS(top);
            }
            break;
        case 0x24: {
            s32 d;
            HSD_ASSERT2(0x240);
            d = stack->data.d;
            stack = (ByteCodeStack *) HSD_SListRemove((HSD_SList *) stack);
            if (stack->data.d > d) {
                stack->data.d = d;
            }
            break;
        }
        case 0x25: {
            s32 d;
            HSD_ASSERT2(0x247);
            d = stack->data.d;
            stack = (ByteCodeStack *) HSD_SListRemove((HSD_SList *) stack);
            if (stack->data.d < d) {
                stack->data.d = d;
            }
            break;
        }
        case 0x26:
            HSD_ASSERT2(0x24E);
            top = stack->data.f;
            stack = (ByteCodeStack *) HSD_SListRemove((HSD_SList *) stack);
            val = RadToDeg(atan2f(stack->data.f, top));
            stack->data.d = FLOAT_BITS(val);
            break;
        case 0x33:
            HSD_ASSERT2(0x254);
            top = stack->data.f;
            stack = (ByteCodeStack *) HSD_SListRemove((HSD_SList *) stack);
            stack->data.d = stack->data.f < top;
            break;
        case 0x34:
            HSD_ASSERT2(0x259);
            top = stack->data.f;
            stack = (ByteCodeStack *) HSD_SListRemove((HSD_SList *) stack);
            stack->data.d = stack->data.f > top;
            break;
        case 0x35:
            HSD_ASSERT2(0x25E);
            top = stack->data.f;
            stack = (ByteCodeStack *) HSD_SListRemove((HSD_SList *) stack);
            stack->data.d = stack->data.f <= top;
            break;
        case 0x36:
            HSD_ASSERT2(0x263);
            top = stack->data.f;
            stack = (ByteCodeStack *) HSD_SListRemove((HSD_SList *) stack);
            stack->data.d = stack->data.f >= top;
            break;
        case 0x37:
            HSD_ASSERT2(0x268);
            top = stack->data.f;
            stack = (ByteCodeStack *) HSD_SListRemove((HSD_SList *) stack);
            stack->data.d = stack->data.f == top;
            break;
        case 0x38:
            HSD_ASSERT2(0x26D);
            top = stack->data.f;
            stack = (ByteCodeStack *) HSD_SListRemove((HSD_SList *) stack);
            stack->data.d = stack->data.f != top;
            break;
        case 0x29: {
            s32 d;
            HSD_ASSERT2(0x272);
            d = stack->data.d;
            stack = (ByteCodeStack *) HSD_SListRemove((HSD_SList *) stack);
            stack->data.d = stack->data.d < d;
            break;
        }
        case 0x2A: {
            s32 d;
            HSD_ASSERT2(0x277);
            d = stack->data.d;
            stack = (ByteCodeStack *) HSD_SListRemove((HSD_SList *) stack);
            stack->data.d = stack->data.d > d;
            break;
        }
        case 0x2B: {
            s32 d;
            HSD_ASSERT2(0x27C);
            d = stack->data.d;
            stack = (ByteCodeStack *) HSD_SListRemove((HSD_SList *) stack);
            stack->data.d = stack->data.d <= d;
            break;
        }
        case 0x2C: {
            s32 d;
            HSD_ASSERT2(0x281);
            d = stack->data.d;
            stack = (ByteCodeStack *) HSD_SListRemove((HSD_SList *) stack);
            stack->data.d = stack->data.d >= d;
            break;
        }
        case 0x2D: {
            s32 d;
            HSD_ASSERT2(0x286);
            d = stack->data.d;
            stack = (ByteCodeStack *) HSD_SListRemove((HSD_SList *) stack);
            stack->data.d = stack->data.d == d;
            break;
        }
        case 0x2E: {
            s32 d;
            HSD_ASSERT2(0x28B);
            d = stack->data.d;
            stack = (ByteCodeStack *) HSD_SListRemove((HSD_SList *) stack);
            stack->data.d = stack->data.d != d;
            break;
        }
        case 0x2F: {
            s32 d;
            HSD_ASSERT2(0x290);
            d = stack->data.d;
            stack = (ByteCodeStack *) HSD_SListRemove((HSD_SList *) stack);
            stack->data.d = stack->data.d && d;
            break;
        }
        case 0x30: {
            s32 d;
            HSD_ASSERT2(0x295);
            d = stack->data.d;
            stack = (ByteCodeStack *) HSD_SListRemove((HSD_SList *) stack);
            stack->data.d = stack->data.d || d;
            break;
        }
        case 0x32: {
            s32 d;
            HSD_ASSERT2(0x29A);
            d = stack->data.d;
            stack = (ByteCodeStack *) HSD_SListRemove((HSD_SList *) stack);
            stack->data.d = (!stack->data.d && d) || (stack->data.d && !d);
            break;
        }
        case 0x39: {
            s32 d;
            HSD_ASSERT2(0x29F);
            d = stack->data.d;
            stack = (ByteCodeStack *) HSD_SListRemove((HSD_SList *) stack);
            stack->data.d = stack->data.d & d;
            break;
        }
        case 0x3A: {
            s32 d;
            HSD_ASSERT2(0x2A4);
            d = stack->data.d;
            stack = (ByteCodeStack *) HSD_SListRemove((HSD_SList *) stack);
            stack->data.d = stack->data.d | d;
            break;
        }
        case 0x3B: {
            s32 d;
            HSD_ASSERT2(0x2A9);
            d = stack->data.d;
            stack = (ByteCodeStack *) HSD_SListRemove((HSD_SList *) stack);
            stack->data.d = stack->data.d ^ d;
            break;
        }
        case 0x27:
            HSD_ASSERT2(0x2AF);
            hi = stack->data.d;
            stack = (ByteCodeStack *) HSD_SListRemove((HSD_SList *) stack);
            lo = stack->data.d;
            stack->data.d = lo + HSD_Randi(hi - lo + 1);
            break;
        default:
            OSReport("unexpected opcode 0x%x.\n", opcode);
            HSD_Panic("bytecode.c", 0x2B5, "");
            break;
        }
    }
}
