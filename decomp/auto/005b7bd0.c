#include "../decomp.h"

GAME_FN(0x5b7bd0, CDECLCALL, uint32_t, Cpu_RunTurn, (void))
{
    if (!GAME_VAR(uint8_t, ADDR(Duel_TurnStep)) && !GAME_VAR(uint8_t, 0xa577ff)) CALL(MemZero, 0xa579a0, 0x5b4);
    uint32_t fn = GAME_VAR(uint32_t, ADDR(Cpu_TurnSteps) + GAME_VAR(uint8_t, ADDR(Duel_TurnStep)) * 4);
    if (!fn) { GAME_VAR(uint8_t, ADDR(Duel_TurnStep)) = 0; return 1; }; if (CALL_CDECL(fn)) Duel_TurnStep = (uint8_t)(GAME_VAR(uint8_t, ADDR(Duel_TurnStep)) + 1);
    return 0;
}
