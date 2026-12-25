#include "../pixels.h"

/* blends the RGB555 pixel at self towards the other by the other's own 4-bit alpha, per channel */
GAME_FN(0x4eda00, THISCALL, uint16_t *, Pixel555_MixPerChannel, (uint16_t *self, uint16_t *other, uint32_t alpha)) {
    uint32_t level = ALPHA_OF(((const uint8_t *)other)[2] << 4);
    *self = mix555(*other, *self, level);
    return self;
}
