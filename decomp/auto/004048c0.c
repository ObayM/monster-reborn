#include "../decomp.h"

/* increments a counter, updates flag bits, calls sub_4811f0, then clears bit 14 of a global flag word */
GAME_FN(0x4048c0, CDECLCALL, uint32_t, sub_4048c0, (void)) {
    uint32_t t = GAME_VAR(uint32_t, Event_Current) & 0xffff;
    uint16_t w = GAME_VAR(uint16_t, Duel_Phase);
    w = (uint16_t)(w ^ 1);
    w = (uint16_t)(w | 0xe);
    GAME_VAR(uint16_t, Duel_Turn) = (uint16_t)(GAME_VAR(uint16_t, Duel_Turn) + 1);
    GAME_VAR(uint16_t, Duel_TurnStep) = 0;
    GAME_VAR(uint16_t, Duel_Phase) = w;
    CALL(sub_4811f0, 1 - (t >> 15), 0xffffffff);
    uint32_t v = GAME_VAR(uint32_t, Command_State);
    v &= 0xffffbfff;
    GAME_VAR(uint32_t, Command_State) = v;
    return v;
}
