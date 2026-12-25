#include "../pixels.h"

/* Blends one 555 source pixel over *self, with the mix level from the multiply table keyed by the source's own alpha byte and the index. */
GAME_FN(0x4c84a0, THISCALL, uint32_t, Pixel555_MixOwnAlpha, (uint16_t *self, uint16_t *src, uint32_t index)) {
    uint8_t alpha = ((const uint8_t *)src)[2];
    uint8_t levelByte = TAB8(MUL_TABLE, ((index << 4) + alpha) << 4);
    uint32_t level = (levelByte & 0xf0) << 12;

    *self = mix16(TABLE_555, *src, *self, level);
    return (uint32_t)(uintptr_t)self;
}
