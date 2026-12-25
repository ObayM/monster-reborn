#include "../types/duel.h"

/* a card is turned face down: the links that hung on it being face up go away, its
 * effect counters are cleared, and its flip effect is marked as ready */
GAME_FN(0x56af90, CDECLCALL, void, Monster_ResetFaceDown, (uint32_t player, uint32_t place)) {
    uint32_t side = player & 1;
    uint32_t offset = place * sizeof(Place) + side * sizeof(Player);    /* of this place in the table's globals */
    /* all links seen as one array, 72 entries of two bytes for every place */
    Link *link_kinds = (Link *)ADDR(Place_LinkKind);
    uint16_t *link_froms = (uint16_t *)ADDR(Place_LinkFrom);

    if ((GAME_VAR(uint32_t, ADDR(Place_Card) + offset) & 0xfff) == 0)
        return;

    for (int32_t i = GAME_VAR(uint16_t, ADDR(Place_LinkCount) + offset) - 1; i >= 0; i--) {
        uint32_t kind = link_kinds[(uint32_t)i + place * 72 + side * 1698].type;
        if (kind == LINK_WHILE_OUT || kind == LINK_FIELD || kind == LINK_LASTING_MARK || kind == LINK_STATS_MARK)
            CALL(Place_RemoveLink, player, place, i);
    }

    /* every field link anywhere on the table that points at this card goes too */
    uint16_t spot = TABLE_SPOT(player & 0xff, place & 0xff);
    for (int other = 0; other < 2; other++) {
        uint32_t counts = ADDR(Place_LinkCount) + (other & 1) * sizeof(Player);
        for (int zone = 0; zone < 5; zone++) {
            for (int32_t i = GAME_VAR(uint16_t, counts) - 1; i >= 0; i--) {
                uint32_t number = (uint32_t)i + zone * 72 + (other & 1) * 1698;
                uint16_t *from = link_froms + number;
                if (((Link *)from)[0x20].type == LINK_FIELD && *from == spot)   /* its kind, 32 links further on */
                    CALL(Place_RemoveLink, other, zone, i);
            }
            counts += sizeof(Place);
        }
    }

    GAME_VAR(uint16_t, ADDR(Place_Flags) + offset) &= 0xfe03;

    uint32_t kind = CALL(Card_Kind, GAME_VAR(uint16_t, ADDR(Place_Card) + offset) & 0xfff) & 0xffff;
    if (kind == KIND_TIME_WIZARD || kind == KIND_PUMPKING_THE_KING_OF_GHOSTS ||
        (kind >= KIND_LEGENDARY_KNIGHT_TIMAEUS && kind <= KIND_LEGENDARY_KNIGHT_HERMOS) ||
        kind == KIND_THE_CLAW_OF_HERMOS || kind == KIND_THE_IMMORTAL_OF_THUNDER ||
        kind == KIND_MILLA_THE_TEMPORAL_MAGICIAN || kind == KIND_RELINQUISHED ||
        kind == KIND_BARREL_DRAGON || kind == KIND_THE_EYE_OF_TIMAEUS || kind == KIND_SPEAR_CRETIN ||
        kind == KIND_SLATE_WARRIOR || kind == KIND_THOUSAND_EYES_RESTRICT ||
        kind == KIND_GOBLIN_ELITE_ATTACK_FORCE || kind == KIND_BAZOO_THE_SOUL_EATER)
        GAME_VAR(uint8_t, ADDR(Place_FlagsHigh) + offset) |= 2;    /* ready */
}
