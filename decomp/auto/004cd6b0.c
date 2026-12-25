#include "../decomp.h"

/* fills a 256-entry ramp: color0 up to start, a line to color1 at end, then color1 */
GAME_FN(0x4cd6b0, THISCALL, uint32_t, Palette_BuildRamp,
        (uint8_t *self, int32_t start, int32_t end, int32_t color0, int32_t color1))
{
    for (int32_t i = 0; i <= start && i < 0x100; i++)
        self[i] = (uint8_t)color0;

    for (int32_t i = start + 1; i < end && i < 0x100; i++) {
        int32_t value = (color1 - color0) * (i - start) / (end - start) + color0;
        self[i] = value < 0 ? 0 : value > 0xff ? 0xff : (uint8_t)value;
    }

    for (int32_t i = end < 0 ? 0 : end; i < 0x100; i++)
        self[i] = (uint8_t)color1;

    return (uint32_t)self;
}
