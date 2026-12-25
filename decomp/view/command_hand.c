/* Animated commands: card effects, counters, hand picks */
#include "../types/anim.h"
#include "../cards.h"
#include "../types/duel_field.h"

/* what the command keeps on the stack */
typedef struct ShowEffectFrame {
    uint8_t unused[0x12];
    uint16_t spot;
    uint32_t card;
    int32_t last_place;
    int32_t first_place;
    uint32_t made;          
    int32_t side;           
    uint32_t both_sides;    
    int32_t player;             /* whose card is played */
    SharedRef ref;
} ShowEffectFrame;

/* puts an activation effect over a card view and counts it */
static void add_activation(ShowEffectFrame *frame, uint32_t view, uint32_t card)
{
    uint32_t effect = CALL(Mem_Alloc, 0x12c);
    if (effect) {
        uint32_t spot = CALL(CardView_GetSpot, view, &frame->spot);
        effect = CALL(ActivateEffect_Construct, effect, card, spot);
    }

    DuelField *field = DuelField_Instance;
    CALL(SharedRef_InitEffect, &frame->ref, 0, 0);
    VCALL(&frame->ref, 4);
    if (effect) {
        frame->ref.obj = (void *)(uintptr_t)effect;
        frame->ref.prev = &frame->ref;
        frame->ref.next = &frame->ref;
    }
    CALL(Vector_InsertEffectRef, &field->overlays, field->overlays.last, &frame->ref);
    CALL(SharedRef_DestructEffect, &frame->ref);
    frame->made++;
}

/* shows a card's effect being played: it waits for the effect views already on the screen, then gives every
 * matching card on the table an activation view, or shows the card's picture on its own when none matches */
GAME_FN(0x40aa40, CDECLCALL, uint32_t, Command_ShowCardEffect, (void)) {
    ShowEffectFrame *frame = (ShowEffectFrame *)(uintptr_t)guest_frame();
    uint32_t event = Event_Current;
    uint32_t player = (event & 0x8000) >> 15;
    frame->player = player;

    uint32_t id = CALL(Card_FromKind, event >> 16) & 0xffff;

    frame->both_sides = Event_Arg2 & 0xffff;
    frame->card = id;

    uint32_t state = STEP;

    if (state == 0) {
        if (CALL(Card_IsMonster, id)) {
            uint32_t kind = CALL(Card_Kind, id) & 0xffff;
            CALL(Reaction_OnCardPlayed, player, kind);
        }
        return NEXT_STEP();
    }

    if (state == 1) {
        DuelField *field = DuelField_Instance;
        for (SharedRef *ref = (SharedRef *)field->overlays.first; ref != (SharedRef *)field->overlays.last; ref++) {
            uint32_t busy = VCALL(ref->obj, EFFECT_IS_BUSY);
            if ((uint8_t)busy) return busy;
        }

        frame->made = 0;
        if (CALL(Card_IsMonster, id)) {
            frame->first_place = PLACE_MONSTER;
            frame->last_place = 4;
        } else {
            frame->first_place = PLACE_SPELL;
            frame->last_place = PLACE_FIELD;
        }

        frame->side = 0;
        for (;;) {
            int32_t side = frame->side;
            uint32_t arg = frame->both_sides;
            uint32_t side_player = frame->player;

            if (arg != 0 || side == (int32_t)side_player) {
                int32_t first = frame->first_place;
                int32_t last = frame->last_place;

                if (first <= last) {
                    Place *place = PLACE_OF(side, first);
                    int32_t at = first;
                    do {
                        if (place->card.id == id) {
                            if (place->face_up & ~place->negated & ~place->in_use & 1) {
                                uint32_t view = CALL(CardViews_Get, side, at, 0);
                                if (view) add_activation(frame, view, id);
                            }
                        }
                        at++;
                        place++;
                    } while (at <= frame->last_place);
                }
            }

            if (++frame->side >= 2) break;
        }

        if (!frame->made) {
            uint32_t effect = CALL(Mem_Alloc, 0x134);
            if (effect) effect = CALL(ShowCardEffect_Construct, effect, id);

            DuelField *field = DuelField_Instance;
            frame->ref.obj = NULL;
            frame->ref.prev = NULL;
            frame->ref.next = NULL;
            frame->ref.vtbl = ADDR(EffectRef_Vtable);
            CALL(SharedRef_Set, &frame->ref, effect);
            CALL(Vector_InsertEffectRef, &field->overlays, field->overlays.last, &frame->ref);
            CALL(SharedRef_DestructEffect, &frame->ref);
        }

        VCALL(DuelField_Instance->card_panel, 0x24, id);
        return NEXT_STEP();
    }

    if (state == 2) {
        DuelField *field = DuelField_Instance;
        for (SharedRef *ref = (SharedRef *)field->overlays.first; ref != (SharedRef *)field->overlays.last; ref++) {
            uint32_t busy = VCALL(ref->obj, EFFECT_IS_BUSY);
            if ((uint8_t)busy) return busy;
        }

        return END_COMMAND();
    }

    return state - 2;
}

/* points at a picked card of a hand: turns its view face up where it lies, then waits for the move to finish */
GAME_FN(0x40ad90, CDECLCALL, void, Command_PointAtHandCard, (void)) {
    uint32_t event = Event_Current;
    uint32_t player = (uint16_t)event >> 15;
    CALL(Card_FromKind, event >> 16);       /* the card's kind, the event's first argument */
    uint32_t index = Event_Arg2 & 0xffff;
    uint32_t view = CALL(CardViews_Get, player, 0xb, index);
    uint32_t state = Command_State;
    if ((state & 0x7f) == 0) {
        if (view != 0) {
            uint16_t spot[2] = { 0, 0 };
            CALL(CardView_GetSpot, view, &spot[1]);
            spot[0] = spot[1] | 0x8000;     /* the same place, face up */
            CALL(CardView_MoveTo, view, spot);
            FIELD(uint32_t, view, 0x18) = 1;
            FIELD(uint32_t, view, 0x1c) = 0x200;
            PLAYER_OF(player)->places[PLACE_ITSELF].state |= 1 << PLAYER_FLAG_SHUFFLE_HAND;
            state = Command_State;
        }
        GO_TO_STEP((state & 0x7f) + 1);
        return;
    }
    if ((state & 0x7f) == 1) {
        if (view != 0) Cursor_CardObject = view;
        if ((uint8_t)CALL(CardViews_AnyMoving, Duel_CardViews) != 0) return;
        END_COMMAND();
    }
}

/* shuffles a pile of cards: flips it over with a sound, then waits until no card view is moving any more */
GAME_FN(0x40ae80, CDECLCALL, uint32_t, Command_ShuffleCardPile, (void)) {
    uint32_t player = (uint16_t)Event_Current >> 15;
    CALL(Card_FromKind, Event_Arg1);
    uint32_t state = STEP;
    if (state == 0) {
        uint32_t pile = CALL(CardViews_GetPile, player, Event_Arg2 & 0xffff);
        if (pile != 0) {
            CALL(Sound_PlayMenu, 6);
            CALL(Pile_StartFlip, pile);
        }
        NEXT_STEP();
        return Command_State;
    }
    if (state != 1) return state - 1;
    uint32_t moving = CALL(CardViews_AnyMoving, Duel_CardViews);
    if ((uint8_t)moving != 0) return moving;
    END_COMMAND();
    return Command_State;
}

/* picks a random hand card: it steps the 7-bit counter on and shows the card it lands on, as an entry of kind 0xb */
GAME_FN(0x40af10, CDECLCALL, void, Command_PickRandomHandCard, (void)) {
    uint32_t player = ((Event_Current & 0xffff) >> 15) & 1;
    uint16_t hand_word = *(uint16_t *)(ADDR(Player_HandCount) + player * SIDE);
    uint32_t hand_count = hand_word & 0xff;

    if (hand_count < 2) {
        Command_State &= 0xffffbfff;
        return;
    }

    uint32_t state = Command_State;
    if ((state & 0x7f) > 0x20) {
        Command_State = state & 0xffffbfff;
        return;
    }

    uint32_t pick = ((state >> 1) & 0x3f) % hand_count;
    state ^= ((state + 1) ^ state) & 0x7f;
    Command_State = state;

    uint32_t view = CALL(CardViews_Get, player, 0xb, pick);
    if (view != 0) {
        Cursor_CardObject = view;
        CardView_HoverGlow = 1;
    }
}

/* Shuffles the event's flagged set monsters: the seed picks their new order, and links and card views follow */
GAME_FN(0x40afc0, CDECLCALL, uint32_t, Command_ShuffleFlaggedPlaces, (void)) {
    uint32_t player;
    uint32_t seed;
    uint16_t flags;
    uint32_t step;
    uint32_t moving;

    seed = ((Event_Arg2 & 0xffffu) << 16) | (uint32_t)Event_Arg1;
    flags = Event_Arg3;
    player = (Event_Current & 0xffffu) >> 15;
    step = Command_State & 0x7fu;

    if (step == 0) {
        uint32_t target[5];
        uint32_t source[5];
        uint8_t saved[0x2d0];       /* room for five places of 0x90 bytes */
        int count;
        int i;
        int j;
        int pick;
        uint32_t swap;
        uint32_t carried;
        uint32_t old_spot;
        uint32_t new_spot;
        uint32_t base;
        uint32_t offset;
        uint32_t view;
        uint32_t *entry;
        uint32_t *vtbl;
        uint32_t card_id;
        uint32_t state;
        uint32_t next;

        count = 0;
        for (i = 0; i < 5; i++) {
            if (((flags >> i) & 1) != 0) {
                target[count] = i;
                source[count] = i;
                count++;
            }
        }
        if (count < 2)
            return END_COMMAND();

        CALL(Rand_SetSeed, seed);

        for (i = count - 1; i > 0; i--) {
            pick = (int32_t)CALL(Rand_Range, i + 1);
            swap = target[i];
            target[i] = target[pick];
            target[pick] = swap;
        }

        /* the cards first move to scratch places of player + 2, so the places can be refilled in the new order */
        carried = 0;
        for (j = 0; j < count; j++) {
            old_spot = (carried & 0xffff0000u) | (source[j] & 0xff);
            old_spot <<= 8;
            new_spot = old_spot | (player + 2);
            carried = CALL(Field_RepointLinks, old_spot | player, new_spot);
        }

        base = player * 0xd44u;     /* bytes per player */

        for (j = 0; j < count; j++) {
            offset = source[j] * 0x90u;
            CALL(MemCopy, (uint32_t *)(saved + offset), (uint32_t *)(ADDR(Place_Card) + base + offset), 0x90u);
        }
        for (i = 0; i < count; i++) {
            offset = target[i] * 0x90u;
            CALL(MemCopy, (uint32_t *)(ADDR(Place_Card) + base + offset), (uint32_t *)(saved + source[i] * 0x90u), 0x90u);
        }

        for (i = 0; i < count; i++)
            CALL(Field_RepointLinks, (source[i] << 8) | (player + 2), (target[i] << 8) | player);

        for (i = 0; i < 5; i++) {
            if (((flags >> i) & 1) == 0)
                continue;
            view = CALL(CardViews_Get, player, PLACE_MONSTER, i);
            if (view == 0)
                continue;
            entry = (uint32_t *)view;
            vtbl = (uint32_t *)entry[0];
            card_id = *(uint32_t *)(ADDR(Place_Card) + base + i * 0x90u) & 0xfff;
            CALL_THIS(vtbl[4], entry, card_id);
            entry[6] = 5;
            entry[7] = 0x200;
        }

        state = Command_State;
        next = state ^ (((state + 1u) ^ state) & 0x7f);
        Command_State = next;
        return next;
    } else if (step == 1) {
        moving = CALL(CardViews_AnyMoving, Duel_CardViews);
        if ((moving & 0xffu) != 0)
            return moving;

        return END_COMMAND();
    }

    return step - 1u;
}

/* Adds a number to the turns counted on the event's card, and shows the counter. */
GAME_FN(0x40b270, CDECLCALL, void, Command_AddCardCounter, (void)) {
    uint32_t player = EVENTS.current.player;
    uint32_t place = EVENTS.current.args[0];
    uint32_t count = EVENTS.current.args[1];

    if (PLACE_OF(player, place)->card.id == 0) {
        END_COMMAND();
        return;
    }

    switch (STATE & 0x7f) {
    case 0: {
        uint32_t *entry = (uint32_t *)(uintptr_t)CALL(CardViews_Get, player, place, 0);
        if (entry) {
            Place *spot = PLACE_OF(player, place);
            uint32_t turns = spot->turns + count;
            if (turns > 0xf) turns = 0xf;
            spot->turns = turns;
            FIELD(uint32_t, entry, 0x18) = 3;
            FIELD(uint32_t, entry, 0x1c) = 0x200;
        }
        NEXT_STEP();
        break;
    }
    case 1:
        if (CALL(CardViews_AnyMoving, Duel_CardViews) & 0xff) return;
        END_COMMAND();
        break;
    }
}

/* periodic per-cell state machine: promotes a cell's stage counter and drives the slot entry update */
GAME_FN(0x40b370, CDECLCALL, void, Command_SetCardStage, (void)) {
    uint32_t player = PLAYER;
    uint32_t place = ARG(1);
    Place *slot = PLACE_OF(player, place);

    uint32_t stage = slot->turns_left;
    uint32_t count = Event_Arg2 & 0xffffu;
    uint32_t new_stage = (stage == 0 || (int32_t)stage > (int32_t)count) ? count : stage;

    if (slot->card.id == 0) {
        Command_State &= 0xffffbfffu;
        return;
    }

    switch (STEP) {
    case 0: {
        uint32_t entry = CALL(CardViews_Get, player, place, 0);
        if (entry != 0) {
            slot->turns_left = new_stage;
            FIELD(uint32_t, entry, 0x18) = 4;
            FIELD(uint32_t, entry, 0x1c) = 0x200;
        }
        NEXT_STEP();
        break;
    }
    case 1:
        if ((CALL(CardViews_AnyMoving, Duel_CardViews) & 0xffu) == 0) Command_State &= 0xffffbfffu;
        break;
    }
}
