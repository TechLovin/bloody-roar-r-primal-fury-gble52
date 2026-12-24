/* Functions from 0x8011AD30 to 0x8011AF54. */
#include "common.h"

void __GetImageTileCount(s32 arg0, u16 arg1, u16 arg2, s32 *arg3, s32 *arg4, s32 *arg5);
u32 GXGetTexBufferSize(u16 width, u16 height, u32 format, u8 mipmap, u8 max_lod) {
    u32 size;
    u32 i;
    s32 nx, ny;
    switch (format) {
    case 0: case 8: case 14: case 0x20: case 0x30:
        nx = 3; ny = 3; break;
    case 1: case 2: case 9: case 0x11: case 0x22: case 0x27: case 0x28: case 0x29: case 0x2A: case 0x39: case 0x3A:
        nx = 3; ny = 2; break;
    case 3: case 4: case 5: case 6: case 10: case 0x13: case 0x16: case 0x23: case 0x2B: case 0x2C: case 0x3C:
        nx = 2; ny = 2; break;
    default:
        ny = 0; nx = 0; break;
    }
    if (format == 6 || format == 0x16) {
        format = 64;
    } else {
        format = 32;
    }
    if (mipmap == 1) {
        size = 0;
        for (i = 0; i < max_lod; i++) {
            int w = width, h = height;
            size += format * (((w + (1 << nx) - 1) >> nx) * ((h + (1 << ny) - 1) >> ny));
            if (width == 1 && height == 1) break;
            width = (width > 1) ? (width >> 1) : 1;
            height = (height > 1) ? (height >> 1) : 1;
        }
    } else {
        size = format * (((width + (1 << nx) - 1) >> nx) * ((height + (1 << ny) - 1) >> ny));
    }
    return size;
}

void __GetImageTileCount(s32 arg0, u16 arg1, u16 arg2, s32 *arg3, s32 *arg4, s32 *arg5) {
    s32 sw, sh;
    switch (arg0) {
    case 0: case 8: case 14: case 0x20: case 0x30:
        sw = 3; sh = 3; break;
    case 1: case 2: case 9: case 0x11: case 0x22: case 0x27: case 0x28: case 0x29: case 0x2A: case 0x39: case 0x3A:
        sw = 3; sh = 2; break;
    case 3: case 4: case 5: case 6: case 10: case 0x13: case 0x16: case 0x23: case 0x2B: case 0x2C: case 0x3C:
        sw = 2; sh = 2; break;
    default:
        sh = 0; sw = 0; break;
    }
    if (arg1 == 0) {
        arg1 = 1;
    }
    if (arg2 == 0) {
        arg2 = 1;
    }
    *arg3 = (arg1 + (1 << sw) - 1) >> sw;
    *arg4 = (arg2 + (1 << sh) - 1) >> sh;
    *arg5 = (arg0 == 6 || arg0 == 0x16) ? 2 : 1;
}
