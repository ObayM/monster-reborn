#include "../types/events.h"

/* Links the card at `from` to the one at `to`, and posts a trigger for it. */
GAME_FN(0x5749b0, CDECLCALL, uint32_t, Place_LinkCard, (uint32_t player, uint32_t from, uint32_t to, uint32_t kind)) {
    uint32_t from_player = from & 0xff;
    uint32_t from_place = (from >> 8) & 0xff;
    Place *card_place = PLACE_OF(from_player, from_place);

    if (kind == LINK_EQUIP) {
        if ((CALL(Card_Kind, card_place->card.id) & 0xffff) == KIND_THE_MASK_OF_REMNANTS)
            CALL(Event_Post, EVENT_OF(from_player, EVENT_SET_VALUE), from_place, 1u - (to & 0xff), 0);
        if (card_place->turns != 0)
            CALL(Event_Post, EVENT_OF(from_player, EVENT_SET_COUNTER), from_place, 0, 0);
    }

    CALL(Event_Post, EVENT_OF(player, EVENT_LINK_CARD), from, to, kind);
    return CALL(Trigger_Post, DUEL.phase.player, 0x1a, ((to & 0xffff) << 16) | (from & 0xffff));
}
