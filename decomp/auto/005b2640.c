#include "../decomp.h"

/* whether the computer turns up one of its face-down traps against the attack that was just declared */
GAME_FN(0x5b2640, CDECLCALL, uint32_t, Cpu_WantsAttackTrap, (uint8_t *effect)) {
    uint16_t from = *(uint16_t *)(effect + 2);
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
    } else {
        uint32_t offset = defender * 0xd44 + target_place * 0x90;
        if (*(uint8_t *)((uint8_t *)ADDR(Place_Flags) + offset) & 1)
            target_stat = CALL(Monster_Defense, defender, target_place);
        else
            target_stat = CALL(Monster_Attack, defender, target_place);
    }

    uint32_t kind = CALL(Card_Kind, *(uint16_t *)effect) & 0xffff;

    if ((int32_t)kind > 0x44a) goto kind_over_0x44a;
    if (kind == 0x44a) {                        /* Enchanted Javelin */
        if (CALL(Cpu_CheckRapidFireMagician, owner) == 0) return 0;
        goto spellbinding_circle;
    }
    if ((int32_t)kind > 0x3c0) goto kind_over_0x3c0;
    if (kind == 0x3c0) goto negate_attack;
    if ((int32_t)kind > 0x2ad) goto kind_over_0x2ad;
    if (kind == 0x2ad) goto widespread_ruin;
    if (kind == 0x15c) goto spellbinding_circle;
    if (kind != 0x28a) return 0;                /* Kunai with Chain */

    if (attacker != 1 - owner) return 0;
    if (direct) return 0;
    if ((int32_t)attack < (int32_t)target_stat) return 0;
    if (CALL(Field_CountMonstersIf, owner, 1, 0) == 0) return 0;
    return 1;

kind_over_0x2ad:
    if (kind != 0x3b1) return 0;                /* Magical Hats */
    {
        if (attacker != 1 - owner) return 0;
        if (direct) return 0;
        uint32_t offset = defender * 0xd44 + target_place * 0x90;
        uint32_t card = *(uint32_t *)((uint8_t *)ADDR(Place_Card) + offset) & 0xfff;
        uint32_t r = CALL(Card_HasFlipEffect, card, 0xffffffff);
        if (r != 0) {
            return (uint32_t)((*(uint8_t *)((uint8_t *)ADDR(Place_Flags) + offset) >> 1) & 1);
        }
        if ((int32_t)attack < (int32_t)target_stat) return 0;
        if ((int32_t)target_stat < 0x708) return 0;
        return 1;
    }

negate_attack:
    if (attacker != 1 - owner) return 0;
    if (direct) {
        uint16_t life = *(uint16_t *)((uint8_t *)ADDR(Player_LifePoints) + owner * 0xd44);
        if ((int32_t)attack < (int32_t)life) {
            if ((int32_t)attack < 0x5dc) return 0;
            return 1;
        }
        return 1;
    } else {
        if ((int32_t)attack < (int32_t)target_stat) {
            if ((int32_t)attack < 0x5dc) return 0;
            return 1;
        }
        return 1;
    }

kind_over_0x3c0:
    if (kind - 0x3de > 0x69) return 0;
    if (kind == 0x3de) goto widespread_ruin;    /* Magic Arm Shield */
    if (kind == 0x41f || kind == 0x420) goto waboku;    /* Waboku, Mirror Force */
    if (kind == 0x447) goto call_of_the_haunted;
    return 0;

kind_over_0x44a:
    if ((int32_t)kind > 0x52b) {
        if (kind == 0x590) goto waboku;         /* Fairy Box */
        if (kind == 0x5f9) goto dark_spirit;
        if (kind == 0x76e) goto call_of_the_haunted;    /* Scapegoat */
        return 0;
    }
    if (kind == 0x52b) goto gravity_bind;
    if (kind - 0x44b > 0xda) return 0;
    if (kind == 0x44b) goto waboku;             /* Mirror Wall */
    if (kind == 0x4be) goto magic_cylinder;
    if (kind == 0x4dd) goto call_of_the_haunted;
    if (kind == 0x525) goto shift;
    return 0;

widespread_ruin:
    return (attacker == (1 - ((*(uint8_t *)(effect + 2)) & 1))) ? 1 : 0;

spellbinding_circle:
    {
        uint32_t opponent = 1 - owner;
        if (attacker != opponent) return 0;
        if (CALL(Field_CountActive, owner, 0x15c) != 0) return 1;
        if (direct) {
            uint16_t life = *(uint16_t *)((uint8_t *)ADDR(Player_LifePoints) + owner * 0xd44);
            if ((int32_t)attack < (int32_t)life) return 0;
            return 1;
        } else {
            uint32_t best_attack = (uint32_t)effect;
            uint32_t best_place = target_place;
            CALL(Field_GetBestStats, opponent, &best_attack, &best_place, 1);
            if (attack != best_attack) return 0;
            return 1;
        }
    }

waboku:
    if (attacker != 1 - owner) return 0;
    if (direct) {
        uint16_t life = *(uint16_t *)((uint8_t *)ADDR(Player_LifePoints) + owner * 0xd44);
        if ((int32_t)attack >= (int32_t)life) return 1;
        if ((int32_t)attack >= 0x5dc) return 1;
        CALL(Field_CountMonstersIf, 1 - owner, 1, 1);
        return 1;
    } else {
        if ((int32_t)attack >= (int32_t)target_stat) return 1;
        if (CALL(Cpu_WouldLoseNextTurn, owner) != 0) return 1;
        return 0;
    }

call_of_the_haunted:
    if (attacker != 1 - owner) return 0;
    if (!direct) return 0;
    if (CALL(Field_CountMonsters, (*(uint8_t *)(effect + 2)) & 1) != 0) return 0;
    return 1;

gravity_bind:
    if (attacker != 1 - owner) return 0;
    {
        uint32_t offset = attacker_place * 0x90 + attacker * 0xd44;
        uint16_t card = *(uint16_t *)((uint8_t *)ADDR(Place_Card) + offset);
        card &= 0xfff;
        uint32_t r = CALL(Card_Level, card);
        return ((uint16_t)r >= 4) ? 1 : 0;
    }

magic_cylinder:
    if (attacker == 1 - owner) {
        uint16_t life = *(uint16_t *)((uint8_t *)ADDR(Player_LifePoints) + (1 - owner) * 0xd44);
        if ((int32_t)attack >= (int32_t)life) return 1;
        if ((int32_t)attack > 0x5db) return 1;
        if (direct) {
            uint16_t own_life = *(uint16_t *)((uint8_t *)ADDR(Player_LifePoints) + owner * 0xd44);
            if ((int32_t)attack >= (int32_t)own_life) return 1;
        } else {
            if ((int32_t)attack >= (int32_t)target_stat) return 1;
        }
    }
    return 0;

shift:
    if (attacker == 1 - owner && !direct && (int32_t)attack >= (int32_t)target_stat) {
        uint32_t offset = 0;
        uint32_t place = 0;
        do {
            if (place != target_place) {
                uint32_t spot = offset + owner * 0xd44;
                if ((*(uint32_t *)((uint8_t *)ADDR(Place_Card) + spot) & 0xfff) != 0 &&
                    (*(uint8_t *)((uint8_t *)ADDR(Place_Flags) + spot) & 1) == 0) {
                    uint32_t other_attack = CALL(Monster_Attack, owner, place);
                    if ((int32_t)attack < (int32_t)other_attack) return 1;
                }
            }
            offset += 0x90;
            place++;
        } while (offset < 0x2d0);
    }
    return 0;

dark_spirit:
    {
        uint32_t opponent = 1 - owner;
        *(uint32_t *)((uint8_t *)guest_frame() + 0x24) = opponent;
        if (attacker != opponent) return 0;
        if (direct) return 0;
        if ((int32_t)attack < (int32_t)target_stat) return 0;
        uint32_t offset = 0;
        uint32_t place = 0;
        do {
            if (place != attacker_place) {
                uint32_t spot = offset + opponent * 0xd44;
                if ((*(uint32_t *)((uint8_t *)ADDR(Place_Card) + spot) & 0xfff) != 0 &&
                    (*(uint8_t *)((uint8_t *)ADDR(Place_Flags) + spot) & 2) != 0) {
                    uint32_t other_attack = CALL(Monster_Attack, opponent, place);
                    if ((int32_t)other_attack < (int32_t)target_stat) return 1;
                }
            }
            offset += 0x90;
            place++;
        } while (offset < 0x2d0);
        return 0;
    }
}
