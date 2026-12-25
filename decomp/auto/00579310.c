#include "../types/duel.h"

/* destroys a hand card, through the pile code */
GAME_FN(0x579310, CDECLCALL, uint32_t, Hand_DestroyCard, (uint32_t player, uint32_t which, uint32_t a3, uint32_t a4)) {
    return CALL(Pile_DestroyCard, player, PLACE_HAND, which, a3, a4);
}
