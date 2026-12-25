#include "../decomp.h"

/* returns a bit derived from a flag, a word field and a global byte */
GAME_FN(0x5ba2d0, CDECLCALL, uint32_t, sub_5ba2d0, (uint32_t p)) {
    if ((GAME_VAR(uint8_t, 0xa577fa) & 0x10) == 0) {
        return 0;
    }
    uint32_t w = *(uint16_t *)(p + 2);
    uint32_t b = GAME_VAR(uint8_t, Duel_Seats);
    return ((w >> 14) ^ w ^ b) & 1;
}
