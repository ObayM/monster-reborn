/* Which spells and traps are worth using as an answer */
#include "../types/chain.h"

/* 1 when the player recorded in the argument isn't the one whose turn it is */
GAME_FN(0x5b1b50, CDECLCALL, uint32_t, Cpu_IsOpponentsTurn, (uint8_t *p))
{
    uint16_t field = *(uint16_t *)(p + 2);
    uint16_t phase = GAME_VAR(uint16_t, ADDR(Duel_Phase));
    return (field ^ phase) & 1;
}

/* 1 when the effect's amount reaches the other player's life, or beats the effect's own low word */
GAME_FN(0x5b1b70, CDECLCALL, uint32_t, Cpu_WantsLegendaryKnight, (uint8_t *p))
{
    uint32_t player = p[2] & 1;
    uint16_t amount = *(uint16_t *)(p + 0x12);
    uint16_t life = PLAYER_OF(1 - player)->life;

    if (amount >= life) return 1;
    return *(uint16_t *)(p + 0x10) >= amount;
}

/* 1 when the opponent has a face-up continuous or equip card */
GAME_FN(0x5b1bb0, CDECLCALL, uint32_t, Cpu_WantsCollectedPower, (uint8_t *p))
{
    for (uint32_t place = PLACE_SPELL; place < PLACE_FIELD; place++) {
        uint32_t opponent = 1 - (p[2] & 1);
        Place *there = PLACE_OF(opponent, place);
        uint32_t id = there->card.id;
        if (id && there->face_up && CALL(Card_IsLasting, opponent, place, id)) return 1;
    }
    return 0;
}

/* 1 when a monster destroyed in battle this turn is worth bringing back with Time Machine */
GAME_FN(0x5b1c30, CDECLCALL, uint32_t, Cpu_WantsTimeMachine, (uint8_t *p))
{
    for (uint32_t i = 0; i < CHAIN_STATE.trigger_count; i++) {
        if (CHAIN_STATE.trigger_kinds[i] != TRIGGER_DESTROYED_IN_BATTLE) continue;

        uint32_t loc = CALL(Card_FindLocation, CHAIN_STATE.trigger_places[i] & 0xff);
        if (loc == 0x1000) continue;

        Place *card = (Place *)CALL(Card_At, loc & 0xff, (loc >> 8) & 0xff, loc >> 16);

        if (((CHAIN_STATE.trigger_places[i] >> 8) & 1) == (p[2] & 1)) {
            if ((uint16_t)CALL(Card_Level, card->card.id) > 4) return 1;
        }

        uint16_t kind = (uint16_t)CALL(Card_Kind, card->card.id);
        if ((kind == KIND_SANGAN || kind == KIND_WITCH_OF_THE_BLACK_FOREST) && card->card.owner == (p[2] & 1))
            return 1;
    }
    return 0;
}

/* 1 when the opponent has a monster on the table */
GAME_FN(0x5b1d30, CDECLCALL, uint32_t, Cpu_WantsMichizure, (uint8_t *p))
{
    return (int32_t)CALL(Field_CountMonsters, 1 - (p[2] & 1)) > 0;
}

GAME_FN(0x5B1D60, CDECLCALL, uint32_t, Cpu_WantsEarthshaker, (uint8_t *param)) {
    uint32_t found = 0;
    uint32_t off = 0;
    uint8_t *base = (uint8_t *)&Place_Card;

    do {
        uint32_t bank = (param[2] & 1u) ? 0u : 0xd44u;
        uint32_t index = off + bank;
        uint32_t id = *(uint32_t *)(base + index) & 0xfffu;

        if (id != 0 && (*(uint8_t *)(base + index + 6) & 2u) != 0) {
            uint32_t first = CALL(Card_Attribute, id) & 0xffffu;
            if (first != found) {
                uint32_t second = CALL(Card_Attribute, id);
                if ((second & 0xffffu) < 7u) {
                    if (found != 0) {
                        return 1;
                    }
                    found = CALL(Card_Attribute, id) & 0xffffu;
                }
            }
        }

        off += 0x90;
    } while (off <= 0x240);

    return 0;
}

/* 1 unless the deck has no Rapid-Fire Magician to come and the 1500 taken would hurt too much */
GAME_FN(0x5b1e00, CDECLCALL, uint32_t, Cpu_WantsSebeksBlessing, (uint8_t *p))
{
    if ((int32_t)CALL(Cpu_CheckRapidFireMagician, p[2] & 1) < 2) {
        uint32_t player = p[2] & 1;
        if (PLAYER_OF(player)->life > 1000 && *(uint16_t *)(p + 0x10) < 1500) return 0;
    }
    return 1;
}

/* 1 in the opponent's draw phase when the field isn't winning but they have attack monsters */
GAME_FN(0x5b1e50, CDECLCALL, uint32_t, Cpu_WantsRegulationOfTribe, (uint8_t *p))
{
    uint8_t phase = Duel_Phase;
    uint32_t player = p[2] & 1;

    if ((phase & 1) == 1 - player && (phase & 0xe) == 0) {
        if ((int32_t)CALL(Cpu_CompareFields, player) <= 0) {
            if (CALL(Field_CountMonstersIf, 1 - (p[2] & 1), 1, 1) != 0) return 1;
        }
    }
    return 0;
}

/* Blind Destruction is worth it when the other side has more monsters than we do */
GAME_FN(0x5b1eb0, CDECLCALL, uint32_t, Cpu_WantsBlindDestruction, (Effect *effect)) {
    uint32_t player = effect->player;
    uint32_t theirs = CALL(Field_CountMonsters, player ^ 1);
    uint32_t ours = CALL(Field_CountMonsters, player);
    return (uint32_t)((int32_t)theirs > (int32_t)ours);
}

/* Graverobber's Retribution, counting the other player's banished monsters */
GAME_FN(0x5b1ef0, CDECLCALL, uint32_t, Cpu_WantsGraverobbersRetribution, (Effect *effect)) {
    return CALL(Banished_CountMonsters, effect->player ^ 1, 1u);
}

/* Mystical Space Typhoon and Dust Tornado on cards set this turn, in the end phase */
GAME_FN(0x5b1f10, CDECLCALL, uint32_t, Cpu_WantsToHitNewCards, (Effect *effect)) {
    if (DUEL.phase.phase != PHASE_END) return 0;
    uint32_t player = effect->player ^ 1;
    for (uint32_t place = PLACE_SPELL; place <= PLACE_FIELD; place++) {
        Place *spot = PLACE_OF(player, place);
        if (spot->card.id != 0 && !spot->may_use) return 1;
    }
    return 0;
}

static uint16_t LookupLimit(uint32_t side) {
    return *(volatile uint16_t *)(ADDR(Player_LifePoints) + side * 0xd44u);
}

GAME_FN(0x5b1f70, CDECLCALL, uint32_t, Cpu_WantsRingOfDestruction, (uint32_t arg))
{
    uint8_t *obj = (uint8_t *)(uintptr_t)arg;
    int32_t value;   /* comes back in the argument slot */
    uint32_t other;
    uint32_t side;
    uint32_t limit_a;
    uint32_t limit_b;

    CALL(Field_GetBestStats,
               1u - (((volatile uint8_t *)obj)[2] & 1u),
               &arg,
               &other,
               1u);

    value = (int32_t)arg;
    if (value > -1) {
        side = ((volatile uint8_t *)obj)[2] & 1u;
        limit_a = LookupLimit(side);
        if (value < (int32_t)limit_a) {
            limit_b = LookupLimit(side ^ 1u);
            if (value >= (int32_t)limit_b) {
                return 1u;
            }
            if (value >= 0x5dc &&
                ((int32_t)limit_b - value) < (int32_t)limit_a) {
                return 1u;
            }
        }
    }

    side = ((volatile uint8_t *)obj)[2] & 1u;
    CALL(Field_GetBestStats,
               side,
               &arg,
               &other,
               1u);

    value = (int32_t)arg;
    if (value > -1) {
        side = ((volatile uint8_t *)obj)[2] & 1u;
        limit_a = LookupLimit(side);
        if (value < (int32_t)limit_a) {
            limit_b = LookupLimit(side ^ 1u);
            if (value >= (int32_t)limit_b) {
                return 1u;
            }
        }
    }

    return 0u;
}

/* Just Desserts, 500 life points per monster of the other player */
GAME_FN(0x5b2090, CDECLCALL, uint32_t, Cpu_WantsJustDesserts, (Effect *effect)) {
    uint32_t player = effect->player;
    uint32_t count = CALL(Field_CountMonsters, player ^ 1);
    if ((int32_t)(count * 500) >= (int32_t)PLAYERS[player ^ 1].life) return 1;
    count = CALL(Field_CountMonsters, player ^ 1);
    return (int32_t)count > 1;
}

/* Gift of Mystical Elf, with three or more monsters on the table and a Rapid-Fire Magician of ours */
GAME_FN(0x5b2110, CDECLCALL, uint32_t, Cpu_WantsGiftOfMysticalElf, (Effect *effect)) {
    uint32_t theirs = CALL(Field_CountMonstersIf, effect->player ^ 1, 0, 0);
    uint32_t ours = CALL(Field_CountMonstersIf, effect->player, 0, 0);
    if ((int32_t)(theirs + ours) > 2) return CALL(Cpu_CheckRapidFireMagician, effect->player);
    return 0;
}

GAME_FN(0x5b2160, CDECLCALL, uint32_t, Cpu_WantsCeasefire, (uint8_t *param_1)) {
    uint32_t count = 0;

    for (uint32_t i = 0; i < 2; i++) {
        uint32_t base = ADDR(Place_Card) + (i & 1u) * 0xd44u;
        for (uint32_t j = 0; j < 5; j++) {
            uint32_t v = *(const uint32_t *)(base + j * 0x90u);
            uint32_t card = v & 0xfffu;
            if (card != 0) {
                if (CALL(Card_IsEffectMonster, card) != 0) {
                    count++;
                }
            }
        }
    }

    uint32_t sel = (uint32_t)(param_1[2] & 1u);
    uint32_t other = (-1u - sel) & 1u;
    uint32_t limit = *(const uint16_t *)(ADDR(Player_LifePoints) + other * 0xd44u);

    if ((int32_t)limit <= (int32_t)(count * 500u)) {
        return 1;
    }

    uint32_t count2 = 0;
    for (uint32_t esi = 0; esi < 0x2d0u; esi += 0x90u) {
        uint32_t b = (uint32_t)(param_1[2] & 1u);
        uint32_t o = (-1u - b) & 1u;

        uint32_t off1 = esi + o * 0xd44u;
        if ((*(const uint32_t *)(ADDR(Place_Card) + off1) & 0xfffu) != 0 &&
            (*(const uint8_t *)(ADDR(Place_Flags) + off1) & 2u) == 0) {
            count2++;
        }

        uint32_t off2 = esi + b * 0xd44u;
        if ((*(const uint32_t *)(ADDR(Place_Card) + off2) & 0xfffu) != 0 &&
            (*(const uint8_t *)(ADDR(Place_Flags) + off2) & 2u) == 0) {
            uint32_t card = *(const uint16_t *)(ADDR(Place_Card) + off2) & 0xfffu;
            if (CALL(Card_HasFlipEffect, card, 0xffffffffu) != 0) {
                return 0;
            }
        }
    }

    return count2 > 0;
}

// whether the computer wants Aqua Chorus: it has a face up monster and another one with the same name
GAME_FN(0x5b22a0, CDECLCALL, uint32_t, Cpu_WantsAquaChorus, (Effect *effect)) {
    uint32_t offset = 0;
    uint32_t place = 0;

    do {
        uint32_t player = FIELD(uint8_t, effect, 2) & 1;
        uint32_t table_offset = offset + player * 0xd44;

        if ((*(uint32_t *)((uint8_t *)ADDR(Place_Card) + table_offset) & 0xfff) != 0 &&
            (*(uint8_t *)((uint8_t *)ADDR(Place_Flags) + table_offset) & 2) != 0) {
            int32_t same_name_count = (int32_t)CALL(Field_CountSameName, player, place);
            if (same_name_count > 0)
                return 1;
        }

        offset += 0x90;
        place++;
    } while (offset < 0x2d0);

    return 0;
}

// whether the computer wants Chain Destruction: the other player summoned
// a monster it still has copies of in its deck and that has 2000 attack or less
GAME_FN(0x5b2310, CDECLCALL, uint32_t, Cpu_WantsChainDestruction, (Effect *effect)) {
    if (CHAIN_STATE.trigger_count == 0)
        return 0;

    for (uint32_t i = 0; i < CHAIN_STATE.trigger_count; i++) {
        uint32_t kind = CHAIN_STATE.trigger_kinds[i];
        if (kind < TRIGGER_NORMAL_SUMMON || kind > TRIGGER_SPECIAL_SUMMON)
            continue;

        uint32_t spot = (uint32_t)CHAIN_STATE.trigger_places[i];
        uint32_t player = (spot >> 8) & 1;
        if (player == effect->player)
            continue;
        uint32_t place = (spot >> 9) & 0xf;

        Place *summoned = PLACE_OF(player, place);
        if (!summoned->face_up)
            continue;
        if (!CALL(Place_CanBeTargeted, player, place))
            continue;
        if ((int32_t)CALL(Monster_Attack, player, place) > 2000)
            continue;

        uint32_t card_kind = CALL(Card_Kind, summoned->card.id);
        if (CALL(Deck_CountKind, player, card_kind) != 0)
            return 1;
    }
    return 0;
}

// whether the computer wants Torrential Tribute: the other player summoned and the computer's field is not weaker
GAME_FN(0x5b2450, CDECLCALL, uint32_t, Cpu_WantsTorrentialTribute, (Effect *effect)) {
    uint32_t count = CHAIN_STATE.trigger_count;

    for (uint32_t i = 0; i < count; i++) {
        uint32_t kind = CHAIN_STATE.trigger_kinds[i];
        if (kind < TRIGGER_NORMAL_SUMMON || kind > TRIGGER_SPECIAL_SUMMON)
            continue;
        if (effect->player == ((uint32_t)CHAIN_STATE.trigger_places[i] >> 8 & 1))
            return 0;
    }

    return (int32_t)CALL(Cpu_CompareFields, effect->player) < 0;
}

GAME_FN(0x5b24c0, CDECLCALL, uint32_t, Cpu_WantsTwoProngedAttack, (uint32_t plan)) {
    uint32_t best = 0;

    for (uint32_t place = 0; place < 5; place++) {
        uint32_t attack = CALL(Monster_Attack, FIELD(uint8_t, plan, 2) & 1, place);
        if ((int32_t)best <= (int32_t)attack)
            best = CALL(Monster_Attack, FIELD(uint8_t, plan, 2) & 1, place);
        uint32_t defense = CALL(Monster_Defense, FIELD(uint8_t, plan, 2) & 1, place);
        if ((int32_t)best <= (int32_t)defense)
            best = CALL(Monster_Defense, FIELD(uint8_t, plan, 2) & 1, place);
    }

    for (uint32_t place = 0; place < 5; place++) {
        uint32_t player = FIELD(uint8_t, plan, 2) & 1;
        if (PLACE_OF(1 - player, place)->face_up) {
            uint32_t attack = CALL(Monster_Attack, 1 - player, place);
            if ((int32_t)attack > (int32_t)best)
                return 1;
        }
    }
    return 0;
}

GAME_FN(0x5b2580, CDECLCALL, uint32_t, Cpu_WantsSkullLair, (uint8_t *param_1)) {
    uint8_t *tbl = (uint8_t *)&GAME_VAR(uint8_t, ADDR(Place_Card));
    int32_t *threshold_slot = (int32_t *)((uint8_t *)guest_frame() + 0x10);

    int32_t threshold = (int32_t)CALL(Grave_CountMonsters, (uint32_t)(param_1[2] & 1));
    *threshold_slot = threshold;
    if (threshold == 0) {
        return 0;
    }

    for (int32_t i = 0; i < 0x2d0; i += 0x90) {
        uint32_t c = param_1[2] & 1;
        uint32_t index = (uint32_t)i + (1u - c) * 0xd44u;

        uint16_t code = *(uint16_t *)(tbl + index) & 0x0fffu;
        uint8_t flags = *(uint8_t *)(tbl + index + 6);

        if ((flags & 2) != 0 && code != 0) {
            uint32_t r = CALL(Card_Level, (uint32_t)code);
            if ((uint16_t)r != 0) {
                r = CALL(Card_Level, (uint32_t)code);
                if ((int32_t)(r & 0xffffu) <= *threshold_slot) {
                    return 1;
                }
            }
        }
    }

    return 0;
}

GAME_FN(0x5b2620, CDECLCALL, uint32_t, Cpu_IsOwnTurn, (uint8_t *p)) {
    uint32_t whose_turn = DUEL.phase.player;
    uint32_t flag = FIELD(uint16_t, p, 2) & 1;
    return whose_turn ^ (flag ^ 1);
}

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

static uint8_t LookupBit(uint32_t player, uint32_t slot) {
    return ((const uint8_t *)&Place_Flags)[slot * 0x90 + player * 0xd44];
}

static uint32_t PositiveNeg(uint32_t x) {
    uint32_t y = 0u - x;
    return (y & 0x80000000u) ? 0u : y;
}

static uint32_t PositiveSelf(uint32_t x) {
    return (x & 0x80000000u) ? 0u : x;
}

/* cards that change attack or defense, only when that turns the battle around */
GAME_FN(0x5b2e60, CDECLCALL, uint32_t, Cpu_WantsBattleBoost, (uint8_t *param)) {
    uint16_t flags = FIELD(uint16_t, param, 2);
    if ((flags & 0x0fc0) != 0x04c0) {
        return 0;
    }

    uint32_t cardFlag = flags & 1u;
    uint32_t g = Battle_State & 0xffffu;
    uint32_t bit0 = g & 1u;
    uint32_t bit1 = (g >> 1) & 1u;
    uint32_t bits8 = (g >> 8) & 7u;
    uint32_t slot = (g >> 11) & 7u;

    uint32_t stack10 = 0;
    uint32_t uVar9 = 0;

    CALL(Monster_Attack, bit0, bits8);

    if (slot < 5) {
        uint8_t lk = LookupBit(bit1, slot);
        if (lk & 1) {
            CALL(Monster_Defense, bit1, slot);
        } else {
            CALL(Monster_Attack, bit1, slot);
        }
    }

    uint32_t id = CALL(Card_Kind, (uint32_t)FIELD(uint16_t, param, 0)) & 0xffffu;

    if (id > 0x43a) {
        if (id > 0x587) {
            if (id == 0x5fe) {
                uVar9 = CALL(Grave_CountMonsters, cardFlag);
            }
        } else if (id == 0x587) {
            uVar9 = 0xfffffd44u;
        } else if (id == 0x4b3) {
            uVar9 = 400u;
            stack10 = 400u;
        } else if (id == 0x4b4) {
            uVar9 = 0xfffffe70u;
            stack10 = 0xfffffe70u;
        }
    } else if (id == 0x43a) {
        stack10 = 0xfffffe0cu;
    } else if (id == 0x3f7) {
        uVar9 = 500u;
    } else if (id == 0x3f8) {
        stack10 = 500u;
    } else if (id == 0x433) {
        uVar9 = 700u;
    } else if (id == 0x434) {
        stack10 = 700u;
    }

    if (slot >= 5) {
        uint32_t sum = 0;
        for (uint32_t i = 0; i < 5; i++) {
            sum += CALL(Monster_CanAttack, bit0, i, 1);
        }
        if ((int32_t)sum <= 1) {
            return 0;
        }

        uint32_t id2 = CALL(Card_Kind, (uint32_t)FIELD(uint16_t, param, 0)) & 0xffffu;
        if (id2 == 0x4b3) {
            return ((FIELD(uint8_t, param, 2) & 1u) == bit0) ? 1u : 0u;
        }
        if (id2 == 0x4b4) {
            return ((FIELD(uint8_t, param, 2) & 1u) == bit1) ? 1u : 0u;
        }
        return 0;
    }

    if (bit0 == bit1) {
        return 0;
    }
    if ((stack10 | uVar9) == 0) {
        return 0;
    }

    if (cardFlag == bit1) {
        uint8_t lk = LookupBit(cardFlag, slot);
        int32_t first = (int32_t)CALL(Monster_Attack, 1u - cardFlag, bits8);
        int32_t second;
        uint32_t extra;

        if (lk & 1) {
            second = (int32_t)CALL(Monster_Defense, cardFlag, slot);
            extra = PositiveNeg(uVar9) + PositiveSelf(stack10);
        } else {
            second = (int32_t)CALL(Monster_Attack, cardFlag, slot);
            extra = PositiveNeg(uVar9) + PositiveSelf(uVar9);
        }

        uint32_t limit = (uint32_t)second + extra;
        if (first > second && first <= (int32_t)limit) {
            return 1;
        }
        return 0;
    } else {
        uint8_t lk = LookupBit(1u - cardFlag, slot);
        int32_t first = (int32_t)CALL(Monster_Attack, cardFlag, bits8);
        int32_t second;
        uint32_t extra;

        if (lk & 1) {
            second = (int32_t)CALL(Monster_Defense, 1u - cardFlag, slot);
            extra = PositiveNeg(stack10) + PositiveSelf(uVar9);
        } else {
            second = (int32_t)CALL(Monster_Attack, 1u - cardFlag, slot);
            extra = PositiveNeg(uVar9) + PositiveSelf(uVar9);
        }

        uint32_t limit = (uint32_t)second + extra;
        if (first <= second && first > (int32_t)limit) {
            return 1;
        }
        return 0;
    }
}

/* field, equip and continuous spells */
GAME_FN(0x5b3210, CDECLCALL, uint32_t, Cpu_WantsToHitPlayedSpell, (uint32_t card, uint32_t spell)) {
    if (spell != 0 && ((FIELD(uint8_t, card, 2) ^ FIELD(uint8_t, spell, 2)) & 1) != 0) {
        uint32_t icon = CALL(Card_SpellIcon, (spell & 0xffff0000) | FIELD(uint16_t, spell, 0)) & 0xffff;
        if (icon >= 2 && icon <= 4) {
            return 1;
        }
    }
    return 0;
}

/* takes the spell Magician of Faith is after */
GAME_FN(0x5b3250, CDECLCALL, uint32_t, Cpu_WantsGraverobberFirst, (const Effect *effect, const Effect *target)) {
    if (target == NULL) {
        return 0;
    }
    if (effect->player == target->player) {
        return 0;
    }
    if ((uint16_t)CALL(Card_Kind, target->id) != KIND_MAGICIAN_OF_FAITH) {
        return 0;
    }
    Cpu_GraverobberPick = target->targets[0] & 0xfff;
    return 1;
}

/* whether the computer would spend a negating card on the other player's effect */
GAME_FN(0x5b32a0, CDECLCALL, uint32_t, Cpu_WantsToNegate, (const uint8_t *mine, const uint8_t *effect)) {
    uint32_t kind;
    uint32_t player;
    uint32_t spot;
    uint32_t word;
    uint32_t target_kind;

    if (effect == NULL) {
        return 0;
    }
    /* only the other player's effects are worth stopping */
    if (((effect[2] ^ mine[2]) & 0x01) == 0) {
        return 0;
    }

    kind = CALL(Card_Kind, (uint32_t)*(const uint16_t *)effect) & 0xffff;

    if (kind > 0x40f) {
        if (kind > 0x46f) {
            if (kind != KIND_NOBLEMAN_OF_EXTERMINATION && kind != KIND_BAIT_DOLL) {
                return 1;
            }
        } else {
            if (kind < KIND_GUST && kind != KIND_MYSTICAL_SPACE_TYPHOON && kind != KIND_DUST_TORNADO) {
                return 1;
            }
        }
        goto check_target;
    }
    if (kind == KIND_RESTRUCTER_REVOLUTION) {
        goto life_is_low;
    }
    if (kind > 0x3ee) {
        if (kind != KIND_RAIMEI && kind != KIND_DE_SPELL) {
            return 1;
        }
        if (kind == KIND_RAIMEI) {
            goto life_is_low;
        }
        goto check_target;
    }
    if (kind == KIND_BLUE_MEDICINE) {
        return 0;
    }
    if (kind > 0x15a) {
        if (kind != KIND_REMOVE_TRAP) {
            return 1;
        }
        goto check_target;
    }
    if (kind >= KIND_SPARKS) {
        goto life_is_low;
    }
    if (kind < KIND_MOOYAN_CURRY) {
        return 1;
    }
    if (kind <= KIND_DIAN_KETO_THE_CURE_MASTER) {
        return 0;
    }
    return 1;

life_is_low:
    /* burn damage: stop it when the life points are down */
    player = mine[2] & 0x01;
    if (*(const uint16_t *)(ADDR(Player_LifePoints) + 3396u * player) <= 1000) {
        return 1;
    }
    return 0;

check_target:
    /* the removers: let them through when the card they would destroy is one of these */
    spot = CALL(Effect_GetTarget, (uint32_t)effect, 0);
    word = *(const uint16_t *)(ADDR(Place_Card) + 144u * ((spot >> 8) & 0xff) + 3396u * (spot & 1));
    target_kind = CALL(Card_Kind, word & 0xfff) & 0xffff;
    if (target_kind == KIND_BLACK_PENDANT || target_kind == KIND_MAGIC_JAMMER) {
        return 0;
    }
    return 1;
}

GAME_FN(0x5b3400, CDECLCALL, uint32_t, Cpu_WantsToNegateSpell, (const Effect *effect, const Effect *target)) {
    if (target == NULL) {
        return 0;
    }
    if ((uint16_t)CALL(Card_Type, target->id) != TYPE_SPELL) {
        return 0;
    }
    return CALL(Cpu_WantsToNegate, effect, target);
}

GAME_FN(0x5b3440, CDECLCALL, uint32_t, Cpu_WantsToNegateTrap, (const Effect *effect, const Effect *target)) {
    if (target == NULL) {
        return 0;
    }
    if ((uint16_t)CALL(Card_Type, target->id) != TYPE_TRAP) {
        return 0;
    }
    return CALL(Cpu_WantsToNegate, effect, target);
}
