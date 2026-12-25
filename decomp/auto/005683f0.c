#include "../types/duel.h"

/* checks whether a card's kind is in one of a few hardcoded sets, picked by the mode */
GAME_FN(0x5683f0, CDECLCALL, uint32_t, Card_CheckIdSet, (uint32_t card, uint32_t mode)) {
    uint16_t id = (uint16_t)CALL(Card_Kind, card);

    if (id > 0x5f5) {
        if (id == KIND_RIRYOKU_FIELD) return 1;
    } else {
        if (id == KIND_BREAKER_THE_MAGICAL_WARRIOR) return 1;
        if (id >= KIND_SOLEMN_JUDGMENT) {
            if (id <= KIND_SEVEN_TOOLS_OF_THE_BANDIT) return 1;
            if (id == KIND_MAGIC_DRAIN) return 1;
        }
    }

    switch (mode) {
    case 0xd:
        id = (uint16_t)CALL(Card_Kind, card);
        if (id < KIND_LEGENDARY_KNIGHT_TIMAEUS) return 0;
        if (id <= KIND_LEGENDARY_KNIGHT_HERMOS) return 1;
        return id == KIND_DESTRUCTION_PUNCH;
    case 0xe:
        id = (uint16_t)CALL(Card_Kind, card);
        if (id == KIND_NUMINOUS_HEALER) return 1;
        if (id == KIND_SEBEKS_BLESSING) return 1;
        if (id == KIND_ATTACK_AND_RECEIVE) return 1;
        return 0;
    case 0x13:
        id = (uint16_t)CALL(Card_Kind, card);
        if (id > KIND_AQUA_CHORUS) {
            if (id > KIND_LIMITER_REMOVAL) {
                if (id == KIND_MASK_OF_WEAKNESS) return 1;
                if (id == KIND_DEAL_OF_PHANTOM) return 1;
                return 0;
            }
            if (id == KIND_LIMITER_REMOVAL) return 1;
            if (id >= KIND_GRACEFUL_DICE) {
                if (id <= KIND_SKULL_DICE) return 1;
                if (id == KIND_SHADOW_SPELL) return 1;
                return 0;
            }
            return 0;
        }
        if (id == KIND_AQUA_CHORUS) return 1;
        if (id > KIND_CASTLE_WALLS) {
            if (id < KIND_RUSH_RECKLESSLY) return 0;
            if (id <= KIND_THE_RELIABLE_GUARDIAN) return 1;
            if (id == KIND_SNAKE_FANG) return 1;
            return 0;
        }
        if (id >= KIND_REINFORCEMENTS) return 1;
        if (id == KIND_KUNAI_WITH_CHAIN) return 1;
        if (id == KIND_METALMORPH) return 1;
        if (id == KIND_REVERSE_TRAP) return 1;
        return 0;
    case 0x15:
        id = (uint16_t)CALL(Card_Kind, card);
        if (id == KIND_TIME_MACHINE) return 1;
        return id == KIND_MICHIZURE;
    default:
        return 0;
    }
}
