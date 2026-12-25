#include "../decomp.h"

/* packs a 4-byte color (B,G,R,A) into a 16-bit value plus a 4-bit alpha byte */
GAME_FN(0x4ab950, THISCALL, uint32_t, Pixel16A_From32, (uint8_t *self, uint8_t *color)) {
    uint16_t pixel = (uint16_t)((((uint16_t)(color[2] & 0xf8) << 5) | (uint16_t)(color[1] & 0xfc)) << 3)
        | (uint16_t)(color[0] >> 3);
    FIELD(uint16_t, self, 0) = pixel;
    FIELD(uint8_t, self, 2) = (uint8_t)(color[3] >> 4);
    return (uint32_t)self;
}
