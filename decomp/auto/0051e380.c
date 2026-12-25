#include "../types/pixel.h"

/* blends one 24-bit pixel through the object's palette tables unless it matches the key */
GAME_FN(0x51e380, THISCALL, uint32_t, Tinted24_AddKeyed, (Tint *tint, uint32_t *dst, uint32_t *src))
{
    uint32_t color = *src;
    if (((tint->key ^ color) & 0xffffff) == 0)
        return color;

    const uint8_t *mul = (const uint8_t *)ADDR(Pixel_MulTable);
    const uint8_t *alpha = (const uint8_t *)ADDR(Pixel_AlphaTable);

    uint32_t base = tint->level << 8;
    uint32_t tinted = alpha[mul[base + (uint8_t)color]]
                   | (alpha[mul[base + (uint8_t)(color >> 8)]] << 8)
                   | (alpha[mul[base + (uint8_t)(color >> 16)]] << 16);

    uint32_t prev = *dst & 0xffffff;
    uint32_t half = ((tinted ^ prev) & 0xfefefe) + ((tinted & prev) << 1);
    half = ((half >> 8) & 0x010101) + 0x7f7f7f;
    half ^= 0x7f7f7f;

    uint32_t result = ((tinted - half) + prev) | half;
    FIELD(uint16_t, dst, 0) = (uint16_t)result;
    FIELD(uint8_t, dst, 2) = (uint8_t)(result >> 16);
    return result >> 16;
}
