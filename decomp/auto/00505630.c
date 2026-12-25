#include "../decomp.h"

/* Per-byte saturating subtract of *other from *self; only the low 3 bytes are written */
GAME_FN(0x505630, THISCALL, uint32_t, Pixel24_SubSat, (uint8_t *self, const uint32_t *other)) {
    uint32_t held = FIELD(uint32_t, self, 0) & 0xffffff;
    uint32_t taken = *other & 0xffffff;

    /* borrow trick: t gathers the per-byte borrows, mask becomes 0xff where a byte had to clamp */
    uint32_t t = ((~held ^ taken) & 0xfefefe) + (~held & taken) * 2;
    uint32_t mask = (t >> 8) & 0x010101;
    mask = (mask + 0x7f7f7f) ^ 0x7f7f7f;

    uint32_t result = (held | mask) - (taken | mask);

    FIELD(uint16_t, self, 0) = (uint16_t)result;
    self[2] = (uint8_t)(result >> 16);
    return (uint32_t)self;
}
