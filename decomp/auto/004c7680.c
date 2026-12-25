#include "../decomp.h"

/* expands a 565 pixel into three bytes in red, green, blue order */
GAME_FN(0x4c7680, THISCALL, void, Pixel24_From565, (uint8_t *self, const uint16_t *src)) {
    uint16_t v = *src;
    self[1] = (v >> 3) & 0xfc;
    self[0] = (v >> 8) & 0xf8;
    self[2] = v << 3;
}
