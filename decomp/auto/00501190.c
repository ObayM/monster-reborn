#include "../pixels.h"

/* Same fading add as Pixel32_AddFaded, for surfaces whose channels are the other way round */
GAME_FN(0x501190, THISCALL, uint32_t, Pixel32_AddFadedBgr, (uint32_t *self, uint32_t *src)) {
    uint32_t faded = *src;
    uint32_t base = ((const uint8_t *)src)[3] << 8;
    uint32_t added = TAB8(MUL_TABLE, base + (faded & 0xff))
        | TAB8(MUL_TABLE, base + (faded >> 8 & 0xff)) << 8
        | TAB8(MUL_TABLE, base + (faded >> 16 & 0xff)) << 16;

    uint32_t held = *self;
    /* per-byte saturating add of held and added, done with the carry trick */
    uint32_t carry = ((held ^ added) & 0xfefefe) + ((held & added) << 1);
    carry = (carry >> 8) & 0x010101;
    carry = (carry + 0x7f7f7f) ^ 0x7f7f7f;

    *self = (held - carry) + added | carry;
    return (uint32_t)self;
}
