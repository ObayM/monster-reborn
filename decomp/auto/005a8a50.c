#include "../decomp.h"

GAME_FN(0x5a8a50, CDECLCALL, uint32_t, TurnEnd_Run, (void)) {
    uint32_t bit = GAME_VAR(uint8_t, Duel_Phase) & 1u;
    uint32_t hi = (uint32_t)(GAME_VAR(uint16_t, Duel_TurnStep) >> 8) & 0xffu;

    if (hi <= 1u) {
        uint32_t event_code = (bit ? 0x8000u : 0u) | (hi == 0u ? 2u : 3u);
        CALL(Event_Post, event_code, 0u, 0u, 0u);

        uint32_t w = GAME_VAR(uint16_t, Duel_TurnStep);
        uint16_t nw = (uint16_t)((((w & 0xff00u) + 0x100u) ^ (w & 0xffu)) & 0xffffu);
        GAME_VAR(uint16_t, Duel_TurnStep) = nw;
    }

    return 0;
}
