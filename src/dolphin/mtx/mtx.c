/* dolphin/mtx/mtx.c: 0x80102F84-0x80103888. Imported from Gauntlet Dark Legacy, source by sabishii-bit's decomp (dolphin/mtx/mtx.c), names as in this project. */
#include <types.h>
#include <dolphin/mtx.h>

#define qr0 0

static f32 Unit01[2] = { 0.0F, 1.0F };

void C_MTXIdentity(Mtx m) {
    m[0][0] = 1;
    m[0][1] = 0;
    m[0][2] = 0;
    m[0][3] = 0;
    m[1][0] = 0;
    m[1][1] = 1;
    m[1][2] = 0;
    m[1][3] = 0;
    m[2][0] = 0;
    m[2][1] = 0;
    m[2][2] = 1;
    m[2][3] = 0;
}

void PSMTXIdentity(register Mtx m) {
    register f32 c_zero = 0.0F;
    register f32 c_one = 1.0F;
    register f32 c_01;
    register f32 c_10;

    asm {
        psq_st c_zero, 8(m), 0, qr0
        ps_merge01 c_01, c_zero, c_one
        psq_st c_zero, 24(m), 0, qr0
        ps_merge10 c_10, c_one, c_zero
        psq_st c_zero, 32(m), 0, qr0
        psq_st c_01, 16(m), 0, qr0
        psq_st c_10, 0(m), 0, qr0
        psq_st c_10, 40(m), 0, qr0
    }
}

asm void PSMTXCopy(register Mtx src, register Mtx dst) {
    psq_l f0, 0(src), 0, qr0
    psq_st f0, 0(dst), 0, qr0
    psq_l f1, 8(src), 0, qr0
    psq_st f1, 8(dst), 0, qr0
    psq_l f2, 16(src), 0, qr0
    psq_st f2, 16(dst), 0, qr0
    psq_l f3, 24(src), 0, qr0
    psq_st f3, 24(dst), 0, qr0
    psq_l f4, 32(src), 0, qr0
    psq_st f4, 32(dst), 0, qr0
    psq_l f5, 40(src), 0, qr0
    psq_st f5, 40(dst), 0, qr0
}

asm void PSMTXConcat(register Mtx mA, register Mtx mB, register Mtx mAB) {
    nofralloc
    stwu r1, -64(r1)
    psq_l f0, 0(mA), 0, qr0
    stfd f14, 8(r1)
    psq_l f6, 0(mB), 0, qr0
    lis r6, Unit01@ha
    psq_l f7, 8(mB), 0, qr0
    stfd f15, 16(r1)
    addi r6, r6, Unit01@l
    stfd f31, 40(r1)
    psq_l f8, 16(mB), 0, qr0
    ps_muls0 f12, f6, f0
    psq_l f2, 16(mA), 0, qr0
    ps_muls0 f13, f7, f0
    psq_l f31, 0(r6), 0, qr0
    ps_muls0 f14, f6, f2
    psq_l f9, 24(mB), 0, qr0
    ps_muls0 f15, f7, f2
    psq_l f1, 8(mA), 0, qr0
    ps_madds1 f12, f8, f0, f12
    psq_l f3, 24(mA), 0, qr0
    ps_madds1 f14, f8, f2, f14
    psq_l f10, 32(mB), 0, qr0
    ps_madds1 f13, f9, f0, f13
    psq_l f11, 40(mB), 0, qr0
    ps_madds1 f15, f9, f2, f15
    psq_l f4, 32(mA), 0, qr0
    psq_l f5, 40(mA), 0, qr0
    ps_madds0 f12, f10, f1, f12
    ps_madds0 f13, f11, f1, f13
    ps_madds0 f14, f10, f3, f14
    ps_madds0 f15, f11, f3, f15
    psq_st f12, 0(mAB), 0, qr0
    ps_muls0 f2, f6, f4
    ps_madds1 f13, f31, f1, f13
    ps_muls0 f0, f7, f4
    psq_st f14, 16(mAB), 0, qr0
    ps_madds1 f15, f31, f3, f15
    psq_st f13, 8(mAB), 0, qr0
    ps_madds1 f2, f8, f4, f2
    ps_madds1 f0, f9, f4, f0
    ps_madds0 f2, f10, f5, f2
    lfd f14, 8(r1)
    psq_st f15, 24(mAB), 0, qr0
    ps_madds0 f0, f11, f5, f0
    psq_st f2, 32(mAB), 0, qr0
    ps_madds1 f0, f31, f5, f0
    lfd f15, 16(r1)
    psq_st f0, 40(mAB), 0, qr0
    lfd f31, 40(r1)
    addi r1, r1, 64
    blr
}

void PSMTXTranspose(register Mtx src, register Mtx xPose) {
    register f32 c_zero = 0.0F;
    register f32 row0a;
    register f32 row1a;
    register f32 row0b;
    register f32 row1b;
    register f32 trns0;
    register f32 trns1;
    register f32 trns2;

    asm {
        psq_l row0a, 0(src), 0, qr0
    }
    xPose[2][3] = c_zero;
    asm {
        psq_l row1a, 16(src), 0, qr0
        ps_merge00 trns0, row0a, row1a
        psq_l row0b, 8(src), 1, qr0
        ps_merge11 trns1, row0a, row1a
        psq_l row1b, 24(src), 1, qr0
        psq_st trns0, 0(xPose), 0, qr0
        psq_l row0a, 32(src), 0, qr0
        ps_merge00 trns2, row0b, row1b
        psq_st trns1, 16(xPose), 0, qr0
        ps_merge00 trns0, row0a, c_zero
        psq_st trns2, 32(xPose), 0, qr0
        ps_merge10 trns1, row0a, c_zero
        psq_st trns0, 8(xPose), 0, qr0
    }
    row0b = src[2][2];
    asm {
        psq_st trns1, 24(xPose), 0, qr0
    }
    xPose[2][2] = row0b;
}

asm u32 PSMTXInverse(register Mtx src, register Mtx inv) {
    nofralloc
    psq_l f0, 0(r3), 1, qr0
    psq_l f1, 4(r3), 0, qr0
    psq_l f2, 16(r3), 1, qr0
    ps_merge10 f6, f1, f0
    psq_l f3, 20(r3), 0, qr0
    psq_l f4, 32(r3), 1, qr0
    ps_merge10 f7, f3, f2
    psq_l f5, 36(r3), 0, qr0
    ps_mul f11, f3, f6
    ps_mul f13, f5, f7
    ps_merge10 f8, f5, f4
    ps_msub f11, f1, f7, f11
    ps_mul f12, f1, f8
    ps_msub f13, f3, f8, f13
    ps_mul f10, f3, f4
    ps_msub f12, f5, f6, f12
    ps_mul f9, f0, f5
    ps_mul f8, f1, f2
    ps_sub f6, f6, f6
    ps_msub f10, f2, f5, f10
    ps_mul f7, f0, f13
    ps_msub f9, f1, f4, f9
    ps_madd f7, f2, f12, f7
    ps_msub f8, f0, f3, f8
    ps_madd f7, f4, f11, f7
    ps_cmpo0 cr0, f7, f6
    bne _1
    li r3, 0x0
    blr
_1:
    fres f0, f7
    ps_add f6, f0, f0
    ps_mul f5, f0, f0
    ps_nmsub f0, f7, f5, f6
    lfs f1, 12(r3)
    ps_muls0 f13, f13, f0
    lfs f2, 28(r3)
    ps_muls0 f12, f12, f0
    lfs f3, 44(r3)
    ps_muls0 f11, f11, f0
    ps_merge00 f5, f13, f12
    ps_muls0 f10, f10, f0
    ps_merge11 f4, f13, f12
    ps_muls0 f9, f9, f0
    psq_st f5, 0(r4), 0, qr0
    ps_mul f6, f13, f1
    psq_st f4, 16(r4), 0, qr0
    ps_muls0 f8, f8, f0
    ps_madd f6, f12, f2, f6
    psq_st f10, 32(r4), 1, qr0
    ps_nmadd f6, f11, f3, f6
    psq_st f9, 36(r4), 1, qr0
    ps_mul f7, f10, f1
    ps_merge00 f5, f11, f6
    psq_st f8, 40(r4), 1, qr0
    ps_merge11 f4, f11, f6
    psq_st f5, 8(r4), 0, qr0
    ps_madd f7, f9, f2, f7
    psq_st f4, 24(r4), 0, qr0
    ps_nmadd f7, f8, f3, f7
    li r3, 0x1
    psq_st f7, 44(r4), 1, qr0
    blr
}

extern f32 sin(f32 x);
extern f32 cos(f32 x);
extern f32 tanf(f32 x);

void PSMTXRotRad(Mtx m, char axis, f32 rad) {
    f32 sinA;
    f32 cosA;

    sinA = sin(rad);
    cosA = cos(rad);
    PSMTXRotTrig(m, axis, sinA, cosA);
}

void PSMTXRotTrig(register Mtx m, register char axis, register f32 sinA, register f32 cosA) {
    register f32 fc0;
    register f32 fc1;
    register f32 nsinA;
    register f32 fw0;
    register f32 fw1;
    register f32 fw2;
    register f32 fw3;

    fc0 = 0.0F;
    fc1 = 1.0F;

    asm {
        ori r0, axis, 0x20
        ps_neg nsinA, sinA
        cmplwi r0, 'x'
        beq _case_x
        cmplwi r0, 'y'
        beq _case_y
        cmplwi r0, 'z'
        beq _case_z
        b _end

    _case_x:
        psq_st fc1, 0(m), 1, qr0
        psq_st fc0, 4(m), 0, qr0
        ps_merge00 fw0, sinA, cosA
        psq_st fc0, 12(m), 0, qr0
        ps_merge00 fw1, cosA, nsinA
        psq_st fc0, 28(m), 0, qr0
        psq_st fc0, 44(m), 1, qr0
        psq_st fw0, 36(m), 0, qr0
        psq_st fw1, 20(m), 0, qr0
        b _end

    _case_y:
        ps_merge00 fw0, cosA, fc0
        ps_merge00 fw1, fc0, fc1
        psq_st fc0, 24(m), 0, qr0
        psq_st fw0, 0(m), 0, qr0
        ps_merge00 fw2, nsinA, fc0
        ps_merge00 fw3, sinA, fc0
        psq_st fw0, 40(m), 0, qr0
        psq_st fw1, 16(m), 0, qr0
        psq_st fw3, 8(m), 0, qr0
        psq_st fw2, 32(m), 0, qr0
        b _end

    _case_z:
        psq_st fc0, 8(m), 0, qr0
        ps_merge00 fw0, sinA, cosA
        ps_merge00 fw2, cosA, nsinA
        psq_st fc0, 24(m), 0, qr0
        psq_st fc0, 32(m), 0, qr0
        ps_merge00 fw1, fc1, fc0
        psq_st fw0, 16(m), 0, qr0
        psq_st fw2, 0(m), 0, qr0
        psq_st fw1, 40(m), 0, qr0

    _end:
    }
}

void PSMTXRotAxisRad(register Mtx m, Vec* axis, register f32 rad) {
    register f32 tT;
    register f32 fc0;
    register f32 tmp0;
    register f32 tmp1;
    register f32 tmp2;
    register f32 tmp3;
    register f32 tmp4;
    register f32 tmp5;
    register f32 tmp6;
    register f32 tmp7;
    register f32 tmp8;
    register f32 tmp9;
    register f32 sT;
    register f32 cT;
    register Vec* vnPtr;
    Vec vN;

    fc0 = 0.0F;
    vnPtr = &vN;
    sT = sin(rad);
    cT = cos(rad);
    tT = 1.0F - cT;
    PSVECNormalize(axis, vnPtr);

    asm {
        psq_l rad, 0(vnPtr), 0, qr0
        lfs tmp1, 8(vnPtr)
        ps_merge00 tmp0, cT, cT
        ps_muls0 tmp4, rad, tT
        ps_muls0 tmp5, tmp1, tT
        ps_muls1 tmp3, tmp4, rad
        ps_muls0 tmp2, tmp4, rad
        ps_muls0 rad, rad, sT
        ps_muls0 tmp4, tmp4, tmp1
        fnmsubs tmp6, tmp1, sT, tmp3
        fmadds tmp7, tmp1, sT, tmp3
        ps_neg tmp9, rad
        ps_sum0 tmp8, tmp4, fc0, rad
        ps_sum0 tmp2, tmp2, tmp6, tmp0
        ps_sum1 tmp3, tmp0, tmp7, tmp3
        ps_sum0 tmp6, tmp9, fc0, tmp4
        ps_sum0 tmp9, tmp4, tmp4, tmp9
        psq_st tmp8, 8(m), 0, qr0
        ps_muls0 tmp5, tmp5, tmp1
        psq_st tmp2, 0(m), 0, qr0
        ps_sum1 tmp4, rad, tmp9, tmp4
        psq_st tmp3, 16(m), 0, qr0
        ps_sum0 tmp5, tmp5, fc0, tmp0
        psq_st tmp6, 24(m), 0, qr0
        psq_st tmp4, 32(m), 0, qr0
        psq_st tmp5, 40(m), 0, qr0
    }
}

void PSMTXTrans(register Mtx m, register f32 xT, register f32 yT, register f32 zT) {
    register f32 c0 = 0.0F;
    register f32 c1 = 1.0F;

    asm {
        stfs xT, 12(m)
        stfs yT, 28(m)
        psq_st c0, 4(m), 0, qr0
        psq_st c0, 32(m), 0, qr0
        stfs c0, 16(m)
        stfs c1, 20(m)
        stfs c0, 24(m)
        stfs c1, 40(m)
        stfs zT, 44(m)
        stfs c1, 0(m)
    }
}

void PSMTXScale(register Mtx m, register f32 xS, register f32 yS, register f32 zS) {
    register f32 c0 = 0.0F;

    asm {
        stfs xS, 0(m)
        psq_st c0, 4(m), 0, qr0
        psq_st c0, 12(m), 0, qr0
        stfs yS, 20(m)
        psq_st c0, 24(m), 0, qr0
        psq_st c0, 32(m), 0, qr0
        stfs zS, 40(m)
        stfs c0, 44(m)
    }
}

void PSMTXQuat(register Mtx m, register Quaternion* q) {
    register f32 c_zero;
    register f32 c_one;
    register f32 c_two;
    register f32 scale;
    register f32 tmp0;
    register f32 tmp1;
    register f32 tmp2;
    register f32 tmp3;
    register f32 tmp4;
    register f32 tmp5;
    register f32 tmp6;
    register f32 tmp7;
    register f32 tmp8;
    register f32 tmp9;

    c_one = 1.0F;
    asm {
        psq_l tmp0, 0(q), 0, qr0
        psq_l tmp1, 8(q), 0, qr0
        fsubs c_zero, c_one, c_one
        fadds c_two, c_one, c_one
        ps_mul tmp2, tmp0, tmp0
        ps_merge10 tmp5, tmp0, tmp0
        ps_madd tmp4, tmp1, tmp1, tmp2
        ps_mul tmp3, tmp1, tmp1
        ps_sum0 scale, tmp4, tmp4, tmp4
        ps_muls1 tmp6, tmp5, tmp1
        fres tmp7, scale
        ps_sum1 tmp4, tmp3, tmp4, tmp2
        ps_nmsub scale, scale, tmp7, c_two
        ps_muls1 tmp3, tmp1, tmp1
        ps_mul scale, tmp7, scale
        ps_sum0 tmp2, tmp2, tmp2, tmp2
        fmuls scale, scale, c_two
        ps_madd tmp7, tmp0, tmp5, tmp3
        ps_msub tmp3, tmp0, tmp5, tmp3
        psq_st c_zero, 12(m), 1, qr0
        ps_nmsub tmp2, tmp2, scale, c_one
        ps_nmsub tmp4, tmp4, scale, c_one
        psq_st c_zero, 44(m), 1, qr0
        ps_mul tmp7, tmp7, scale
        ps_mul tmp3, tmp3, scale
        psq_st tmp2, 40(m), 1, qr0
        ps_madds0 tmp5, tmp0, tmp1, tmp6
        ps_merge00 tmp1, tmp7, tmp4
        ps_nmsub tmp6, tmp6, c_two, tmp5
        ps_merge10 tmp0, tmp4, tmp3
        psq_st tmp1, 16(m), 0, qr0
        ps_mul tmp5, tmp5, scale
        ps_mul tmp6, tmp6, scale
        psq_st tmp0, 0(m), 0, qr0
        psq_st tmp5, 8(m), 1, qr0
        ps_merge10 tmp3, tmp6, c_zero
        ps_merge01 tmp7, tmp6, tmp5
        psq_st tmp3, 24(m), 0, qr0
        psq_st tmp7, 32(m), 0, qr0
    }
}

void C_MTXLookAt(Mtx m, Vec* camPos, Vec* camUp, Vec* target) {
    Vec vLook;
    Vec vRight;
    Vec vUp;

    vLook.x = camPos->x - target->x;
    vLook.y = camPos->y - target->y;
    vLook.z = camPos->z - target->z;
    PSVECNormalize(&vLook, &vLook);
    PSVECCrossProduct(camUp, &vLook, &vRight);
    PSVECNormalize(&vRight, &vRight);
    PSVECCrossProduct(&vLook, &vRight, &vUp);

    m[0][0] = vRight.x;
    m[0][1] = vRight.y;
    m[0][2] = vRight.z;
    m[0][3] = -(camPos->x * vRight.x + camPos->y * vRight.y + camPos->z * vRight.z);
    m[1][0] = vUp.x;
    m[1][1] = vUp.y;
    m[1][2] = vUp.z;
    m[1][3] = -(camPos->x * vUp.x + camPos->y * vUp.y + camPos->z * vUp.z);
    m[2][0] = vLook.x;
    m[2][1] = vLook.y;
    m[2][2] = vLook.z;
    m[2][3] = -(camPos->x * vLook.x + camPos->y * vLook.y + camPos->z * vLook.z);
}

void C_MTXLightFrustum(Mtx m, f32 t, f32 b, f32 l, f32 r, f32 n, f32 scaleS, f32 scaleT, f32 transS, f32 transT) {
    f32 tmp;

    tmp = 1.0f / (r - l);
    m[0][0] = scaleS * (2 * n * tmp);
    m[0][1] = 0.0f;
    m[0][2] = scaleS * (tmp * (r + l)) - transS;
    m[0][3] = 0.0f;
    tmp = 1.0f / (t - b);
    m[1][0] = 0.0f;
    m[1][1] = scaleT * (2 * n * tmp);
    m[1][2] = scaleT * (tmp * (t + b)) - transT;
    m[1][3] = 0.0f;
    m[2][0] = 0.0f;
    m[2][1] = 0.0f;
    m[2][2] = -1.0f;
    m[2][3] = 0.0f;
}

void C_MTXLightPerspective(Mtx m, f32 fovY, f32 aspect, f32 scaleS, f32 scaleT, f32 transS, f32 transT) {
    f32 angle;
    f32 cot;

    angle = fovY * 0.5f;
    angle = angle * 0.017453293f;
    cot = 1.0f / tanf(angle);
    m[0][0] = scaleS * (cot / aspect);
    m[0][1] = 0.0f;
    m[0][2] = -transS;
    m[0][3] = 0.0f;
    m[1][0] = 0.0f;
    m[1][1] = cot * scaleT;
    m[1][2] = -transT;
    m[1][3] = 0.0f;
    m[2][0] = 0.0f;
    m[2][1] = 0.0f;
    m[2][2] = -1.0f;
    m[2][3] = 0.0f;
}

void C_MTXLightOrtho(Mtx m, f32 t, f32 b, f32 l, f32 r, f32 scaleS, f32 scaleT, f32 transS, f32 transT) {
    f32 tmp;

    tmp = 1.0f / (r - l);
    m[0][0] = 2.0f * tmp * scaleS;
    m[0][1] = 0.0f;
    m[0][2] = 0.0f;
    m[0][3] = scaleS * (tmp * -(r + l)) + transS;
    tmp = 1.0f / (t - b);
    m[1][0] = 0.0f;
    m[1][1] = 2.0f * tmp * scaleT;
    m[1][2] = 0.0f;
    m[1][3] = scaleT * (tmp * -(t + b)) + transT;
    m[2][0] = 0.0f;
    m[2][1] = 0.0f;
    m[2][2] = 0.0f;
    m[2][3] = 1.0f;
}
