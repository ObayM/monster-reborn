#include "../types/duel.h"

/* destroys the card lying at an index of a player's deck */
GAME_FN(0x579660, CDECLCALL, uint32_t, Deck_DestroyCard, (uint32_t player, uint32_t index, uint32_t cause)) {
    uint32_t card = CALL(Card_At, player, PLACE_DECK, index);
    return CALL(Pile_DestroyCard, player, PLACE_DECK, index, card, cause);
}
