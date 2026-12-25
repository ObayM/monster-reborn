#include "../decomp.h"

GAME_FN(0x5bc5d0, CDECLCALL, uint32_t, Player_RunTurn, (void))
{
    uint32_t fn = GAME_VAR(uint32_t, Player_TurnSteps + GAME_VAR(uint8_t, Duel_TurnStep) * 4);
    if (!fn) return 1;
    if (CALL_CDECL(fn)) GAME_VAR(uint16_t, Duel_TurnStep) = (uint8_t)(GAME_VAR(uint8_t, Duel_TurnStep) + 1);
    return 0;
}
