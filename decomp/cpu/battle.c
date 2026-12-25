/* Thinking battles through, picking attackers, targets and summons */
#include "../types/cpu.h"

/* whether the monster in my_place dares attack the one in opp_place (past 4: the player), some cards aside */
GAME_FN(0x5b05a0, CDECLCALL, uint32_t, Cpu_DaresAttack, (uint32_t me, int32_t my_place, int32_t opp_place, int32_t careful)) {
    uint32_t opp = 1 - me;
    uint32_t oside = (opp & 1) * sizeof(Player);      /* into the opponent's places */
    int no_target = opp_place > 4;
    int32_t v, r;
    uint32_t kind = (uint16_t)CALL(Card_Kind, PLACE_OF(me, my_place)->card.id);

    if (kind > KIND_INSECT_QUEEN) {
        if (kind != KIND_GOBLIN_ELITE_ATTACK_FORCE) goto check_target;
        if (no_target) goto direct;
        {
            uint16_t fl = FIELD(uint16_t, ADDR(Place_Flags) + oside + opp_place * 0x90, 0);
            if (!(fl & 2)) return 0;
            if (!(fl & 1)) {
                v = (int32_t)CALL(Monster_Attack, opp, opp_place);
                if (v < 1900) return 0;
            } else {
                v = (int32_t)CALL(Monster_Defense, opp, opp_place);
                if (v < 2000) return 0;
            }
        }
        goto magicians;
    }

    if (kind == KIND_INSECT_QUEEN || kind == KIND_PANTHER_WARRIOR) {
        goto needs_weaker;
    } else if (kind == KIND_JIRAI_GUMO) {
        int risky;
        if (CALL(Monster_CanHitPlayer, me, my_place) == 0) {
            risky = 1;
        } else {
            v = (int32_t)CALL(Monster_Attack, me, my_place);
            risky = v < (int32_t)PLAYER_OF(opp)->life;
        }
        if (risky && careful != 0 && PLAYER_OF(me)->life > 4000) return 0;
        goto check_target;
    } else {
        goto check_target;
    }

needs_weaker:
    /* only with a weaker monster of its own beside it */
    if (careful != 0) {
        int has_weaker = 0;
        v = (int32_t)CALL(Monster_Attack, me, my_place);
        for (int32_t i = 0; i < 5; i++) {
            if ((PLACE_OF(me, i)->card.id) != 0) {
                if ((int32_t)CALL(Monster_Attack, me, i) < v) has_weaker = 1;
            }
        }
        if (!has_weaker) return 0;
    }

check_target:
    if (no_target) goto direct;

magicians:
    {
        int16_t sid = (int16_t)CALL(Card_Kind, PLACE_OF(opp, opp_place)->card.id);
        if (sid == KIND_MAGICIANS_VALKYRIA && PLACE_OF(opp, opp_place)->face_up) {
            for (int32_t i = 0; i < 5; i++) {
                Place *spot = PLACE_OF(opp, i);
                if (spot->card.id != 0) {
                    if (!spot->face_up) return 0;
                    if ((int16_t)CALL(Card_Kind, spot->card.id) != KIND_MAGICIANS_VALKYRIA) return 0;
                }
            }
        }
    }
    if (CALL(Monster_CanChangePosition, me, my_place) == 0) return 1;
    v = (int32_t)CALL(Monster_Attack, me, my_place) + 1000;
    r = (int32_t)CALL(Cpu_GetBestAttack, opp, opp_place);
    return v > r ? 1 : 0;

direct:
    v = (int32_t)CALL(Monster_Attack, me, my_place);
    if (v >= (int32_t)PLAYER_OF(opp)->life) return 1;
    if (CALL(Monster_CanChangePosition, me, my_place) == 0) return 1;
    v = (int32_t)CALL(Monster_Attack, me, my_place);
    if (v < 300) return 0;
    v = (int32_t)CALL(Monster_Attack, me, my_place) + 1000;
    r = (int32_t)CALL(Cpu_GetBestAttack, opp, (uint32_t)-1);
    return v > r ? 1 : 0;
}

/* play the battle phase out in thought and say what it's worth */
GAME_FN(0x5b08b0, CDECLCALL, uint32_t, Cpu_ForecastBattles, (uint32_t side)) {
    uint32_t worth;
    CALL(Cpu_SaveField, side);
    CALL(Cpu_TurnToAttack, side);
    worth = CALL(Cpu_PlayOutBattles, side);
    CALL(Cpu_RestoreField, side);
    return worth;
}

/* keep the table and both players' attack marks, so the battle can be thought through on the real field */
GAME_FN(0x5b08e0, CDECLCALL, uint32_t, Cpu_SaveField, (uint32_t side)) {
    Player *player = PLAYER_OF(side);
    CPU_PLAN.saved_can_attack = player->can_attack;
    CPU_PLAN.saved_has_attacked = player->has_attacked;
    CALL(MemCopy, &CPU_PLAN.saved_monsters[0][0], PLACE_OF(0, 0), 0x2d0);
    return CALL(MemCopy, &CPU_PLAN.saved_monsters[1][0], PLACE_OF(1, 0), 0x2d0);
}

/* put the table back as it was before the battle was thought through */
GAME_FN(0x5b0950, CDECLCALL, uint32_t, Cpu_RestoreField, (uint32_t side)) {
    Player *player = PLAYER_OF(side);
    uint16_t attacked = player->has_attacked;
    player->can_attack = CPU_PLAN.saved_can_attack;
    CPU_PLAN.will_attack = attacked;
    player->has_attacked = CPU_PLAN.saved_has_attacked;
    CALL(MemCopy, PLACE_OF(0, 0), &CPU_PLAN.saved_monsters[0][0], 0x2d0);
    return CALL(MemCopy, PLACE_OF(1, 0), &CPU_PLAN.saved_monsters[1][0], 0x2d0);
}

GAME_FN(0x5b09c0, CDECLCALL, void, Cpu_TurnToAttack, (uint32_t side)) {
    volatile uint16_t *p = (volatile uint16_t *)(ADDR(Place_Flags) + (side & 1) * 0xd44);
    int32_t i;
    for (i = 0; i < 5; i++, p = (volatile uint16_t *)((uint32_t)p + 0x90)) {
        uint32_t id = (uint32_t)*(volatile uint16_t *)((uint32_t)p - 6) & 0xfff;
        if (id == 0)
            continue;
        if ((*(volatile uint8_t *)p & 2) == 0) {
            if (CALL(Player_CanNormalSummon, side) == 0)
                continue;
            if ((*(volatile uint8_t *)p & 2) == 0) {
                if (CALL(Card_HasFlipEffect, id, 0) != 0)
                    continue;
            }
        }
        if ((*(volatile uint8_t *)p & 1) == 0)
            continue;
        if (CALL(Monster_CanChangePosition, side, (uint32_t)i) == 0)
            continue;
        {
            uint32_t v = *p;
            v = (v & 0xfffe) | 2;
            *p = (uint16_t)v;
        }
    }
}

/* on the real field, that's why it's saved before */
GAME_FN(0x5b0a50, CDECLCALL, int32_t, Cpu_PlayOutBattles, (uint32_t player)) {
    uint32_t side = player & 1;
    uint32_t base = side * 0xd44;
    int32_t total = 0;

    Cpu_BattleLosses = Cpu_BattleLosses & 0xffc0;
    FIELD(uint16_t, ADDR(Player_Attacked), base) = 0;
    if (CALL(Player_CanBattle, player) == 0)
        return 0;
    if (CALL(Cpu_PickAttack, player) == 0)
        return 0;

    /* battle_losses counts lost attackers in its low three bits and beaten targets in the next three, each wrapping at 8 */
    do {
        uint32_t attack_info = GAME_VAR(uint32_t, ADDR(Cpu_Attack));
        uint32_t attack = Cpu_Attack;
        uint32_t attacker = (attack >> 4) & 7;
        FIELD(uint16_t, ADDR(Player_Attacked), base) |= (uint16_t)(1u << (attacker & 31));
        if (attack_info & 0x400) {          /* loses_attacker: the attacker is gone */
            uint32_t card_addr = ADDR(Place_Card) + attacker * 0x90 + base;
            GAME_VAR(uint32_t, card_addr) = GAME_VAR(uint32_t, card_addr) & 0xfffff000;
            uint8_t old_losses = GAME_VAR(uint8_t, ADDR(Cpu_BattleLosses));
            uint8_t flipped = (uint8_t)(old_losses + 1) ^ old_losses;
            Cpu_BattleLosses = Cpu_BattleLosses ^ (uint16_t)(flipped & 7);
        }
        if (attack_info & 0x800) {          /* beats_target: the target is gone */
            uint32_t target = (attack >> 7) & 7;
            uint32_t other_side = (0xffffffffu - player) & 1;
            uint32_t card_addr = ADDR(Place_Card) + target * 0x90 + other_side * 0xd44;
            GAME_VAR(uint32_t, card_addr) = GAME_VAR(uint32_t, card_addr) & 0xfffff000;
            uint8_t old_losses = GAME_VAR(uint8_t, ADDR(Cpu_BattleLosses));
            uint8_t flipped = (uint8_t)((old_losses & 0xf8) + 8) ^ old_losses;
            Cpu_BattleLosses = Cpu_BattleLosses ^ (uint16_t)(flipped & 0x38);
        }
        total += Cpu_AttackGain;
    } while (CALL(Cpu_PickAttack, player) != 0);
    return total;
}

GAME_FN(0x5b0b90, CDECLCALL, uint32_t, Cpu_PickAttack, (uint32_t param_1)) {
    int32_t arr[5];
    int32_t n = 0;
    int32_t i, j, k;
    uint32_t p;

    Cpu_Attack = (uint16_t)(Cpu_Attack & 0xf3f9);
    GAME_VAR(uint16_t, ADDR(Cpu_AttackGain)) = 0;

    for (i = 0; i < 5; i++) {
        if (CALL(Monster_CanAttack, param_1, i, 1)) {
            arr[n] = i;
            n++;
        }
    }
    if (n == 0)
        return 0;

    p = param_1;
    if (n - 1 > 0) {
        int32_t o = 0;
        do {
            uint32_t best = 0xffffffff;
            int32_t bestidx = o;
            if (o < n) {
                uint32_t sel = p & 1;
                uint32_t base = sel * 0xd44;
                for (j = o; j < n; j++) {
                    int32_t c = arr[j];
                    uint32_t r = CALL(Monster_Attack, p, c);
                    uint32_t w = GAME_VAR(uint16_t, ADDR(Place_Card) + (uint32_t)c * 0x90 + base) & 0xfff;
                    uint32_t v = CALL(Card_Kind, w) & 0xffff;
                    uint32_t cls = 2;
                    if (v <= 0x2f9) {
                        if (v == 0x2f9 || v == 0x226 || v == 0x2e8)
                            cls = 3;
                    } else if (v == 0x5f3) {
                        cls = 1;
                    }
                    uint32_t val = ((cls & 0xffff) << 16) | (r & 0xffff);
                    if (val < best) {
                        best = val;
                        bestidx = j;
                    }
                }
            }
            {
                int32_t t = arr[o];
                arr[o] = arr[bestidx];
                arr[bestidx] = t;
            }
            o++;
        } while (o < n - 1);
    }

    for (k = 0; k < n; k++) {
        int32_t c = arr[k];
        CALL(Monster_Attack, p, c);
        if (CALL(Cpu_PickAttackTarget, p, c, 1, &param_1)) {
            CALL(MemCopy, ADDR(Cpu_Attack), &param_1, 4);
            GAME_VAR(uint8_t, ADDR(Cpu_Attack)) |= 4;
            return 1;
        }
    }
    return 0;
}

GAME_FN(0x5b0d90, CDECLCALL, uint32_t, Cpu_PickAttackTarget, (uint32_t p1, uint32_t p2, uint32_t p3, uint16_t *out)) {
    uint32_t buf = p1;
    int32_t i;
    uint32_t inv;

    if (CALL(Monster_CanHitPlayer, p1, p2) != 0 || CALL(Monster_AttacksDirectly, p1, p2) != 0) {
        uint16_t r;
        if (CALL(Cpu_DaresAttack, p1, p2, 5, p3) == 0) {
            return 0;
        }
        *(uint8_t *)out |= 2;
        r = (uint16_t)CALL(Monster_Attack, p1, p2);
        out[0] = (uint16_t)(((p2 & 7) << 4) | (out[0] & 0xf38f));
        out[1] = r;
        return (int16_t)r > 0;
    }

    out[0] = out[0] & 0xfff5;
    out[1] = 0;
    inv = 1 - p1;
    for (i = 0; i < 5; i++) {
        uint16_t cur;
        int doCopy;

        if (CALL(Monster_CanFight, p1, p2, inv, i) == 0) continue;
        if (CALL(Cpu_DaresAttack, p1, p2, i, p3) == 0) continue;
        CALL(Cpu_ForecastBattle, p1, p2, i, &buf);
        if ((buf & 8) == 0) continue;

        cur = out[0];
        if ((cur & 8) == 0) {
            doCopy = 1;
        } else {
            int16_t nh = (int16_t)(buf >> 16);
            int16_t oh = (int16_t)out[1];
            if (nh > oh) {
                doCopy = 1;
            } else if (nh != oh) {
                continue;
            } else {
                uint32_t idx = (buf >> 7) & 7;
                uint32_t side = (-1u - p1) & 1;
                if ((GAME_VAR(uint8_t, ADDR(Place_Flags) + idx * 0x90 + side * 0xd44) & 2) == 0) {
                    doCopy = 1;
                } else {
                    int32_t a = (int32_t)CALL(Monster_Defense, inv, idx);
                    int32_t b = (int32_t)CALL(Monster_Defense, inv, (uint32_t)((cur >> 7) & 7));
                    if (a <= b) continue;
                    doCopy = 1;
                }
            }
        }
        if (doCopy) {
            CALL(MemCopy, out, &buf, 4);
        }
    }
    return (*(uint8_t *)out >> 3) & 1;
}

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

GAME_FN(0x5b1310, CDECLCALL, uint32_t, Cpu_PickAttacker, (uint32_t player))
{
    return CALL(Cpu_PickAttack, player);
}

/* Picks what the chosen monster attacks, 0 if nothing is worth it. */
GAME_FN(0x5b1320, CDECLCALL, uint32_t, Cpu_PickBattleTarget, (uint32_t player, uint32_t attacker)) {
    uint32_t target = CALL(Cpu_PickAttackTarget, player, attacker, 0, &CPU_PLAN.attack.word);
    CPU_PLAN.attack.is_found = target & 1;
    return target & 1;
}

/* the card in hand whose summon makes the battles go best */
/* The card in hand whose summon makes the battles go best, -1 if none. The tributes for it are kept
 * in the slot the player came in. */
GAME_FN(0x5b1360, CDECLCALL, int32_t, Cpu_PickSummonToAttack, (uint32_t slot, int32_t tribute_mode)) {
    uint32_t player = slot;
    int32_t best = -1;
    int32_t best_score = (int32_t)CALL(Cpu_ForecastBattles, player);
    uint32_t best_losses = (GAME_VAR(uint8_t, ADDR(Cpu_BattleLosses)) >> 3) & 7;
    int32_t index = 0;
    uint32_t stats[3];
    const Card *hand = PLAYERS[player & 1].hand;

    if (PLAYERS[player & 1].hand_count == 0)
        return -1;
    do {
        uint32_t card = hand[index].id;
        if (CALL(Summon_CheckNormal, player, card) != 0) {
            uint32_t id = CALL(Card_Kind, card);
            if (CALL(Cpu_ShouldKeep, player, 2, id) == 0 && CALL(Cpu_LikesFaceDown, card) == 0) {
                uint32_t tributes = 0;
                uint32_t level = CALL(Card_Level, card) & 0xffff;
                int try_summon = 0;
                if (level >= 1 && level <= 4) {
                    if (tribute_mode != 1) try_summon = 1;
                } else if (level == 5 || level == 6) {
                    if (tribute_mode != 0) {
                        uint16_t r = (uint16_t)CALL(Cpu_PickTributeFor, player, 0xffffffff, card, 0);
                        FIELD(uint16_t, &slot, 0) = r;
                        if (r != 0xffff) { tributes = 1; try_summon = 1; }
                    }
                } else {
                    if (tribute_mode != 0) {
                        uint16_t r = (uint16_t)CALL(Cpu_PickTributeFor, player, 0xffffffff, card, 0);
                        uint16_t r2;
                        FIELD(uint16_t, &slot, 0) = r;
                        r2 = (uint16_t)CALL(Cpu_PickTributeFor, player, slot & 0xffff, card, 0);
                        FIELD(uint16_t, &slot, 2) = r2;
                        if (r2 != 0xffff) { tributes = 2; try_summon = 1; }
                    }
                }
                if (try_summon) {
                    uint32_t ret;
                    int32_t score;
                    uint32_t v;
                    CALL(Cpu_SaveField, player);
                    CALL(Cpu_TurnToAttack, player);
                    ret = CALL(Cpu_TrySummon, player, card, tributes, &slot);
                    CALL(Monster_CalcStats, player, ret, stats);
                    score = (int32_t)CALL(Cpu_PlayOutBattles, player);
                    v = CALL(Field_CountMonsters, player);
                    Cpu_BattleLosses = (uint16_t)(((v & 7) << 6) | (Cpu_BattleLosses & 0xfe3f));
                    v = CALL(Field_CountMonsters, 1 - player);
                    Cpu_BattleLosses = (uint16_t)(((v & 7) << 9) | (Cpu_BattleLosses & 0xf1ff));
                    CALL(Cpu_RestoreField, player);
                    if ((int32_t)stats[1] >= 900 &&
                        ((uint32_t)Cpu_WillAttack & (1u << (ret & 31))) != 0) {
                        if (score > best_score
                            || (score == best_score &&
                                 (int32_t)best_losses < (int32_t)((GAME_VAR(uint8_t, ADDR(Cpu_BattleLosses)) >> 3) & 7) &&
                                 (GAME_VAR(uint32_t, ADDR(Cpu_BattleLosses)) & 0x1c0) != 0)) {
                            best_score = score;
                            best = index;
                            best_losses = (GAME_VAR(uint8_t, ADDR(Cpu_BattleLosses)) >> 3) & 7;
                        }
                    }
                }
            }
        }
        index++;
    } while (index < (int32_t)PLAYERS[player & 1].hand_count);
    return best;
}

/* puts it on the field for the forecast, the field is restored after */
GAME_FN(0x5b1610, CDECLCALL, uint32_t, Cpu_TrySummon, (uint32_t a, uint32_t bits, int32_t count, uint8_t *list)) {
    uint8_t *base = &GAME_VAR(uint8_t, ADDR(Place_Card));
    if (count > 0) {
        do {
            uint8_t *slot = base + (uint32_t)list[1] * 0x90u + (uint32_t)(list[0] & 1u) * 0xd44u;
            CALL(MemZero, slot, 0x90);
            list += 2;
            count--;
        } while (count != 0);
    }
    uint32_t idx = CALL(Field_FindFreeZone, a);
    uint8_t *p = base + idx * 0x90u + (a & 1u) * 0xd44u;
    uint32_t v = *(uint32_t *)p;
    *(uint32_t *)p = ((v ^ bits) & 0xfffu) ^ v;
    uint16_t w = *(uint16_t *)(p + 6);
    *(uint16_t *)(p + 6) = (uint16_t)((w & 0xfffeu) | 2u);
    return idx;
}

/* Chooses a monster from the hand to summon, -1 when none is worth it */
GAME_FN(0x5b16c0, CDECLCALL, int32_t, Cpu_PickSummon, (uint32_t player)) {
    uint32_t me = player;
    int32_t found;
    int32_t has_tribute = ((int32_t)CALL(Cpu_PickCheapTribute, me, 0xffffffff, 1) != -1);
    uint32_t side, hand_offset, count, i;
    int32_t max_attack, best, best_index;
    uint32_t opponent, place;
    uint32_t hand_card;

    if (!has_tribute && CALL(Field_CountFreeZones, me) != 0) {
        opponent = 1 - me;
        if ((int32_t)CALL(Field_CountMonsters, opponent) > 0) {
            found = (int32_t)CALL(Hand_FindKind, me, KIND_OLD_VINDICTIVE_MAGICIAN);
            if (found > -1) return found;
            found = (int32_t)CALL(Hand_FindKind, me, KIND_EVILSWARM_HRAESVELG);
            if (found > -1) return found;
        }
        if ((int32_t)CALL(Grave_CountType, me, TYPE_SPELL) > 0) {
            found = (int32_t)CALL(Hand_FindKind, me, KIND_MAGICIAN_OF_FAITH);
            if (found > -1) return found;
        }
        if ((int32_t)CALL(Grave_CountType, me, TYPE_TRAP) > 0) {
            found = (int32_t)CALL(Hand_FindKind, me, KIND_MASK_OF_DARKNESS);
            if (found > -1) return found;
        }
        {
            uint32_t own_side = me & 1;
            uint32_t own_count = GAME_VAR(uint8_t, ADDR(Player_HandCount) + own_side * 0xd44);
            uint32_t other_side = (0xffffffff - me) & 1;
            uint32_t other_count = GAME_VAR(uint8_t, ADDR(Player_HandCount) + other_side * 0xd44);
            if (own_count < 3 || (int32_t)other_count > (int32_t)(own_count + 2)) {
                found = (int32_t)CALL(Hand_FindKind, me, KIND_SKELENGEL);
                if (found > -1) return found;
                found = (int32_t)CALL(Hand_FindKind, me, KIND_MORPHING_JAR);
                if (found > -1) return found;
            }
        }
        if ((int32_t)CALL(Field_CountActive, opponent, KIND_SWORDS_OF_REVEALING_LIGHT) > 0) {
            found = (int32_t)CALL(Hand_FindKind, me, KIND_WEATHER_REPORT);
            if (found > -1) return found;
        }
        if ((int32_t)CALL(Field_CountActive, opponent, KIND_DRAGON_CAPTURE_JAR) > 0) {
            found = (int32_t)CALL(Hand_FindKind, me, KIND_DRAGON_PIPER);
            if (found > -1) return found;
        }
        if ((int32_t)CALL(Field_CountSpells, opponent, 0, 0, 1) > 1) {
            found = (int32_t)CALL(Hand_FindKind, me, KIND_BOWGANIAN);
            if (found > -1) return found;
        }
        if ((int32_t)CALL(Field_CountSetReady, opponent, 0) > 1) {
            found = (int32_t)CALL(Hand_FindKind, me, KIND_TIGER_DRAGON);
            if (found > -1) return found;
        }
        if ((int32_t)CALL(Field_CountSetReady, opponent, 0) > 0) {
            found = (int32_t)CALL(Hand_FindKind, me, KIND_TRAP_MASTER);
            if (found > -1) return found;
        }
        if ((int32_t)CALL(Cpu_CompareFields, me) < 0) {
            found = (int32_t)CALL(Hand_FindKind, me, KIND_MORPHING_JAR_2);
            if (found > -1) return found;
            found = (int32_t)CALL(Hand_FindKind, me, KIND_CYBER_JAR);
            if (found > -1) return found;
        }
    }

    max_attack = 0;
    for (place = 0; (int32_t)place < 5; place++) {
        int32_t attack = (int32_t)CALL(Monster_Attack, 1 - me, place);
        if (max_attack < attack) max_attack = attack;
    }
    best = (int32_t)CALL(Cpu_GetBestStat, me, me, 0xffffffff, 1, 0);
    side = me & 1;
    hand_offset = side * 0xd44;
    best_index = -1;
    count = GAME_VAR(uint8_t, ADDR(Player_HandCount) + hand_offset);
    if (count != 0) {
        hand_card = ADDR(Player_Hand) + hand_offset;
        i = 0;
        do {
            uint32_t card_id = GAME_VAR(uint16_t, hand_card) & 0xfff;
            uint16_t defense = (uint16_t)CALL(Card_Defense, card_id);
            uint16_t attack = (uint16_t)CALL(Card_Attack, card_id);
            uint16_t stronger;
            int32_t stat;
            if (attack > defense) stronger = (uint16_t)CALL(Card_Attack, card_id);
            else stronger = (uint16_t)CALL(Card_Defense, card_id);
            stat = (int32_t)(uint32_t)stronger;
            if (CALL(Summon_CheckNormal, me, card_id) != 0) {
                uint32_t kind = CALL(Card_Kind, card_id);
                if (CALL(Cpu_ShouldKeep, me, 2, kind) == 0) {
                    int worth_it = 0;
                    if ((best < stat && max_attack <= stat) ||
                        (has_tribute && (uint16_t)CALL(Card_Level, card_id) > 4)) {
                        if ((uint16_t)CALL(Card_Level, card_id) > 4 ||
                            CALL(Field_CountFreeZones, me) != 0) {
                            if (CALL(Cpu_HasTributesFor, me, card_id, 0) != 0) worth_it = 1;
                        }
                    }
                    if (worth_it) {
                        best_index = (int32_t)i;
                        best = stat;
                    }
                }
            }
            i++;
            hand_card += 4;
        } while ((int32_t)i < (int32_t)GAME_VAR(uint8_t, ADDR(Player_HandCount) + hand_offset));
        if (best_index > -1) return best_index;
    }

    if (CALL(Field_CountFreeZones, me) != 0) {
        uint32_t losing = CALL(Cpu_WouldLoseNextTurn, me);
        uint32_t keep_level = (losing != 0) ? 1 : 2;
        count = GAME_VAR(uint8_t, ADDR(Player_HandCount) + hand_offset);
        if (count != 0) {
            hand_card = ADDR(Player_Hand) + hand_offset;
            i = 0;
            do {
                uint32_t card_id = GAME_VAR(uint16_t, hand_card) & 0xfff;
                if ((uint16_t)CALL(Card_Level, card_id) <= 4 &&
                    CALL(Summon_CheckNormal, me, card_id) != 0) {
                    uint32_t kind = CALL(Card_Kind, card_id);
                    if (CALL(Cpu_ShouldKeep, me, keep_level, kind) == 0) return (int32_t)i;
                }
                hand_card += 4;
                i++;
            } while ((int32_t)i < (int32_t)GAME_VAR(uint8_t, ADDR(Player_HandCount) + hand_offset));
        }
    }
    return -1;
}
