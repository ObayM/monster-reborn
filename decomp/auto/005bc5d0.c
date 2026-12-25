#include "../decomp.h"

/* runs the turn step the low byte of Duel_TurnStep picks, and goes on to the next one when it's done */
GAME_FN(0x5bc5d0, CDECLCALL, uint32_t, Player_RunTurn, (void)) {
    uint32_t step = GAME_VAR(uint32_t, ADDR(Player_TurnSteps) + (Duel_TurnStep & 0xff) * 4);
    if (step == 0)
        return 1;
    if (CALL_CDECL(step))
        Duel_TurnStep = (uint8_t)(Duel_TurnStep + 1);
    return 0;
}
