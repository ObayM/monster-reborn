#include "../types/cursor.h"

/* the higher of a card's attack and defense */
static uint32_t best_stat(uint32_t card)
{
    uint32_t defense = CALL(Card_Defense, card) & 0xffff;
    uint32_t attack = CALL(Card_Attack, card) & 0xffff;
    if ((uint16_t)attack > (uint16_t)defense) return CALL(Card_Attack, card) & 0xffff;
    return CALL(Card_Defense, card) & 0xffff;
}

/* the same, asked the other way round */
static uint32_t best_stat_to_take(uint32_t card)
{
    uint32_t defense = CALL(Card_Defense, card) & 0xffff;
    uint32_t attack = CALL(Card_Attack, card) & 0xffff;
    if ((uint16_t)attack <= (uint16_t)defense) return CALL(Card_Defense, card) & 0xffff;
    return CALL(Card_Attack, card) & 0xffff;
}

/* which card the computer takes when it's offered a list to pick from */
GAME_FN(0x5af600, CDECLCALL, uint32_t, Cpu_ChooseFromSelection, (uint32_t player, uint32_t card)) {
    uint32_t count = GAME_VAR(uint32_t, ADDR(Selection_Count)) & 0xffff;
    const Card *cards = SELECTION.cards;
    uint32_t found, kind, i;
    if (count == 0) return 0xffffffff;

    /* while Exodia's head is in play, take what gets the other pieces */
    if (CALL(Player_HasKindAnywhere, player, KIND_EXODIA_THE_FORBIDDEN_ONE) != 0) {
        kind = CALL(Card_Kind, card) & 0xffff;
        if (kind > KIND_CALL_OF_THE_HAUNTED) {
            if (kind - KIND_SPEAR_CRETIN <= KIND_PREMATURE_BURIAL - KIND_SPEAR_CRETIN) {
                if (kind == KIND_SPEAR_CRETIN || kind == KIND_THE_SHALLOW_GRAVE || kind == KIND_PREMATURE_BURIAL) goto bring_back;
                if (kind == KIND_MYSTIC_TOMATO) goto bring_back_or_other;
                if (kind == KIND_BACKUP_SOLDIER) goto get_exodia_piece;
            }
            goto by_card;
        }
        if (kind == KIND_CALL_OF_THE_HAUNTED) goto bring_back;
        if (kind > KIND_MONSTER_REBORN) {
            if (kind == KIND_LAST_WILL) goto bring_back_or_other;
            if (kind == KIND_PAINFUL_CHOICE) goto offer_pieces;
            goto by_card;
        }
        if (kind == KIND_MONSTER_REBORN) goto bring_back;
        if (kind == KIND_SANGAN || kind == KIND_WITCH_OF_THE_BLACK_FOREST) goto get_exodia_piece;
        goto by_card;
    }
    goto by_card;

bring_back:
    found = CALL(Selection_FindKindOf, player, KIND_SANGAN);
    if ((int32_t)found >= 0) return found;
    found = CALL(Selection_FindKindOf, player, KIND_WITCH_OF_THE_BLACK_FOREST);
    if ((int32_t)found >= 0) return found;
    goto by_card;

get_exodia_piece:
    found = CALL(Selection_FindKind, KIND_RIGHT_LEG_OF_THE_FORBIDDEN_ONE);
    if ((int32_t)found >= 0) return found;
    found = CALL(Selection_FindKind, KIND_LEFT_LEG_OF_THE_FORBIDDEN_ONE);
    if ((int32_t)found >= 0) return found;
    found = CALL(Selection_FindKind, KIND_RIGHT_ARM_OF_THE_FORBIDDEN_ONE);
    if ((int32_t)found >= 0) return found;
    found = CALL(Selection_FindKind, KIND_LEFT_ARM_OF_THE_FORBIDDEN_ONE);
    if ((int32_t)found >= 0) return found;
    found = CALL(Selection_FindKind, KIND_EXODIA_THE_FORBIDDEN_ONE);
    if ((int32_t)found >= 0) return found;
    goto by_card;

bring_back_or_other:
    found = CALL(Selection_FindKindOf, player, KIND_SANGAN);
    if ((int32_t)found >= 0) return found;
    found = CALL(Selection_FindKindOf, player, KIND_WITCH_OF_THE_BLACK_FOREST);
    if ((int32_t)found >= 0) return found;
    return CALL(Selection_FindOther, KIND_EXODIA_THE_FORBIDDEN_ONE);

offer_pieces:
    found = CALL(Selection_FindKind, KIND_LEFT_LEG_OF_THE_FORBIDDEN_ONE);
    if ((int32_t)found >= 0) return found;
    found = CALL(Selection_FindKind, KIND_RIGHT_ARM_OF_THE_FORBIDDEN_ONE);
    if ((int32_t)found >= 0) return found;
    found = CALL(Selection_FindKind, KIND_LEFT_ARM_OF_THE_FORBIDDEN_ONE);
    if ((int32_t)found >= 0) return found;
    return CALL(Selection_FindOther, KIND_EXODIA_THE_FORBIDDEN_ONE);

by_card:
    kind = CALL(Card_Kind, card) & 0xffff;
    if (kind > KIND_GRAVEROBBER) {
        if (kind > KIND_TEMPEST_DRAGON_RULER_OF_STORMS) {
            if (kind == KIND_SKULL_LAIR) goto give_up_weakest;
            goto strongest;
        }
        if (kind >= KIND_DARK_NECROFEAR) goto give_up_weakest;
        if (kind != KIND_SPEAR_CRETIN) goto strongest;
        if (CALL(Field_CountActiveBoth, KIND_LIGHT_OF_INTERVENTION) != 0) goto strongest;
        if ((int32_t)count <= 0) return 0xffffffff;
        for (i = 0; i < count; i++) {
            if (CALL(Selection_IsTaken, i) == 0 && cards[i].id == (uint16_t)card) return i;
        }
        goto strongest;
    }
    if (kind == KIND_GRAVEROBBER) {
        for (int32_t k = (int32_t)count - 1; k >= 0; k--) {
            if (CALL(Selection_IsTaken, k) == 0 && cards[k].id == Cpu_GraverobberPick) return k;
        }
        goto wanted_kinds;
    }
    if (kind == KIND_MASK_OF_DARKNESS || kind == KIND_MAGICIAN_OF_FAITH) goto wanted_kinds;
    if (kind == KIND_SOUL_RELEASE) {
        i = 0;
        for (; i < count; i++) {
            if (CALL(Selection_IsTaken, i) == 0 && cards[i].owner != 1 - player) break;
        }
        count = i;
        if (i == 0) return 0xffffffff;
        goto strongest;
    }
    goto strongest;

wanted_kinds:
    /* the first card of the first kind on the list of wanted ones */
    for (uint32_t at = ADDR(Cpu_SelectionTable); at < ADDR(Cpu_GoodCards); at += 2) {
        for (i = 0; i < count; i++) {
            if (CALL(Selection_IsTaken, i) != 0) continue;
            if ((uint16_t)CALL(Card_Kind, cards[i].id) == *(uint16_t *)at) return i;
        }
    }
    goto strongest;

give_up_weakest: {
        int32_t lowest = -1;
        uint32_t weakest = 0xffffffff;
        for (i = 0; i < count; i++) {
            if (CALL(Selection_IsTaken, i) != 0) continue;
            uint32_t stat = best_stat(cards[i].id);
            if (lowest < 0 || (int32_t)stat < lowest) {
                lowest = (int32_t)stat;
                weakest = i;
            }
        }
        return weakest;
    }

strongest:
    if ((int32_t)count <= 0) return 0xffffffff;
    kind = CALL(Card_Kind, card) & 0xffff;
    if (kind != KIND_CALL_OF_THE_HAUNTED && kind != KIND_PREMATURE_BURIAL) {
        /* the strongest card that stands up to the other player's monsters */
        int32_t their_attack = 0;
        int32_t their_defense = 0;
        uint32_t best_value = 0;
        uint32_t pick = 0xffffffff;
        for (uint32_t place = 0; place < 5; place++) {
            int32_t stats[3];     /* level, attack, defense */
            CALL(Monster_CalcStats, 1 - player, place, stats);
            if (their_attack < stats[1]) their_attack = stats[1];
            if (their_defense < stats[2]) their_defense = stats[2];
        }
        for (i = 0; i < count; i++) {
            if (CALL(Selection_IsTaken, i) != 0) continue;
            uint32_t id = cards[i].id;
            uint32_t value = best_stat_to_take(id);
            if (best_value >= value) continue;
            if (their_attack <= (int32_t)(CALL(Card_Attack, id) & 0xffff)) {
                best_value = value;
                pick = i;
                continue;
            }
            if (their_defense < (int32_t)(CALL(Card_Attack, id) & 0xffff)) {
                best_value = value;
                pick = i;
                continue;
            }
            if (their_attack > (int32_t)(CALL(Card_Defense, id) & 0xffff)) continue;
            best_value = value;
            pick = i;
        }
        if ((int32_t)pick >= 0) return pick;
    }

    /* else the highest attack, else one at random */
    uint32_t highest = 0;
    uint32_t pick = 0xffffffff;
    uint32_t untaken = 0;
    if ((int32_t)count > 0) {
        for (i = 0; i < count; i++) {
            if (CALL(Selection_IsTaken, i) != 0) continue;
            uint32_t id = cards[i].id;
            if ((int32_t)highest < (int32_t)(CALL(Card_Attack, id) & 0xffff)) {
                highest = CALL(Card_Attack, id) & 0xffff;
                pick = i;
            }
            untaken++;
        }
        if ((int32_t)pick >= 0) return pick;
    }

    uint32_t skip = CALL(Rand_Range, untaken);
    for (i = 0; i < count; i++) {
        if (CALL(Selection_IsTaken, i) != 0) continue;
        if (skip == 0) return i;
        skip--;
    }
    return i;
}
