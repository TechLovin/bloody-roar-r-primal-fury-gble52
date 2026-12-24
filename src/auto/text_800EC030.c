/* Functions from 0x800EC030 to 0x800EC708, found by decomp-toolkit. */
#include "common.h"

typedef struct { int a; int b; int c; } FragmentInfo;
extern FragmentInfo fragmentinfo_801CDBE8[1];

#pragma push
#pragma optimization_level 2
#pragma peephole off
void __unregister_fragment(int i) {
    FragmentInfo *f;
    if (i >= 0 && i < 1) {
        f = &fragmentinfo_801CDBE8[i];
        f->c = f->b = f->a = 0;
    }
}
int __register_fragment(int a, int b) {
    FragmentInfo *f = fragmentinfo_801CDBE8;
    if (f->c == 0) {
        f->a = a;
        f->b = b;
        f->c = 1;
        return 0;
    }
    return -1;
}
#pragma pop
extern double lbl_8017A308[3];
extern double lbl_8017A308[];
s32 fn_800EC0A0(f32 farg0) {
    f32 var_f2;
    s32 temp_cr0_lt;
    s32 var_r3;

    var_r3 = 0;
    temp_cr0_lt = farg0 < (f32) M2C_FIELD(&lbl_8017A308, f64 *, 0);
    M2C_ERROR(/* "fcmpu $cr6, $f1, $f3" is not supported, the first arg is not $cr0 */);
    if (temp_cr0_lt == 0) {
        var_r3 = -1;
        if (temp_cr0_lt != 0) {
            M2C_ERROR(/* "fcmpu $cr7, $f1, $f4" is not supported, the first arg is not $cr0 */);
            var_f2 = farg0;
            if (temp_cr0_lt == 0) {
                var_f2 = (f32) ((f64) farg0 - M2C_FIELD(&lbl_8017A308, f64 *, 0x10));
            }
            var_r3 = (s32) var_f2;
            if (temp_cr0_lt == 0) {
                var_r3 += 0x80000000;
            }
        }
    }
    return var_r3;
}

unsigned long long __div2u(unsigned long long a, unsigned long long b) {
    return a / b;
}

long long fn_800EC1E8(long long a, long long b) {
    return a / b;
}

unsigned long long __mod2u(unsigned long long a, unsigned long long b) {
    return a % b;
}

long long fn_800EC404(long long a, long long b) {
    return a / b;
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
    union { double d; struct { unsigned int hi, lo; } w; } x;
    union { long long ll; struct { unsigned int hi, lo; } w; } r;
    unsigned int hi, lo, sign;
    unsigned int e;
    int s;
    x.d = d;
    hi = x.w.hi;
    lo = x.w.lo;
    sign = hi;
    e = (hi >> 20) & 0x7ff;
    if (e < 0x3ff) return 0;
    hi = (hi & 0xFFFFF) | 0x100000;
    s = e - 0x433;
    if (s < 0) {
        s = -s;
        lo = (lo >> s) | (hi << (32 - s)) | (hi >> (s - 32));
        hi = hi >> s;
    } else if (s > 10) {
        if (sign & 0x80000000) return 0x8000000000000000LL;
        return 0x7FFFFFFFFFFFFFFFLL;
    } else {
        hi = (hi << s) | (lo >> (32 - s)) | (lo << (s - 32));
        lo = lo << s;
    }
    r.w.hi = hi;
    r.w.lo = lo;
    if (sign & 0x80000000) return -r.ll;
    return r.ll;
}

extern int _SDA2_BASE_;
int GetR2__Fv_800EC700(void) { register int r = (int)&_SDA2_BASE_; return r; }

