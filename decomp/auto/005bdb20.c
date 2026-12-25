#include "../decomp.h"

GAME_FN(0x5bdb20, CDECLCALL, void, Net_Reset, (void)) {
    CALL(MemZero, (void *)0xa57f60, 0x33c);
    GAME_VAR(uint16_t, ADDR(Duel_Phase)) &= 0xffdf;
}
