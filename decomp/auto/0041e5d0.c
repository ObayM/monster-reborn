#include "../types/card_view.h"
#include "../types/duel.h"

/* the id of the top card of a pile, given the first player's pile */
static uint32_t Pile_TopId(Card *cards, uint32_t player, uint32_t count)
{
    return cards[player * (sizeof(Player) / sizeof(Card)) + count - 1].id;
}

/* stores the card count and, except on the deck's place, moves the spot's index to the top card */
static void Pile_SetCount(Pile *pile, uint32_t count)
{
    CardSpot spot;
    spot.word = pile->spot;
    pile->count = count;
    if (spot.place != PLACE_DECK) {
        spot.index = count - 1;
        pile->spot = spot.word;
    }
}

/* Gives each of the eight drawn piles (deck, fusion, graveyard, banished, both players) its card count and top card */
GAME_FN(0x41e5d0, THISCALL, void, CardViews_SyncPiles, (CardViews *self)) {
    SideViews *side = &self->side[0];
    for (uint32_t i = 0; i < 2; i++, side++) {
        Player *player = PLAYER_OF(i);

        Pile_SetCount(&side->deck, player->deck_count);
        VCALL(&side->deck, PILE_SET_CARD, player->deck[0].id);

        Pile_SetCount(&side->fusion, player->fusion_count);
        VCALL(&side->fusion, PILE_SET_CARD, Pile_TopId(PLAYERS[0].fusion, i, player->fusion_count));

        Pile_SetCount(&side->grave, player->grave_count);
        VCALL(&side->grave, PILE_SET_CARD, Pile_TopId(PLAYERS[0].grave, i, player->grave_count));

        Pile_SetCount(&side->banished, player->banished_count);
        VCALL(&side->banished, PILE_SET_CARD, Pile_TopId(PLAYERS[0].banished, i, player->banished_count));
    }
}
