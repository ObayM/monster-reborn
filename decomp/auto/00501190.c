#include "../decomp.h"

/* blends a table-transformed 24-bit color into *self and returns self */
GAME_FN(0x501190, THISCALL, uint32_t, Pixel32_AddFadedBgr, (uint32_t *self, uint32_t *src)) {
    const uint8_t *tbl = (const uint8_t *)ADDR(Pixel_MulTable);
    uint32_t srcWord = *src;
    uint32_t tableOff = (uint32_t)((const uint8_t *)src)[3] << 8;
    uint32_t c = (uint32_t)tbl[tableOff + (srcWord & 0xffU)];
    c |= (uint32_t)tbl[tableOff + ((srcWord >> 8) & 0xffU)] << 8;
    c |= (uint32_t)tbl[tableOff + ((srcWord >> 16) & 0xffU)] << 16;

    uint32_t d = *self;
    uint32_t t = ((d ^ c) & 0xfefefeU) + ((d & c) * 2U);
    uint32_t m = (t >> 8) & 0x10101U;
    m = (m + 0x7f7f7fU) ^ 0x7f7f7fU;
    *self = ((d - m) + c) | m;
    return (uint32_t)self;
}
