#include "../pixels.h"

/* Scales the three source bytes by the fade level in the fourth, then subtracts from *self with clamp */
GAME_FN(0x50d9e0, THISCALL, uint32_t *, Pixel24_SubFaded, (uint32_t *self, const uint8_t *in)) {
    uint32_t base = (uint32_t)in[3] << 8;
    uint32_t mapped = TAB8(MUL_TABLE, base + in[0]);
    mapped |= TAB8(MUL_TABLE, base + in[1]) << 8;
    mapped |= TAB8(MUL_TABLE, base + in[2]) << 16;

    uint32_t old = *self & 0xffffff;
    uint32_t not_old = ~old;
    uint32_t v = ((not_old ^ mapped) & 0xfefefe) + (not_old & mapped) * 2;
    v = (v >> 8 & 0x10101) + 0x7f7f7f;
    v ^= 0x7f7f7f;

    uint32_t result = (v | old) - (v | mapped);
    uint8_t *bytes = (uint8_t *)self;
    *(uint16_t *)bytes = (uint16_t)result;
    bytes[2] = (uint8_t)(result >> 16);
    return self;
}
