#include "../types/duel.h"

/* a card in the hand is always available, whatever is asked */
GAME_FN(0x57f930, CDECLCALL, uint32_t, CanUse_FromHand, (Effect *effect, Effect *cause, uint32_t part)) {
    (void)effect;
    (void)cause;
    return part != 0;
}
