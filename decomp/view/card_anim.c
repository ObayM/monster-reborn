/* The card animation a command is waiting for */
#include "../types/card_view.h"
#include "../types/duel.h"

GAME_EMPTY_INIT(0x40cd40, CardAnim_StaticInit)

/* Starts a card animation: the low state byte gets the kind in bits 1 to 7 and the running bit, the step byte is cleared */
GAME_FN(0x40cd70, CDECLCALL, uint32_t, CardAnim_Start, (uint32_t kind, uint32_t arg)) {
    uint8_t state = (uint8_t)(kind * 2 + 1);

    CardAnim_Arg = arg;
    CardAnim_State = state;
    return state;
}

GAME_FN(0x40cdb0, CDECLCALL, void, Command_ShowCardMove, (uint32_t card, uint16_t *from, uint16_t *to)) {
    CardAnim_State = (uint16_t)((CardAnim_State & 0xff07) | 6);
    CardAnim_Arg = card & 0xffff;
    GAME_VAR(uint16_t, ADDR(CardAnim_From)) = *from;
    CardAnim_To = *to;
    CardAnim_State = 7;
}

GAME_FN(0x40ce10, CDECLCALL, uint32_t, CardAnim_MoveToPlace, (uint32_t card, uint16_t *from, uint16_t *to)) {
    CardAnim_State = (uint16_t)((CardAnim_State & 0xff09) | 8);
    CardAnim_Arg = card & 0xffff;
    GAME_VAR(uint16_t, ADDR(CardAnim_From)) = *from;
    uint32_t state = (GAME_VAR(uint8_t, ADDR(CardAnim_State)) & 0xfe) | 1;
    CardAnim_To = *to;
    CardAnim_State = (uint16_t)state;
    return state;
}

/* Sets up and starts the summon animation: it aims at the spot word given. */
GAME_FN(0x40ce70, CDECLCALL, uint32_t, CardAnim_Summon, (uint32_t packed, uint16_t *spot)) {
    uint16_t state = CardAnim_State;
    uint32_t kind = ((uint32_t)state & 0xff0bu) | 0x000au;
    uint32_t arg = packed & 0xffffu;
    CardAnim_Arg = arg;
    CardAnim_State = (uint16_t)kind;

    uint8_t low = (uint8_t)CardAnim_State;
    uint16_t from = *(volatile uint16_t *)spot;
    uint32_t going = (uint32_t)low & 0xfeu;
    GAME_VAR(uint16_t, ADDR(CardAnim_From)) = from;
    uint16_t to = *(volatile uint16_t *)spot;
    CardAnim_To = to;
    going |= 1u;
    CardAnim_State = (uint16_t)going;

    return ((uint32_t)(uintptr_t)spot & 0xffff0000u) | (uint32_t)to;
}

/* Starts the swap animation between the two spot words given. */
GAME_FN(0x40ced0, CDECLCALL, uint32_t, CardAnim_Swap, (const uint16_t *from_spot, const uint16_t *to_spot)) {
    CardAnim_State = (CardAnim_State & 0xff0d) | 0x000c;

    GAME_VAR(uint16_t, ADDR(CardAnim_From)) = *from_spot;

    uint16_t state = CardAnim_State;
    CardAnim_To = *to_spot;
    CardAnim_State = (state & 0x00fe) | 1;

    return (uint32_t)(uintptr_t)to_spot;
}

/* dispatches on mode bits in the byte at CardAnim_State; returns 1 if a handler ran */
GAME_FN(0x40cf20, CDECLCALL, uint32_t, CardAnim_Step, (void)) {
    uint8_t state = GAME_VAR(uint8_t, ADDR(CardAnim_State));
    if (state & 1) {
        switch ((state >> 1) & 0x7f) {
        case 1:
            CALL(CardAnim_StepSlot);
            return 1;
        case 2:
            CALL(CardAnim_StepSlot);
            return 1;
        case 3:
            CALL(CardAnim_StepMove);
            return 1;
        case 4:
            CALL(CardAnim_StepMoveToPlace);
            return 1;
        case 5:
            CALL_CDECL(AT_CardAnim_StepSummon);
            return 1;
        case 6:
            CALL(CardAnim_StepSwap);
            return 1;
        }
    }
    return 0;
}

/* Runs one step of the slot animation: the chosen card is moved into place,
   then the state waits until no card is moving any more. */
GAME_FN(0x40cfa0, CDECLCALL, uint32_t, CardAnim_StepSlot, (void)) {
    uint32_t arg = CardAnim_Arg;
    uint32_t player = arg & 0xff;
    uint32_t place = (arg >> 8) & 0xff;
    uint32_t defense = (arg >> 16) & 0xff;
    uint32_t face_up = (arg >> 24) & 0xff;
    void *views = (void *)Duel_CardViews;
    uint32_t state = GAME_VAR(uint32_t, ADDR(CardAnim_State));

    if (((state >> 8) & 0xff) == 0) {           /* step count run down: start moving the card */
        CardAnim_State = (uint16_t)((state & 0xff) ^ 0x100);
        CALL(Sound_PlayMenu, 6);

        uint32_t spot = defense & 1;
        spot |= face_up * 2;
        spot <<= 13;
        spot |= place & 0x1f;
        spot <<= 1;
        spot |= player & 1;
        place = (uint32_t)(uint16_t)spot;

        return CALL(CardViews_MoveInPlace, views, &place);
    }

    uint32_t moving = CALL(CardViews_AnyCardMoving, views);
    if ((moving & 0xff) == 0) {
        CardAnim_State &= 0xfffeu;
    }
    return moving;
}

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

/* mixes a spot into a slot: the slot keeps only its place (bits 1 to 5), every other bit comes from
 * the spot, which is also what the helper returns */
static uint16_t Spot_KeepPlace(uint16_t *slot, uint16_t spot)
{
    uint32_t spot_word = (uint32_t)spot;
    uint16_t word = *slot;

    word = (uint16_t)((((uint32_t)word ^ spot_word) & 0x7fffu) ^ spot_word);
    *slot = word;
    word = (uint16_t)((uint32_t)word ^ ((((uint32_t)(uint8_t)spot_word ^ (uint32_t)(uint8_t)word) & 1u)));
    *slot = word;
    word = (uint16_t)((uint32_t)word ^ ((((uint32_t)word ^ spot_word) & 0x4000u)));
    *slot = word;
    word = (uint16_t)((uint32_t)word ^ ((((uint32_t)word ^ spot_word) & 0x3fc0u)));
    *slot = word;

    return (uint16_t)(((((uint32_t)(uint8_t)spot_word ^ (uint32_t)(uint8_t)word) & 0x3eu) ^ (uint32_t)word));
}

/* one step of the animation that carries a card to another place: the first step creates or removes
 * the card view, later steps wait until the move has finished */
GAME_FN(0x40d550, CDECLCALL, uint32_t, CardAnim_StepMoveToPlace, (void))
{
    uint32_t state = GAME_VAR(uint32_t, ADDR(CardAnim_State));
    uint32_t card_id = CardAnim_Arg;
    uint32_t views = Duel_CardViews;
    uint16_t *new_spot = (uint16_t *)((uint8_t *)guest_frame() + 0x12);
    uint16_t *scratch = (uint16_t *)((uint8_t *)guest_frame() + 0x14);

    if ((uint8_t)(state >> 8) != 0) {
        uint32_t moving = CALL(CardViews_AnyCardMoving, views);
        if ((uint8_t)moving == 0) {
            CardAnim_State = (uint16_t)(CardAnim_State & 0xfffeu);
        }
        return moving;
    }

    CardAnim_State = (uint16_t)((state & 0xffu) ^ 0x100u);

    uint32_t from_word = CardAnim_From;
    uint16_t from = (uint16_t)from_word;
    uint32_t from_place = ((uint32_t)from >> 1) & 0x1fu;

    if (from_place >= 0xcu && from_place <= 0xfu) {
        *new_spot = Spot_KeepPlace(scratch, from);
        CALL(CardViews_Create, views, card_id, new_spot);
    } else {
        uint32_t from_player = (uint32_t)from & 1u;
        uint32_t from_index = ((uint32_t)from >> 6) & 0xffu;
        CardView *view = (CardView *)CALL(CardViews_Get, from_player, from_place, from_index);
        if (view == NULL) {
            CardAnim_State = (uint16_t)(CardAnim_State & 0xfffeu);
            return 0;
        }

        from_word = CardAnim_From;
        from = (uint16_t)from_word;
        from_player = (uint32_t)from & 1u;
        from_place = ((uint32_t)from >> 1) & 0x1fu;
        from_index = ((uint32_t)from >> 6) & 0xffu;
        view = (CardView *)CALL(CardViews_Get, from_player, from_place, from_index);
        card_id = view->card;
    }

    uint16_t kind = (uint16_t)CALL(Card_Kind, card_id);
    if (kind >= KIND_INSECT_MONSTER_TOKEN) {
        uint16_t kind2 = (uint16_t)CALL(Card_Kind, card_id);
        if (kind2 <= KIND_SLIME_TOKEN) {
            uint8_t to_byte = GAME_VAR(uint8_t, ADDR(CardAnim_To));
            uint32_t to_place = ((uint32_t)to_byte >> 1) & 0x1fu;
            if (to_place >= 0xcu && to_place <= 0xfu) {
                from_word = CardAnim_From;
                from = (uint16_t)from_word;
                *new_spot = Spot_KeepPlace(scratch, from);
                return CALL(CardViews_Remove, views, new_spot);
            }
        }
    }

    uint16_t to = CardAnim_To;
    *new_spot = Spot_KeepPlace(scratch, to);

    from_word = CardAnim_From;
    from = (uint16_t)from_word;
    *scratch = Spot_KeepPlace(scratch, from);

    return CALL(CardViews_Transfer, views, scratch, new_spot);
}

/* one step of the summon animation: on the first step the card view is created at the destination,
 * later ones wait until no card is moving any more */
GAME_FN(0x40d840, THISCALL, void, CardAnim_StepSummon, (uint32_t p)) {
    uint32_t views = Duel_CardViews;
    uint16_t state = CardAnim_State;

    if ((state >> 8) == 0) {
        /* a roundabout way over the bits of the destination spot that ends at the same value again */
        uint16_t to, flipped_low, flip_bit0, flipped_mid, flip_bits, bit14, flipped_mid2, flip_bits2, flip_place, spot;
        uint32_t arg;

        CardAnim_State = (state & 0xff) | 0x100;

        to = CardAnim_To;
        flipped_low = (uint16_t)(((to ^ (uint16_t)p) & 0x7fff) ^ to);
        flip_bit0 = (uint16_t)((to ^ flipped_low) & 1);
        flipped_mid = (uint16_t)(flipped_low ^ flip_bit0);
        flip_bits = (uint16_t)(to ^ flipped_mid);
        bit14 = (uint16_t)(flip_bits & 0x4000);
        flipped_mid2 = (uint16_t)(flipped_mid ^ bit14);
        flip_bits2 = (uint16_t)(to ^ flipped_mid2);
        flip_place = (uint16_t)(flipped_mid2 ^ (flip_bits2 & 0x3fc0));
        spot = (uint16_t)(((to ^ flip_place) & 0x3e) ^ flip_place);

        arg = (p & 0xffff0000u) | spot;
        CALL(CardViews_Create, views, CardAnim_Arg, (uint16_t *)&arg);
    } else {
        if ((uint8_t)CALL(CardViews_AnyCardMoving, views) == 0) {
            CardAnim_State &= 0xfffe;
        }
    }
}

/* Steps the swap animation: while its high byte is set, wait until no card view is moving; then swap the two spots. */
GAME_FN(0x40d900, CDECLCALL, uint32_t, CardAnim_StepSwap, (void)) {
    uint32_t state = GAME_VAR(uint32_t, ADDR(CardAnim_State));
    void *self = (void *)Duel_CardViews;

    if ((state & 0xff00) != 0) {
        uint32_t moving = CALL(CardViews_AnyCardMoving, self);
        if ((uint8_t)moving == 0)
            CardAnim_State &= 0xfffe;
        return moving;
    }

    CardAnim_State = (uint16_t)((state & 0xff) ^ 0x100);

    uint32_t from = CardAnim_From & 0xffff;
    if (CALL(CardViews_Get, from & 1, (from >> 1) & 0x1f, (from >> 6) & 0xff) == 0)
        return 0;

    uint32_t to = CardAnim_To;
    if (CALL(CardViews_Get, to & 1, (to >> 1) & 0x1f, (to >> 6) & 0xff) == 0)
        return 0;

    /* CardViews_Swap picks the two spots up as 16-bit words in the frame. Every bit field of both words is
     * written in place, one after another, and the first word starts from whatever the frame slot holds. */
    uint8_t *frame = (uint8_t *)guest_frame();
    volatile uint16_t *from_slot = (volatile uint16_t *)(frame + 8);
    volatile uint16_t *to_slot = (volatile uint16_t *)(frame + 6);

    uint16_t leftover = ORIG_STACK(uint16_t, 8);
    uint16_t to_word = (uint16_t)to;

    uint16_t word = (uint16_t)(((((uint32_t)(uint16_t)(to_word ^ leftover)) & 0x7fff) ^ (uint32_t)to_word) & 0xffff);
    *from_slot = word;
    word ^= (uint16_t)(((uint32_t)(uint8_t)to_word ^ (uint32_t)(uint8_t)word) & 1);
    word ^= (uint16_t)(((uint32_t)to_word ^ (uint32_t)word) & 0x4000);
    word ^= (uint16_t)(((uint32_t)to_word ^ (uint32_t)word) & 0x3fc0);
    *from_slot = word;
    uint16_t to_view = word;

    uint32_t from_raw = CardAnim_From;
    uint16_t from_word = (uint16_t)(from_raw & 0xffff);

    uint16_t out_to = (uint16_t)((((uint32_t)(uint8_t)to_word ^ (uint32_t)(uint8_t)to_view) & 0x3e) ^ (uint32_t)to_view);
    *to_slot = out_to;

    word = (uint16_t)(((from_raw ^ (uint32_t)to_view) & 0x7fff) ^ from_raw);
    *from_slot = word;
    word ^= (uint16_t)(((uint32_t)(uint8_t)from_word ^ (uint32_t)(uint8_t)word) & 1);
    *from_slot = word;
    word ^= (uint16_t)(((uint32_t)from_word ^ (uint32_t)word) & 0x4000);
    *from_slot = word;
    word ^= (uint16_t)(((uint32_t)from_word ^ (uint32_t)word) & 0x3fc0);
    *from_slot = word;
    word = (uint16_t)((((uint32_t)(uint8_t)from_word ^ (uint32_t)(uint8_t)word) & 0x3e) ^ (uint32_t)word);
    *from_slot = word;

    return CALL(CardViews_Swap, self, (void *)(frame + 8), (void *)(frame + 6));
}
