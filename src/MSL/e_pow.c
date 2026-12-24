/* MSL/e_pow.c: 0x800EF3C4-0x800EFBDC. Metrowerks C library. */
#include "common.h"

#define __HI(x) *(s32 *)&x

#define __LO(x) *(1 + (s32 *)&x)

f32 fabs(f32 x);
extern f64 lbl_8017A5B8[];

static const f64 bp[] = { 1.0, 1.5 };
static const f64 dp_h[] = { 0.0, 5.84962487220764160156e-01 };
static const f64 dp_l[] = { 0.0, 1.35003920212974897128e-08 };

#define huge 1.0e300
#define tiny 1.0e-300

extern s32 lbl_801FF908;
f64 fn_800F06AC(f64 x);

#pragma push
#pragma ppc_unroll_speculative on
f64 __ieee754_pow(f64 x, f64 y) {
    extern f64 fabs(f64);
    extern f64 ldexp(f64);
    extern f32 __float_nan[];
    f64 *tbl = lbl_8017A5B8;
    f64 z, ax, z_h, z_l, p_h, p_l;
    f64 y1, t1, t2, r, s, t, u, v, w, sgn;
    s32 j, k, yisint, n, neg;
    s32 hx, hy, ix, iy;
    u32 lx, ly;

    hx = __HI(x);
    lx = __LO(x);
    hy = __HI(y);
    ly = __LO(y);
    ix = hx & 0x7FFFFFFF;
    iy = hy & 0x7FFFFFFF;

    if ((iy | ly) == 0) {
        return 1.0;
    }
    if (ix > 0x7FF00000 || (ix == 0x7FF00000 && lx != 0) || iy > 0x7FF00000 || (iy == 0x7FF00000 && ly != 0)) {
        return x + y;
    }

    yisint = 0;
    if (hx < 0) {
        if (iy >= 0x43400000) {
            yisint = 2;
        } else if (iy >= 0x3FF00000) {
            k = (iy >> 20) - 0x3FF;
            if (k > 20) {
                j = ly >> (52 - k);
                if ((j << (52 - k)) == ly) {
                    yisint = 2 - (j & 1);
                }
            } else if (ly == 0) {
                j = iy >> (20 - k);
                if ((j << (20 - k)) == iy) {
                    yisint = 2 - (j & 1);
                }
            }
        }
    }

    if (ly == 0) {
        if (iy == 0x7FF00000) {
            if (((ix - 0x3FF00000) | lx) == 0) {
                return y - y;
            } else if (ix >= 0x3FF00000) {
                return (hy >= 0) ? y : 0.0;
            } else {
                return (hy < 0) ? -y : 0.0;
            }
        }
        if (iy == 0x3FF00000) {
            if (hy < 0) {
                return 1.0 / x;
            }
            return x;
        }
        if (hy == 0x40000000) {
            return x * x;
        }
        if (hy == 0x3FE00000) {
            if (hx >= 0) {
                return fn_800F06AC(x);
            }
        }
    }

    ax = fabs(x);
    if (lx == 0) {
        if (ix == 0x7FF00000 || ix == 0 || ix == 0x3FF00000) {
            z = ax;
            if (hy < 0) {
                z = 1.0 / z;
            }
            if (hx < 0) {
                if (((ix - 0x3FF00000) | yisint) == 0) {
                    z = (z - z) / (z - z);
                } else if (yisint == 1) {
                    z = -z;
                }
            }
            return z;
        }
    }

    neg = (hx >> 31) + 1;
    if ((neg | yisint) == 0) {
        lbl_801FF908 = 33;
        return __float_nan[0];
    }

    if (iy > 0x41E00000) {
        if (iy > 0x43F00000) {
            if (ix <= 0x3FEFFFFF) {
                return (hy < 0) ? 1.0e300 : 0.0;
            }
            if (ix >= 0x3FF00000) {
                return (hy > 0) ? 1.0e300 : 0.0;
            }
        }
        if (ix < 0x3FEFFFFF) {
            return (hy < 0) ? 1.0e300 : 0.0;
        }
        if (ix > 0x3FF00000) {
            return (hy > 0) ? 1.0e300 : 0.0;
        }
        t = x - 1.0;
        w = (t * t) * (0.5 - t * (0.3333333333333333333333 - t * 0.25));
        u = 1.44269502162933349609e+00 * t;
        v = t * 1.92596299112661746887e-08 - w * 1.44269504088896338700e+00;
        t1 = u + v;
        __LO(t1) = 0;
        t2 = v - (t1 - u);
    } else {
        f64 s2, s_h, s_l, t_h, t_l;
        n = 0;
        if (ix < 0x00100000) {
            ax *= 9007199254740992.0;
            n -= 53;
            ix = __HI(ax);
        }
        n += ((ix) >> 20) - 0x3FF;
        j = ix & 0x000FFFFF;
        ix = j | 0x3FF00000;
        if (j <= 0x3988E) {
            k = 0;
        } else if (j < 0xBB67A) {
            k = 1;
        } else {
            k = 0;
            n += 1;
            ix -= 0x00100000;
        }
        __HI(ax) = ix;

        u = ax - tbl[k];
        v = 1.0 / (ax + tbl[k]);
        s = u * v;
        s_h = s;
        __LO(s_h) = 0;
        t_h = 0.0;
        __HI(t_h) = ((ix >> 1) | 0x20000000) + 0x00080000 + (k << 18);
        t_l = ax - (t_h - tbl[k]);
        s_l = v * ((u - s_h * t_h) - s_h * t_l);
        s2 = s * s;
        r = s2 * s2 * (5.99999999999994648725e-01 + s2 * (4.28571428578550184252e-01 + s2 * (3.33333329818377432918e-01 + s2 * (2.72728123808534006489e-01 + s2 * (2.30660745775561754067e-01 + s2 * 2.06975017800338417784e-01)))));
        r += s_l * (s_h + s);
        s2 = s_h * s_h;
        t_h = 3.0 + s2 + r;
        __LO(t_h) = 0;
        t_l = r - ((t_h - 3.0) - s2);
        u = s_h * t_h;
        v = s_l * t_h + t_l * s;
        p_h = u + v;
        __LO(p_h) = 0;
        p_l = v - (p_h - u);
        z_h = 9.61796700954437255859e-01 * p_h;
        z_l = tbl[4 + k] + (-7.02846165095275826516e-09 * p_h + p_l * 9.61796693925975554329e-01);
        t = (f64)n;
        t1 = (((z_h + z_l) + tbl[2 + k]) + t);
        __LO(t1) = 0;
        t2 = z_l - (((t1 - t) - tbl[2 + k]) - z_h);
    }

    sgn = 1.0;
    if ((neg | (yisint - 1)) == 0) {
        sgn = -1.0;
    }

    y1 = y;
    __LO(y1) = 0;
    p_l = (y - y1) * t1 + y * t2;
    p_h = y1 * t1;
    z = p_l + p_h;
    {
    s32 zh, zl, m, e;
    zh = __HI(z);
    zl = __LO(z);
    if (zh >= 0x40900000) {
        if (((zh - 0x40900000) | zl) != 0) {
            return sgn * 1.0e300 * 1.0e300;
        }
        if (p_l + 8.0085662595372944372e-17 > z - p_h) {
            return sgn * 1.0e300 * 1.0e300;
        }
    } else if ((zh & 0x7FFFFFFF) >= 0x4090CC00) {
        if (((zh - 0xC090CC00) | zl) != 0) {
            return sgn * 1.0e-300 * 1.0e-300;
        }
        if (p_l <= z - p_h) {
            return sgn * 1.0e-300 * 1.0e-300;
        }
    }

    m = zh & 0x7FFFFFFF;
    e = (m >> 20) - 0x3FF;
    n = 0;
    if (m > 0x3FE00000) {
        n = zh + (0x00100000 >> (e + 1));
        e = ((n & 0x7FFFFFFF) >> 20) - 0x3FF;
        t = 0.0;
        __HI(t) = n & ~(0x000FFFFF >> e);
        n = ((n & 0x000FFFFF) | 0x00100000) >> (20 - e);
        if (zh < 0) {
            n = -n;
        }
        p_h -= t;
    }
    }
    t = p_l + p_h;
    __LO(t) = 0;
    u = t * 6.93147182464599609375e-01;
    v = (p_l - (t - p_h)) * 6.93147180559945286227e-01 + t * -1.90465429995776804525e-09;
    z = u + v;
    w = v - (z - u);
    t = z * z;
    t1 = z - t * (1.66666666666666019037e-01 + t * (-2.77777777770155933842e-03 + t * (6.61375632143793436117e-05 + t * (-1.65339022054652515390e-06 + t * 4.13813679705723846039e-08))));
    r = (z * t1) / (t1 - 2.0) - (w + z * w);
    z = 1.0 - (r - z);
    j = __HI(z);
    j += (n << 20);
    if ((j >> 20) <= 0) {
        z = ldexp(z);
    } else {
        __HI(z) += (n << 20);
    }
    return sgn * z;
}
#pragma pop
