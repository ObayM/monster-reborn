#include "../types/duel.h"

/* whether the computer would spend a negating card on the other player's effect */
GAME_FN(0x5b32a0, CDECLCALL, uint32_t, Cpu_WantsToNegate, (const uint8_t *mine, const uint8_t *effect)) {
    uint32_t kind;
    uint32_t player;
    uint32_t spot;
    uint32_t word;
    uint32_t target_kind;

    if (effect == NULL) {
        return 0;
    }
    /* only the other player's effects are worth stopping */
    if (((effect[2] ^ mine[2]) & 0x01) == 0) {
        return 0;
    }

    kind = CALL(Card_Kind, (uint32_t)*(const uint16_t *)effect) & 0xffff;

    if (kind > 0x40f) {
        if (kind > 0x46f) {
            if (kind != KIND_NOBLEMAN_OF_EXTERMINATION && kind != KIND_BAIT_DOLL) {
                return 1;
            }
        } else {
            if (kind < KIND_GUST && kind != KIND_MYSTICAL_SPACE_TYPHOON && kind != KIND_DUST_TORNADO) {
                return 1;
            }
        }
        goto check_target;
    }
    if (kind == KIND_RESTRUCTER_REVOLUTION) {
        goto life_is_low;
    }
    if (kind > 0x3ee) {
        if (kind != KIND_RAIMEI && kind != KIND_DE_SPELL) {
            return 1;
        }
        if (kind == KIND_RAIMEI) {
            goto life_is_low;
        }
        goto check_target;
    }
    if (kind == KIND_BLUE_MEDICINE) {
        return 0;
    }
    if (kind > 0x15a) {
        if (kind != KIND_REMOVE_TRAP) {
            return 1;
        }
        goto check_target;
    }
    if (kind >= KIND_SPARKS) {
        goto life_is_low;
    }
    if (kind < KIND_MOOYAN_CURRY) {
        return 1;
    }
    if (kind <= KIND_DIAN_KETO_THE_CURE_MASTER) {
        return 0;
    }
    return 1;

life_is_low:
    /* burn damage: stop it when the life points are down */
    player = mine[2] & 0x01;
    if (*(const uint16_t *)(ADDR(Player_LifePoints) + 3396u * player) <= 1000) {
        return 1;
    }
    return 0;

check_target:
    /* the removers: let them through when the card they would destroy is one of these */
    spot = CALL(Effect_GetTarget, (uint32_t)effect, 0);
    word = *(const uint16_t *)(ADDR(Place_Card) + 144u * ((spot >> 8) & 0xff) + 3396u * (spot & 1));
    target_kind = CALL(Card_Kind, word & 0xfff) & 0xffff;
    if (target_kind == KIND_BLACK_PENDANT || target_kind == KIND_MAGIC_JAMMER) {
        return 0;
    }
    return 1;
}
