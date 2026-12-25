/* How the computer judges monsters and the table */
#include "../types/duel.h"

/* a face-down monster counts as 1000, or 1900 above level 4 */
GAME_FN(0x5addc0, CDECLCALL, void, Cpu_GuessStats, (uint32_t player, int32_t idx, uint8_t *out)) {
    Place *place = PLACE_OF(player, idx);
    if (place->face_up) {
        CALL(Monster_CalcStats, player, idx, out);
        return;
    }
    uint16_t level = (uint16_t)CALL(Card_Level, place->card.id);
    uint32_t guess = level <= 4 ? 1000 : 0x76c;
    *(uint32_t *)(out + 4) = guess;
    *(uint32_t *)(out + 8) = guess;
    *(uint16_t *)(out + 2) = 0;
    *(uint16_t *)(out + 0) = 0;
}

/* how strong the best monster it may attack with is, by its guess */
GAME_FN(0x5ade40, CDECLCALL, int32_t, Cpu_GetBestAttack, (uint32_t side, int32_t skip)) {
    uint32_t stats[3];
    int32_t best = -1;
    for (int32_t place = 0; place < 5; place++) {
        if (place == skip) continue;
        Place *spot = PLACE_OF(side, place);
        if (spot->card.id == 0) continue;
        if (CALL(Monster_MayAttack, side, place, 1) == 0) continue;
        CALL(Cpu_GuessStats, side, place, stats);
        if ((int32_t)stats[1] > best) best = (int32_t)stats[1];
    }
    return best;
}

/* 1 defense, 0 attack, -1 doesn't matter */
GAME_FN(0x5adec0, CDECLCALL, uint32_t, Cpu_PickPosition, (uint32_t player, uint32_t place)) {
    uint32_t side = player & 1;
    Place *spot = PLACE_OF(player, place);
    uint32_t id = spot->card.id;
    uint16_t *flags = &spot->flags;
    uint32_t stats[3];
    uint32_t kind = CALL(Card_Kind, id) & 0xffff;

    if (kind <= KIND_ANCIENT_LAMP) {
        if (kind == KIND_ANCIENT_LAMP || kind == KIND_BLAST_SPHERE || kind == KIND_KISEITAI) {
            if ((*(uint8_t *)flags & 2) == 0)
                return 1;
        }
    } else if (kind == KIND_DANCING_FAIRY) {
        if (*(uint8_t *)flags & 2) {
            if (CALL(Field_CountMonsters, 1 - player) == 0) {
                if ((int32_t)CALL(Field_CountMonsters, player) > 1)
                    return 1;
            }
        }
    } else if (kind == KIND_VANITYS_FIEND) {
        if ((*(uint8_t *)flags & 2) == 0) {
            uint32_t theirs_only = 0;
            uint32_t other = ((uint32_t)-1 - player) & 1;
            for (int i = 0; i < 5; i++) {
                Place *theirs = &PLAYERS[other].places[i];
                if (theirs->card.id != 0 && theirs->special_summoned) theirs_only = 1;
            }
            if (theirs_only) {
                for (int i = 0; i < 5; i++) {
                    Place *mine = &PLAYERS[side].places[i];
                    if (mine->card.id != 0 && mine->special_summoned) theirs_only = 0;
                }
                if (theirs_only)
                    return 0;
            }
        }
    }
    if (CALL(Card_HasFlipEffect, id, 0xffffffff) != 0 && (*(uint8_t *)flags & 2) == 0)
        return 1;

    /* a face-down monster is turned up for a moment to work out its stats */
    uint16_t before = *flags;
    if (before & 2) {
        CALL(Monster_CalcStats, player, place, stats);
    } else {
        *flags = before | 2;
        CALL(Monster_CalcStats, player, place, stats);
        *flags &= 0xfffd;
    }
    return CALL(Cpu_JudgePosition, player, stats[1], stats[2]);
}

GAME_FN(0x5ae0a0, CDECLCALL, int32_t, Cpu_JudgePosition, (uint32_t p1, int32_t p2, int32_t p3)) {
    int32_t opp = (int32_t)(1 - p1);
    int32_t a = (int32_t)CALL(Cpu_GetBestAttack, opp, 0xffffffff);
    int32_t b = (int32_t)CALL(Cpu_GetBestStat, p1, p1, 0xffffffff, 1, 0);
    int32_t c = (int32_t)CALL(Cpu_GetBestStat, p1, p1, 0xffffffff, 0, 1);
    int32_t r = (int32_t)CALL(Field_CountMonsters, opp);
    if (r == 0) {
        int32_t v = (int32_t)CALL(Cpu_SumAttack, p1, p1);
        uint32_t idx = (0xffffffffu - p1) & 1;
        uint32_t lim = GAME_VAR(uint16_t, ADDR(Player_LifePoints) + idx * 0xd44);
        if ((int32_t)lim <= v) {
            return p2 == 0 ? 1 : 0;
        }
    }
    if (p2 == 0) {
        return 1;
    }
    if (CALL(Field_CountActive, p1, 0x590) != 0) {
        return 0;
    }
    if (a - p2 >= 1000) {
        return 1;
    }
    if (p2 < p3) {
        int32_t m;
        if (p2 >= a && p2 >= 0x6a4) {
            return 0;
        }
        m = (b > c) ? b : c;
        if (p3 >= m && p3 > 0x5dc) {
            return 1;
        }
        if (CALL(Field_CountMonstersIf, opp, 1, 0) != 0 && p2 >= a) {
            return 0;
        }
    } else {
        if (p2 >= a) {
            return 0;
        }
        if (a - p2 <= 0x12c && GAME_VAR(uint16_t, ADDR(Player_LifePoints) + (p1 & 1) * 0xd44) > 0x12c) {
            return 0;
        }
    }
    return (p2 + 0x12c >= a) ? -1 : 1;
}

/* whether the computer would rather set this card face down than summon it face up */
GAME_FN(0x5ae220, CDECLCALL, uint32_t, Cpu_LikesFaceDown, (uint32_t card)) {
    if (CALL(Card_HasFlipEffect, card, 0xffffffff) != 0) {
        return 1;
    }
    uint16_t kind = CALL(Card_Kind, card) & 0xffff;
    if (kind > KIND_ANCIENT_LAMP) {
        return kind == KIND_RARE_METAL_DRAGON;
    }
    return kind == KIND_ANCIENT_LAMP || kind == KIND_BLAST_SPHERE || kind == KIND_KISEITAI;
}

/* picks where to summon a monster: 0 face up in attack position, 1 set, or the caller's fallback */
GAME_FN(0x5ae270, CDECLCALL, int32_t, Cpu_PickSummonPosition, (uint32_t player, uint32_t card, int32_t may_set, int32_t fallback)) {
    int32_t face_down_possible = 1;
    if ((int32_t)CALL(Field_CountActiveBoth, KIND_LIGHT_OF_INTERVENTION) <= 0) {
        face_down_possible = may_set;
    }
    uint16_t kind = CALL(Card_Kind, card) & 0xffff;
    switch (kind) {
    case KIND_COPYCAT: case KIND_RELINQUISHED: case KIND_DARK_MAGICIAN_KNIGHT: case KIND_TIME_WIZARD:
    case KIND_DREAM_CLOWN: case KIND_CANNON_SOLDIER: case KIND_SENJU_OF_THE_THOUSAND_HANDS:
    case KIND_SONIC_BIRD: case KIND_BERFOMET: case KIND_BLIZZARD_DRAGON: case KIND_SLATE_WARRIOR:
    case KIND_THOUSAND_EYES_RESTRICT: case KIND_RAPID_FIRE_MAGICIAN: case KIND_BREAKER_THE_MAGICAL_WARRIOR:
        if (face_down_possible == 0) {
            return 0;
        }
        break;
    case KIND_THE_LEGENDARY_FISHERMAN: case KIND_DIVINE_DRAGON_AQUABIZARRE:
        if (face_down_possible == 0) {
            if (CALL(Terrain_Is, KIND_UMI) != 0) {
                return 0;
            }
            if (CALL(Cpu_LikesFaceDown, card) != 0) {
                return 1;
            }
        }
        break;
    default:
        if (face_down_possible == 0 && CALL(Cpu_LikesFaceDown, card) != 0) {
            return 1;
        }
        break;
    }
    uint32_t defense = CALL(Card_Defense, card) & 0xffff;
    uint32_t attack = CALL(Card_Attack, card) & 0xffff;
    int32_t position = (int32_t)CALL(Cpu_JudgePosition, player, attack, defense);
    if (position == -1) {
        position = fallback;
    }
    return position;
}

/* every Chain Energy on the table costs 500 life points per turn */
GAME_FN(0x5ae390, CDECLCALL, uint32_t, Cpu_CanAffordChainEnergy, (uint32_t side)) {
    int32_t cost = (int32_t)CALL(Field_CountActiveBoth, KIND_CHAIN_ENERGY) * 500;
    return PLAYER_OF(side)->life > cost;
}

/* 2 when its best attack wins, -2 when it's behind, else 0 */
GAME_FN(0x5afe90, CDECLCALL, uint32_t, Cpu_CompareFields, (int32_t best_attack)) {
    int32_t player = best_attack;
    int32_t their_defense, own_attack, own_defense;
    int32_t m;
    CALL(Field_GetBestStats, 1 - player, &best_attack, &their_defense, 1);
    CALL(Field_GetBestStats, player, &own_attack, &own_defense, 0);
    if (their_defense < best_attack) {
        their_defense = best_attack;
    }
    if (own_attack > their_defense) {
        return 2;
    }
    m = (own_attack > own_defense) ? own_attack : own_defense;
    return (uint32_t)(((best_attack <= m) ? 1 : 0) - 1) & 0xfffffffeu;
}

/* the best attack and defense among the player's monsters; face-down ones too when skipBusy is 0 */
GAME_FN(0x5aff10, CDECLCALL, void, Field_GetBestStats, (uint32_t player, int32_t *outAttack, int32_t *outDefense, int32_t skipBusy)) {
    int32_t stats[3];

    *outDefense = 0;
    *outAttack = 0;
    uint8_t *flags = (uint8_t *)(ADDR(Place_Flags) + (player & 1) * 0xd44);
    for (int32_t place = 0; place < 5; place++, flags += 0x90) {
        if ((FIELD(uint32_t, flags, -6) & 0xfff) != 0) {
            if ((FIELD(uint16_t, flags, 0) & 2) != 0) {
                CALL(Monster_CalcStats, player, place, stats);
            } else {
                if (skipBusy != 0)
                    continue;
                FIELD(uint16_t, flags, 0) = (uint16_t)(FIELD(uint16_t, flags, 0) | 2);
                CALL(Monster_CalcStats, player, place, stats);
                FIELD(uint16_t, flags, 0) = (uint16_t)(FIELD(uint16_t, flags, 0) & 0xfffd);
            }
            int32_t best = *outAttack;
            if (!(best > stats[1]))
                best = stats[1];
            *outAttack = best;
            best = *outDefense;
            if (!(best > stats[2]))
                best = stats[2];
            *outDefense = best;
        }
    }
}

/* the best stat of the owner's monsters, guessed for the ones the viewer can't see */
GAME_FN(0x5affd0, CDECLCALL, int32_t, Cpu_GetBestStat, (uint32_t viewer, uint32_t owner, int32_t skipPlace, int32_t useAttack, int32_t useDefense)) {
    int32_t stats[3];
    int32_t best = -1;

    for (int32_t place = 0; place < 5; place++) {
        if (place == skipPlace || !PLACE_OF(owner, place)->card.id) continue;
        if (viewer == owner) {
            CALL(Monster_CalcStatsTurnedUp, owner, place, stats);
        } else {
            CALL(Cpu_GuessStats, owner, place, stats);
        }
        int32_t stat = 0;
        if (useAttack && stats[1] >= 0) stat = stats[1];
        if (useDefense && stat <= stats[2]) stat = stats[2];
        if (stat > best) best = stat;
    }
    return best;
}

/* out-parameter struct filled by Monster_CalcStatsTurnedUp / Cpu_GuessStats */
typedef struct SlotInfo SlotInfo;

struct SlotInfo {
    uint32_t f0;      /* 0x00 */
    int32_t attack;   /* 0x04 */
    int32_t defense;  /* 0x08 */
};
_Static_assert(sizeof(SlotInfo) == 12, "SlotInfo");

/* the monster with the best stats, skipping one place; the real stats are only
 * known when the asking player is the owner, otherwise they are guessed */
GAME_FN(0x5b0090, CDECLCALL, int32_t, Cpu_PickBestMonster, (uint32_t viewer, uint32_t player, int32_t skip_place, int32_t want_attack, int32_t want_defense)) {
    int32_t best_place = -1;
    int32_t best_score = -1;
    for (int32_t i = 0; i < 5; i++) {
        SlotInfo stats;
        int32_t score;
        if (i == skip_place) continue;
        if (PLACE_OF(player, i)->card.id == 0) continue;
        if (viewer == player)
            CALL(Monster_CalcStatsTurnedUp, player, i, &stats);
        else
            CALL(Cpu_GuessStats, player, i, &stats);
        score = 0;
        if (want_attack != 0 && stats.attack >= 0) score = stats.attack;
        if (want_defense != 0 && score <= stats.defense) score = stats.defense;
        if (score > best_score) {
            best_score = score;
            best_place = i;
        }
    }
    return best_place;
}

/* the strongest face-up monster the equip card may be put on */
GAME_FN(0x5b0150, CDECLCALL, int32_t, Cpu_PickEquipTarget, (Effect *effect, uint32_t player, int32_t skip_place, int32_t fallback)) {
    uint8_t *cards = (uint8_t *)ADDR(Place_Card);
    int32_t best_score = -1;
    int32_t best_place = -1;
    int32_t place;
    uint32_t offset;

    for (place = 0, offset = 0; offset < 5 * sizeof(Place); offset += sizeof(Place), place++) {
        Place *spot;
        int32_t score;
        uint32_t kind;

        if (place == skip_place) continue;
        spot = (Place *)(cards + offset + (player & 1) * sizeof(Player));
        if (spot->card.id == 0) continue;
        if (!spot->face_up) continue;
        if (CALL(Target_Equip, effect, ((place & 0xff) << 8) | (player & 0xff)) == 0) continue;
        score = (int32_t)CALL(Monster_Attack, player, place);
        if (CALL(Place_HasMark, player, place, KIND_CHANGE_OF_HEART) != 0) continue;
        if (CALL(Monster_MayAttack, player, place, 1) == 0) continue;
        kind = CALL(Card_Kind, spot->card.id) & 0xffff;
        if ((int32_t)kind > KIND_MAHA_VAILO) {
            if (kind == KIND_GEARFRIED_THE_IRON_KNIGHT) score = -1;    /* it destroys the card given to it */
        } else if (kind == KIND_MAHA_VAILO) {
            score += 500;
        } else if (kind == KIND_RED_EYES_B_DRAGON || kind == KIND_ZOA) {
            /* Metalmorph on one of them is worth taking at once */
            if ((CALL(Card_Kind, effect->id) & 0xffff) == KIND_METALMORPH) return place;
        }
        if (best_score < score) {
            best_score = score;
            best_place = place;
        }
    }

    if (fallback != 0 && best_place == -1) {
        for (place = 0, offset = 0; offset < 5 * sizeof(Place); offset += sizeof(Place), place++) {
            Place *spot;

            if (place == skip_place) continue;
            spot = (Place *)(cards + offset + (player & 1) * sizeof(Player));
            if (spot->card.id == 0 || !spot->face_up) continue;
            if (CALL(Target_Equip, effect, ((place & 0xff) << 8) | (player & 0xff)) != 0) return place;
        }
    }
    return best_place;
}

/* the attack the player's monsters are believed to have together */
GAME_FN(0x5b0330, CDECLCALL, int32_t, Cpu_SumAttack, (uint32_t viewer, uint32_t player)) {
    int32_t sum = 0;
    for (uint32_t i = 0; i < 5; i++) {
        SlotInfo stats;
        if (viewer == player)
            CALL(Monster_CalcStatsTurnedUp, player, i, &stats);
        else
            CALL(Cpu_GuessStats, player, i, &stats);
        sum += stats.attack;
    }
    return sum;
}

GAME_FN(0x5b0380, CDECLCALL, uint32_t, Cpu_HasRoomForSpell, (uint32_t p, uint32_t id)) {
    uint32_t side = p & 1;
    if ((uint16_t)CALL(Card_SpellIcon, id) == 2) {
        uint32_t v = GAME_VAR(uint32_t, ADDR(FieldPlace_Card) + side * 3396) & 0xfff;
        return (uint16_t)v != (uint16_t)id;
    }
    {
        int32_t empty = 0;
        int32_t i;
        uint32_t addr = ADDR(SpellPlace_Card) + side * 3396;
        for (i = 5; i < 10; i++) {
            uint32_t v = GAME_VAR(uint32_t, addr) & 0xfff;
            if (v == (id & 0xffff)) {
                return 0;
            }
            if (v == 0) {
                empty++;
            }
            addr += 0x90;
        }
        return empty > 1;
    }
}

/* in a player's hand, limited cards first */
GAME_FN(0x5b0420, CDECLCALL, int32_t, Cpu_FindGoodCard, (uint32_t player))
{
    uint32_t side = player & 1u;
    uint32_t base = side * 0xd44u;
    const uint8_t *hand_count = (const uint8_t *)(ADDR(Player_HandCount) + base);
    const uint16_t *hand = (const uint16_t *)(ADDR(Player_Hand) + base);
    const uint16_t *kind;
    int32_t i;
    uint16_t word;
    int32_t limit;

    if (*hand_count != 0) {
        i = 0;
        do {
            word = hand[i * 2];
            limit = (int32_t)CALL(Card_GetLimit, word & 0xfffu);
            if (limit < 3)
                return i;
            i++;
        } while (i < (int32_t)*hand_count);
    }

    kind = (const uint16_t *)ADDR(Cpu_GoodCards);
    do {
        i = 0;
        if (*hand_count != 0) {
            do {
                word = hand[i * 2];
                if ((uint16_t)CALL(Card_Kind, word & 0xfffu) == *kind)
                    return i;
                i++;
            } while (i < (int32_t)*hand_count);
        }
        kind++;
    } while (kind < (const uint16_t *)0x5efb4e);

    return -1;
}

GAME_FN(0x5b04f0, CDECLCALL, int32_t, Cpu_PickOpponentsHandCard, (uint32_t player)) {
    uint32_t wanted = CALL(Cpu_FindGoodCard, 0x1u - player);
    if (wanted == 0xffffffffu) {
        uint32_t opponent = (0xffffffffu - player) & 1u;
        uint32_t n = *(uint8_t *)(ADDR(Player_HandCount) + opponent * 0x0d44u);
        return (int32_t)CALL(Rand_Range, n);
    }
    return (int32_t)wanted;
}

/* whether the player has a card of this kind in the deck, hand or graveyard */
GAME_FN(0x5b0540, CDECLCALL, uint32_t, Player_HasKindAnywhere, (uint32_t player, int32_t kind)) {
    if (CALL(Deck_CountKind, player, kind) != 0) {
        return 1;
    }
    if (CALL(Hand_CountKind, player, kind) != 0) {
        return 1;
    }
    if (CALL(Grave_CountKind, player, kind) != 0) {
        return 1;
    }
    return CALL(Deck_CountKind, player, kind) != 0;
}
