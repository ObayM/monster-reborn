#include "../decomp.h"

/* adds two RGB colors and clamps each channel to 255, writing an opaque alpha byte */
GAME_FN(0x51e940, THISCALL, uint32_t, Color_AddClamp_51e940, (uint8_t *self, const uint8_t *other)) {
    uint16_t r = (uint16_t)((uint16_t)self[0] + (uint16_t)other[0]);
    uint16_t g = (uint16_t)((uint16_t)self[1] + (uint16_t)other[1]);
    uint16_t b = (uint16_t)((uint16_t)self[2] + (uint16_t)other[2]);

    if (r > 0xff) r = 0xff;
    if (g > 0xff) g = 0xff;
    if (b > 0xff) b = 0xff;

    self[0] = (uint8_t)r;
    self[1] = (uint8_t)g;
    self[2] = (uint8_t)b;
    self[3] = 0xff;

    return (uint32_t)self;
}
