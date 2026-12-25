#include "../types/duel.h"

/* Fire Sorcerer: the cost is two cards of the hand, picked at random */
GAME_FN(0x57ddf0, CDECLCALL, uint32_t, Cost_FireSorcerer, (Effect *effect)) {
    CALL(Question_RandomHandCard, effect->player, 2);
    return 1;
}
