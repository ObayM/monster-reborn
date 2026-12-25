#include "../types/duel.h"

/* everything it can answer an attack with */
GAME_FN(0x5b2640, CDECLCALL, uint32_t, Cpu_WantsAttackTrap, (Effect *effect)) {
    uint16_t from = effect->from;
    if ((from & 0xfc0) != 0x480) return 0;      /* only an effect answering an attack */

    uint32_t owner = from & 1;                  /* the player whose trap it is */
    uint32_t battle = Battle_State & 0xffff;
    uint32_t attacker = battle & 1;             /* the player who attacked */
    uint32_t attacker_place = (battle >> 8) & 7;
    uint32_t defender = (battle >> 1) & 1;      /* the other side */
    uint32_t target_place = (battle >> 11) & 7;
    int direct = (target_place >= 5);           /* 5 and up: the attack goes at the player */

    uint32_t attack = CALL(Monster_Attack, attacker, attacker_place);
    uint32_t target_stat;
    if (direct) {
        target_stat = 0;
    } else if (PLAYERS[defender].places[target_place].defense) {
        target_stat = CALL(Monster_Defense, defender, target_place);
    } else {
        target_stat = CALL(Monster_Attack, defender, target_place);
    }

    uint32_t kind = CALL(Card_Kind, effect->id) & 0xffff;

    if ((int32_t)kind > KIND_ENCHANTED_JAVELIN) goto kind_over_javelin;
    if (kind == KIND_ENCHANTED_JAVELIN) {
        if (CALL(Cpu_CheckRapidFireMagician, owner) == 0) return 0;
        goto spellbinding_circle;
    }
    if ((int32_t)kind > KIND_NEGATE_ATTACK) goto kind_over_negate_attack;
    if (kind == KIND_NEGATE_ATTACK) goto negate_attack;
    if ((int32_t)kind > KIND_WIDESPREAD_RUIN) goto kind_over_widespread_ruin;
    if (kind == KIND_WIDESPREAD_RUIN) goto widespread_ruin;
    if (kind == KIND_SPELLBINDING_CIRCLE) goto spellbinding_circle;
    if (kind != KIND_KUNAI_WITH_CHAIN) return 0;

    if (attacker != 1 - owner) return 0;
    if (direct) return 0;
    if ((int32_t)attack < (int32_t)target_stat) return 0;
    if (CALL(Field_CountMonstersIf, owner, 1, 0) == 0) return 0;
    return 1;

kind_over_widespread_ruin:
    if (kind != KIND_MAGICAL_HATS) return 0;
    {
        if (attacker != 1 - owner) return 0;
        if (direct) return 0;
        Place *target = &PLAYERS[defender].places[target_place];
        if (CALL(Card_HasFlipEffect, target->card.id, 0xffffffff) != 0) return target->face_up;
        if ((int32_t)attack < (int32_t)target_stat) return 0;
        if ((int32_t)target_stat < 1800) return 0;
        return 1;
    }

negate_attack:
    if (attacker != 1 - owner) return 0;
    if (direct) {
        if ((int32_t)attack < (int32_t)PLAYERS[owner].life) {
            if ((int32_t)attack < 1500) return 0;
            return 1;
        }
        return 1;
    }
    if ((int32_t)attack < (int32_t)target_stat) {
        if ((int32_t)attack < 1500) return 0;
        return 1;
    }
    return 1;

kind_over_negate_attack:
    if (kind - KIND_MAGIC_ARM_SHIELD > KIND_CALL_OF_THE_HAUNTED - KIND_MAGIC_ARM_SHIELD) return 0;
    if (kind == KIND_MAGIC_ARM_SHIELD) goto widespread_ruin;
    if (kind == KIND_WABOKU || kind == KIND_MIRROR_FORCE) goto waboku;
    if (kind == KIND_CALL_OF_THE_HAUNTED) goto call_of_the_haunted;
    return 0;

kind_over_javelin:
    if ((int32_t)kind > KIND_GRAVITY_BIND) {
        if (kind == KIND_FAIRY_BOX) goto waboku;
        if (kind == KIND_DARK_SPIRIT_OF_THE_SILENT) goto dark_spirit;
        if (kind == KIND_SCAPEGOAT) goto call_of_the_haunted;
        return 0;
    }
    if (kind == KIND_GRAVITY_BIND) goto gravity_bind;
    if (kind - KIND_MIRROR_WALL > KIND_SHIFT - KIND_MIRROR_WALL) return 0;
    if (kind == KIND_MIRROR_WALL) goto waboku;
    if (kind == KIND_MAGIC_CYLINDER) goto magic_cylinder;
    if (kind == 0x4dd) goto call_of_the_haunted;
    if (kind == KIND_SHIFT) goto shift;
    return 0;

widespread_ruin:
    return attacker == 1 - effect->player;

spellbinding_circle: {
        uint32_t opponent = 1 - owner;
        if (attacker != opponent) return 0;
        if (CALL(Field_CountActive, owner, KIND_SPELLBINDING_CIRCLE) != 0) return 1;
        if (direct) {
            if ((int32_t)attack < (int32_t)PLAYERS[owner].life) return 0;
            return 1;
        }
        uint32_t best_attack = (uint32_t)effect;
        uint32_t best_place = target_place;
        CALL(Field_GetBestStats, opponent, &best_attack, &best_place, 1);
        if (attack != best_attack) return 0;
        return 1;
    }

waboku:
    if (attacker != 1 - owner) return 0;
    if (direct) {
        if ((int32_t)attack >= (int32_t)PLAYERS[owner].life) return 1;
        if ((int32_t)attack >= 1500) return 1;
        CALL(Field_CountMonstersIf, 1 - owner, 1, 1);
        return 1;
    }
    if ((int32_t)attack >= (int32_t)target_stat) return 1;
    if (CALL(Cpu_WouldLoseNextTurn, owner) != 0) return 1;
    return 0;

call_of_the_haunted:
    if (attacker != 1 - owner) return 0;
    if (!direct) return 0;
    if (CALL(Field_CountMonsters, effect->player) != 0) return 0;
    return 1;

gravity_bind:
    if (attacker != 1 - owner) return 0;
    return (uint16_t)CALL(Card_Level, PLAYERS[attacker].places[attacker_place].card.id) >= 4;

magic_cylinder:
    if (attacker == 1 - owner) {
        if ((int32_t)attack >= (int32_t)PLAYERS[1 - owner].life) return 1;
        if ((int32_t)attack > 1499) return 1;
        if (direct) {
            if ((int32_t)attack >= (int32_t)PLAYERS[owner].life) return 1;
        } else {
            if ((int32_t)attack >= (int32_t)target_stat) return 1;
        }
    }
    return 0;

shift:
    if (attacker == 1 - owner && !direct && (int32_t)attack >= (int32_t)target_stat) {
        for (uint32_t place = 0; place < 5; place++) {
            if (place == target_place) continue;
            Place *other = &PLAYERS[owner].places[place];
            if (other->card.id != 0 && !other->defense
                && (int32_t)attack < (int32_t)CALL(Monster_Attack, owner, place))
                return 1;
        }
    }
    return 0;

dark_spirit:
    {
        uint32_t opponent = 1 - owner;
        *(uint32_t *)((uint8_t *)guest_frame() + 0x24) = opponent;
        if (attacker != opponent) return 0;
        if (direct) return 0;
        if ((int32_t)attack < (int32_t)target_stat) return 0;
        uint32_t place = 0;
        do {
            if (place != attacker_place) {
                Place *other = &PLAYERS[opponent].places[place];
                if (other->card.id != 0 && other->face_up) {
                    uint32_t other_attack = CALL(Monster_Attack, opponent, place);
                    if ((int32_t)other_attack < (int32_t)target_stat) return 1;
                }
            }
            place++;
        } while (place < 5);
        return 0;
    }
}
