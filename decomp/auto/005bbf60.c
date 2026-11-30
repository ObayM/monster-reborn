#include "../decomp.h"

/* reads a 2-bit field (bits 6-7) of the byte at 0xa577fa */
GAME_FN(0x5bbf60, CDECLCALL, uint32_t, sub_5bbf60, (void)) {
    return ((uint32_t)GAME_VAR(uint8_t, 0xa577fa) >> 6) & 3;
}
