/* musyx/runtime/hw_volconv.c: 0x80132478-0x80132C10. MusyX, the sound library; file and function names from the public MusyX source (AxioDL/musyx), whose compiled code matches (docs/library_functions.tsv). */
#include "common.h"
extern f32 lbl_802019BC;
extern f32 __cvt_sll_flt();
extern void __cvt_dbl_usll(f32);

static inline f32 wrap132478(f32 x) {
    __cvt_dbl_usll(__fabsf(lbl_802019BC) > __fabsf(x) ? x : x / lbl_802019BC);
    return x - lbl_802019BC * __cvt_sll_flt();
}

extern u8 lbl_801A2CFC[], lbl_801A2F18[];
extern f32 lbl_802019B8, lbl_802019C0, lbl_802019D0, lbl_802019D4, lbl_802019D8, lbl_802019DC;
extern u32 __cvt_fp2unsigned(f32);
void salCalcVolume(u8 arg0, f32 *out, u32 r5, u32 r6, u32 r7, u32 r8, f32 farg0, f32 farg1, f32 farg2) {
    f32 *T = (f32 *)lbl_801A2F18;
    f32 *p;
    u32 a, b;
    f32 fx, fy, f23, f24, f25, f26, f27, f28, t, w, fr, d;
    u32 i23 = 0, i24 = 0, i25, i26, i27, i28;
    f32 y, nx, ny;

    if (arg0 == 0) {
        p = T;
    } else {
        p = (f32 *)lbl_801A2CFC;
    }
    if (r5 == 0x800000) {
        r5 = 0;
        r6 = 0x7F0000;
    }
    if (r5 <= 0x10000) { a = 0; } else { a = r5 - 0x10000; }
    if (r6 <= 0x10000) { b = 0; } else { b = r6 - 0x10000; }
    fx = lbl_802019D0 * (f32)a;
    fy = lbl_802019D0 * (f32)b;
    if (r8 != 0) {
        f24 = wrap132478(fx);
        i24 = __cvt_fp2unsigned(fx);
        nx = lbl_802019D4 - fx;
        f23 = wrap132478(nx);
        i23 = __cvt_fp2unsigned(nx);
    }
    if (r7 != 0) {
        fx = lbl_802019BC + lbl_802019D8 * (fx - lbl_802019BC);
    }
    f28 = wrap132478(fx);
    i28 = __cvt_fp2unsigned(fx);
    f27 = wrap132478(fy);
    i27 = __cvt_fp2unsigned(fy);
    nx = lbl_802019D4 - fx;
    ny = lbl_802019D4 - fy;
    f26 = wrap132478(nx);
    i26 = __cvt_fp2unsigned(nx);
    f25 = wrap132478(ny);
    i25 = __cvt_fp2unsigned(ny);

    if (r8 == 0) {
        t = lbl_802019B8 * farg0;
        a = __cvt_fp2unsigned(t);
        fr = t - (f32)a;
        w = (lbl_802019BC - fr) * p[a] + fr * p[a + 1];
        out[2] = lbl_802019C0 * (w * ((lbl_802019BC - f27) * T[i27 + 0x81] + f27 * T[i27 + 0x82]));
        d = w * ((lbl_802019BC - f25) * T[i25 + 0x81] + f25 * T[i25 + 0x82]);
        out[1] = d * ((lbl_802019BC - f28) * T[i28 + 0x81] + f28 * T[i28 + 0x82]);
        out[0] = d * ((lbl_802019BC - f26) * T[i26 + 0x81] + f26 * T[i26 + 0x82]);
        t = lbl_802019B8 * farg1;
        a = __cvt_fp2unsigned(t);
        fr = t - (f32)a;
        w = (lbl_802019BC - fr) * p[a] + fr * p[a + 1];
        out[5] = lbl_802019C0 * (w * ((lbl_802019BC - f27) * T[i27 + 0x81] + f27 * T[i27 + 0x82]));
        d = w * ((lbl_802019BC - f25) * T[i25 + 0x81] + f25 * T[i25 + 0x82]);
        out[4] = d * ((lbl_802019BC - f28) * T[i28 + 0x81] + f28 * T[i28 + 0x82]);
        out[3] = d * ((lbl_802019BC - f26) * T[i26 + 0x81] + f26 * T[i26 + 0x82]);
        t = lbl_802019B8 * farg2;
        a = __cvt_fp2unsigned(t);
        fr = t - (f32)a;
        w = (lbl_802019BC - fr) * p[a] + fr * p[a + 1];
        out[8] = lbl_802019C0 * (w * ((lbl_802019BC - f27) * T[i27 + 0x81] + f27 * T[i27 + 0x82]));
        d = w * ((lbl_802019BC - f25) * T[i25 + 0x81] + f25 * T[i25 + 0x82]);
        out[7] = d * ((lbl_802019BC - f28) * T[i28 + 0x81] + f28 * T[i28 + 0x82]);
        out[6] = d * ((lbl_802019BC - f26) * T[i26 + 0x81] + f26 * T[i26 + 0x82]);
        return;
    }
    t = lbl_802019B8 * farg0;
    a = __cvt_fp2unsigned(t);
    fr = t - (f32)a;
    w = (lbl_802019BC - fr) * p[a] + fr * p[a + 1];
    d = w * ((lbl_802019BC - f27) * T[i27 + 0x81] + f27 * T[i27 + 0x82]);
    y = w * ((lbl_802019BC - f25) * T[i25 + 0x81] + f25 * T[i25 + 0x82]);
    out[1] = y * ((lbl_802019BC - f28) * T[i28 + 0x81] + f28 * T[i28 + 0x82]);
    out[0] = y * ((lbl_802019BC - f26) * T[i26 + 0x81] + f26 * T[i26 + 0x82]);
    out[7] = d * ((lbl_802019BC - f24) * T[i24 + 0x85] + f24 * T[i24 + 0x82]);
    out[6] = d * ((lbl_802019BC - f23) * T[i23 + 0x85] + f23 * T[i23 + 0x82]);
    t = lbl_802019B8 * farg1;
    a = __cvt_fp2unsigned(t);
    fr = t - (f32)a;
    w = (lbl_802019BC - fr) * p[a] + fr * p[a + 1];
    out[5] = lbl_802019C0 * (w * ((lbl_802019BC - f27) * T[i27 + 0x81] + f27 * T[i27 + 0x82]));
    d = w * ((lbl_802019BC - f25) * T[i25 + 0x81] + f25 * T[i25 + 0x82]);
    out[4] = d * ((lbl_802019BC - f28) * T[i28 + 0x81] + f28 * T[i28 + 0x82]);
    out[3] = d * ((lbl_802019BC - f26) * T[i26 + 0x81] + f26 * T[i26 + 0x82]);
    out[2] = lbl_802019DC;
    out[8] = lbl_802019DC;
}
