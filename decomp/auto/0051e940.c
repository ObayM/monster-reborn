#include "../decomp.h"

/* adds two RGB colors and clamps each channel to 255, writing an opaque alpha byte */
GAME_FN(0x51e940, THISCALL, uint32_t, Color32_AddSatBgr, (uint8_t *self, const uint8_t *other)) {
    uint32_t red = self[0] + other[0];
    uint32_t green = self[1] + other[1];
    uint32_t blue = self[2] + other[2];

    if (red > 0xff) red = 0xff;
    if (green > 0xff) green = 0xff;
    if (blue > 0xff) blue = 0xff;

    self[0] = (uint8_t)red;
    self[1] = (uint8_t)green;
    self[2] = (uint8_t)blue;
    self[3] = 0xff;
    return (uint32_t)(uintptr_t)self;
}
