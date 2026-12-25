#include "../types/events.h"

/* is there a face up card in this place? */
static inline int Attacker_IsFaceUp(uint32_t player, uint32_t place) {
    Place *attacker = PLACE_OF(player, place);
    return attacker->card.id != 0 && attacker->face_up;
}

/* Mirror Force, Enchanted Javelin, Magic Cylinder and Mask of Weakness */
GAME_FN(0x58d660, CDECLCALL, uint32_t, Run_AgainstAttacker, (Effect *effect)) {
    /* the attack being answered: the attacker's player and place */
    const uint8_t *attack = (const uint8_t *)&effect->value;
    uint32_t player = attack[0];
    uint32_t place = attack[1];

    if (effect->negated)
        return 0;

    uint32_t kind = CALL(Card_Kind, effect->id) & 0xffff;

    if (kind > KIND_MAGIC_CYLINDER) {
        if (kind != KIND_MASK_OF_WEAKNESS || !Attacker_IsFaceUp(player, place))
            return 0;
        return CALL(Event_AddLink, effect->player, effect->id, (uint16_t)effect->value, LINK_STATS_MARK) & 0xffff0000;
    }

    if (kind == KIND_MAGIC_CYLINDER) {
        uint32_t flags = DUEL.flags;
        if ((flags & 1 << DUEL_FLAG_IN_DAMAGE) != 0 || (flags & 1 << DUEL_FLAG_ATTACK_DECLARED) == 0)
            return 0;
        if (!Attacker_IsFaceUp(player, place))
            return 0;
        CALL(Event_Post, EVENT_OF(player, EVENT_NEXT_ATTACK), place, 0, 0);
        uint32_t damage = CALL(Monster_Attack, player, place);
        return CALL(Player_TakeDamage, player, damage) & 0xffff0000;
    }

    if (kind == KIND_MIRROR_FORCE) {
        uint32_t places = 0;
        for (uint32_t i = 0; i < 5; i++) {
            Place *monster = PLACE_OF(player, i);
            if (monster->card.id != 0 && !monster->defense)
                places |= 1u << ((player * 16 + i) & 31);
        }
        return CALL(Field_DestroyBy, effect, places) & 0xffff0000;
    }

    if (kind == KIND_ENCHANTED_JAVELIN) {
        uint32_t flags = DUEL.flags;
        if ((flags & 1 << DUEL_FLAG_IN_DAMAGE) != 0 || (flags & 1 << DUEL_FLAG_ATTACK_DECLARED) == 0)
            return 0;
        if (!Attacker_IsFaceUp(player, place))
            return 0;
        uint32_t attacking = CALL(Monster_Attack, player, place);
        return CALL(Player_GainLife, effect->player, attacking) & 0xffff0000;
    }

    return (kind - KIND_ENCHANTED_JAVELIN) & 0xffff0000;
}
