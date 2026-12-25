#include "../types/duel.h"

/* the trunk word of a card kind, through the id of one of its pictures */
static uint16_t Trunk_EntryOfKind(uint32_t kind) {
    uint32_t id = CALL(Card_FromKind, kind);
    return *(uint16_t *)(ADDR(Trunk_Cards) + (id & 0xffff) * 2);
}

/* counts the other pictures of the card too. Every trunk word holds the copies in the deck as
 * three 2-bit counts, at bits 8, 10 and 12 */
GAME_FN(0x5be1f0, CDECLCALL, uint32_t, Deck_HasRoomForCopy, (uint32_t card)) {
    uint16_t entry = *(uint16_t *)(ADDR(Trunk_Cards) + (card & 0xffff) * 2);
    int32_t copies = ((entry >> 12) & 3) + ((entry >> 10) & 3) + ((entry >> 8) & 3);
    int32_t limit = (int32_t)CALL(Card_GetLimit, card);
    uint32_t kind = CALL(Card_Kind, card) & 0xffff;
    uint32_t partner = 0, second = 0;
    /* 0 none, 1 the partner's deck counts too, 2 only its third count, 3 two partners */
    int share = 0;

    switch (kind) {
    case KIND_SUPER_POLYMERIZATION: partner = KIND_POLYMERIZATION; share = 1; break;
    case KIND_POLYMERIZATION: partner = KIND_SUPER_POLYMERIZATION; share = 1; break;
    case KIND_HARPIE_LADY: partner = KIND_CYBER_HARPIE_LADY; share = 1; break;
    case KIND_CYBER_HARPIE_LADY: partner = KIND_HARPIE_LADY; share = 1; break;
    case KIND_BLUE_EYES_WHITE_DRAGON: partner = KIND_BLUE_EYES_BABY_DRAGON; share = 1; break;
    case KIND_BLUE_EYES_BABY_DRAGON: partner = KIND_BLUE_EYES_WHITE_DRAGON; share = 1; break;
    case KIND_FLAME_SWORDSMAN: partner = KIND_FLAME_SWORDSMAN_2; share = 2; break;
    case KIND_FLAME_SWORDSMAN_2: partner = KIND_FLAME_SWORDSMAN; share = 2; break;
    case KIND_GAIA_THE_FIERCE_KNIGHT: partner = KIND_GAIA_THE_FIERCE_KNIGHT_2; share = 1; break;
    case KIND_GAIA_THE_FIERCE_KNIGHT_2: partner = KIND_GAIA_THE_FIERCE_KNIGHT; share = 1; break;
    case KIND_CELTIC_GUARDIAN: partner = KIND_CELTIC_GUARDIAN_2; share = 1; break;
    case KIND_CELTIC_GUARDIAN_2: partner = KIND_CELTIC_GUARDIAN; share = 1; break;
    case KIND_KURIBOH: partner = KIND_ARCANA_FORCE_XIV_THE_TEMPERANCE; share = 1; break;
    case KIND_ARCANA_FORCE_XIV_THE_TEMPERANCE: partner = KIND_KURIBOH; share = 1; break;
    case KIND_TIGER_AXE: partner = KIND_TIGER_AXE_2; share = 1; break;
    case KIND_TIGER_AXE_2: partner = KIND_TIGER_AXE; share = 1; break;
    case KIND_THOUSAND_DRAGON: partner = KIND_THOUSAND_DRAGON_2; share = 2; break;
    case KIND_THOUSAND_DRAGON_2: partner = KIND_THOUSAND_DRAGON; share = 2; break;
    case KIND_PENDULUM_MACHINE: partner = KIND_PENDULUM_MACHINE_2; share = 1; break;
    case KIND_PENDULUM_MACHINE_2: partner = KIND_PENDULUM_MACHINE; share = 1; break;
    case KIND_LAUNCHER_SPIDER: partner = KIND_LAUNCHER_SPIDER_2; share = 1; break;
    case KIND_LAUNCHER_SPIDER_2: partner = KIND_LAUNCHER_SPIDER; share = 1; break;
    case KIND_DARK_MAGICIAN: partner = KIND_SKILLED_DARK_MAGICIAN; second = KIND_DARK_ERADICATOR_WARLOCK; share = 3; break;
    case KIND_SKILLED_DARK_MAGICIAN: partner = KIND_DARK_MAGICIAN; second = KIND_DARK_ERADICATOR_WARLOCK; share = 3; break;
    case KIND_DARK_ERADICATOR_WARLOCK: partner = KIND_DARK_MAGICIAN; second = KIND_SKILLED_DARK_MAGICIAN; share = 3; break;
    default: break;
    }

    if (share == 1) {
        copies += (Trunk_EntryOfKind(partner) >> 8) & 3;
        copies += (Trunk_EntryOfKind(partner) >> 10) & 3;
    } else if (share == 2) {
        copies += (Trunk_EntryOfKind(partner) >> 12) & 3;
    } else if (share == 3) {
        copies += (Trunk_EntryOfKind(partner) >> 8) & 3;
        copies += (Trunk_EntryOfKind(partner) >> 10) & 3;
        copies += (Trunk_EntryOfKind(second) >> 8) & 3;
        copies += (Trunk_EntryOfKind(second) >> 10) & 3;
    }
    return copies < limit;
}
