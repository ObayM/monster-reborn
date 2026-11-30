#include "../decomp.h"

/* returns bit 5 of a global byte flag */
GAME_FN(0x5bdac0, CDECLCALL, uint32_t, sub_5bdac0, (void)) {
    return (GAME_VAR(uint8_t, 0xa577fa) >> 5) & 1;
}
