#include "../decomp.h"

/* 1 won, 2 lost, 3 draw */
GAME_FN(0x5bbf60, CDECLCALL, uint32_t, Duel_GetResult, (void)) {
    return ((uint32_t)GAME_VAR(uint8_t, Duel_Phase) >> 6) & 3;
}
