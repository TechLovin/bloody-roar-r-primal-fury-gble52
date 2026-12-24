/* Functions from 0x8011A428 to 0x8011A830. */
#include "common.h"

extern void *gx;
typedef union { u8 u8; u16 u16; u32 u32; f32 f32; } GXWGPipe;
extern volatile GXWGPipe GXWGFifo : 0xCC008000;
f32 cos(f32);
void GXInitLightAttn(void *arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5) {
    M2C_FIELD(arg0, f32 *, 0x10) = farg0;
    M2C_FIELD(arg0, f32 *, 0x14) = farg1;
    M2C_FIELD(arg0, f32 *, 0x18) = farg2;
    M2C_FIELD(arg0, f32 *, 0x1C) = farg3;
    M2C_FIELD(arg0, f32 *, 0x20) = farg4;
    M2C_FIELD(arg0, f32 *, 0x24) = farg5;
}

void GXInitLightSpot(f32 *p, u32 type, f32 t) {
    f32 a, b, c, d;
    if (t <= 0.0f || t > 90.0f) {
        type = 0;
    }
    t = cos(3.14159274f * t / 180.0f);
    switch (type) {
    case 1:
        a = -1000.0f * t; b = 1000.0f; c = 0.0f;
        break;
    case 2:
        a = -t / (1.0f - t); b = 1.0f / (1.0f - t); c = 0.0f;
        break;
    case 3:
        a = 0.0f; b = -t / (1.0f - t); c = 1.0f / (1.0f - t);
        break;
    case 4:
        d = (1.0f - t) * (1.0f - t);
        b = 2.0f / d; a = (t * (t - 2.0f)) / d; c = -1.0f / d;
        break;
    case 5:
        d = (1.0f - t) * (1.0f - t);
        a = (-4.0f * t) / d; b = (4.0f * (1.0f + t)) / d; c = -4.0f / d;
        break;
    case 6:
        d = (1.0f - t) * (1.0f - t);
        a = 1.0f - (2.0f * t * t) / d; b = (4.0f * t) / d; c = -2.0f / d;
        break;
    case 0:
    default:
        b = 0.0f; a = 1.0f; c = b;
        break;
    }
    p[4] = a; p[5] = b; p[6] = c;
}

void GXInitLightDistAttn(u8 *arg0, s32 arg1, f32 farg0, f32 farg1) {
    f32 var_f3;
    f32 var_f4;
    f32 one;
    f32 temp;

    if (farg0 < 0.0f) {
        arg1 = 0;
    }
    if (farg1 <= 0.0f || farg1 >= 1.0f) {
        arg1 = 0;
    }
    switch (arg1) {
    case 1:
        one = 1.0f;
        var_f4 = 0.0f;
        var_f3 = (one - farg1) / (farg1 * farg0);
        break;
    case 2:
        one = 1.0f;
        temp = farg1 * farg0;
        var_f3 = (0.5f * (one - farg1)) / temp;
        var_f4 = (0.5f * (one - farg1)) / (farg0 * temp);
        break;
    case 3:
        one = 1.0f;
        var_f3 = 0.0f;
        var_f4 = (one - farg1) / (farg0 * (farg1 * farg0));
        break;
    case 0:
    default:
        one = 1.0f;
        var_f3 = 0.0f;
        var_f4 = var_f3;
        break;
    }
    *(f32 *)(arg0 + 0x1C) = one;
    *(f32 *)(arg0 + 0x20) = var_f3;
    *(f32 *)(arg0 + 0x24) = var_f4;
}

void GXInitLightPos(void *arg0, f32 farg0, f32 farg1, f32 farg2) {
    M2C_FIELD(arg0, f32 *, 0x28) = farg0;
    M2C_FIELD(arg0, f32 *, 0x2C) = farg1;
    M2C_FIELD(arg0, f32 *, 0x30) = farg2;
}

void GXInitLightDir(void *arg0, f32 farg0, f32 farg1, f32 farg2) {
    M2C_FIELD(arg0, f32 *, 0x34) = (f32) -farg0;
    M2C_FIELD(arg0, f32 *, 0x38) = (f32) -farg1;
    M2C_FIELD(arg0, f32 *, 0x3C) = (f32) -farg2;
}

void GXInitLightColor(u8 *arg0, u8 *arg1) {
    *(u32 *)(arg0 + 0xC) = (arg1[0] << 24) | (arg1[1] << 16) | (arg1[2] << 8) | arg1[3];
}

void GXLoadLightObjImm(u8 *arg0, s32 arg1) {
    s32 r;
    switch (arg1) {
    case 0x1: r = 0; break;
    case 0x2: r = 1; break;
    case 0x4: r = 2; break;
    case 0x8: r = 3; break;
    case 0x10: r = 4; break;
    case 0x20: r = 5; break;
    case 0x40: r = 6; break;
    case 0x80: r = 7; break;
    default: r = 0; break;
    }
    GXWGFifo.u8 = 0x10;
    GXWGFifo.u32 = ((r << 4) + 0x600) | 0xF0000;
    GXWGFifo.u32 = 0;
    GXWGFifo.u32 = 0;
    GXWGFifo.u32 = 0;
    GXWGFifo.u32 = *(u32 *)(arg0 + 0xC);
    GXWGFifo.f32 = *(f32 *)(arg0 + 0x10);
    GXWGFifo.f32 = *(f32 *)(arg0 + 0x14);
    GXWGFifo.f32 = *(f32 *)(arg0 + 0x18);
    GXWGFifo.f32 = *(f32 *)(arg0 + 0x1C);
    GXWGFifo.f32 = *(f32 *)(arg0 + 0x20);
    GXWGFifo.f32 = *(f32 *)(arg0 + 0x24);
    GXWGFifo.f32 = *(f32 *)(arg0 + 0x28);
    GXWGFifo.f32 = *(f32 *)(arg0 + 0x2C);
    GXWGFifo.f32 = *(f32 *)(arg0 + 0x30);
    GXWGFifo.f32 = *(f32 *)(arg0 + 0x34);
    GXWGFifo.f32 = *(f32 *)(arg0 + 0x38);
    GXWGFifo.f32 = *(f32 *)(arg0 + 0x3C);
    *(u16 *)((u8 *)gx + 2) = 1;
}
