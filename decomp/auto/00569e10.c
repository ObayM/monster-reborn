#include "../types/duel.h"

/* not blocked by Ground Collapse or a card that is away for a turn */
GAME_FN(0x569e10, CDECLCALL, uint32_t, Zone_IsUsable, (uint32_t player, uint32_t zone)) {
    uint32_t off = (player & 1) * 0xd44;

    /* the marks on the player itself: Player_MarkKind is links[], the spot each link came from 0x40 bytes earlier */
    Link *marks = &GAME_VAR(Link, ADDR(Player_MarkKind) + off);
    uint32_t mark_from = ADDR(Player_MarkKind) + off - 0x40;
    for (uint32_t i = 0; i < GAME_VAR(uint16_t, ADDR(Player_MarkCount) + off); i++) {
        if (marks[i].type != LINK_TARGET)
            continue;
        uint16_t from = GAME_VAR(uint16_t, mark_from + 2 * i);
        Place *source = PLACE_OF(from & 1, from >> 8);
        uint32_t kind = CALL(Card_Kind, source->card.id);
        if ((uint16_t)kind == KIND_GROUND_COLLAPSE && zone == marks[i].value) {
            /* face up, not negated, its effect not on the chain */
            if (source->face_up && !source->negated && !source->in_use)
                return 0;
        }
    }

    /* a card banished as 0x40 keeps the zone it came from blocked until it returns */
    for (uint32_t other = 0; other < 2; other++) {
        Player *other_player = PLAYER_OF(other);
        for (uint32_t i = 0; i < other_player->banished_count; i++) {
            uint16_t entry = other_player->banished_how[i];
            if ((entry & 0xff) == 0x40 && player == (entry >> 8 & 1) && zone == (entry >> 12))
                return 0;
        }
    }
    return 1;
}
