#include "../types/duel.h"

/* costs 2000 when the card was taken with Graverobber */
GAME_FN(0x575a10, CDECLCALL, void, Hand_Use, (uint32_t player, int32_t index))
{
    if (index < 0)
        return;
    uint32_t *card = (uint32_t *)CALL(Card_At, player, PLACE_HAND, index);
    CALL(Hand_Remove, player, index, card, 0);
    uint32_t word = *card;
    if (CALL(Player_FindStolenCard, player, Card_Serial(word))) {
        CALL(Event_ShowCard, player, CALL(Card_FromKind, KIND_GRAVEROBBER));
        CALL(Player_TakeDamage, player, 2000);
    }
}
