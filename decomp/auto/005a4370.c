#include "../cards.h"

GAME_FN(0x5a4370, CDECLCALL, uint32_t, EndPhase_SkullArchfiend, (uint32_t player))
{
    while (ENDING < 5) {
        uint32_t i = ENDING, id = ID(PLACE(player, i)), found = CALL(Place_HasActive, player, i, 0x228);
        if (found) CALL(Effect_Queue, (player << 15 | 0x820 | i) << 16 | id, SERIAL(CARD(PLACE(player, i))), 0);
        ENDING_STEP(ENDING + 1);
        if (found) return 0;
    }
    return 1;
}
