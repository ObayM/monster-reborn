/* Animated commands: summon effects and activations */
#include "../types/anim.h"
#include "../cards.h"
#include "../types/duel_field.h"

/* the listeners of the duel screen (open dialogs and the like) that have to agree before a command goes on */
typedef struct ListenerRefs {
    SharedRef *first;   /* 0x132c in DuelField */
    SharedRef *last;    /* 0x1330 */
} ListenerRefs;

/* EVENT_SHUFFLE_HAND: wait until every listener agrees, shuffle the hand with the given seed and send its
   card views to their new places; when the views have stopped moving, the command is done */
GAME_FN(0x406060, CDECLCALL, void, Command_ShuffleHand, (void)) {
    uint32_t current = Event_Current;
    uint32_t arg2 = Event_Arg2;
    uint32_t player = (current & 0xffff) >> 15;
    uint32_t seed = (arg2 & 0xffff) << 16 | current >> 16;

    if (STEP == 0) {
        ListenerRefs *refs = &FIELD(ListenerRefs, DuelField_Instance, 0x132c);
        for (SharedRef *ref = refs->first; ref != refs->last; ref++) {
            if ((VCALL(ref->obj, 4) & 0xff) != 0)
                return;
        }
        CALL(Rand_SetSeed, seed);
        if (CALL(Hand_Shuffle, player) != 0) {
            for (uint32_t i = 0; i < PLAYER_OF(player)->hand_count; i++) {
                uint32_t view = CALL(CardViews_Get, player, PLACE_HAND, i);
                if (view != 0) {
                    FIELD(uint32_t, view, 0x18) = 5;
                    FIELD(uint32_t, view, 0x1c) = 0x200;
                }
            }
        }
        PLACE_OF(player, PLACE_ITSELF)->state &= ~(1u << PLAYER_FLAG_SHUFFLE_HAND);
        NEXT_STEP();
    } else if (STEP == 1) {
        if ((CALL(CardViews_AnyMoving, Duel_CardViews) & 0xff) == 0)
            END_COMMAND();
    }
}

/* shows the summoning of the card with number Event_Arg1: waits for the effects on the duel field, puts a summon
 * effect there and waits for that one too */
GAME_FN(0x4061b0, CDECLCALL, void, Command_ShowSummonEffect, (void)) {
    uint8_t *frame = (uint8_t *)guest_frame();
    uint32_t kind = Event_Arg1;
    uint32_t player = (Event_Current & 0xffff) >> 15;
    uint32_t id = CALL(Card_FromKind, kind) & 0xffff;
    uint32_t state = STEP;
    uint32_t place = Event_Arg2 & 0xffff;
    uint32_t how = Event_Arg3;
    uint32_t out = (uint32_t)(uintptr_t)(frame + 0x16);
    uint32_t spot = (uint32_t)(uintptr_t)(frame + 0x10);
    SharedRef *shared = (SharedRef *)(frame + 0x1c);
    uint32_t effect, view, returned;

    *(volatile uint32_t *)(frame + 0x18) = id;

    if (state == 0) {
        NEXT_STEP();
    } else if (state != 1) {
        if (state != 2) return;
        DuelField *screen = DuelField_Instance;
        for (SharedRef *ref = (SharedRef *)screen->overlays.first; ref != (SharedRef *)screen->overlays.last; ref++) {
            if ((uint8_t)VCALL(ref->obj, EFFECT_IS_BUSY)) return;
        }
        END_COMMAND();
        return;
    }

    DuelField *field = DuelField_Instance;
    SharedRef *entry = (SharedRef *)field->overlays.first;
    *(volatile uint32_t *)(frame + 0x10) = (uint32_t)(uintptr_t)&field->overlays.last;
    for (; entry != (SharedRef *)field->overlays.last; entry++) {
        if ((uint8_t)VCALL(entry->obj, EFFECT_IS_BUSY)) return;
    }

    view = CALL(CardViews_Get, player, place, 0);
    returned = CALL(CardView_GetSpot, view, out);
    *(volatile uint16_t *)(frame + 0x10) = *(volatile uint16_t *)(uintptr_t)returned;

    if (how == 2) {
        effect = CALL(Mem_Alloc, 0x188);
        if (effect) effect = CALL(SpSummonEffect_Construct, effect, id, spot);
        Vector *overlays = &DuelField_Instance->overlays;
        CALL(SharedRef_InitEffect, shared, 0, 0);
        CALL(SharedRef_Set, shared, effect);
        CALL(Vector_InsertEffectRef, overlays, overlays->last, shared);
        *(volatile uint32_t *)(frame + 0x1c) = ADDR(EffectRef_Vtable);
        CALL(SharedRef_Release, shared);
    } else {
        effect = CALL(Mem_Alloc, 0xb4);
        if (effect) effect = CALL(SummonEffect_Construct, effect, id, spot);
        Vector *overlays = &DuelField_Instance->overlays;
        CALL(SharedRef_InitEffect, shared, 0, 0);
        VCALL(shared, 4);
        if (effect != 0) {
            *(volatile uint32_t *)(frame + 0x20) = effect;
            *(volatile uint32_t *)(frame + 0x28) = (uint32_t)(uintptr_t)shared;
            *(volatile uint32_t *)(frame + 0x24) = (uint32_t)(uintptr_t)shared;
        }
        CALL(Vector_InsertEffectRef, overlays, overlays->last, shared);
        CALL(SharedRef_DestructEffect, shared);
    }

    VCALL(DuelField_Instance->card_panel, 0x24, id);
    NEXT_STEP();
}

/* what the command keeps on the stack */
typedef struct SummonBySerialFrame {
    uint8_t unused[0x10];
    uint16_t from;              /* a CardSpot */
    uint16_t unused_12;
    uint32_t defense;
    uint32_t face_up;
    uint32_t player;
    uint16_t to;                /* a CardSpot */
    uint16_t unused_22;
    uint32_t place;             /* step 0 puts the spot summoned to here */
    uint16_t found_place;
    uint16_t unused_2a;
    uint32_t found_index;
    SharedRef ref;
} SummonBySerialFrame;

/* a CardSpot with index 0, put together from parts */
static uint32_t spot_of(uint32_t player, uint32_t place, uint32_t face_up, uint32_t defense)
{
    return (((face_up * 2 | (defense & 1)) << 13 | (place & 0x1f)) << 1) | (player & 1);
}

/* the answer of the first overlay that is still running, 0 when none is */
static uint32_t busy_overlay(DuelField *field)
{
    for (SharedRef *ref = (SharedRef *)field->overlays.first; ref != (SharedRef *)field->overlays.last; ref++) {
        uint32_t busy = VCALL(ref->obj, EFFECT_IS_BUSY);
        if (busy & 0xff) return busy;
    }
    return 0;
}

/* on to the next step, with the counter in bits 7 to 13 back to 0 */
static uint32_t next_step_from(uint32_t state)
{
    state &= 0xffffc07f;
    state ^= ((state + 1) ^ state) & 0x7f;
    Command_State = state;
    return state;
}

/* special summons the card with the serial number in Event_Arg2 at the place in Event_Arg1,
 * once the effects registered on the duel field agree */
GAME_FN(0x4063e0, CDECLCALL, uint32_t, Command_SpecialSummonBySerial, (void)) {
    SummonBySerialFrame *frame = (SummonBySerialFrame *)(uintptr_t)guest_frame();

    uint32_t player = GAME_VAR(uint8_t, ADDR(Event_Arg1));
    uint32_t place = GAME_VAR(uint8_t, ADDR(Event_Arg1) + 1);
    uint32_t serial = GAME_VAR(uint16_t, ADDR(Event_Arg2));
    uint32_t face_up = GAME_VAR(uint8_t, ADDR(Event_Arg3));
    uint32_t defense = GAME_VAR(uint8_t, ADDR(Event_Arg3) + 1);

    frame->player = player;
    frame->face_up = face_up;
    frame->defense = defense;
    frame->place = place;

    uint32_t state = Command_State;
    uint32_t step = state & 0x7f;

    switch (step) {
    case 0: {
        uint32_t busy = busy_overlay(DuelField_Instance);
        if (busy) return busy;

        uint32_t id = CALL(Card_IdFromSerial, serial);
        *(uint16_t *)&frame->place = spot_of(player, place, face_up, defense);

        uint32_t effect = CALL(Mem_Alloc, 0x188);
        if (effect) effect = CALL(SpSummonEffect_Construct, effect, id, &frame->place);

        DuelField *field = DuelField_Instance;
        frame->ref.obj = NULL;
        frame->ref.vtbl = ADDR(EffectRef_Vtable);
        frame->ref.prev = NULL;
        frame->ref.next = NULL;
        CALL_THIS(EffectRef_Vtable[1], &frame->ref);
        if (effect) {
            frame->ref.obj = (void *)(uintptr_t)effect;
            frame->ref.prev = &frame->ref;
            frame->ref.next = &frame->ref;
        }
        CALL(Vector_InsertEffectRef, &field->overlays, field->overlays.last, &frame->ref);
        CALL(SharedRef_DestructEffect, &frame->ref);

        VCALL(DuelField_Instance->card_panel, 0x24, id);
        return next_step_from(Command_State);
    }

    case 1: {
        /* bits 7 to 13 count 8 calls */
        uint32_t counted = state ^ ((((state & ~0x7f) + 0x80) ^ state) & 0x3f80);
        Command_State = counted;

        uint32_t shown = counted & 0x3f80;
        if (shown < 0x400) return shown;
        next_step_from(counted);
        return shown;
    }

    case 2: {
        uint32_t found = CALL(Card_FindLocation, serial);
        uint32_t index = found >> 16;
        uint32_t found_place = (found >> 8) & 0xff;
        frame->found_index = index;
        frame->found_place = found_place;

        uint32_t source = CALL(Card_At, found & 0xff, found_place, index & 0xffff);
        CALL(Card_Copy, &Moving_Card, source);

        uint32_t kept = frame->from & 0xc000;
        uint32_t packed = ((found_place & 0x1f) | ((index & 0xff) << 5)) << 1;
        uint16_t from = packed | (found & 1) | kept;
        frame->from = from;

        uint32_t lies_sideways = CALL(Card_IsInDefense, from & 1, (from >> 1) & 0x1f, (from >> 6) & 0xff);
        from = (from & 0xbfff) | ((lies_sideways & 1) << 14);
        frame->from = from;

        uint32_t lies_face_up = CALL(Card_IsFaceUp, from & 1, (from >> 1) & 0x1f, (from >> 6) & 0xff);
        from = (from & 0x7fff) | ((lies_face_up << 15) & 0xffff);
        frame->from = from;

        uint32_t to_defense = (uint8_t)frame->defense;
        uint32_t to_face_up = frame->face_up;
        uint32_t to_place = (uint8_t)frame->place;
        uint32_t to_player = frame->player;
        uint16_t to = spot_of(to_player, to_place, to_face_up, to_defense);
        frame->to = to;

        CALL(Card_TakeAway, from & 1, (from >> 1) & 0x1f, (from >> 6) & 0xff);
        uint32_t flags = (uint8_t)frame->defense << 8 | (uint8_t)frame->face_up;
        CALL(Card_PutAt, to & 1, (to >> 1) & 0x1f, flags, &Moving_Card);
        CALL(CardAnim_MoveToPlace, Moving_Card & 0xfff, &frame->from, &frame->to);
        CALL(Place_SetFlag, to_player, frame->place, PLACE_FLAG_IN_USE, 1);
        return NEXT_STEP();
    }

    case 3: {
        DuelField *field = DuelField_Instance;
        uint32_t busy = busy_overlay(field);
        if (busy) return busy;

        uint32_t end = (uint32_t)(uintptr_t)field->overlays.last;
        END_COMMAND();
        return end;
    }

    default:
        return step;
    }
}

typedef struct {
    uint8_t unknown_00[0x10];
    uint32_t from_place;        /* 0x10  step 3 puts the spot moved to here */
    uint32_t from_index;        /* 0x14  and the spot moved from here */
    uint32_t player;            /* 0x18 */
    uint32_t face_up;           /* 0x1c */
    uint32_t defense;           /* 0x20 */
    uint32_t card;              /* 0x24 */
    uint32_t zone;              /* 0x28 */
    SharedRef ref;              /* 0x2c */
} SummonFrame;

/* Special-summons a monster from the hand, or from a pile in newer card databases, and puts it on the field. */
GAME_FN(0x4067d0, CDECLCALL, void, Command_SummonFromHand, (void)) {
    SummonFrame *frame = (SummonFrame *)guest_frame();

    uint16_t where = Event_Arg1;
    uint32_t current = Event_Current;
    uint16_t card_high = Event_Arg3;
    uint32_t card_low = Event_Arg2;

    uint8_t from = where;
    uint8_t how = where >> 8;
    frame->from_index = from >> 4;
    frame->from_place = from & 0xf;
    frame->zone = how >> 4;
    frame->defense = (how >> 1) & 1;
    frame->face_up = how & 1;
    uint32_t player = (current >> 15) & 1;
    frame->player = player;

    uint32_t card = (uint32_t)card_high << 16 | (card_low & 0xffff);
    frame->card = card;
    uint32_t found = CALL(Card_FromKind, card & 0xfff);
    frame->card = (card & 0xfffff000) | (found & 0xfff);
    uint32_t card_id = frame->card & 0xfff;

    uint32_t from_index, from_player;
    if ((int32_t)CALL(Duel_GetVersion) < 1000) {
        if (frame->from_place == PLACE_GRAVE) {
            from_player = frame->from_index;
            from_index = 1;
        } else {
            from_index = frame->from_index;
            from_player = frame->player;
        }
    } else {
        if (frame->from_place == PLACE_DECK || frame->from_place == PLACE_FUSION || frame->from_place == PLACE_GRAVE) {
            uint32_t source = frame->from_index;
            frame->from_index = 1;
            frame->player = source;
        }
        from_index = frame->from_index;
        from_player = frame->player;
    }

    uint32_t state = Command_State;
    uint32_t step = state & 0x7fu;
    if (step > 4)
        return;

    switch (step) {
    case 0:
        state ^= ((state + 1) ^ state) & 0x7f;
        Command_State = state;
        /* fall through */
    case 1: {
        DuelField *screen = DuelField_Instance;
        for (SharedRef *ref = (SharedRef *)screen->overlays.first; ref != (SharedRef *)screen->overlays.last; ref++) {
            if (VCALL(ref->obj, EFFECT_IS_BUSY) & 0xff)
                return;
        }

        uint32_t lying = (frame->defense & 1) | (frame->face_up & 1) << 1;
        uint32_t spot = lying << 8 | (uint8_t)frame->zone;
        *(uint16_t *)&frame->zone = spot << 6 | (player & 1);

        uint32_t effect = CALL(Mem_Alloc, 0x188);
        if (effect != 0)
            effect = CALL(SpSummonEffect_Construct, effect, card_id, &frame->zone);

        frame->ref.obj = NULL;
        frame->ref.vtbl = ADDR(EffectRef_Vtable);
        frame->ref.prev = NULL;
        frame->ref.next = NULL;
        CALL(SharedRef_Set, &frame->ref, effect);

        DuelField *now = DuelField_Instance;
        CALL(Vector_InsertEffectRef, &now->overlays, now->overlays.last, &frame->ref);
        CALL(SharedRef_DestructEffect, &frame->ref);

        VCALL(DuelField_Instance->card_panel, 0x24, card_id);

        uint32_t next = Command_State & 0xffffc07f;
        Command_State = next ^ (((next + 1) ^ next) & 0x7f);
        return;
    }
    case 2: {
        /* bits 7 to 13 count 8 calls */
        uint32_t counted = state ^ ((((state & ~0x7f) + 0x80) ^ state) & 0x3f80);
        Command_State = counted;
        if ((counted & 0x3f80) < 0x400)
            return;
        counted &= 0xffffc07f;
        Command_State = counted ^ (((counted + 1) ^ counted) & 0x7f);
        return;
    }
    case 3: {
        uint32_t source = (from_index & 0xff) | frame->face_up << 9;
        source = source << 5 | (frame->from_place & 0x1f);
        *(uint16_t *)&frame->from_index = source << 1 | (from_player & 1);

        uint32_t lying = (frame->defense & 1) | (frame->face_up & 1) << 1;
        uint32_t to = lying << 8 | (uint8_t)frame->zone;
        *(uint16_t *)&frame->from_place = to << 6 | (player & 1);

        CALL(CardAnim_MoveToPlace, card_id, &frame->from_index, &frame->from_place);
        uint32_t next = Command_State;
        Command_State = next ^ (((next + 1) ^ next) & 0x7f);
        return;
    }
    case 4: {
        DuelField *screen = DuelField_Instance;
        for (SharedRef *ref = (SharedRef *)screen->overlays.first; ref != (SharedRef *)screen->overlays.last; ref++) {
            if (VCALL(ref->obj, EFFECT_IS_BUSY) & 0xff)
                return;
        }
        CALL(Hand_CloseGaps, player);
        CALL(Place_PutMonster, player, frame->zone, &frame->card, frame->defense, frame->face_up, player);
        END_COMMAND();
        return;
    }
    }
    return;
}

/* advances the 7-bit state counter of the command */
typedef struct {
    uint8_t unknown_00[0x10];
    uint32_t serial;            /* 0x10  later the card view's spot is written here */
    SharedRef *next_effect;     /* 0x14 */
    uint32_t found;             /* 0x18  first the end of the effect list, then the card view looked up */
    SharedRef view;             /* 0x1c  to the card's view or pile */
    SharedRef effect;           /* 0x2c */
} ActivationFrame;

/* bumps the 7 bit step counter */
static void StepOn(void)
{
    uint32_t state = Command_State;

    state = state ^ (((state + 1) ^ state) & 0x7f);
    Command_State = state;
}

/* shows the card being activated and advances the command once its animation is done */
GAME_FN(0x406b20, CDECLCALL, void, Command_ShowActivation, (void))
{
    ActivationFrame *frame = (ActivationFrame *)guest_frame();

    uint32_t current = Event_Current;
    uint32_t player = (current >> 15) & 1;
    uint32_t card = CALL(Card_FromKind, current >> 16) & 0xffff;

    uint32_t arg = Event_Arg2;
    uint32_t place = arg & 0xff;
    uint32_t serial = (arg >> 8) & 0xff;
    uint32_t index = (arg >> 16) & 0xffff;

    frame->serial = serial;

    if (serial != 0) {
        uint32_t found = CALL(Card_FindLocation, serial);

        index = 0xffffffff;
        if ((found & 0xff) == player && ((found >> 8) & 0xff) == place)
            index = found >> 16;
    } else if (place == PLACE_GRAVE) {
        uint32_t kind = CALL(Card_Kind, card);

        if (CALL(Grave_CountKind, player, kind) == 0)
            index = 0xffffffff;
    }

    uint32_t state = Command_State & 0x7f;

    if (state == 0) {
        if (place == PLACE_GRAVE) {
            if (serial != 0) {
                if ((int32_t)index < 0) {
                    StepOn();
                    return;
                }
                if (index == (uint32_t)(PLAYER_OF(player)->grave_count - 1)) {
                    StepOn();
                    return;
                }
                CALL(Grave_BringSerialToTop, player, serial);
            } else {
                uint32_t kind = CALL(Card_Kind, card);

                if (CALL(Grave_CountKind, player, kind) == 0) {
                    StepOn();
                    return;
                }
                Pile *pile = (Pile *)CALL(CardViews_GetPile, player, PLACE_GRAVE);

                if (pile->card == card) {
                    StepOn();
                    return;
                }
                CALL(Grave_BringToTop, player, card);
            }
            CALL(Sound_PlayMenu, 7);
            uint32_t pile = CALL(CardViews_GetPile, player, PLACE_GRAVE);

            CALL(Pile_StartNewTop, pile, card);
        }
        StepOn();
        return;
    } else if (state == 1) {
        if ((CALL(CardViews_AnyMoving, (void *)(uintptr_t)Duel_CardViews) & 0xff) != 0)
            return;
        if (CALL(Card_IsMonster, card) != 0) {
            uint32_t kind = CALL(Card_Kind, card) & 0xffff;

            CALL(Reaction_OnCardPlayed, player, kind);
        }
        StepOn();
        return;
    } else if (state == 2) {
        DuelField *screen = DuelField_Instance;
        SharedRef *ref = (SharedRef *)screen->overlays.first;
        SharedRef *end = (SharedRef *)screen->overlays.last;

        frame->next_effect = ref;
        frame->found = (uint32_t)&screen->overlays.last;
        while (ref != end) {
            if (VCALL(ref->obj, EFFECT_IS_BUSY) & 0xff)
                return;
            ref = frame->next_effect + 1;
            frame->next_effect = ref;
            end = *(SharedRef **)frame->found;
        }

        SharedRef *view_ref = &frame->view;
        uint32_t view = CALL(CardViews_GetPile, player, place);

        view_ref->obj = (void *)view;
        view_ref->vtbl = ADDR(CardViewRef_Vtable);
        view_ref->prev = NULL;
        view_ref->next = NULL;

        if (view == 0) {
            frame->found = CALL(CardViews_Get, player, place, index);
            VCALL(view_ref, 4);
            view = frame->found;
            view_ref->obj = (void *)view;
            view_ref->prev = NULL;
            view_ref->next = NULL;
        }

        if (view == 0) {
            int32_t sum = place + index;

            if (sum <= 4) {
                view = CALL(CardViews_Get, player, sum, 0xff);
                VCALL(view_ref, 4);
                view_ref->obj = (void *)view;
                view_ref->prev = NULL;
                view_ref->next = NULL;
            }
        }

        SharedRef *effect_ref = &frame->effect;

        if (index != 0xffffffff && view != 0 && ((CardView *)view)->card == card) {
            uint32_t effect = CALL(Mem_Alloc, 0x12c);

            if (effect != 0) {
                uint32_t spot = CALL(CardView_GetSpot, view, &frame->serial);
                effect = CALL(ActivateEffect_Construct, effect, card, spot);
            }

            DuelField *now = DuelField_Instance;

            CALL(SharedRef_InitEffect, effect_ref, 0, 0);
            VCALL(effect_ref, 4);
            if (effect != 0) {
                effect_ref->obj = (void *)effect;
                effect_ref->prev = effect_ref;
                effect_ref->next = effect_ref;
            }

            CALL(Vector_InsertEffectRef, &now->overlays, now->overlays.last, effect_ref);
            CALL(SharedRef_DestructEffect, effect_ref);
        } else {
            uint32_t effect = CALL(Mem_Alloc, 0x134);

            if (effect != 0)
                effect = CALL(ShowCardEffect_Construct, effect, card);

            DuelField *now = DuelField_Instance;

            effect_ref->obj = NULL;
            effect_ref->vtbl = ADDR(EffectRef_Vtable);
            effect_ref->prev = NULL;
            effect_ref->next = NULL;
            CALL(SharedRef_Set, effect_ref, effect);

            CALL(Vector_InsertEffectRef, &now->overlays, now->overlays.last, effect_ref);
            CALL(SharedRef_DestructEffect, effect_ref);
        }

        VCALL(DuelField_Instance->card_panel, 0x24, card);

        uint32_t next_state = Command_State;

        view_ref->vtbl = ADDR(CardViewRef_Vtable);
        next_state = next_state ^ (((next_state + 1) ^ next_state) & 0x7f);
        Command_State = next_state;

        SharedRef *next = view_ref->next;

        if (next != NULL) {
            if (next == view_ref) {
                void *obj = view_ref->obj;

                if (obj != NULL)
                    VCALL(obj, CARDVIEW_DELETE, 1);
                return;
            } else {
                SharedRef *prev = view_ref->prev;

                next->prev = prev;
                prev->next = next;
                return;
            }
        }
        return;
    } else if (state == 3) {
        DuelField *screen = DuelField_Instance;
        for (SharedRef *ref = (SharedRef *)screen->overlays.first; ref != (SharedRef *)screen->overlays.last; ref++) {
            if (VCALL(ref->obj, EFFECT_IS_BUSY) & 0xff)
                return;
        }
        END_COMMAND();
        return;
    }
}

/* bumps the 7 bit step counter */
static uint32_t ShowPlayedCard_StepOn(void)
{
    uint32_t state = Command_State;

    state ^= ((state + 1) ^ state) & 0x7f;
    Command_State = state;
    return state;
}

/* Shows the card the current event played: reacts to it, queues the effect that puts its picture on the
 * field, and ends the command once every shown effect says it is done. */
GAME_FN(0x406f70, CDECLCALL, uint32_t, Command_ShowPlayedCard, (void)) {
    uint32_t kind = Event_Arg1;
    uint32_t player = PLAYER;
    uint32_t card = CALL(Card_FromKind, kind) & 0xffff;
    uint32_t state = STEP;

    if (state == 0) {
        if (CALL(Card_IsMonster, card) != 0) {
            uint32_t known = CALL(Card_Kind, card) & 0xffff;
            CALL(Reaction_OnCardPlayed, player, known, card);
        }
        return ShowPlayedCard_StepOn();
    }

    if (state == 1) {
        /* the effects already showing a card: each is asked whether it is done, one still busy keeps the command */
        DuelField *screen = DuelField_Instance;
        for (SharedRef *ref = (SharedRef *)screen->overlays.first; ref != (SharedRef *)screen->overlays.last; ref++) {
            uint32_t busy = VCALL(ref->obj, EFFECT_IS_BUSY);
            if (busy & 0xff)
                return busy;
        }

        uint32_t effect = CALL(Mem_Alloc, 0x134);
        if (effect != 0)
            effect = CALL(ShowCardEffect_Construct, effect, card);

        Vector *effects = &DuelField_Instance->overlays;

        /* a shared reference to the new effect, on the guest stack so the vector can copy it in */
        volatile SharedRef *ref = (volatile SharedRef *)((uint8_t *)guest_frame() + 0xc);
        ref->obj = NULL;
        ref->vtbl = ADDR(EffectRef_Vtable);
        ref->prev = NULL;
        ref->next = NULL;
        CALL_THIS(EffectRef_Vtable[1], ref);

        if (effect != 0) {
            ref->obj = (void *)effect;
            ref->prev = (SharedRef *)ref;
            ref->next = (SharedRef *)ref;
        }

        uint8_t *pos = effects->last;
        CALL(Vector_InsertEffectRef, effects, pos, ref);

        ref->vtbl = ADDR(EffectRef_Vtable);
        CALL(SharedRef_Release, ref);

        return ShowPlayedCard_StepOn();
    }

    if (state == 2) {
        DuelField *screen = DuelField_Instance;
        for (SharedRef *ref = (SharedRef *)screen->overlays.first; ref != (SharedRef *)screen->overlays.last; ref++) {
            uint32_t busy = VCALL(ref->obj, EFFECT_IS_BUSY);
            if (busy & 0xff)
                return busy;
        }

        return END_COMMAND();
    }

    return state - 2;
}
