#include "../decomp.h"

/* returns the low nibble of the packed byte at base + index*2 + 6, with the high nibble shifted into bits 8..11 */
GAME_FN(0x583440, CDECLCALL, uint32_t, sub_583440, (const uint8_t *base, uint32_t index)) {
    uint8_t b = *(const uint8_t *)((uint32_t)base + index * 2 + 6);
    return (uint32_t)(b & 0xf) | ((uint32_t)(b >> 4) << 8);
}
