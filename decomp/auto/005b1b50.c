#include "../decomp.h"

/* returns bit 0 of a 16-bit field at offset 2 of the argument, XORed with a global word */
GAME_FN(0x5b1b50, CDECLCALL, uint32_t, sub_5b1b50, (uint8_t *p)) {
    uint16_t field = *(uint16_t *)(p + 2);
    uint16_t global = GAME_VAR(uint16_t, 0xa577fa);
    return (uint32_t)((field ^ global) & 1);
}
