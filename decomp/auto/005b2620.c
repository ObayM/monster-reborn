#include "../decomp.h"

/* returns bit 0 of the inverted 16-bit word at p+2 XORed with bit 0 of the global byte at 0xa577fa */
GAME_FN(0x5b2620, CDECLCALL, uint32_t, sub_5b2620, (uint8_t *p)) {
    uint32_t b = GAME_VAR(uint8_t, 0xa577fa) & 1u;
    uint32_t w = *(uint16_t *)(p + 2);
    return ((~w) & 1u) ^ b;
}
