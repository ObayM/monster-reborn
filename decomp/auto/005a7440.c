#include "../types/events.h"

/* Lightforce Sword: on its owner's turn, the card its mark names leaves the banished pile for the hand */

GAME_FN(0x5a7440, CDECLCALL, uint32_t, Standby_LightforceSword, (uint32_t player)) {
    uint32_t side, base, i, kind;
    uint8_t *mark;

    if (CALL(Player_HasMark, player, KIND_LIGHTFORCE_SWORD) == 0)
        return 1;

    side = player & 1;
    base = side * 0xd44;

    if (*(uint16_t *)(ADDR(Player_MarkCount) + base) == 0)
        return 1;

    kind = side;
    mark = (uint8_t *)(ADDR(Player_MarkKind) + base);

    for (i = 0; ; ) {
        uint16_t link = *(uint16_t *)mark;
        /* the card behind the mark lies 0x40 bytes earlier, in the place's link_from */
        kind = (kind & 0xffff0000u) | (uint32_t)*(uint16_t *)(mark - 0x40);
        if ((link & 0xf) == LINK_MARK) {
            kind = CALL(Card_Kind, kind);
            if ((kind & 0xffff) == KIND_LIGHTFORCE_SWORD && (link & 0xf0) == 0) {
                uint32_t serial = (uint32_t)(link >> 8);
                uint32_t where;
                kind = CALL(Card_FindLocation, serial);
                where = kind;
                kind = (where >> 8) & 0xff;
                if (kind == PLACE_BANISHED) {
                    uint32_t card = CALL(Card_FromKind, KIND_LIGHTFORCE_SWORD);
                    uint32_t shown = CALL(Event_ShowCard, player, card);
                    uint32_t from_spot = (serial << 8) | ((where & 1) | PLACE_BANISHED << 1);
                    uint32_t to_spot = ((uint32_t)*(uint8_t *)(ADDR(Player_HandCount) + base) << 8) | ((player & 1) | PLACE_HAND << 1);
                    kind = (shown & 0xffffff00u) | ((player & 1) | PLACE_HAND << 1);
                    kind = CALL(Event_Post, EVENT_MOVE_CARD, from_spot, to_spot, 0);
                }
            }
        }
        i++;
        mark += 2;
        if ((int32_t)i >= (int32_t)*(uint16_t *)(ADDR(Player_MarkCount) + base))
            break;
    }
    return 1;
}
