#include "../decomp.h"

GAME_FN(0x5a59b0, CDECLCALL, uint32_t, TurnStart_Run, (void)) {
    uint32_t side = GAME_VAR(uint8_t, Duel_Phase) & 1;
    uint32_t state = GAME_VAR(uint16_t, Duel_TurnStep) >> 8;

    if (state != 0) {
        if (state == 1) {
            if (CALL(Player_HasMark, side, 0x517) != 0) {
                CALL(Player_ChangeFlag, side, 0x17, 1);
            }
        }
        return 1;
    }

    CALL(Event_Post, side ? 0x8001u : 1u, 0, 0, 0);

    {
        uint32_t word = GAME_VAR(uint16_t, Duel_TurnStep);
        uint32_t low = GAME_VAR(uint8_t, Duel_TurnStep);
        word = ((word & 0xff00u) + 0x100u) ^ (low & 0xffu);
        GAME_VAR(uint16_t, Duel_TurnStep) = (uint16_t)word;
    }
    return 0;
}
