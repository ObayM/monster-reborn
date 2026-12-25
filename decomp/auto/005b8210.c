#include "../types/battle.h"

/* what the fight that is going on does: which monster is destroyed and what each player loses */
GAME_FN(0x5b8210, CDECLCALL, void, Battle_CalcResult, (int32_t show_events)) {
    Fighter *fighters = (Fighter *)ADDR(Battle_Fighters);
    uint32_t attacker_player = Battle_State & 1;
    uint32_t defender_player = (Battle_State & 0xffff) >> 1 & 1;
    Fighter *attacker = &fighters[attacker_player];
    Fighter *defender = &fighters[1 - attacker_player];
    uint32_t attacker_prohibited, defender_prohibited, difference = 0, no_damage;
    int32_t attack, opposing;
    uint32_t kind;

    attacker_prohibited = CALL(Card_IsProhibited, attacker->card, attacker->flags >> 8);
    if ((Battle_State & 4) == 0) {
        defender_prohibited = CALL(Card_IsProhibited, defender->card, defender->flags >> 8);
    } else {
        defender_prohibited = 0;
    }
    if (Battle_State & 0x20) attacker->attack = 0;
    /* both fighters start the fight whole: no destroyed, reflects or own damage, no damage points */
    for (uint32_t entry = ADDR(Battle_Fighters); (int32_t)entry < ADDR(Battle_AttackerCard); entry += sizeof(Fighter)) {
        ((Fighter *)entry)->flags &= 0xff2f;
        ((Fighter *)entry)->damage = 0;
    }
    attack = attacker->attack;
    if (Battle_State & 4) {
        defender->damage = attack;
    } else {
        uint16_t in_defense = defender->flags & 0x20;
        opposing = in_defense ? defender->defense : defender->attack;
        if (attack == opposing) {
            if (in_defense == 0 && attack > 0) {
                attacker->is_destroyed = 1;
                defender->is_destroyed = 1;
            }
        } else if (attack > opposing) {
            difference = attack - opposing;
            if (in_defense == 0) {
                defender->is_destroyed = 1;
                defender->damage = difference;
            } else {
                /* the attack goes through the defense position */
                int pierces = 0;
                if (attacker_prohibited == 0 && (uint16_t)CALL(Card_Kind,
                    attacker->card) == KIND_DARK_DRICERATOPS) {
                    pierces = 1;
                } else if (CALL(Place_CountAttachedBy, attacker_player, BATTLE.attacker_place,
                    KIND_FAIRY_METEOR_CRUSH, attacker_player) != 0) {
                    pierces = 1;
                } else if (CALL(Place_CountAttachedBy, attacker_player, BATTLE.attacker_place, KIND_CYCLON_LASER,
                    attacker_player) != 0) {
                    pierces = 1;
                }
                if (pierces) {
                    uint16_t flags = defender->flags;
                    defender->damage = difference;
                    defender->flags = (uint16_t)(((attacker_player == defender_player) << 6) | (flags & 0xffbf));
                }
                if (CALL(Place_CountAttachedBy, attacker_player, BATTLE.attacker_place, KIND_FAIRY_METEOR_CRUSH,
                    1 - attacker_player) != 0 ||
                    CALL(Place_CountAttachedBy, attacker_player, BATTLE.attacker_place, KIND_CYCLON_LASER,
                        1 - attacker_player) != 0) {
                    attacker->own_damage = 1;
                    attacker->damage = difference;
                }
                defender->is_destroyed = 1;
            }
        } else {
            attacker->damage = opposing - attack;
            if (!defender->in_defense) attacker->is_destroyed = 1;
        }
    }
    if (attacker->damage > 0xffff) attacker->damage = 0xffff;
    if (defender->damage > 0xffff) defender->damage = 0xffff;
    no_damage = 0;
    if (attacker_player != defender_player) {
        if (PLAYER_OF(defender_player)->places[PLACE_ITSELF].state & (1 << PLAYER_FLAG_NO_BATTLE_DAMAGE)) {
            defender->is_destroyed = 0;
            defender->damage = 0;
        }
        if (PLAYER_OF(attacker_player)->places[PLACE_ITSELF].state & (1 << PLAYER_FLAG_NO_BATTLE_DAMAGE)) {
            attacker->is_destroyed = 0;
            attacker->damage = 0;
        }
    }
    if (CALL(Terrain_Is, KIND_UMI) != 0) {
        if (defender->damage != no_damage) {
            if ((int32_t)CALL(Field_CountActive, defender->reflects ^ defender_player,
                KIND_TORNADO_WALL) > 0)
                defender->damage = 0;
        }
        if (attacker->damage != no_damage) {
            if ((int32_t)CALL(Field_CountActive, attacker->reflects ^ attacker_player,
                KIND_TORNADO_WALL) > 0)
                attacker->damage = 0;
        }
    }
    if (Battle_State & 4) return;

    if (attacker_prohibited == 0) {
        kind = CALL(Card_Kind, attacker->card) & 0xffff;
        if (kind > KIND_ROCKET_WARRIOR) {
            if (kind == KIND_OBNOXIOUS_CELTIC_GUARD) {
                if ((uint32_t)defender->attack >= 1900) attacker->is_destroyed = 0;
                goto after_attacker;
            } else if (kind == KIND_THOUSAND_EYES_RESTRICT) {
                goto attacker_absorbed;
            }
            goto after_attacker;
        }
        if (kind == KIND_ROCKET_WARRIOR) {
                        if (DUEL.phase.player == attacker_player && DUEL.phase.phase == PHASE_BATTLE) {
                attacker->is_destroyed = 0;
                if ((attacker->flags & 0xc0) == 0) attacker->damage = 0;
                if (show_events != 0) {
                    CALL(Event_ShowEffect, attacker_player, attacker->card, BATTLE.attacker_place);
                    CALL(Event_AddLink, attacker_player, attacker->card,
                               ((BATTLE.target_place) << 8) | defender_player, LINK_STATS_MARK);
                }
            }
        } else if (kind == KIND_GENEX_ALLY_DURADARK) {
            uint16_t attribute = (uint16_t)CALL(Monster_Attribute, defender_player, BATTLE.target_place);
            if (attribute == 2 && show_events != 0) {
                CALL(Event_AddLink, defender_player, attacker->card,
                           ((BATTLE.target_place) << 8) | defender_player, LINK_MARK);
            }
        } else if (kind == KIND_RELINQUISHED) {
            goto attacker_absorbed;
        }
        goto after_attacker;
    attacker_absorbed:
        /* Relinquished and Thousand-Eyes Restrict are not destroyed while they hold a monster */
        if (attacker->is_destroyed) {
            uint16_t held = (uint16_t)CALL(Place_FindAbsorbed, attacker_player, BATTLE.attacker_place);
            if (held != 0xffff) {
                attacker->is_destroyed = 0;
                if (show_events != 0) {
                    uint32_t spot = ((BATTLE.attacker_place) << 8) | (attacker_player & 0xff);
                    uint32_t card = CALL(Card_FromKind, KIND_RELINQUISHED);
                    CALL(Event_AddLink, attacker_player, card, spot, LINK_MARK);
                }
            }
        }
    }
after_attacker:
    if (defender_prohibited == 0) {
        kind = CALL(Card_Kind, defender->card) & 0xffff;
        if (kind > KIND_OBNOXIOUS_CELTIC_GUARD) {
            if (kind != KIND_THOUSAND_EYES_RESTRICT) goto after_defender;
        } else if (kind == KIND_OBNOXIOUS_CELTIC_GUARD) {
            if ((uint32_t)attacker->attack >= 1900) defender->is_destroyed = 0;
            goto after_defender;
        } else if (kind != KIND_RELINQUISHED) {
            if (kind == KIND_ROCKET_WARRIOR) {
                                if (DUEL.phase.player == defender_player && DUEL.phase.phase == PHASE_BATTLE) {
                    defender->is_destroyed = 0;
                    if ((defender->flags & 0xc0) == 0) defender->damage = 0;
                }
            }
            goto after_defender;
        }
        if (defender->is_destroyed) {
            uint16_t held = (uint16_t)CALL(Place_FindAbsorbed, defender_player, BATTLE.target_place);
            if (held != 0xffff) {
                defender->is_destroyed = 0;
                if (show_events == 0) return;
                {
                    uint32_t spot = ((BATTLE.target_place) << 8) | defender_player;
                    uint32_t card = CALL(Card_FromKind, KIND_RELINQUISHED);
                    CALL(Event_AddLink, defender_player, card, spot, LINK_MARK);
                }
            }
        }
    }
after_defender:
    if (show_events != 0) {
        if (CALL(Place_CountAttached, attacker_player, BATTLE.attacker_place, KIND_SWORD_OF_DRAGONS_SOUL) != 0 &&
            (uint16_t)CALL(Monster_Race, defender_player, BATTLE.target_place) == 1) {
            uint32_t spot = ((BATTLE.target_place) << 8) | defender_player;
            uint32_t card = CALL(Card_FromKind, KIND_SWORD_OF_DRAGONS_SOUL);
            CALL(Event_AddLink, defender_player, card, spot, LINK_MARK);
        }
        if (CALL(Place_CountAttached, defender_player, BATTLE.target_place, KIND_SWORD_OF_DRAGONS_SOUL) != 0 &&
            (uint16_t)CALL(Monster_Race, attacker_player, BATTLE.attacker_place) == 1) {
            uint32_t spot = ((BATTLE.attacker_place) << 8) | (attacker_player & 0xff);
            uint32_t card = CALL(Card_FromKind, KIND_SWORD_OF_DRAGONS_SOUL);
            CALL(Event_AddLink, attacker_player, card, spot, LINK_MARK);
        }
    }
}
