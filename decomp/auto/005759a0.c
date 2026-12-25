#include "../cards.h"

/* sends a card from the hand to the graveyard, and posts that it happened */
GAME_FN(0x5759a0, CDECLCALL, uint32_t, Hand_Remove, (uint32_t player, int32_t index, Card *card, int32_t how)) {
    if (index < 0) return (uint32_t)index;

    CALL(Hand_SendToGrave, player, card, (uint32_t)(how != 0));
    if (player == card->owner) {
        CALL(Field_CountMagicThorn, player, 1);
    }
    CALL(Field_RunForcedRequisition, player);
    return CALL(Trigger_Post, TURN_OF, 0x1e, player & 0xff);
}
