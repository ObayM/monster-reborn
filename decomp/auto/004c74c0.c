#include "../decomp.h"

/* stores the source pixel at dst only when it differs from this key, repacking it on the way (a no-op for 565) */
GAME_FN(0x4c74c0, THISCALL, void, Keyed565_Copy, (uint16_t *self, uint16_t *dst, const uint16_t *src)) {
    uint32_t v = *src;
    if (v != *self) {
        uint32_t red = (v >> 8) & 0xf8;
        uint32_t green = (v >> 3) & 0xfc;
        FIELD(uint16_t, dst, 0) = red << 8 | green << 3 | (v & 0x1f);
    }
}
