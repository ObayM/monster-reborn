#include "../decomp.h"

/* looks up a 16-bit value via the table at 0x62ee04 and blends it into *self */
GAME_FN(0x4f2340, THISCALL, uint32_t, Pixel565_SubFaded, (uint16_t *self, uint16_t *param)) {
    uint32_t current = *self;
    uint32_t index = ((uint32_t)(*((uint8_t *)param + 2) & 0xf) << 16) + (uint32_t)*param;
    uint32_t lookup = ((const uint16_t *)0x62ee04)[index];

    uint32_t not_current = ~current;
    uint32_t v = ((not_current >> 1) & 0x7bef) ^ ((lookup >> 1) & 0x7bef);
    v = (v + (not_current & lookup)) & 0x8410;
    v = (v + 0x3df0) & 0xffff;
    v = (v >> 5) | ((v & 0x8000) ? 0xf800 : 0);
    v = ((v & 0xfbff) + 0x200) ^ 0x3ef;

    uint32_t result = ((v | current) - (v | lookup)) & 0xffff;
    *self = (uint16_t)result;
    return (uint32_t)self;
}
