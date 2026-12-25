/* Attack against defense, who is beaten, the damage */
#include "../types/battle.h"

/* what Monster_CalcStats fills in */
typedef struct {
    int32_t unknown0, attack, defense;
} MonsterStats;

static int32_t RepeatHalfRoundUp(int32_t gain, int32_t times) {
    if (times > 0) {
        do {
            gain = (int32_t)CALL(Half_RoundUp, gain);
            times--;
        } while (times != 0);
    }
    return gain;
}

/* what both fighters of the fight that is going on attack and defend with */
GAME_FN(0x5b7c50, CDECLCALL, void, Battle_CalcStats, (uint32_t show_effects)) {
    MonsterStats stats[2];
    uint32_t attacker, other;
    Fighter *other_fighter;

    other = ((Battle_State & 0xffff) >> 1) & 1;
    attacker = Battle_State & 1;
    other_fighter = &BATTLE.fighters[1 - attacker];

    for (uint32_t i = 0; (int32_t)(ADDR(Fighter_Attack) + 16 * i) < ADDR(Battle_CalcResults); i++) {
        uint32_t state = Battle_State;
        uint32_t side, idx;
        if (i == attacker) {
            side = (state & 0xffff) & 1;
            idx = ((state & 0xffff) >> 8) & 7;
        } else {
            side = ((state & 0xffff) >> 1) & 1;
            idx = ((state & 0xffff) >> 11) & 7;
        }
        Place *spot = PLACE_OF(side, idx);
        Fighter *fighter = &BATTLE.fighters[i];
        uint32_t word = spot->card.word;
        uint16_t flags = (uint16_t)((((FIELD(uint8_t, spot, 6) & 1) << 4 | idx) << 1) | side);
        fighter->flags = (uint16_t)(flags ^ Card_Serial(word) << 8);
        uint16_t card = spot->card.word;
        fighter->attack = 0;
        fighter->defense = 0;
        fighter->damage = 0;
        fighter->card = card & 0xfff;
        CALL(Monster_CalcStats, side, idx, &stats[i]);
    }

    if (Battle_State & 4) {
        other_fighter->card = 0;
        other_fighter->attack = 0;
        other_fighter->defense = 0;
        if (Battle_State & 4) goto done;
    }

    if (CALL(Card_IsProhibited, BATTLE.fighters[attacker].card,
                     BATTLE.fighters[attacker].flags >> 8) == 0) {
        int32_t walls = (int32_t)CALL(Place_CountAffecting, attacker, BATTLE.attacker_place, KIND_MIRROR_WALL);
        uint32_t kind = CALL(Card_Kind, BATTLE.fighters[attacker].card) & 0xffff;
        if (kind == KIND_INSECT_SOLDIERS_OF_THE_SKY) {
            uint16_t attribute = (uint16_t)CALL(Monster_Attribute, other, BATTLE.target_place);
            if (attribute == 6) {
                int32_t gain = 1000;
                if (Duel_Flags & (1 << DUEL_FLAG_REVERSED)) gain = -1000;
                gain = RepeatHalfRoundUp(gain, walls);
                stats[attacker].attack += gain;
                if (show_effects != 0) {
                    uint32_t shown = (show_effects & 0xffff0000u) | BATTLE.fighters[attacker].card;
                    CALL(Event_ShowEffect, attacker, shown, BATTLE.attacker_place);
                }
            }
        } else if (kind == KIND_KINETIC_SOLDIER) {
            uint16_t race = (uint16_t)CALL(Monster_Race, other, BATTLE.target_place);
            if (race == 0xf) {
                int32_t gain = 2000;
                if (Duel_Flags & (1 << DUEL_FLAG_REVERSED)) gain = -2000;
                gain = RepeatHalfRoundUp(gain, walls);
                stats[attacker].attack += gain;
                stats[attacker].defense += gain;
                if (show_effects != 0) {
                    uint32_t shown = ((uint32_t)(uintptr_t)&stats[attacker].defense & 0xffff0000u) |
                                 BATTLE.fighters[attacker].card;
                    CALL(Event_ShowEffect, attacker, shown, BATTLE.attacker_place);
                }
            }
        }
    }

    if (CALL(Card_IsProhibited, other_fighter->card, other_fighter->flags >> 8) == 0) {
        int32_t walls = (int32_t)CALL(Place_CountAffecting, other, BATTLE.target_place, KIND_MIRROR_WALL);
        uint32_t kind = CALL(Card_Kind, other_fighter->card) & 0xffff;
        if (kind == KIND_EXXOD_MASTER_OF_THE_GUARD) {
            uint16_t attribute = (uint16_t)CALL(Monster_Attribute, attacker, BATTLE.attacker_place);
            if (attribute == 1) {
                stats[other].defense = (int32_t)CALL(Half_RoundUp, stats[other].defense);
                if (show_effects != 0) {
                    uint32_t shown = (show_effects & 0xffff0000u) | other_fighter->card;
                    CALL(Event_ShowEffect, other, shown, BATTLE.target_place);
                }
            }
        } else if (kind == KIND_KINETIC_SOLDIER) {
            uint16_t race = (uint16_t)CALL(Monster_Race, attacker, BATTLE.attacker_place);
            if (race == 0xf) {
                int32_t gain = 2000;
                if (Duel_Flags & (1 << DUEL_FLAG_REVERSED)) gain = -2000;
                gain = RepeatHalfRoundUp(gain, walls);
                stats[other].attack += gain;
                stats[other].defense += gain;
                if (show_effects != 0) {
                    uint32_t shown = ((uint32_t)(uintptr_t)&stats[other].defense & 0xffff0000u) |
                                 other_fighter->card;
                    CALL(Event_ShowEffect, other, shown, BATTLE.target_place);
                }
            }
        }
    }

    {
        int32_t walls = (int32_t)CALL(Place_CountAffecting, attacker, BATTLE.attacker_place, KIND_MIRROR_WALL);
        int32_t metalmorphs = (int32_t)CALL(Place_CountAttached, attacker, BATTLE.attacker_place, KIND_METALMORPH);
        int32_t half = (int32_t)CALL(Half_RoundUp, stats[other].attack);
        int32_t gain = metalmorphs * half;
        gain = RepeatHalfRoundUp(gain, walls);
        stats[attacker].attack += gain;
    }

    if (show_effects != 0) {
        uint32_t side = attacker & 1;
        uint32_t idx = BATTLE.attacker_place;
        if (PLAYERS[side].places[idx].link_count != 0) {
            uint32_t link_base = side * 0x6a2;
            int32_t j = 0;
            *(uint32_t *)((uint8_t *)guest_frame() + 0x48) = link_base;
            do {
                Place *spot = &PLAYERS[side].places[idx];
                uint16_t from = spot->link_from[j];
                uint32_t from_player = from & 0xff;
                uint32_t from_place = (from >> 8) & 0xff;
                if (spot->links[j].type == LINK_EQUIP && CALL(Place_HasActive, from_player, from_place,
                    KIND_METALMORPH) != 0)
                    CALL(Event_ShowEffect, from_player, PLACE_OF(from_player, from_place)->card.id, from_place);
                idx = BATTLE.attacker_place;
                j++;
            } while (j < (int32_t)PLAYERS[side].places[idx].link_count);
        }
    }

done:
    for (uint32_t i = 0; (int32_t)(ADDR(Fighter_Defense) + 16 * i) < (int32_t)ADDR(Battle_AttackerCard) + 8; i++) {
        int32_t attack = stats[i].attack;
        int32_t defense = stats[i].defense;
        BATTLE.fighters[i].attack = attack < 0 ? 0 : attack;
        BATTLE.fighters[i].defense = defense < 0 ? 0 : defense;
    }
}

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
