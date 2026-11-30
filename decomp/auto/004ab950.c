#include "../decomp.h"

/* packs a 4-byte color (B,G,R,A) into a 16-bit value plus a 4-bit alpha byte */
GAME_FN(0x4ab950, THISCALL, uint32_t, Color_Pack_4ab950, (uint8_t *self, uint8_t *src)) {
    uint16_t v = (uint16_t)((((uint16_t)(src[2] & 0xf8) << 5) | (uint16_t)(src[1] & 0xfc)) << 3) | (uint16_t)(src[0] >> 3);
    FIELD(uint16_t, self, 0) = v;
    FIELD(uint8_t, self, 2) = (uint8_t)(src[3] >> 4);
    return (uint32_t)self;
}
