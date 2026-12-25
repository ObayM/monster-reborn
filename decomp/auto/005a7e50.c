#include "../cards.h"

/* standby step: ask about activating a Blast Juggler on the field */
GAME_FN(0x5a7e50, CDECLCALL, uint32_t, Standby_AskBlastJuggler, (uint32_t player))
{
    if (COMPUTER(player)) return 1;
    if (ENDING > 4) {
        uint32_t place = ENDING - 5;
        if (ANSWER) {
            uint32_t card = CARD(PLACE(player, place));
            CALL(Effect_QueueAlways, ((place & 0x1f) | player << 15 | 0x20) << 16 | (card & 0xfff), SERIAL(card));
        }
        ENDING_STEP(ENDING - 4);
        return 0;
    }
    for (; ENDING <= 4; ENDING_STEP(ENDING + 1)) {
        uint32_t place = ENDING;
        uint32_t id = ID(PLACE(player, place));
        if (KIND(id) != 0x1a0 || !CALL(Place_CanUseFaceUp, player, place, id)) continue;
        SHOW_NAME(0x100, 0xfa, ID(PLACE(player, place)));
        YES_OR_NO(1, 0);
        ENDING_STEP(ENDING + 5);
        return 0;
    }
    return 1;
}
