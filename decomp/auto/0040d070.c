#include "../types/card_pile.h"
#include "../types/duel.h"

/* one step of the card-move animation: the high byte of CardAnim_State says which step runs next */

/* the step counter in the state word's high byte goes one on */
static uint16_t AdvanceStateWord(uint16_t state)
{
    return (uint16_t)((((uint32_t)state & 0xff00u) + 0x100u) ^ ((uint32_t)state & 0xffu));
}

/* mixes a spot word into the two-word spot at pair, and returns the mixed word */
static uint16_t MixSpotPair(uint16_t *pair, uint16_t spot, int store)
{
    uint8_t spot_low = (uint8_t)spot;
    uint32_t pair_word, flipped, bits, more_bits;
    uint16_t word, mixed;

    pair_word = (uint32_t)pair[0] | ((uint32_t)pair[1] << 16);
    flipped = (((uint32_t)spot ^ pair_word) & 0x7fffu) ^ (uint32_t)spot;
    pair[0] = (uint16_t)flipped;

    bits = (uint32_t)(uint8_t)(spot_low ^ (uint8_t)pair[0]) & 1u;
    word = (uint16_t)((uint16_t)flipped ^ (uint16_t)bits);
    pair[0] = word;

    pair_word = (uint32_t)pair[0] | ((uint32_t)pair[1] << 16);
    bits = ((uint32_t)spot ^ pair_word) & 0x4000u;
    word = (uint16_t)(word ^ (uint16_t)bits);
    pair[0] = word;

    pair_word = (uint32_t)pair[0] | ((uint32_t)pair[1] << 16);
    more_bits = ((uint32_t)spot ^ pair_word) & 0x3fc0u;
    word = (uint16_t)(word ^ (uint16_t)more_bits);
    pair[0] = word;

    mixed = (uint16_t)((((uint16_t)(uint8_t)(spot_low ^ (uint8_t)word)) & 0x3e) ^ word);
    if (store) {
        pair[0] = mixed;
    }
    return mixed;
}

GAME_FN(0x40d070, CDECLCALL, void, CardAnim_StepMove, (void)) {
    uint32_t card = CardAnim_Arg;
    uint32_t views = Duel_CardViews;
    uint16_t words[8];
    uint16_t state_word;
    uint32_t step, from_word, player, place, mismatch, pile, top_card, view, idx;

    words[0] = ORIG_STACK(uint16_t, 0x0c);
    words[1] = ORIG_STACK(uint16_t, 0x0e);
    words[2] = ORIG_STACK(uint16_t, 0x10);
    words[3] = ORIG_STACK(uint16_t, 0x12);
    words[4] = ORIG_STACK(uint16_t, 0x14);
    words[5] = ORIG_STACK(uint16_t, 0x16);
    words[6] = ORIG_STACK(uint16_t, 0x18);
    words[7] = ORIG_STACK(uint16_t, 0x1a);

    state_word = CardAnim_State;
    step = (uint32_t)(state_word >> 8);

    if (step == 0) {
        if ((GAME_VAR(uint8_t, ADDR(CardAnim_From)) & 0x3e) == 0x1c) {
            int32_t version = (int32_t)CALL(Duel_GetVersion);
            mismatch = 0;
            if (version > 1000) {
                from_word = CardAnim_From;
                player = from_word & 1u;
                place = (from_word >> 6) & 0xffu;   /* the graveyard index here */
                {
                    uint8_t grave_count = GAME_VAR(uint8_t, ADDR(Player_GraveCount) + 0xd44u * player);
                    mismatch = (((uint32_t)grave_count ^ place) & 0xffffu) != 0;
                }
            } else {
                from_word = CardAnim_From & 0xffffu;
                player = from_word & 1u;
                place = (from_word >> 1) & 0x1fu;
                pile = CALL(CardViews_GetPile, player, place);
                mismatch = ((Pile *)pile)->card != CardAnim_Arg;
            }

            if (mismatch) {
                CALL(Sound_PlayMenu, 7);
                from_word = CardAnim_From & 0xffffu;
                player = from_word & 1u;
                place = (from_word >> 1) & 0x1fu;
                top_card = CardAnim_Arg;
                pile = CALL(CardViews_GetPile, player, place);
                CALL(Pile_StartNewTop, pile, top_card);
                state_word = CardAnim_State;
                CardAnim_State = AdvanceStateWord(state_word);
                return;
            }
        }

        state_word = CardAnim_State;
        CardAnim_State = (uint16_t)((state_word & 0x00ffu) | 0x1000u);
        goto state_10;
    }

    if (step == 0x11) {
        if ((uint8_t)CALL(CardViews_AnyCardMoving, views) != 0) {
            return;
        }
        state_word = CardAnim_To;
        place = ((uint32_t)state_word >> 1) & 0x1fu;
        {
            uint32_t set_layer = 0;
            if (place == 0xc) {
                set_layer = (CardAnim_To & 0x3fc0u) == 0;
            } else if (place == 0xd) {
                set_layer = (CardAnim_To & 0x3fc0u) != 0;
            }
            if (set_layer) {
                pile = CALL(CardViews_GetPile, (uint32_t)state_word & 1u, place);
                ((Pile *)pile)->layer = 0x100u;
            }
        }
        CardAnim_State = (uint16_t)(CardAnim_State & 0xfffeu);
        return;
    }

    if (step != 0x10) {
        state_word = CardAnim_State;
        CardAnim_State = AdvanceStateWord(state_word);
        return;
    }

state_10:
    if ((uint8_t)CALL(CardViews_AnyCardMoving, views) != 0) {
        return;
    }

    state_word = CardAnim_To;
    place = ((uint32_t)state_word >> 1) & 0x1fu;
    {
        uint32_t set_layer = 0;
        if (place == 0xc) {
            set_layer = (CardAnim_To & 0x3fc0u) == 0;
        } else if (place == 0xd) {
            set_layer = (CardAnim_To & 0x3fc0u) != 0;
        }
        if (set_layer) {
            pile = CALL(CardViews_GetPile, (uint32_t)state_word & 1u, place);
            ((Pile *)pile)->layer = 0x810u;
        }
    }

    from_word = CardAnim_From;
    player = from_word & 0xffffu;   /* the whole from spot, not just its player */
    place = (player >> 1) & 0x1fu;

    if (place < 0xc || place > 0xf) {
        view = CALL(CardViews_Get, (uint32_t)(player & 1u), place, (player >> 6) & 0xffu);
        if (view == 0) {
            CardAnim_State = (uint16_t)(CardAnim_State & 0xfffeu);
            return;
        }
    } else {
        MixSpotPair(&words[0], (uint16_t)player, 1);
        CALL(CardViews_Create, views, CardAnim_Arg, (uint32_t)&words[0]);
    }

    {
        uint16_t card_kind = (uint16_t)CALL(Card_Kind, card);
        if (card_kind >= KIND_INSECT_MONSTER_TOKEN) {
            card_kind = (uint16_t)CALL(Card_Kind, card);
            if (card_kind <= KIND_SLIME_TOKEN) {
                uint32_t to_place = ((uint32_t)GAME_VAR(uint8_t, ADDR(CardAnim_To)) >> 1) & 0x1fu;
                if (to_place >= 0xc && to_place <= 0xf) {
                    from_word = CardAnim_From;
                    MixSpotPair(&words[2], (uint16_t)from_word, 1);
                    CALL(CardViews_Remove, views, (uint32_t)&words[2]);
                    return;
                }
            }
        }
    }

    CALL(Sound_PlayMenu, 7);
    {
        uint16_t to_spot = CardAnim_To;
        uint16_t mixed = MixSpotPair(&words[6], to_spot, 0);
        words[5] = mixed;
        from_word = CardAnim_From;
        MixSpotPair(&words[6], (uint16_t)from_word, 1);
    }
    CALL(CardViews_Move, views, (uint32_t)&words[6], (uint32_t)&words[5]);
    state_word = CardAnim_State;
    CardAnim_State = AdvanceStateWord(state_word);
}
