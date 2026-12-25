#include "../decomp.h"

/* increments a counter, updates flag bits, calls PhaseButtons_ShowCurrent, then clears bit 14 of a global flag word */
GAME_FN(0x4048c0, CDECLCALL, uint32_t, Command_NextTurn, (void)) {
    uint32_t t = Event_Current & 0xffff;
    uint16_t w = GAME_VAR(uint16_t, ADDR(Duel_Phase));
    w = (uint16_t)(w ^ 1);
    w = (uint16_t)(w | 0xe);
    Duel_Turn = (uint16_t)(Duel_Turn + 1);
    Duel_TurnStep = 0;
    GAME_VAR(uint16_t, ADDR(Duel_Phase)) = w;
    CALL(PhaseButtons_ShowCurrent, 1 - (t >> 15), 0xffffffff);
    uint32_t v = Command_State;
    v &= 0xffffbfff;
    Command_State = v;
    return v;
}
