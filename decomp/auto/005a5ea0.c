#include "../types/events.h"

/* the links of a place, from Place.link_count on */
typedef struct PlaceLinks {
    uint16_t count;
    uint16_t from[32];
    Link links[32];
} PlaceLinks;

/* Interdimensional Matter Transporter: the monster it banished comes back */
GAME_FN(0x5a5ea0, CDECLCALL, uint32_t, Standby_InterdimensionalMatter, (uint32_t player)) {
    if (CALL(Player_HasMark, player, KIND_INTERDIMENSIONAL_MATTER_TRANSPORTER) == 0) return 1;

    PlaceLinks *marks = (PlaceLinks *)((uint8_t *)&Player_MarkCount + (player & 1) * 0xd44u);
    uint16_t count = marks->count;
    if (count == 0) return 1;

    for (uint32_t i = 0; i < count; i++) {
        uint16_t id = marks->from[i];
        if (marks->links[i].type != LINK_MARK) continue;
        if ((uint16_t)CALL(Card_Kind, id) != KIND_INTERDIMENSIONAL_MATTER_TRANSPORTER) continue;

        uint8_t serial = marks->links[i].value;
        uint32_t found = CALL(Card_FindLocation, serial);
        if ((found >> 8 & 0xff) != PLACE_BANISHED) continue;

        uint32_t holder = found & 0xff;
        uint8_t *how = (uint8_t *)&Player_BanishedHow + ((found >> 16) + (holder & 1) * 0x6a2u) * 2;
        if (how[0] != 0x40) continue;

        uint8_t taken = how[1];
        uint32_t owner = taken & 1;
        uint32_t place = taken >> 4;
        uint32_t card = CALL(Card_FromKind, KIND_INTERDIMENSIONAL_MATTER_TRANSPORTER);
        CALL(Event_ShowCard, player, card);
        CALL(Event_PutOnField, holder, PLACE_BANISHED, serial, owner, place, taken >> 1 & 1, taken >> 2 & 1);
        if (owner != holder) CALL(Event_Post, EVENT_OF(owner, EVENT_SET_PLACE_FLAG), place, PLACE_FLAG_STOLEN, 0);
        CALL(Event_Post, EVENT_OF(owner, EVENT_SET_PLACE_FLAG), place, 0x11, 0);
        return 0;
    }
    return 1;
}
