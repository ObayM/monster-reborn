#include "../decomp.h"

/* blends a 16-bit color using a lookup table selected by a parameter's low word and nibble */
GAME_FN(0x4ef7a0, THISCALL, uint16_t *, Pixel555_AddFaded, (uint16_t *self, uint16_t *param)) {
    uint32_t index = ((((uint32_t)*(const uint8_t *)((const uint8_t *)param + 2)) & 0xf) << 16)
                   + (uint32_t)*(const uint16_t *)param;
    uint32_t lookup = (uint32_t)((const uint16_t *)0x82ee04)[index];
    uint32_t current = (uint32_t)*self;

    uint32_t v = ((lookup ^ current) & 0x7bde) + 2 * (lookup & current);
    v = (v >> 5) & 0x421;
    v = (v + 0x3def) ^ 0x3def;

    uint32_t result = (lookup - v) + current;
    result |= v;
    *self = (uint16_t)result;
    return self;
}
