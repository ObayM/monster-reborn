#include "../decomp.h"

/* sets bits 10..14 of a 16-bit packed word from the top 5 bits of a byte, preserving bits 0..9 */
GAME_FN(0x4ee5c0, THISCALL, uint32_t, Packed_SetHighBits_4ee5c0, (uint16_t *self, uint32_t param)) {
    uint32_t old = *self;
    uint32_t v = ((param & 0xf8) << 7) | (old & 0x3ff);
    *self = (uint16_t)v;
    return old & 0x3ff;
}
