#include "../decomp.h"

/* combines a 15-bit color with an indexed palette color and stores the result back */
GAME_FN(0x4f22e0, THISCALL, uint32_t, Pixel555_SubFaded, (uint16_t *dst, uint8_t *src)) {
    uint16_t current = *dst;
    uint32_t index = ((uint32_t)(src[2] & 0x0f) << 16) + (uint32_t)*(uint16_t *)src;
    uint32_t lookup = ((const uint16_t *)0x82ee04)[index];

    uint32_t not_current = ~(uint32_t)current;
    uint32_t v = ((not_current ^ lookup) & 0x7bde) + ((not_current & lookup) << 1);
    uint32_t w = (v >> 5) & 0x421;
    w = (w + 0x3def) ^ 0x3def;

    *dst = (uint16_t)((w | (uint32_t)current) - (w | lookup));
    return (uint32_t)dst;
}
