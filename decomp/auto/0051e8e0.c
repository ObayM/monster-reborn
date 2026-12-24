#include "../decomp.h"

/* adds two RGB colors with each channel clamped to 255, and sets alpha to 255 */
GAME_FN(0x51e8e0, THISCALL, uint32_t, Color_AddClamp_51e8e0, (uint8_t *self, uint8_t *other)) {
    uint32_t r2 = (uint32_t)self[2] + (uint32_t)other[2];
    if (r2 > 0xff) r2 = 0xff;

    uint32_t r1 = (uint32_t)self[1] + (uint32_t)other[1];
    if (r1 > 0xff) r1 = 0xff;

    uint32_t r0 = (uint32_t)self[0] + (uint32_t)other[0];
    if (r0 > 0xff) r0 = 0xff;

    self[2] = (uint8_t)r2;
    self[1] = (uint8_t)r1;
    self[0] = (uint8_t)r0;
    self[3] = 0xff;

    return (uint32_t)(uintptr_t)self;
}
