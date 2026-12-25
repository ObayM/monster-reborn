#include "../types/duel.h"

/* Updates Prohibition's lasting links. */
GAME_FN(0x59d370, CDECLCALL, void, Field_RunProhibition, (uint32_t side, uint32_t place)) {
    Place *target = PLACE_OF(side, place);
    if ((uint16_t)CALL(Card_Kind, target->card.id) != KIND_PROHIBITION)
        return;

    uint32_t intid = CALL(Card_FromKind, KIND_PROHIBITION) & 0xffff;
    uint32_t pair = TABLE_SPOT(side & 0xff, place & 0xff);

    uint32_t named = 0;
    int32_t count = target->link_count;
    for (int32_t i = 0; i < count; i++) {
        if (target->links[i].type == LINK_PROHIBITED) {
            named = target->link_from[i];
            break;
        }
    }

    CALL(Place_PostMarkDrop, side, place, intid, 1u);

    for (uint32_t player = 0; player < 2; player++) {
        for (int32_t k = 0; k < 11; k++) {
            Place *spot = PLACE_OF(player, k);
            if (CALL(Card_SameName, spot->card.id, named) != 0) {
                uint32_t link = ((uint32_t)(uint8_t)Card_Serial(spot->card.word) << 8) | LINK_LASTING_MARK;
                CALL(Event_AddLink, side, intid, pair, link);
            }
        }
    }

    if ((uint16_t)CALL(Card_Kind, named) != KIND_PARASITE_PARACIDE)
        return;

    for (uint32_t player = 0; player < 2; player++) {
        Place *marks = PLACE_OF(player, PLACE_ITSELF);
        volatile uint16_t *mark_count = (volatile uint16_t *)&marks->link_count;
        if (*mark_count == 0)
            continue;
        uint32_t i = 0;
        do {
            Link *link = &marks->links[i];
            if (link->type == LINK_CONTROL_MARK && marks->link_from[i] == named) {
                uint32_t out = ((uint32_t)link->value << 8) | LINK_LASTING_MARK;
                CALL(Event_AddLink, side, intid, pair, out);
            }
            i++;
        } while ((int32_t)i < (int32_t)*mark_count);
    }
}
