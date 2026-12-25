#include "../decomp.h"

GAME_FN(0x5b7bd0, CDECLCALL, uint32_t, Cpu_RunTurn, (void))
{
    if (!GAME_VAR(uint8_t, ADDR(Duel_TurnStep)) && !Duel_TurnSubStep) CALL(MemZero, ADDR(Cpu_MainStep), 0x5b4);
    uint32_t fn = GAME_VAR(uint32_t, ADDR(Cpu_TurnSteps) + GAME_VAR(uint8_t, ADDR(Duel_TurnStep)) * 4);
    if (!fn) { GAME_VAR(uint8_t, ADDR(Duel_TurnStep)) = 0; return 1; }; if (CALL_CDECL(fn)) Duel_TurnStep = (uint8_t)(GAME_VAR(uint8_t, ADDR(Duel_TurnStep)) + 1);
    return 0;
}
