#include "../types/events.h"

/* a stolen monster that is turned face down stays with its new player */
GAME_FN(0x574b80, CDECLCALL, void, Monster_KeepController, (uint32_t player, uint32_t place))
{
    uint32_t side = player & 1;
    Place *monster = (Place *)(ADDR(Place_Card) + place * 0x90 + side * 0xd44);

    int32_t i = monster->link_count - 1;
    if (i < 0)
        return;

    /* the links of all places seen as one array: 72 entries of two bytes for each */
    Link *link = (Link *)ADDR(Place_LinkKind) + ((uint32_t)i + place * 72 + side * 1698);
    for (; i >= 0; i--, link--) {
        uint16_t from = *(uint16_t *)((uint8_t *)link - 0x40);     /* link_from[i] */
        if (link->type != LINK_EQUIP)
            continue;

        uint32_t from_player = from & 0xff;
        uint32_t from_place = from >> 8;
        Place *equip = (Place *)(ADDR(Place_Card) + from_place * 0x90 + (from_player & 1) * 0xd44);
        if (equip->card.id == 0 || !equip->face_up || equip->negated)
            continue;

        uint32_t kind = CALL(Card_Kind, equip->card.id) & 0xffff;
        uint32_t controller;
        if (kind == KIND_SNATCH_STEAL || kind == KIND_DARK_NECROFEAR)
            controller = from_player;
        else if (kind == KIND_THE_MASK_OF_REMNANTS)
            controller = equip->value;
        else
            continue;

        CALL(Event_Post, EVENT_OF(player, EVENT_SET_LINK), (i & 0xff) << 8 | (place & 0xff), equip->card.id,
             (controller & 0xff) << 8 | LINK_CONTROL_MARK);
        return;
    }
}
