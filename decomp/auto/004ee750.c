#include "../decomp.h"

/* sets bits 0..9 to a 10-bit value and bits 16..25 to the same value from a 5-bit input, clearing the rest */
GAME_FN(0x4ee750, THISCALL, uint32_t, SetPacked10Bit_4ee750, (uint32_t *self, uint32_t param)) {
    uint32_t v = ((param & 0xf8u) << 7) | (*self & 0x3ffu);
    *self = v * 0x10001u;
    return v;
}
