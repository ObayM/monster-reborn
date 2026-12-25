#include "../types/duel.h"

/* what Monster_CalcStats fills in */
typedef struct FightStats {
    union {
        uint32_t word;
        struct {
            uint16_t id;
            uint8_t race;
            uint8_t attribute;
        };
    };
    int32_t attack;
    int32_t defense;
} FightStats;
_Static_assert(sizeof(FightStats) == 12, "FightStats");

/* bits of CpuAttack.word */
enum { ATTACK_LOSES_ATTACKER = 0x400, ATTACK_BEATS_TARGET = 0x800 };

/* works out what an attack of one monster on another would come to: who is destroyed and the difference
 * in damage */
GAME_FN(0x5b0f40, CDECLCALL, void, Cpu_ForecastBattle, (uint32_t side, uint32_t slot, uint32_t field, uint16_t *out))
{
    FightStats mine;
    FightStats theirs;
    int32_t dealt = 0;
    int32_t taken = 0;
    uint32_t other = 1 - side;

    uint32_t in_defense = *((uint8_t *)&Place_Flags + (field * sizeof(Place) + ((1 - side) & 1) * sizeof(Player))) & 1;

    CALL(Monster_CalcStatsTurnedUp, side, slot, (uint32_t)&mine);
    CALL(Cpu_GuessStats, other, field, (uint32_t)&theirs);

    uint32_t my_kind = CALL(Card_Kind, mine.word) & 0xffffu;
    if (my_kind == KIND_INSECT_SOLDIERS_OF_THE_SKY) {
        if (theirs.race == 6) {
            mine.attack += 1000;
        }
    } else if (my_kind == KIND_KINETIC_SOLDIER) {
        if (theirs.race == 0xf) {
            mine.attack += 2000;
            mine.defense += 2000;
        }
    }

    uint32_t their_kind = CALL(Card_Kind, theirs.word) & 0xffffu;
    if (their_kind == KIND_EXXOD_MASTER_OF_THE_GUARD) {
        if (mine.race == 1) {
            theirs.defense = CALL(Half_RoundUp, theirs.defense);
        }
    } else if (their_kind == KIND_KINETIC_SOLDIER) {
        if (mine.race == 0xf) {
            theirs.attack += 2000;
            theirs.defense += 2000;
        }
    }

    int32_t metalmorphs = CALL(Place_CountAttached, side, slot, KIND_METALMORPH);
    uint32_t half = CALL(Half_RoundUp, theirs.attack);
    int32_t attack = (int32_t)(mine.attack + metalmorphs * half);

    uint32_t places = (((field & 7) << 3) | (slot & 7)) << 4;
    uint16_t word = (uint16_t)((out[0] & 0xf005) | places);

    mine.attack = attack;
    out[0] = word;
    out[1] = 0;

    int32_t against = in_defense ? theirs.defense : theirs.attack;

    if (attack == against) {
        if (!in_defense && attack > 0) {
            out[0] |= ATTACK_LOSES_ATTACKER | ATTACK_BEATS_TARGET;
        }
    } else if (attack > against) {
        int32_t diff = attack - against;

        if (!in_defense) {
            out[0] |= ATTACK_BEATS_TARGET;
            dealt = diff;
        } else {
            uint16_t kind = CALL(Card_Kind, mine.word);
            if (kind == KIND_DARK_DRICERATOPS) {
                dealt = diff;
            } else if (CALL(Place_CountAttachedBy, side, slot, KIND_FAIRY_METEOR_CRUSH, side) != 0 ||
                       CALL(Place_CountAttachedBy, side, slot, KIND_CYCLON_LASER, side) != 0) {
                dealt = diff;
            }

            if (CALL(Place_CountAttachedBy, side, slot, KIND_FAIRY_METEOR_CRUSH, other) != 0 ||
                CALL(Place_CountAttachedBy, side, slot, KIND_CYCLON_LASER, other) != 0)
                taken = diff;

            out[0] |= ATTACK_BEATS_TARGET;
        }
    } else {
        taken = against - attack;
        if (!in_defense) {
            out[0] |= ATTACK_LOSES_ATTACKER;
        }
    }

    if (PLAYERS[(1 - side) & 1].places[PLACE_ITSELF].state & (1 << PLAYER_FLAG_NO_BATTLE_DAMAGE)) {
        out[0] &= ~ATTACK_BEATS_TARGET;
        dealt = 0;
    }

    if (PLAYERS[side & 1].places[PLACE_ITSELF].state & (1 << PLAYER_FLAG_NO_BATTLE_DAMAGE)) {
        out[0] &= ~ATTACK_LOSES_ATTACKER;
        taken = 0;
    }

    if (dealt > 0) {
        if ((int32_t)CALL(Field_CountActive, other, KIND_TORNADO_WALL) > 0) {
            if (CALL(Terrain_Is, KIND_UMI) != 0) {
                dealt = 0;
            }
        }
    }

    if (taken > 0) {
        if ((int32_t)CALL(Field_CountActive, side, KIND_TORNADO_WALL) > 0) {
            if (CALL(Terrain_Is, KIND_UMI) != 0) {
                taken = 0;
            }
        }
    }

    uint32_t last_kind = CALL(Card_Kind, mine.word) & 0xffffu;
    if (last_kind == KIND_GENEX_ALLY_DURADARK) {
        if (theirs.attribute == 2) {
            out[0] |= ATTACK_BEATS_TARGET;
        }
    } else if (last_kind == KIND_ROCKET_WARRIOR) {
        out[0] &= ~ATTACK_LOSES_ATTACKER;
        taken = 0;
        dealt = in_defense ? 0 : 500;
    } else if (last_kind == KIND_OBNOXIOUS_CELTIC_GUARD) {
        if (theirs.attack >= 1900) {
            out[0] &= ~ATTACK_LOSES_ATTACKER;
        }
    }

    uint16_t net = (uint16_t)(dealt - taken);
    out[1] = net;

    int32_t good;
    if ((int16_t)net > 0) {
        good = 1;
    } else {
        uint16_t result = out[0];
        uint32_t loses = result & ATTACK_LOSES_ATTACKER;
        uint32_t beats = (result >> 1) & ATTACK_LOSES_ATTACKER;
        good = beats > loses;
    }

    out[0] = (uint16_t)((out[0] & 0xfff7) | ((good & 1) << 3));
}
