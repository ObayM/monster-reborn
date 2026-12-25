#include "../types/duel.h"

/* how many cards of this kind on the table work on this one */
GAME_FN(0x56d790, CDECLCALL, int32_t, Place_CountAttached, (uint32_t player, int32_t place, int32_t kind))
{
    Place *self = PLACE_OF(player, place);
    if (self->link_count == 0)
        return 0;

    int32_t count = 0;
    for (int32_t i = 0; i < self->link_count; i++) {
        Link *link = &self->links[i];
        uint8_t type = link->type;
        if (type != LINK_EQUIP && type != LINK_TARGET && !(type >= LINK_WHILE_OUT && type <= LINK_FIELD))
            continue;
        uint16_t from = self->link_from[i];
        Place *source = PLACE_OF(from & 1, from >> 8);
        uint32_t id = source->card.id;
        if ((uint16_t)CALL(Card_Kind, id) == (uint16_t)kind && !source->negated &&
            CALL(Card_IsProhibited, id, Card_Serial(source->card.word)) == 0)
            count++;
    }
    return count;
}
