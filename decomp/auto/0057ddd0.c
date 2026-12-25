#include "../types/duel.h"

/* Lady Assailant of Flames: the cost is the top three cards of the deck */
GAME_FN(0x57ddd0, CDECLCALL, uint32_t, Cost_LadyAssailant, (Effect *effect)) {
    CALL(Deck_BanishTop, effect->player, 3);
    return 1;
}
