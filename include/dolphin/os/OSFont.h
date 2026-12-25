#ifndef DOLPHIN_OS_OSFONT_H
#define DOLPHIN_OS_OSFONT_H

#include <dolphin/types.h>

#ifdef __cplusplus
extern "C" {
#endif

#define OS_FONT_ENCODE_ANSI 0u
#define OS_FONT_ENCODE_SJIS 1u

u16 OSGetFontEncode(void);
u32 OSLoadFont(u8 *fontData, u8 *temp);
u8 *OSGetFontTexel(u8 *s, u8 *image, s32 pos, s32 stride, u32 *out);
s32 OSInitFont(u8 *fontData);
u8 *OSGetFontTexture(u8 *s, s32 *image, s32 *x, s32 *y, u32 *out);
u8 *OSGetFontWidth(u8 *s, u32 *out);

#ifdef __cplusplus
}
#endif

#endif /* DOLPHIN_OS_OSFONT_H */
