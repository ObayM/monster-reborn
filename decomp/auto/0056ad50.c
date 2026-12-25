#include "../types/duel.h"

/* Every face-up Prohibition on the table drops the lasting mark naming the given card. */
GAME_FN(0x56ad50, CDECLCALL, void, Prohibition_ForgetCard, (const uint32_t *card_word)) {
    uint32_t serial = Card_Serial(*card_word);

    for (uint32_t player = 0; player < 2; player++) {
        for (uint32_t place = PLACE_SPELL; place <= PLACE_FIELD; place++) {
            Place *spot = PLACE_OF(player, place);
            if ((uint16_t)CALL(Card_Kind, spot->card.id) != KIND_PROHIBITION) continue;

            /* face up, not negated, not on the chain */
            if (!spot->face_up || spot->negated || spot->in_use) continue;

            int32_t i = (int32_t)spot->link_count - 1;
            if (i < 0) continue;

            Link *link = &spot->links[i];
            do {
                if (link->type == LINK_LASTING_MARK) {
                    uint32_t id = CALL(Card_FromKind, KIND_PROHIBITION);
                    if (spot->link_from[i] == (uint16_t)id && link->value == serial) {
                        CALL(Place_RemoveLink, player, place, i);
                    }
                }
                i--;
                link--;
            } while (i >= 0);
        }
    }
}
