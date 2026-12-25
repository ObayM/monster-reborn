/* Animated commands: duel start and end, turns, destroying */
#include "../types/anim.h"
#include "../cards.h"
#include "../types/duel_field.h"

GAME_EMPTY_INIT(0x404430, Command_StaticInit)

/* One step of the flash on a view record: the first step arms it, later ones ask the record
 * whether it has finished. Returns true while the flash still runs. */
static int Flash_Step(void *record)
{
    if (STEP == 0) {
        NEXT_STEP();
        FIELD(uint32_t, record, 0x18) = 1;
        FIELD(uint32_t, record, 0x1c) = 0x100;
        return 1;
    }
    return (uint8_t)VCALL(record, 4) != 0;
}

/* Looks up the record for the currently signaled event index/kind, arms it (or runs its check)
 * and updates the 7-bit step counter in Command_State. */
GAME_FN(0x404460, CDECLCALL, void, Command_FlashCard, (void)) {
    uint32_t spot = Event_Arg2;             /* index in the high byte, the card's kind in the low one */
    uint32_t index = (spot >> 8) & 0xff;
    uint32_t kind = spot & 0xff;
    uint32_t view = Event_Arg1;

    if (GAME_VAR(uint8_t, ADDR(Event_Arg3)) & 1) {
        NEXT_STEP();
        if (STEP >= 15) {
            END_COMMAND();
        } else if (STATE & 2) {
            CALL(FieldView_MarkZone, view, index + kind);
        }
        return;
    }

    if (kind == KIND_FLAME_SWORDSMAN) {
        void *pile = (void *)CALL(CardViews_GetPile, view, KIND_FLAME_SWORDSMAN);
        if (!Flash_Step(pile)) END_COMMAND();
        return;
    }

    void *record = (void *)CALL(CardViews_Get, view, kind, index);
    if (record && Flash_Step(record)) return;
    END_COMMAND();
}

/* puts a new effect at the end of the duel screen's list */
static void QueueEffect(SharedRef *ref, uint32_t effect)
{
    DuelField *screen = DuelField_Instance;

    CALL(SharedRef_InitEffect, ref, 0, 0);
    VCALL(ref, 4);
    if (effect != 0) {
        ref->obj = (void *)effect;
        ref->prev = ref;
        ref->next = ref;
    }
    CALL(Vector_InsertEffectRef, &screen->overlays, screen->overlays.last, ref);
    CALL(SharedRef_DestructEffect, ref);
}

/* the same with the empty reference set up in place */
static void QueueEffectInline(SharedRef *ref, uint32_t effect)
{
    DuelField *screen = DuelField_Instance;

    ref->obj = NULL;
    ref->vtbl = ADDR(EffectRef_Vtable);
    ref->prev = NULL;
    ref->next = NULL;
    CALL_THIS(EffectRef_Vtable[1], ref);
    if (effect != 0) {
        ref->obj = (void *)effect;
        ref->prev = ref;
        ref->next = ref;
    }
    CALL(Vector_InsertEffectRef, &screen->overlays, screen->overlays.last, ref);
    CALL(SharedRef_DestructEffect, ref);
}

/* The first step queues the duel's opening effects, the second waits for them to finish. */
GAME_FN(0x404580, CDECLCALL, void, Command_StartDuel, (void)) {
    if ((GAME_VAR(uint8_t, ADDR(Command_State)) & 0x7f) == 0) {
        SharedRef ref;

        uint32_t effect = CALL(Mem_Alloc, 0xa0);
        if (effect != 0)
            effect = CALL(DuelStartEffect_Construct, effect);
        QueueEffect(&ref, effect);

        if (CALL(Duel_IsMode5Or7) != 0) {
            effect = CALL(Mem_Alloc, 0xa0);
            if (effect != 0)
                effect = CALL(SpinLabel_Construct, effect);
            QueueEffect(&ref, effect);
        }

        if (CALL(Duel_IsNetGame) != 0) {
            effect = CALL(Mem_Alloc, 0xa4);
            if (effect != 0)
                effect = CALL(LayerLabel_Construct, effect);
            QueueEffectInline(&ref, effect);
        }

        uint32_t state = Command_State;
        Command_State = state ^ (((state + 1) ^ state) & 0x7f);
        return;
    }

    DuelField *screen = DuelField_Instance;
    for (SharedRef *ref = (SharedRef *)screen->overlays.first; ref != (SharedRef *)screen->overlays.last; ref++) {
        if (VCALL(ref->obj, EFFECT_IS_BUSY) & 0xff)
            return;
    }
    Command_State = Command_State & 0xffffbfff;
}

/* step 0: post the duel's result as a DuelEndEffect on the field screen's list, then wait in later
 * steps until every effect there reports it is done */
GAME_FN(0x404770, CDECLCALL, void, Command_EndDuel, (void)) {
    if (STEP == 0) {
        uint16_t result = Event_Arg1;
        if (result < 3) {
            int32_t shown = result;
            uint8_t other = ~Duel_Seats & 1;        /* the player not on this screen */
            uint32_t event_player = EVENTS.current.player;
            if (event_player == other) {
                if (shown < 2) shown = (shown == 0);
                else shown = 2;
            }
            uint32_t object = CALL(Mem_Alloc, 0xa8);
            if (object) object = CALL(DuelEndEffect_Construct, object, (uint32_t)shown, 0);
            Vector *list = (Vector *)((uint8_t *)DuelField_Instance + 0x1328);
            SharedRef ref;
            ref.prev = NULL;
            ref.vtbl = ADDR(EffectRef_Vtable);
            ref.next = NULL;
            ref.obj = NULL;
            CALL_THIS(GAME_VAR(uint32_t, ADDR(EffectRef_Vtable) + 0x4), &ref);
            if (object) {
                ref.obj = (void *)object;
                ref.prev = &ref;
                ref.next = &ref;
            }
            CALL(Vector_InsertEffectRef, list, list->last, &ref);
            ref.vtbl = ADDR(EffectRef_Vtable);
            CALL(SharedRef_Release, &ref);
        }
        NEXT_STEP();
        return;
    }
    Vector *list = (Vector *)((uint8_t *)DuelField_Instance + 0x1328);
    for (SharedRef *entry = (SharedRef *)list->first; entry != (SharedRef *)list->last; entry++) {
        void *effect = entry->obj;
        uint32_t busy = CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, effect, 0), 4), effect);
        if (busy & 0xff) return;
    }
    END_COMMAND();
}

/* counts the turn, hands over to the other player in the between phase, then shows the phase buttons */
GAME_FN(0x4048c0, CDECLCALL, uint32_t, Command_NextTurn, (void)) {
    DuelPhase phase;
    phase.word = DUEL.phase.word;
    phase.player ^= 1;
    phase.phase = PHASE_BETWEEN;
    int player = EVENTS.current.player;
    Duel_Turn++;
    Duel_TurnStep = 0;
    DUEL.phase.word = phase.word;
    CALL(PhaseButtons_ShowCurrent, 1 - player, 0xffffffff);
    END_COMMAND();
    return Command_State;
}

/* step 0: move the shown phase on and update the display, then wait until the phase buttons are ready */
GAME_FN(0x404920, CDECLCALL, void, Command_ShowPhase, (uint32_t param)) {
    uint32_t player = (Event_Current & 0xffff) >> 15;
    if (STEP == 0) {
        volatile uint32_t pad; /* keeps the frame 4 bytes deeper, matching the original's conditional push ebx */
        pad = 0;
        NEXT_STEP();
        if (param == 3) {
            CALL(AttackDisplay_Begin, player);
        } else if ((Duel_Phase & 0xe) == 6) {
            CALL(AttackDisplay_Hide);
        }
        uint16_t word = (uint16_t)(((param & 7) << 1) | (GAME_VAR(uint16_t, ADDR(Duel_Phase)) & 0xfff1));
        GAME_VAR(uint16_t, ADDR(Duel_Phase)) = word;
        CALL(PhaseButtons_Show, Phase_Buttons, player, param);
        return;
    }
    uint32_t buttons = Phase_Buttons;
    uint32_t *vtbl = (uint32_t *)GAME_VAR(uint32_t, buttons);
    uint32_t ready = CALL_THIS(vtbl[1], buttons);
    if ((ready & 0xff) == 0) {
        END_COMMAND();
    }
}

/* per-frame state machine: builds card/UI data and advances a 7-bit step counter in Command_State */
GAME_FN(0x4049c0, CDECLCALL, void, Command_PutToken, (void)) {
    /* arg 1: the place, face up in bit 8 and defense in bit 9; args 2 and 3: the card */
    uint32_t arg = Event_Arg1;
    uint32_t place = arg & 0xff;
    uint32_t how = (arg >> 8) & 0xff;
    uint32_t defense = (how >> 1) & 1;
    uint32_t face_up = how & 1;
    uint32_t player = (Event_Current & 0xffff) >> 15;

    uint32_t card = ((uint32_t)Event_Arg3 << 16) | (Event_Arg2 & 0xffff);
    uint32_t id = CALL(Card_FromKind, card & 0xfff);
    card = (card & 0xfffff000) | (id & 0xfff);

    uint32_t state = Command_State;
    uint32_t step = state & 0x7f;

    if (step != 0) {
        if (step == 1) {
            Command_State = state ^ (((state + 1) ^ state) & 0x7f);
            return;
        }
        if (step == 2) {
            /* wait until every watcher on the duel screen says it is done */
            uint32_t field = (uint32_t)DuelField_Instance;
            uint32_t entry = FIELD(uint32_t, (void *)field, 0x132c);
            uint32_t end = FIELD(uint32_t, (void *)field, 0x1330);
            if (entry != end) {
                do {
                    void *object = (void *)FIELD(uint32_t, (void *)entry, 4);
                    if ((VCALL(object, 0x4) & 0xff) != 0) return;
                    entry += 0x10;
                } while (entry != FIELD(uint32_t, (void *)field, 0x1330));
            }
            state = Command_State;
            Command_State = state ^ (((state + 1) ^ state) & 0x7f);
            return;
        }
        Command_State = state & ~0x4000u;
        return;
    }

    CALL(Place_PutMonster, player, place, &card, defense, face_up);

    uint32_t spot = (defense & 1) | (face_up * 2);
    spot <<= 13;
    spot |= place & 0x1f;
    spot <<= 1;
    spot |= player & 1;
    uint16_t view = (uint16_t)spot;

    CALL(CardViews_Create, Duel_CardViews, card & 0xfff, &view);

    state = Command_State;
    Command_State = state ^ (((state + 1) ^ state) & 0x7f);
}

typedef struct {
    uint8_t unknown_00[0x10];
    CardSpot to;                /* 0x10  where the card is going, kept from one step to the next */
    uint16_t unknown_12;
    CardSpot from;              /* 0x14 */
    uint16_t unknown_16;
    uint32_t index;             /* 0x18 */
    uint32_t place;             /* 0x1c */
    SharedRef ref;              /* 0x20 */
} DestroyFrame;

static void DropRef(volatile SharedRef *ref)
{
    SharedRef *next = ref->next;

    if (next == NULL)
        return;
    if (next == (SharedRef *)ref) {
        void *obj = ref->obj;
        if (obj != NULL)
            VCALL(obj, EFFECT_DELETE, 1);
    } else {
        next->prev = ref->prev;
        SharedRef *prev = ref->prev;
        next = ref->next;
        prev->next = next;
    }
}

static void StepOn(void)
{
    uint32_t state = Command_State;
    Command_State = state ^ (((state + 1) ^ state) & 0x7f);
}

/* Carries out EVENT_DESTROY: marks the card as gone, moves it to the graveyard or the banished
 * pile and shows the move. Arg2 0x10 means banished, Arg3 bit 0 that it counted as a summon and
 * bit 3 that it may not be brought back. The spot it is moving the card to is kept in the
 * frame's 0x10 slot from one step to the next, the spot it came from in 0x14 */
GAME_FN(0x404b40, CDECLCALL, void, Command_DestroyCard, (void)) {
    DestroyFrame *frame = (DestroyFrame *)guest_frame();
    uint32_t current = Event_Current;
    uint32_t player = (current & 0xffffu) >> 15;
    uint32_t index = (current >> 16) & 0xffu;
    uint32_t place = (current >> 24) & 0xffu;
    uint32_t to_banished = (GAME_VAR(uint16_t, ADDR(Event_Arg2)) == 0x10u) ? 1u : 0u;
    uint32_t flags = (uint32_t)Event_Arg3;
    uint32_t no_revive = flags & 8u;
    uint32_t just_summoned = flags & 1u;
    uint32_t state = Command_State;
    uint32_t step = state & 0x7fu;

    frame->place = place;
    frame->index = index;
    *(uint32_t *)&frame->from = no_revive;

    switch (step) {
    case 0: {
        StepOn();
        return;
    }

    case 1: {
        uint32_t id = CALL(Card_IdAt, player, place, index) & 0xffffu;
        if (id == 0u) {
            Command_State &= 0xffffbfffu;
        } else {
            uint32_t face_up = CALL(Card_IsFaceUp, player, place, index);
            uint32_t defense = CALL(Card_IsInDefense, player, place, index);
            uint32_t pile_index;

            if (place == PLACE_DECK) {
                pile_index = 0u;
            } else if ((int32_t)place >= PLACE_FUSION) {
                pile_index = 1u;
            } else {
                pile_index = index;
            }

            uint32_t position = ((defense & 1u) | (((uint32_t)(uint8_t)face_up << 1) & 0xffu)) & 0xffu;
            uint32_t spot_word = (position << 8) | (pile_index & 0xffu);
            spot_word = (((spot_word << 5) | (place & 0x1fu)) << 1) | (player & 1u);
            frame->to.word = (uint16_t)spot_word;

            uint32_t alloc = CALL(Mem_Alloc, 0x104u);
            uint32_t effect = 0u;
            if (alloc != 0u) {
                effect = CALL(BreakEffect_Construct, alloc, id, &frame->to);
            }

            DuelField *screen = DuelField_Instance;
            SharedRef *ref = &frame->ref;

            ref->obj = NULL;
            ref->vtbl = ADDR(EffectRef_Vtable);
            ref->prev = NULL;
            ref->next = NULL;

            CALL_THIS(EffectRef_Vtable[1], ref);

            if (effect != 0u) {
                ref->obj = (void *)effect;
                ref->prev = ref;
                ref->next = ref;
            }

            CALL(Vector_InsertEffectRefs, &screen->overlays, screen->overlays.last, 1, ref);

            ref->vtbl = ADDR(EffectRef_Vtable);

            DropRef(ref);
        }

        StepOn();
        return;
    }

    case 2: {
        uint32_t *card = (uint32_t *)CALL(Card_At, player, place, index);
        uint32_t marks = (((just_summoned & 1u) | 2u) << 22);
        uint32_t old_word = *card;
        uint32_t word = (old_word & 0xff9fffffu) | marks;

        *card = word;
        if (no_revive != 0u) {
            word &= 0xffffbfffu;
            *card = word;
        }

        if (((Card *)card)->owner == player && (int32_t)place < PLACE_SPELL && !to_banished && !no_revive
            && ((uint16_t)CALL(Card_Kind, ((Card *)card)->id) < KIND_INSECT_MONSTER_TOKEN
                || (uint16_t)CALL(Card_Kind, ((Card *)card)->id) > KIND_SLIME_TOKEN))
            PLAYER_OF(player)->places[PLACE_ITSELF].state |= 1 << PLAYER_FLAG_LOST_MONSTER;

        CALL(Card_Copy, &Moving_Card, card);

        {
            uint32_t low = ((index & 0xffu) << 5) | (place & 0x1fu);
            uint32_t bits = (((player & 0xffu) ^ (no_revive & 0xffu)) & 0xffu) & 1u;
            bits ^= no_revive;
            bits &= 0xc001u;

            frame->from.word = (uint16_t)(((low << 1) | bits) & 0xffffu);
        }

        {
            uint32_t defense = CALL(Card_IsInDefense, player, place, index);
            uint32_t old14 = *(volatile uint32_t *)&frame->from;
            frame->from.word =
                (uint16_t)((old14 & 0xbfffu) | ((defense & 1u) << 14));
        }

        {
            uint32_t face_up = CALL(Card_IsFaceUp, player, place, index);
            uint32_t old14 = *(volatile uint32_t *)&frame->from;
            uint32_t word14 = ((face_up << 15) | (old14 & 0x7fffu)) & 0xffffu;
            uint32_t moved = Moving_Card;
            uint32_t old10 = *(volatile uint32_t *)&frame->to;

            frame->from.word = (uint16_t)word14;

            uint32_t to_bits = (((moved >> 12) & 1u) ^ (old10 & 1u));
            to_bits ^= old10;
            to_bits &= 0xc041u;
            to_bits |= (((to_banished != 0u ? 15u : 14u) | 0x20u) << 1);
            frame->to.word = (uint16_t)to_bits;
        }

        {
            uint32_t from = *(volatile uint32_t *)&frame->from & 0xffffu;
            CALL(Card_TakeAway, from & 1u, (from >> 1) & 0x1fu, index);
        }

        {
            uint32_t spot10 = *(volatile uint32_t *)&frame->to;
            uint32_t pile_index = (to_banished == 0u) ? ((spot10 >> 6) & 0xffu) : 0u;
            uint32_t to = spot10 & 0xffffu;
            CALL(Card_PutAt, to & 1u, (to >> 1) & 0x1fu, pile_index, &Moving_Card);
        }

        {
            uint32_t to = *(volatile uint32_t *)&frame->to & 0xffffu;
            uint32_t defense = CALL(Card_IsInDefense,
                                      to & 1u,
                                      (to >> 1) & 0x1fu,
                                      (to >> 6) & 0xffu);
            uint32_t full = *(volatile uint32_t *)&frame->to;
            frame->to.word =
                (uint16_t)((full & 0xbfffu) | ((defense & 1u) << 14));
        }

        {
            uint32_t to = *(volatile uint32_t *)&frame->to & 0xffffu;
            uint32_t face_up = CALL(Card_IsFaceUp,
                                      to & 1u,
                                      (to >> 1) & 0x1fu,
                                      (to >> 6) & 0xffu);
            uint32_t full = *(volatile uint32_t *)&frame->to;
            uint32_t card_id = Moving_Card & 0xfffu;
            uint16_t new10 = (uint16_t)(((face_up << 15) | (full & 0x7fffu)) & 0xffffu);

            frame->to.word = new10;
            CALL(CardAnim_MoveToPlace, card_id,
                       &frame->from,
                       &frame->to);
        }

        StepOn();
        return;
    }

    case 3: {
        if ((just_summoned != 0u) && ((int32_t)(place + index) <= 10)) {
            uint32_t kind = CALL(Card_Kind, Moving_Card & 0xfffu);
            kind &= 0xffffu;
            CALL(Reaction_OnSummon, player, kind);
        }

        StepOn();
        return;
    }

    case 4: {
        DuelField *screen = DuelField_Instance;
        SharedRef *ref = (SharedRef *)screen->overlays.first;

        if (ref != (SharedRef *)screen->overlays.last) {
            do {
                if (VCALL(ref->obj, EFFECT_IS_BUSY) & 0xff)
                    return;
                ref++;
            } while (ref != (SharedRef *)screen->overlays.last);
            state = Command_State;
        }
        Command_State = state & 0xffffbfff;
        return;
    }

    default:
        return;
    }
}
