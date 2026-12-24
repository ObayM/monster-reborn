#include "../cards.h"

/* asks about every monster 0x1a0 that 57ec70 allows; the ones answered yes go to 5ba860. Steps 5 to 9 are the answers */
GAME_FN(0x5a7e50, CDECLCALL, uint32_t, AskEach_5a7e50, (uint32_t player))
{
    if (COMPUTER(player)) return 1;
    if (ENDING > 4) {
        uint32_t i = ENDING - 5;
        if (ANSWER) {
            uint32_t card = CARD(PLACE(player, i));
            CALL_CDECL(0x5ba860, ((i & 0x1f) | player << 15 | 0x20) << 16 | (card & 0xfff), SERIAL(card));
        }
        ENDING_STEP(ENDING - 4);
        return 0;
    }
    for (; ENDING <= 4; ENDING_STEP(ENDING + 1)) {
        uint32_t i = ENDING, id = ID(PLACE(player, i));
        if (KIND(id) != 0x1a0 || !CALL_CDECL(0x57ec70, player, i, id)) continue;
        SHOW_NAME(0x100, 0xfa, ID(PLACE(player, i)));
        YES_OR_NO(1, 0);
        ENDING_STEP(ENDING + 5);
        return 0;
    }
    return 1;
}
