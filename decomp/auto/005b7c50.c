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
