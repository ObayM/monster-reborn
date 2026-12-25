#include "../pixels.h"

/* Adds *src to *self byte by byte, with src's channels first faded through the mul table by its alpha byte */
GAME_FN(0x500b30, THISCALL, uint32_t, Pixel32_AddFaded, (uint32_t *self, uint32_t *src))
{
    uint32_t faded = *src;
    uint32_t base = (faded >> 24) << 8;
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
