/* 0x8016C470-0x8016FCF4. File name as in Melee's sysdolphin, whose compiled functions are identical (docs/library_functions.tsv). */
#include "common.h"

extern void GXSetVtxDesc(s32, s32);
extern void GXClearVtxDesc(void);
f32 cos(f32);
f32 sin(f32);
void setVtxDesc(s32 arg0) {
    M2C_UNK GXSetVtxDesc(M2C_UNK, M2C_UNK);
    GXClearVtxDesc();
    switch (arg0) {                                 /* irregular */
    case 0:
        GXSetVtxDesc(9, 1);
        GXSetVtxDesc(0xD, 2);
        return;
    case 1:
        GXSetVtxDesc(9, 1);
        return;
    case 2:
        GXSetVtxDesc(9, 1);
        GXSetVtxDesc(0xB, 1);
        GXSetVtxDesc(0xD, 2);
        return;
    case 3:
        GXSetVtxDesc(9, 1);
        GXSetVtxDesc(0xB, 1);
        return;
    case 4:
        GXSetVtxDesc(9, 1);
        GXSetVtxDesc(0xD, 1);
        return;
    case 5:
        GXSetVtxDesc(9, 1);
        GXSetVtxDesc(0xB, 1);
        GXSetVtxDesc(0xD, 1);
        return;
    }
}

void calcTornadoLastPos(u8 *arg0, f32 *arg1, f32 *arg2, f32 *arg3) {
    f32 tanf(f32);
    f32 cos(f32);
    f32 sin(f32);
    f32 sx, dy, dz, mag, c0, c1, s0, s1, a, b, t5, t6;
    u8 *p;

    p = *(u8 **)(arg0 + 0x88);
    if (p == NULL) {
        *arg1 = *(f32 *)(arg0 + 0x40);
        *arg2 = *(f32 *)(arg0 + 0x44);
        *arg3 = *(f32 *)(arg0 + 0x48);
        return;
    }
    c0 = sin(*(f32 *)(arg0 + 0x38));
    c1 = sin(*(f32 *)(arg0 + 0x3C));
    s0 = cos(*(f32 *)(arg0 + 0x38));
    s1 = cos(*(f32 *)(arg0 + 0x3C));
    dz = *(f32 *)(arg0 + 0x34) - *(f32 *)(p + 0x60);
    dy = *(f32 *)(arg0 + 0x2C) - *(f32 *)(p + 0x3C);
    mag = *(f32 *)(p + 0x48);
    if (mag < 0.0f) {
        mag = -mag;
    }
    a = *(f32 *)(p + 0x4C);
    if (a < 0.0f) {
        a = -a;
    }
    mag += dz * tanf(a);
    mag *= *(f32 *)(arg0 + 0x30);
    sx = mag * cos(dy);
    t6 = mag * sin(dy);
    t5 = -sx;
    b = (c1 * (t5 * c0)) + (t6 * s0);
    *arg1 = *(f32 *)(p + 0x24) + ((sx * s1) + (dz * c1));
    *arg2 = *(f32 *)(p + 0x28) + ((s1 * (dz * c0)) + b);
    *arg3 = *(f32 *)(p + 0x2C) + ((s1 * (dz * s0)) + ((c1 * (t5 * s0)) - (t6 * c0)));
}

void getColorPrimEnv(u8 *arg0, u8 *arg1, u8 *arg2) {
    u16 d0 = *(u16 *)(arg0 + 0xE);
    if (d0 != 0) {
        u8 a;
        s32 t = (s32)(*(u16 *)(arg0 + 0x68) << 16) / (s32)d0;
        a = arg0[0x6C]; arg1[0] = ((a << 16) + t * (arg0[0x12] - a)) >> 16;
        a = arg0[0x6D]; arg1[1] = ((a << 16) + t * (arg0[0x13] - a)) >> 16;
        a = arg0[0x6E]; arg1[2] = ((a << 16) + t * (arg0[0x14] - a)) >> 16;
        a = arg0[0x6F]; arg1[3] = ((a << 16) + t * (arg0[0x15] - a)) >> 16;
    } else {
        *(u32 *)arg1 = *(u32 *)(arg0 + 0x12);
    }
    {
        u16 d1 = *(u16 *)(arg0 + 0x10);
        if (d1 != 0) {
            u8 a;
            s32 t = (s32)(*(u16 *)(arg0 + 0x6A) << 16) / (s32)d1;
            a = arg0[0x70]; arg2[0] = ((a << 16) + t * (arg0[0x16] - a)) >> 16;
            a = arg0[0x71]; arg2[1] = ((a << 16) + t * (arg0[0x17] - a)) >> 16;
            a = arg0[0x72]; arg2[2] = ((a << 16) + t * (arg0[0x18] - a)) >> 16;
            a = arg0[0x73]; arg2[3] = ((a << 16) + t * (arg0[0x19] - a)) >> 16;
        } else {
            *(u32 *)arg2 = *(u32 *)(arg0 + 0x16);
        }
    }
}

void getColorMatAmb(void *arg0, void *arg1, void *arg2) {
    s32 temp_r0;
    s32 temp_r0_3;
    s32 temp_r6_2;
    s32 temp_r9;
    u16 temp_r6;
    u16 temp_r7;
    u8 temp_r0_2;
    u8 temp_r0_4;
    u8 temp_r4;
    u8 temp_r7_2;
    u8 temp_r7_3;
    u8 temp_r8;

    temp_r7 = M2C_FIELD(arg0, u16 *, 0x5A);
    if (temp_r7 != 0) {
        temp_r8 = M2C_FIELD(arg0, u8 *, 0x80);
        temp_r9 = (s32) (M2C_FIELD(arg0, u16 *, 0x74) << 0x10) / (s32) temp_r7;
        temp_r0 = (s32) ((temp_r8 << 0x10) + (temp_r9 * (M2C_FIELD(arg0, u8 *, 0x7C) - temp_r8))) >> 0x10;
        M2C_FIELD(arg1, u8 *, 2) = (u8) temp_r0;
        M2C_FIELD(arg1, u8 *, 1) = (u8) temp_r0;
        M2C_FIELD(arg1, u8 *, 0) = (u8) temp_r0;
        temp_r7_2 = M2C_FIELD(arg0, u8 *, 0x81);
        M2C_FIELD(arg1, u8 *, 3) = (u8) ((s32) ((temp_r7_2 << 0x10) + (temp_r9 * (M2C_FIELD(arg0, u8 *, 0x7D) - temp_r7_2))) >> 0x10);
    } else {
        temp_r0_2 = M2C_FIELD(arg0, u8 *, 0x7C);
        M2C_FIELD(arg1, u8 *, 2) = temp_r0_2;
        M2C_FIELD(arg1, u8 *, 1) = temp_r0_2;
        M2C_FIELD(arg1, u8 *, 0) = temp_r0_2;
        M2C_FIELD(arg1, u8 *, 3) = (u8) M2C_FIELD(arg0, u8 *, 0x7D);
    }
    temp_r6 = M2C_FIELD(arg0, u16 *, 0x5C);
    if (temp_r6 != 0) {
        temp_r7_3 = M2C_FIELD(arg0, u8 *, 0x82);
        temp_r6_2 = (s32) (M2C_FIELD(arg0, u16 *, 0x76) << 0x10) / (s32) temp_r6;
        temp_r0_3 = (s32) ((temp_r7_3 << 0x10) + (temp_r6_2 * (M2C_FIELD(arg0, u8 *, 0x7E) - temp_r7_3))) >> 0x10;
        M2C_FIELD(arg2, u8 *, 2) = (u8) temp_r0_3;
        M2C_FIELD(arg2, u8 *, 1) = (u8) temp_r0_3;
        M2C_FIELD(arg2, u8 *, 0) = (u8) temp_r0_3;
        temp_r4 = M2C_FIELD(arg0, u8 *, 0x83);
        M2C_FIELD(arg2, u8 *, 3) = (u8) ((s32) ((temp_r4 << 0x10) + (temp_r6_2 * (M2C_FIELD(arg0, u8 *, 0x7F) - temp_r4))) >> 0x10);
        return;
    }
    temp_r0_4 = M2C_FIELD(arg0, u8 *, 0x7E);
    M2C_FIELD(arg2, u8 *, 2) = temp_r0_4;
    M2C_FIELD(arg2, u8 *, 1) = temp_r0_4;
    M2C_FIELD(arg2, u8 *, 0) = temp_r0_4;
    M2C_FIELD(arg2, u8 *, 3) = (u8) M2C_FIELD(arg0, u8 *, 0x7F);
}

void psDispParticles(int arg0, unsigned int arg1) {
    if (arg1 == 0) {
        return;
    }
}
