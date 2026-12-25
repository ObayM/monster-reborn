#include "../decomp.h"

GAME_FN(0x5bdac0, CDECLCALL, uint32_t, Net_IsLost, (void)) {
    return (GAME_VAR(uint8_t, Duel_Phase) >> 5) & 1;
}
