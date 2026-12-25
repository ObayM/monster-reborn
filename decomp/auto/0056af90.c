#include "../types/duel.h"

/* a card is turned face down: the links that hung on it being face up go away, its
 * effect counters are cleared, and its flip effect is marked as ready */
GAME_FN(0x56af90, CDECLCALL, void, Monster_ResetFaceDown, (uint32_t player, uint32_t place)) {
    uint32_t bit = player & 1u;
    uint32_t offset = place * 0x90u + bit * 0xd44u;
    uint32_t link_offset, counts;
    int32_t count, index;
    uint16_t spot;
    int other, zone;

    if ((*(uint32_t *)(uintptr_t)(ADDR(Place_Card) + offset) & 0xfffu) == 0)
        return;

    count = (int32_t)*(uint16_t *)(uintptr_t)(ADDR(Place_LinkCount) + offset) - 1;
    while (count >= 0) {
        uint8_t *link;
        uint32_t kind;
        link_offset = (uint32_t)count + place * 72u + bit * 1698u;
        link = (uint8_t *)(uintptr_t)(ADDR(Place_LinkKind) + link_offset * 2u);
        kind = (uint32_t)*link & 0xfu;
        if (kind == LINK_WHILE_OUT || kind == LINK_FIELD || kind == LINK_LASTING_MARK || kind == LINK_STATS_MARK)
            CALL(Place_RemoveLink, player, place, (uint32_t)count);
        count--;
    }

    /* every field link anywhere on the table that points at this card goes too */
    spot = (uint16_t)((player & 0xffu) | ((place & 0xffu) << 8));
    for (other = 0; other < 2; other++) {
        counts = ADDR(Place_LinkCount) + (uint32_t)(other & 1) * 0xd44u;
        for (zone = 0; zone < 5; zone++) {
            index = (int32_t)*(uint16_t *)(uintptr_t)counts - 1;
            while (index >= 0) {
                uint8_t *from;
                link_offset = (uint32_t)index + (uint32_t)zone * 72u + (uint32_t)(other & 1) * 1698u;
                from = (uint8_t *)(uintptr_t)(ADDR(Place_LinkFrom) + link_offset * 2u);
                if ((from[0x40] & 0xfu) == LINK_FIELD && *(uint16_t *)from == spot)
                    CALL(Place_RemoveLink, (uint32_t)other, (uint32_t)zone, (uint32_t)index);
                index--;
            }
            counts += 0x90u;
        }
    }

    *(uint16_t *)(uintptr_t)(ADDR(Place_Flags) + offset) &= 0xfe03u;

    {
        uint32_t id = (uint32_t)*(uint16_t *)(uintptr_t)(ADDR(Place_Card) + offset) & 0xfffu;
        uint32_t kind = CALL(Card_Kind, id) & 0xffffu;
        if (kind == KIND_TIME_WIZARD || kind == KIND_PUMPKING_THE_KING_OF_GHOSTS ||
            (kind >= KIND_LEGENDARY_KNIGHT_TIMAEUS && kind <= KIND_LEGENDARY_KNIGHT_HERMOS) ||
            kind == KIND_THE_CLAW_OF_HERMOS || kind == KIND_THE_IMMORTAL_OF_THUNDER ||
            kind == KIND_MILLA_THE_TEMPORAL_MAGICIAN || kind == KIND_RELINQUISHED ||
            kind == KIND_BARREL_DRAGON || kind == KIND_THE_EYE_OF_TIMAEUS || kind == KIND_SPEAR_CRETIN ||
            kind == KIND_SLATE_WARRIOR || kind == KIND_THOUSAND_EYES_RESTRICT ||
            kind == KIND_GOBLIN_ELITE_ATTACK_FORCE || kind == KIND_BAZOO_THE_SOUL_EATER)
            *(uint8_t *)(uintptr_t)(ADDR(Place_FlagsHigh) + offset) |= 2u;
    }
}
