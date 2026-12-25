#include "../types/duel.h"

/* deals an effect's direct damage, the amount depending on which card it belongs to */
GAME_FN(0x584e60, CDECLCALL, uint16_t, Run_DealDamage, (Effect *effect)) {
    uint32_t opponent = 1 - effect->player;

    if (effect->negated) return 0;

    switch (CALL(Card_Kind, effect->id) & 0xffff) {
    case KIND_CATAPULT_TURTLE:
        return CALL(Player_TakeDamage, opponent, effect->targets[0]) & 0xffff0000;
    case KIND_BOWGANIAN:
        return CALL(Player_TakeDamage, opponent, CALL(Field_CountSpells, opponent, 0, 0, 1) * 500) & 0xffff0000;
    case KIND_SPARKS:
        return CALL(Player_TakeDamage, effect->targets[0] & 1, 200) & 0xffff0000;
    case KIND_HINOTAMA:
        return CALL(Player_TakeDamage, effect->targets[0] & 1, 500) & 0xffff0000;
    case KIND_FINAL_FLAME:
        return CALL(Player_TakeDamage, effect->targets[0] & 1, 600) & 0xffff0000;
    case KIND_OOKAZI:
        return CALL(Player_TakeDamage, effect->targets[0] & 1, 800) & 0xffff0000;
    case KIND_NEEDLE_BALL:
    case KIND_MINAR:
        return CALL(Player_TakeDamage, opponent, 1000) & 0xffff0000;
    case KIND_CANNON_SOLDIER:
        return CALL(Player_TakeDamage, opponent, 500) & 0xffff0000;
    case KIND_RAIMEI:
        return CALL(Player_TakeDamage, effect->targets[0] & 1, 300) & 0xffff0000;
    case KIND_JUST_DESSERTS:
        return CALL(Player_TakeDamage, opponent, CALL(Field_CountMonsters, opponent) * 500) & 0xffff0000;
    case KIND_RESTRUCTER_REVOLUTION: {
        uint32_t target = effect->targets[0] & 1;
        return CALL(Player_TakeDamage, target, PLAYERS[target].hand_count * 200) & 0xffff0000;
    }
    case KIND_TYPE_ZERO_MAGIC_CRUSHER: {
        Place *place = PLACE_OF(effect->player, effect->place);
        if (place->card.id == effect->id && effect->targets[0] != 0)
            return CALL(Player_TakeDamage, opponent, 500) & 0xffff0000;
        return CALL(Player_TakeDamage, opponent, 0) & 0xffff0000;
    }
    case KIND_SUPER_CONDUCTOR_TYRANNO:
        return CALL(Player_TakeDamage, opponent, 1200) & 0xffff0000;
    case KIND_LADY_ASSAILANT_OF_FLAMES:
    case KIND_FIRE_SORCERER:
        return CALL(Player_TakeDamage, opponent, 800) & 0xffff0000;
    default:
        return CALL(Player_TakeDamage, opponent, 0) & 0xffff0000;
    }
}
