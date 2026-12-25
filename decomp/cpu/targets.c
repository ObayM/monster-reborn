/* Targets for the computer's effects */
#include "../types/duel.h"

typedef struct {
    int32_t f0; /* 0x00 */
    int32_t f1; /* 0x04 */
    int32_t f2; /* 0x08 */
} EvalOut;
_Static_assert(offsetof(EvalOut, f0) == 0, "f0");
_Static_assert(offsetof(EvalOut, f1) == 4, "f1");
_Static_assert(offsetof(EvalOut, f2) == 8, "f2");

/* highest or lowest attack/defense, by the sign */
GAME_FN(0x5b3d80, CDECLCALL, int32_t, Cpu_PickTarget,
        (uint16_t *card, uint32_t player, int32_t attack, int32_t defense, int32_t skipPlace)) {
    int32_t effectIndex = (int32_t)CALL(Effect_Find, *card);
    int32_t bestValue = -1;
    int32_t bestPlace = -1;
    uint32_t bankWords = (player & 1u) * 849u; /* 0xd44 / 4 */
    uint32_t *cardWords = &Place_Card;
    uint32_t *targetFns = &Effect_TargetFn;

    for (int32_t offset = 0, place = 0; offset < 0x2d0; offset += 0x90, place++) {
        if (place == skipPlace) continue;

        uint32_t cardWord = cardWords[bankWords + (uint32_t)offset / 4u];
        if ((cardWord & 0xfff) == 0) continue;

        if (effectIndex >= 0) {
            uint32_t check = targetFns[(uint32_t)effectIndex * 6u];
            if (check != 0) {
                uint32_t spot = TABLE_SPOT(player & 0xff, place & 0xff);
                if (CALL_CDECL(check, card, spot) == 0) continue;
            }
        }

        EvalOut stats;
        CALL(Monster_CalcStats, player, place, &stats);

        int32_t value;
        if (attack != 0) {
            value = stats.f1;
            if (defense != 0) value = (stats.f2 < stats.f1) ? stats.f1 : stats.f2;
        } else {
            value = (defense != 0) ? stats.f2 : 0;
        }

        if (bestValue < 0) {
            bestValue = value;
            bestPlace = place;
        } else {
            int better = 0;
            if (attack > 0 && value > bestValue) better = 1;
            if (attack < 0 && value < bestValue) better = 1;
            if (defense > 0 && value > bestValue) better = 1;
            if (defense < 0 && value < bestValue) better = 1;
            if (better) {
                bestValue = value;
                bestPlace = place;
            }
        }
    }
    return bestPlace;
}

/* picks a random table place, on either side, that the effect may be used on */
GAME_FN(0x5b3ef0, CDECLCALL, uint32_t, Cpu_PickRandomTarget, (Effect *effect, uint32_t player)) {
    int32_t places[11];
    for (int32_t i = 0; i < 11; i++) places[i] = i;
    for (int32_t i = 10; i > 0; i--) {
        int32_t j = (int32_t)CALL(Rand_Range, i + 1);
        int32_t swap = places[i];
        places[i] = places[j];
        places[j] = swap;
    }

    for (uint32_t side = 0; side < 2; side++) {
        uint32_t who = player ^ side;
        for (int32_t i = 0; i < 11; i++) {
            if (CALL(Effect_IsTarget, effect, who, places[i]) != 0) {
                CALL(Effect_AddTarget, effect, who, places[i]);
                return 1;
            }
        }
    }
    return 0;
}

/* what Monster_CalcStats fills in */
typedef struct {
    int32_t unknown0, attack, defense;
} MonsterStats;

/* effect->player, read as the byte it is in */
#define EFFECT_SIDE(effect) (FIELD(uint8_t, effect, 2) & 1u)

static uint32_t Take(Effect *effect, uint32_t player, uint32_t place) {
    CALL(Effect_AddTarget, effect, player, place);
    return 1;
}

/* the place of the card being answered, from the effect's value: its byte 1 or 3, by whose it is */
static uint32_t AnsweredPlace(const Effect *effect, uint32_t player) {
    if (FIELD(uint8_t, effect, 0x10) == player)
        return FIELD(uint8_t, effect, 0x11);
    return FIELD(uint8_t, effect, 0x13);
}

GAME_FN(0x5b3fa0, CDECLCALL, uint32_t, Cpu_AskTarget, (Effect *effect, uint32_t unused, int32_t kind))
{
    uint32_t card_kind, who, first, best_attack;
    MonsterStats stats;

    (void)unused;
    effect->target_count = 0;
    if (CALL(Effect_CountTargets, effect) == 0)
        return 1;

    if (kind > KIND_REINFORCEMENTS) goto L460e;
    if (kind == KIND_REINFORCEMENTS) goto L441c;
    if (kind > KIND_BROTHERHOOD_OF_THE_FIRE_FIST_GORILLA) goto L435a;
    if (kind == KIND_BROTHERHOOD_OF_THE_FIRE_FIST_GORILLA) goto L415d;
    if (kind == KIND_CRASS_CLOWN) goto L40e0;
    if (kind != KIND_LEGENDARY_SWORD) goto L4316;

    /* KIND_LEGENDARY_SWORD: whose monsters to look at first */
    first = EFFECT_SIDE(effect);
    card_kind = CALL(Card_Kind, effect->id) & 0xffff;
    if (card_kind > KIND_THE_MASK_OF_REMNANTS) goto L407a;
    if (card_kind >= KIND_MASKED_BEAST_DES_GARDIUS) goto L4088;
    if (card_kind == KIND_MEGAMORPH) goto L403a;
    if (card_kind <= KIND_ROBBIN_GOBLIN) goto L4095;
    if (card_kind <= KIND_PARALYZING_POTION) goto L4088;
    goto L4095;

L403a:
    who = EFFECT_SIDE(effect);
    if (PLAYERS[who].life <= PLAYERS[1 - who].life)
        goto L4095;
    goto L408e;

L407a:
    if (card_kind == KIND_NIGHTMARE_WHEEL) goto L4088;
    if (card_kind != KIND_EKIBYO_DRAKMORD) goto L4095;
    goto L4088;

L4088:
    who = EFFECT_SIDE(effect);
L408e:
    first = 1 - who;

L4095:
    {
        int32_t place = CALL(Cpu_PickEquipTarget, effect, first, -1, 1);
        if (place >= 0)
            return Take(effect, first, place);
        place = CALL(Cpu_PickEquipTarget, effect, 1 - first, -1, 1);
        if (place >= 0)
            return Take(effect, 1 - first, place);
        goto L4316;
    }

L40e0:
    {
        int32_t place;
        if ((uint16_t)CALL(Card_Kind, effect->id) == KIND_SPELLBINDING_CIRCLE) {
            /* the other way round from AnsweredPlace */
            if (FIELD(uint8_t, effect, 0x10) == (EFFECT_SIDE(effect)))
                place = FIELD(uint8_t, effect, 0x13);
            else
                place = FIELD(uint8_t, effect, 0x11);
        } else {
            place = CALL(Cpu_PickTarget, effect, 1 - (EFFECT_SIDE(effect)), 1, 0, -1);
        }
        if (place > -1)
            return Take(effect, 1 - (EFFECT_SIDE(effect)), place);
        goto L4316;
    }

L415d:
    {
        /* first a spell that is on the chain, then a face up card, then a set one */
        for (uint32_t place = PLACE_SPELL; place <= PLACE_FIELD; place++) {
            Place *spot = &PLAYERS[1 - EFFECT_SIDE(effect)].places[place];
            if (spot->card.id == 0 || !spot->in_use)
                continue;
            uint32_t icon = CALL(Card_SpellIcon, spot->card.id) & 0xffff;
            if ((int32_t)icon < 2 || (int32_t)icon > 4)
                continue;
            if (CALL(Effect_IsTarget, effect, 1 - EFFECT_SIDE(effect), place))
                return Take(effect, 1 - EFFECT_SIDE(effect), place);
        }
        for (uint32_t place = PLACE_SPELL; place <= PLACE_FIELD; place++) {
            uint32_t player = 1 - EFFECT_SIDE(effect);
            Place *spot = &PLAYERS[player].places[place];
            if (spot->card.id == 0 || !spot->face_up || spot->in_use)
                continue;
            if (CALL(Effect_IsTarget, effect, player, place))
                return Take(effect, 1 - EFFECT_SIDE(effect), place);
        }
        for (uint32_t place = PLACE_SPELL; place <= PLACE_FIELD; place++) {
            Place *spot = &PLAYERS[1 - EFFECT_SIDE(effect)].places[place];
            if (spot->card.id == 0 || spot->face_up)
                continue;
            if (spot->may_use && (int32_t)CALL(Card_SpellSpeed, spot->card.id) >= 2)
                continue;
            if (CALL(Effect_IsTarget, effect, 1 - EFFECT_SIDE(effect), place))
                return Take(effect, 1 - EFFECT_SIDE(effect), place);
        }
        goto L4316;
    }

L435a:
    if (kind == KIND_OLD_VINDICTIVE_MAGICIAN) goto L43c2;
    if (kind != KIND_RING_OF_DESTRUCTION) goto L4316;
    {
        uint32_t side = 1 - effect->player;
        int32_t place = CALL(Cpu_PickTarget, effect, side, 1, 0, -1);
        if (place < 0) {
            side = 1 - side;
            place = CALL(Cpu_PickTarget, effect, side, 1, 0, -1);
            if (place < 0) goto L4316;
        }
        CALL(Effect_AddTarget, effect, side, place);
        return 1;
    }

L43c2:
    {
        uint32_t side = 1 - effect->player;
        int32_t place = CALL(Cpu_PickTarget, effect, side, 1, 1, -1);
        if (place < 0) {
            side = 1 - side;
            place = CALL(Cpu_PickTarget, effect, side, -1, -1, -1);
            if (place < 0) goto L4316;
        }
        CALL(Effect_AddTarget, effect, side, place);
        return 1;
    }

L441c:
    card_kind = CALL(Card_Kind, effect->id) & 0xffff;
    if (card_kind > 0x434) goto L44d9;
    if (card_kind == 0x434) goto L4456;
    if (card_kind == 0x3f7) goto L44ef;
    if (card_kind == 0x3f8) goto L4456;
    if (card_kind == 0x433) goto L44ef;
    goto L4316;

L44d9:
    if (card_kind == 0x43a) goto L4582;
    if (card_kind != 0x5fe) goto L4316;
    goto L44ef;

L44ef:
    {
        uint32_t player = EFFECT_SIDE(effect);
        uint32_t place = AnsweredPlace(effect, player);
        if (!PLAYERS[player].places[place].defense && CALL(Effect_IsTarget, effect, player, place))
            return Take(effect, EFFECT_SIDE(effect), place);
        goto L456a;
    }

L4456:
    {
        uint32_t player = EFFECT_SIDE(effect);
        uint32_t place = AnsweredPlace(effect, player);
        if (PLAYERS[player].places[place].defense && CALL(Effect_IsTarget, effect, player, place))
            return Take(effect, EFFECT_SIDE(effect), place);
        goto L456a;
    }

L456a:
    return CALL(Cpu_PickRandomTarget, effect, EFFECT_SIDE(effect));

L4582:
    {
        uint32_t player = 1 - (EFFECT_SIDE(effect));
        uint32_t place = AnsweredPlace(effect, player);
        if (PLAYERS[player].places[place].defense && CALL(Effect_IsTarget, effect, player, place))
            return Take(effect, 1 - (EFFECT_SIDE(effect)), place);
        goto L4316;
    }

L460e:
    if (kind > KIND_COPYCAT) goto L480a;
    if (kind == KIND_COPYCAT) goto L4742;
    if (kind == KIND_ENEMY_CONTROLLER) goto L4647;
    if (kind != KIND_DARKNESS_APPROACHES) goto L4316;
    return CALL(Cpu_PickRandomTarget, effect, effect->player);

L4647:
    best_attack = 0;
    for (uint32_t place = PLACE_MONSTER; place < 5; place++) {
        Place *spot = &PLAYERS[EFFECT_SIDE(effect)].places[place];
        if (spot->card.id != 0 && !spot->defense
            && (int32_t)best_attack <= (int32_t)CALL(Monster_Attack, EFFECT_SIDE(effect), place))
            best_attack = CALL(Monster_Attack, EFFECT_SIDE(effect), place);
    }

    if (best_attack == 0) {
        uint32_t owner = EFFECT_SIDE(effect);
        best_attack = CALL(Cpu_GetBestStat, owner, owner, -1, 1, 0);
    }
    effect->target_count = 0;
    for (uint32_t place = PLACE_MONSTER; place < 5; place++) {
        if (!CALL(Effect_IsTarget, effect, 1 - EFFECT_SIDE(effect), place))
            continue;
        CALL(Monster_CalcStats, 1 - EFFECT_SIDE(effect), place, &stats);
        if ((int32_t)stats.attack >= (int32_t)best_attack && stats.defense < (int32_t)best_attack)
            return Take(effect, 1 - EFFECT_SIDE(effect), place);
    }
    goto L4316;

L4742:
    {
        int32_t best = -1;
        int32_t best_place = -1;
        for (uint32_t place = PLACE_MONSTER; place < 5; place++) {
            uint32_t player = 1 - EFFECT_SIDE(effect);
            uint32_t card = PLAYERS[player].places[place].card.id;
            if (card != 0 && CALL(Effect_IsTarget, effect, player, place)
                && (int32_t)(CALL(Card_Attack, card) & 0xffff) > best) {
                best = CALL(Card_Attack, card) & 0xffff;
                best_place = place;
            }
        }
        if (best_place <= -1)
            goto L4316;
        return Take(effect, 1 - EFFECT_SIDE(effect), best_place);
    }

L480a:
    if (kind != KIND_DARK_SPIRIT_OF_THE_SILENT) goto L4316;
    {
        int32_t place = CALL(Cpu_PickTarget, effect, 1 - effect->player, -1, 1, -1);
        if (place >= 0)
            return Take(effect, 1 - effect->player, place);
        goto L4316;
    }

L4316:
    return CALL(Cpu_PickRandomTarget, effect, 1 - effect->player);
}
