#include "../types/duel.h"

/* Vanity's Fiend: its player discards a card at random */
GAME_FN(0x57de10, CDECLCALL, uint32_t, Cost_VanitysFiend, (Effect *effect)) {
    CALL(Question_DiscardRandom, effect->player, 0, 1);
    return 1;
}
