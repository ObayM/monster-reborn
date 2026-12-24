#include "../decomp.h"

/* sets bit 0x20 of the byte at 0xa577fa */
GAME_FN(0x5bdab0, CDECLCALL, void, SetFlagBit20_5bdab0, (void)) {
    GAME_VAR(uint8_t, 0xa577fa) |= 0x20;
}
