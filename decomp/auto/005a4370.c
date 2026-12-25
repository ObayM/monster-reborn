#include "../cards.h"

/* finds the first working face-up copy on the monster zones and queues its end phase effect */
GAME_FN(0x5a4370, CDECLCALL, uint32_t, EndPhase_SkullArchfiend, (uint32_t player))
{
    while (ENDING < 5) {
        uint32_t place = ENDING;
        uint32_t id = ID(PLACE(player, place));
        uint32_t found = CALL(Place_HasActive, player, place, 0x228);
        if (found)
            CALL(Effect_Queue, (player << 15 | 0x820 | place) << 16 | id, SERIAL(CARD(PLACE(player, place))), 0);
        ENDING_STEP(ENDING + 1);
        if (found)
            return 0;
    }
    return 1;
}
