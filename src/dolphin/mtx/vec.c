/* dolphin/mtx/vec.c: 0x80103B34-0x80103D00. Imported from Gauntlet Dark Legacy, source by sabishii-bit's decomp (dolphin/mtx/vec.c), names as in this project. */
#include <types.h>
#include <dolphin/mtx.h>

#define qr0 0

asm void PSVECAdd(register Vec* a, register Vec* b, register Vec* ab) {
    nofralloc
    psq_l f2, 0(a), 0, qr0
    psq_l f4, 0(b), 0, qr0
    ps_add f6, f2, f4
    psq_st f6, 0(ab), 0, qr0
    psq_l f3, 8(a), 1, qr0
    psq_l f5, 8(b), 1, qr0
    ps_add f7, f3, f5
    psq_st f7, 8(ab), 1, qr0
    blr
}

asm void PSVECSubtract(register Vec* a, register Vec* b, register Vec* a_b) {
    nofralloc
    psq_l f2, 0(a), 0, qr0
    psq_l f4, 0(b), 0, qr0
    ps_sub f6, f2, f4
    psq_st f6, 0(a_b), 0, qr0
    psq_l f3, 8(a), 1, qr0
    psq_l f5, 8(b), 1, qr0
    ps_sub f7, f3, f5
    psq_st f7, 8(a_b), 1, qr0
    blr
}

asm void PSVECScale(register Vec* src, register Vec* dst, register f32 scale) {
    nofralloc
    psq_l f0, 0(src), 0, qr0
    psq_l f2, 8(src), 1, qr0
    ps_muls0 f0, f0, f1
    psq_st f0, 0(dst), 0, qr0
    ps_muls0 f0, f2, f1
    psq_st f0, 8(dst), 1, qr0
    blr
}

void PSVECNormalize(register Vec* vec1, register Vec* dst) {
    register f32 c_half = 0.5F;
    register f32 c_three = 3.0F;
    register f32 v1_xy;
    register f32 v1_z;
    register f32 xx_zz;
    register f32 xx_yy;
    register f32 sqsum;
    register f32 rsqrt;
    register f32 nwork0;
    register f32 nwork1;

    asm {
        psq_l v1_xy, 0(vec1), 0, qr0
        ps_mul xx_yy, v1_xy, v1_xy
        psq_l v1_z, 8(vec1), 1, qr0
        ps_madd xx_zz, v1_z, v1_z, xx_yy
        ps_sum0 sqsum, xx_zz, v1_z, xx_yy
        frsqrte rsqrt, sqsum
        fmuls nwork0, rsqrt, rsqrt
        fmuls nwork1, rsqrt, c_half
        fnmsubs nwork0, nwork0, sqsum, c_three
        fmuls rsqrt, nwork0, nwork1
        ps_muls0 v1_xy, v1_xy, rsqrt
        psq_st v1_xy, 0(dst), 0, qr0
        ps_muls0 v1_z, v1_z, rsqrt
        psq_st v1_z, 8(dst), 1, qr0
    }
}

asm f32 PSVECSquareMag(register Vec* v) {
    nofralloc
    psq_l f0, 0(v), 0, qr0
    ps_mul f0, f0, f0
    lfs f1, 8(v)
    ps_madd f1, f1, f1, f0
    ps_sum0 f1, f1, f0, f0
    blr
}

f32 PSVECMag(register Vec* v) {
    register f32 v_xy;
    register f32 v_zz;
    register f32 square_mag;
    register f32 ret_mag;
    register f32 n_0;
    register f32 n_1;
    register f32 three;
    register f32 half;
    register f32 zero;

    asm {
        psq_l v_xy, 0(v), 0, qr0
        ps_mul v_xy, v_xy, v_xy
        lfs v_zz, 8(v)
        ps_madd square_mag, v_zz, v_zz, v_xy
    }
    half = 0.5F;
    asm {
        ps_sum0 square_mag, square_mag, v_xy, v_xy
        frsqrte ret_mag, square_mag
    }
    three = 3.0F;
    asm {
        fmuls n_0, ret_mag, ret_mag
        fmuls n_1, ret_mag, half
        fnmsubs n_0, n_0, square_mag, three
        fmuls ret_mag, n_0, n_1
        fsel ret_mag, ret_mag, ret_mag, square_mag
        fmuls square_mag, square_mag, ret_mag
    }
    return square_mag;
}

asm f32 PSVECDotProduct(register Vec* a, register Vec* b) {
    nofralloc
    psq_l f2, 4(a), 0, qr0
    psq_l f3, 4(b), 0, qr0
    ps_mul f2, f2, f3
    psq_l f5, 0(a), 0, qr0
    psq_l f4, 0(b), 0, qr0
    ps_madd f3, f5, f4, f2
    ps_sum0 f1, f3, f2, f2
    blr
}

asm void PSVECCrossProduct(register Vec* vec1, register Vec* vec2, register Vec* dst) {
    nofralloc
    psq_l f1, 0(vec2), 0, qr0
    lfs f2, 8(vec1)
    psq_l f0, 0(vec1), 0, qr0
    ps_merge10 f6, f1, f1
    lfs f3, 8(vec2)
    ps_mul f4, f1, f2
    ps_muls0 f7, f1, f0
    ps_msub f5, f0, f3, f4
    ps_msub f8, f0, f6, f7
    ps_merge11 f9, f5, f5
    ps_merge01 f10, f5, f8
    psq_st f9, 0(dst), 1, qr0
    ps_neg f10, f10
    psq_st f10, 4(dst), 0, qr0
    blr
}

asm f32 PSVECSquareDistance(register Vec* a, register Vec* b) {
    nofralloc
    psq_l f0, 4(a), 0, qr0
    psq_l f1, 4(b), 0, qr0
    ps_sub f2, f0, f1
    psq_l f0, 0(a), 0, qr0
    psq_l f1, 0(b), 0, qr0
    ps_mul f2, f2, f2
    ps_sub f0, f0, f1
    ps_madd f1, f0, f0, f2
    ps_sum0 f1, f1, f2, f2
    blr
}

f32 PSVECDistance(register Vec* a, register Vec* b) {
    register f32 half;
    register f32 three;
    register f32 v0_yz;
    register f32 v1_yz;
    register f32 v0_xy;
    register f32 v1_xy;
    register f32 d_yz;
    register f32 sq_dist;
    register f32 rsqrt;
    register f32 n_0;
    register f32 n_1;

    asm {
        psq_l v0_yz, 4(a), 0, qr0
        psq_l v1_yz, 4(b), 0, qr0
        ps_sub d_yz, v0_yz, v1_yz
        psq_l v0_xy, 0(a), 0, qr0
        psq_l v1_xy, 0(b), 0, qr0
        ps_mul d_yz, d_yz, d_yz
        ps_sub v0_xy, v0_xy, v1_xy
    }
    half = 0.5F;
    asm {
        ps_madd sq_dist, v0_xy, v0_xy, d_yz
        ps_sum0 sq_dist, sq_dist, d_yz, d_yz
    }
    three = 3.0F;
    asm {
        frsqrte rsqrt, sq_dist
        fmuls n_0, rsqrt, rsqrt
        fmuls n_1, rsqrt, half
        fnmsubs n_0, n_0, sq_dist, three
        fmuls rsqrt, n_0, n_1
        fsel rsqrt, rsqrt, rsqrt, sq_dist
        fmuls sq_dist, sq_dist, rsqrt
    }
    return sq_dist;
}
