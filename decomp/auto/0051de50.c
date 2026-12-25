#include "../decomp.h"

/* Maps src's 24-bit color through a palette selected by src's high byte and
   subtracts it, clamping per byte at zero, from the 24-bit color at dst.
   Does nothing when src's low 24 bits equal the this object's reference color. */
GAME_FN(0x51de50, THISCALL, uint32_t, Keyed24_SubFaded, (const uint32_t *self, uint8_t *dst, const uint8_t *src)) {
    uint32_t src_color = *(const uint32_t *)src;
    if (((src_color ^ self[0]) & 0xffffffu) == 0)
        return (uint32_t)(uintptr_t)src;

    const uint8_t *mul = Pixel_MulTable;
    uint32_t level = (uint32_t)src[3] << 8;
    uint32_t faded = (uint32_t)mul[level + src[0]]
                   | ((uint32_t)mul[level + src[1]] << 8)
                   | ((uint32_t)mul[level + src[2]] << 16);

    uint32_t dst_color = *(const uint32_t *)dst & 0xffffffu;
    uint32_t inv = ~dst_color;
    uint32_t sat = ((((inv ^ faded) & 0xfefefeu) + ((inv & faded) << 1)) >> 8) & 0x10101u;
    sat = (sat + 0x7f7f7fu) ^ 0x7f7f7fu;

    uint32_t result = (dst_color | sat) - (faded | sat);

    *(uint16_t *)dst = (uint16_t)result;
    dst[2] = (uint8_t)(result >> 16);
    return result >> 16;
}
