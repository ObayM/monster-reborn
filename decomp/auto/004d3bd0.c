#include "../decomp.h"

/* Packs three masked 8-bit components into a 16-bit color value. */
GAME_FN(0x4d3bd0, THISCALL, void, Color_Pack_4d3bd0,
        (uint16_t *self, uint8_t param_2, uint8_t param_3, uint8_t param_4))
{
    uint32_t r = param_2 & 0xf8;
    uint32_t g = param_3 & 0xf8;
    uint32_t b = param_4 >> 3;

    *self = (uint16_t)(((((r << 5) | g) << 2) | b));
}
