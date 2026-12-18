/* Functions from 0x800EC030 to 0x800EC708, found by decomp-toolkit. */
#include "common.h"

typedef struct { int a; int b; int c; } FragmentInfo;
extern FragmentInfo fragmentinfo_801CDBE8[1];

unsigned long long __div2u(unsigned long long a, unsigned long long b) {
    return a / b;
}

unsigned long long __mod2u(unsigned long long a, unsigned long long b) {
    return a % b;
}

s32 fn_800EC510(s32 arg0, u32 arg1, s32 arg2) {
    return (arg0 << arg2) | (arg1 >> (0x20 - arg2)) | (arg1 << (arg2 - 0x20));
}

unsigned long long fn_800EC534(unsigned long long a, int n) {
    return a >> n;
}

long long fn_800EC558(long long a, int n) {
    return a >> n;
}

float fn_800EC580(long long a) {
    return (float)a;
}

long long fn_800EC634(double d) {
    return (long long)d;
}

