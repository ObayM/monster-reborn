#include "../types/duel.h"
#include "../types/std.h"

/* shows the deck's top card again after it changed */
GAME_FN(0x408b20, CDECLCALL, uint32_t, Command_RefreshDeckTop, (uint32_t player))
{
    uint32_t face_up = CALL(Card_IsFaceUp, player, PLACE_DECK, 0) != 0;

    void *pile = (void *)CALL(CardViews_GetPile, player, PLACE_DECK);
    VCALL(pile, 0x10, PLAYER_OF(player)->deck[0].id);

    pile = (void *)CALL(CardViews_GetPile, player, PLACE_DECK);
    return CALL(Pile_SetPlace, pile, player, PLACE_DECK, (player & 0xffffff00u) | face_up);
}
