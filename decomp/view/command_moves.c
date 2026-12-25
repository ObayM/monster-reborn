/* Animated commands: life, shuffles, card moves */
#include "../cards.h"
#include "../types/duel_field.h"
#include "../types/life_display.h"
#include "../types/screen_effect.h"

/* the three fusion material cards fly together and the fused monster appears on the field;
 * every step first waits until none of the effects shown on the field is still busy */
/* the part of the duel screen this works with: the list of effects it is showing,
 * one SharedRef per effect */
typedef struct {
    uint8_t pad[0x1328];
    Vector shown;               /* 0x1328 */
} DuelFieldEffects;

/* the first effect on the field that is still busy showing something, or 0 when all are done */
static uint32_t BusyShownEffect(Vector *shown)
{
    for (SharedRef *ref = (SharedRef *)shown->first; (uint8_t *)ref != shown->last; ref++) {
        void *object = ref->obj;
        uint32_t busy = VCALL(object, 4);
        if ((uint8_t)busy != 0) return busy;
    }
    return 0;
}

GAME_FN(0x408270, CDECLCALL, uint32_t, Command_ShowThreeCards, (void)) {
    uint32_t player = PLAYER;
    uint32_t id = CALL(Card_FromKind, ARG(1)) & 0xffff;
    uint32_t step = STEP;

    /* step 0: announce the fusion */
    if (step == 0) {
        CALL(Reaction_PlayLine08, player, KIND(id));
        return NEXT_STEP();
    }

    DuelFieldEffects *screen = (DuelFieldEffects *)DuelField_Instance;

    if (step != 1) {
        uint32_t busy = BusyShownEffect(&screen->shown);
        if (busy != 0) return busy;
        return END_COMMAND();
    }

    /* step 1: create the fused monster's effect and hang it on the field */
    uint32_t busy = BusyShownEffect(&screen->shown);
    if (busy != 0) return busy;

    uint32_t memory = CALL(Mem_Alloc, 0xc4);
    FusionEffect *effect = NULL;
    if (memory != 0)
        effect = (FusionEffect *)CALL(FusionEffect_Construct, memory, player, id,
                                      Event_CardId0, Event_CardId1, Event_CardId2);

    screen = (DuelFieldEffects *)DuelField_Instance;

    SharedRef ref;
    ref.obj = NULL;
    ref.vtbl = ADDR(EffectRef_Vtable);
    ref.prev = NULL;
    ref.next = NULL;
    CALL_FAST(EffectRef_Vtable[1], &ref, screen);

    if (effect != NULL) {
        ref.obj = effect;
        ref.prev = &ref;
        ref.next = &ref;
    }

    uint8_t *end = screen->shown.last;
    CALL(Vector_InsertEffectRef, &screen->shown, end, &ref);

    ref.vtbl = ADDR(EffectRef_Vtable);
    CALL(SharedRef_Release, &ref);

    return NEXT_STEP();
}

/* a player's life points run out */
GAME_FN(0x408410, CDECLCALL, uint32_t, Command_ZeroLife, (void)) {
    uint32_t player = (Event_Current & 0xffff) >> 15;

    void *display = (void *)((uint32_t)DuelField_Instance + player * 0x40 + 0xe68);
    PLAYER_OF(player)->life = 0;
    uint32_t result = CALL(LifeDisplay_SetLife, display, 0);

    uint32_t state = Command_State;
    SEATS.word |= 0x240;
    state &= ~0x4000u;
    Command_State = state;
    return result;
}

/* the life display of one player on the duel screen */
static LifeDisplay *life_display(DuelField *field, uint32_t player) {
    return (LifeDisplay *)((uint8_t *)field + 0xe68 + player * 0x40);
}

/* gains life when gain isn't 0, loses it otherwise */
GAME_FN(0x408470, CDECLCALL, void, Command_ChangeLife, (int32_t gain)) {
    uint32_t player = PLAYER;
    uint32_t amount = Event_Arg1;
    int battle_damage = Event_Arg3 != 0;
    DuelField *field = DuelField_Instance;
    if (gain == 0) amount = (uint32_t)(-(int32_t)amount);
    switch (STEP) {
    case 0:
        /* begin the change unless one of the two displays is still busy with an earlier one */
        if ((FIELD(uint8_t, life_display(field, 1), 0x30) | FIELD(uint8_t, life_display(field, 0), 0x30)) == 0) {
            CALL(LifeDisplay_Change, life_display(field, player), amount, 0xffffffff, 1);
        }
        NEXT_STEP();
        return;
    case 1: {
        uint32_t busy1 = VCALL(life_display(field, 1), 0x04) & 0xff;
        uint32_t busy0 = VCALL(life_display(field, 0), 0x04) & 0xff;
        if ((busy1 | busy0) != 0) return;
        if (battle_damage) CALL(Reaction_OnLifeLoss, player, amount);
        uint32_t state = Command_State;
        /* on to the next step, dropping the end flag and anything in bits 7 to 12 */
        Command_State = ((((state + 1) ^ state) & 0x7f) ^ state) & 0xffffc07f;
        return;
    }
    case 2: {
        /* wait until every effect still being shown has finished: one shared ref each, object at ->obj */
        Vector *effects = &FIELD(Vector, field, 0x1328);
        for (SharedRef *entry = (SharedRef *)effects->first; entry != (SharedRef *)effects->last; entry++) {
            if ((VCALL(entry->obj, 0x04) & 0xff) != 0) return;
        }
        /* the state also counts the change along in bits 7 to 12, and goes on once that passes 0x500 */
        uint32_t state = Command_State;
        state ^= ((((state & 0xffffff80) + 0x80) ^ state) & 0x3f80);
        Command_State = state;
        if ((state & 0x3f80) > 0x500) {
            Command_State = state ^ (((state + 1) ^ state) & 0x7f);
        }
        return;
    }
    case 3:
        CALL(LifeDisplay_Change, life_display(field, player), amount, 0xffffffff, 0);
        NEXT_STEP();
        return;
    case 4: {
        uint32_t busy0 = VCALL(life_display(field, 0), 0x04) & 0xff;
        uint32_t busy1 = VCALL(life_display(field, 1), 0x04) & 0xff;
        if ((busy0 | busy1) == 0) {
            CALL(DuelField_UpdateMusic);
            END_COMMAND();
        }
        return;
    }
    }
}

/* takes the battle's numbers off the screen and stops the life displays */
GAME_FN(0x408670, CDECLCALL, uint32_t, Command_ClearBattleDisplay, (void)) {
    uint8_t *displays = (uint8_t *)DuelField_Instance + 0xe68;
    GAME_VAR(uint32_t, ADDR(Battle_DamageRight) - (Battle_State & 1) * 0x10) = 0;
    CALL(LifeDisplay_CancelChange, displays);
    CALL(LifeDisplay_CancelChange, displays + 0x40);
    END_COMMAND();
    return Command_State;
}

/* sets the duel's terrain from the command's argument and shows it on the field view, which answers whether it has finished */
GAME_FN(0x4086c0, THISCALL, uint32_t, Command_SetTerrain, (void *self)) {
    DUEL.terrain = Event_Arg1;

    FieldView *view = (FieldView *)((uint8_t *)DuelField_Instance + 0x310);
    if (STEP == 0) {
        NEXT_STEP();
        return CALL(FieldView_SetTerrain, view, Event_Arg1);
    }

    /* the field view keeps going until its animation has finished */
    uint32_t vtbl = FIELD(uint32_t, view, 0);
    uint32_t result = CALL_THIS(FIELD(uint32_t, (void *)vtbl, 4), view);
    if (result & 0xff)
        return result;
    END_COMMAND();
    return Command_State;
}

typedef struct {
    uint8_t unknown_00[0x10];
    CardSpot at;                /* 0x10  the negated card's spot */
    uint16_t unknown_12;
    CardSpot target;            /* 0x14  starts as Event_Arg3, gets the spot */
    uint16_t unknown_16;
    SharedRef ref;              /* 0x18 */
} DisableFrame;

/* Turns a card's "negated" flag on or off, and hangs the animation object for it on the duel screen. */
/* steps the command on: the low 7 bits of its state count the steps */
static uint32_t StepOn(void) {
    uint32_t state = Command_State;
    state ^= ((state + 1u) ^ state) & 0x7fu;
    Command_State = state;
    return state;
}

/* ends the command: clears the bit that keeps it running */
static uint32_t EndCommand(void) {
    uint32_t state = Command_State;
    state &= 0xffffbfffu;
    Command_State = state;
    return state;
}

GAME_FN(0x408730, CDECLCALL, uint32_t, Command_DisableCard, (void)) {
    DisableFrame *frame = (DisableFrame *)guest_frame();

    uint32_t current = Event_Current;
    uint32_t player = (current & 0xffff) >> 15;
    uint32_t place = (uint32_t)Event_Arg1;
    uint32_t arg3 = (uint32_t)Event_Arg3;
    *(uint32_t *)&frame->target = arg3;

    /* wait until every effect shown on the duel screen says it is done */
    DuelField *screen = DuelField_Instance;
    for (SharedRef *ref = (SharedRef *)screen->overlays.first; ref != (SharedRef *)screen->overlays.last; ref++) {
        uint32_t busy = VCALL(ref->obj, EFFECT_IS_BUSY);
        if ((uint8_t)busy != 0)
            return busy;
    }

    if (STEP != 0 || (int32_t)place > PLACE_FIELD) {
        return EndCommand();
    }

    uint32_t offset = place * 0x90 + player * 0xd44;
    Place *card = (Place *)(ADDR(Place_Card) + offset);
    if (card->card.id == 0) {
        return EndCommand();
    }

    uint32_t set_to = Event_Arg2 & 0xffffu;
    CALL(Place_SetFlag, player, place, PLACE_FLAG_NEGATED, set_to);

    if ((uint16_t)Event_Arg2 == 0 || *(uint32_t *)&frame->target != 0) {
        return StepOn();
    }

    /* build the spot the animation is shown at: player, zone, place in the zone, and how the card lies */
    uint16_t at = ORIG_STACK(uint16_t, 0x10);   /* whatever earlier calls left there */
    uint8_t owner = (uint8_t)(player ^ (uint32_t)(at & 0xffu));
    owner &= 1;
    at = (uint16_t)(at ^ (uint16_t)(uint32_t)owner);
    frame->at.word = at;

    uint32_t zone = (int32_t)place >= 10 ? 10 : place / 5 * 5;

    uint32_t merged = *(uint32_t *)&frame->at;
    merged = (merged & 0xffc1u) | ((zone & 0x1fu) << 1);
    frame->at.word = (uint16_t)merged;

    uint32_t in_zone = (int32_t)place >= 10 ? 0 : place % 5;

    uint32_t lying = (uint32_t)*(uint8_t *)&card->flags;   /* defense position and face up */
    merged = (((lying << 8) | (in_zone & 0xffu)) << 6) | ((uint32_t)*(uint8_t *)&frame->at & 0x3fu);
    frame->at.word = (uint16_t)merged;

    /* fold the spot into the word from Event_Arg3, field by field */
    uint32_t word = *(uint32_t *)&frame->target;
    uint32_t at_word = *(uint32_t *)&frame->at;
    uint8_t at_low = (uint8_t)(at_word & 0xffu);
    word ^= at_word;
    word &= 0x7ffeu;
    word ^= at_word;
    uint16_t effect = (uint16_t)word;
    frame->target.word = effect;

    word = *(uint32_t *)&frame->target;
    word ^= at_word;
    word &= 0x4000u;
    effect ^= (uint16_t)word;
    frame->target.word = effect;

    uint8_t low = (uint8_t)frame->target.word;
    low ^= at_low;
    word = (uint32_t)low & 0x3eu;
    effect ^= (uint16_t)word;
    frame->target.word = effect;

    word = *(uint32_t *)&frame->target;
    word ^= at_word;
    word &= 0x3fc0u;
    effect ^= (uint16_t)word;
    frame->target.word = effect;

    /* the effect object to show, and a shared reference to it for the screen's list */
    uint32_t created = CALL(Mem_Alloc, 0xa4);
    if (created != 0) {
        created = CALL(DisableEffect_Construct, created, &frame->target);
    }

    DuelField *now = DuelField_Instance;
    SharedRef *ref = &frame->ref;
    ref->obj = NULL;
    ref->vtbl = ADDR(EffectRef_Vtable);
    ref->prev = NULL;
    ref->next = NULL;

    CALL_THIS(EffectRef_Vtable[1], ref);

    if (created != 0) {
        ref->obj = (void *)created;
        ref->prev = ref;
        ref->next = ref;
    }

    CALL(Vector_InsertEffectRefs, &now->overlays, now->overlays.last, 1, ref);

    SharedRef *entered = ref->next;
    ref->vtbl = ADDR(EffectRef_Vtable);

    if (entered != NULL) {
        if (entered == ref) {
            void *held = frame->ref.obj;
            if (held != NULL)
                VCALL(held, EFFECT_DELETE, 1);
        } else {
            entered->prev = ref->prev;
            SharedRef *prev = ref->prev;
            entered = ref->next;
            prev->next = entered;
        }
    }
    return StepOn();
}

/* plays the reaction line of the command's player, then polls the queued objects of the duel
 * screen until none is busy any more, and ends the command */
GAME_FN(0x4089c0, CDECLCALL, uint32_t, Command_PlayReaction, (void))
{
    if (STEP == 0) {
        uint32_t player = (Event_Current >> 15) & 1;
        CALL(Reaction_PlayLine02, player);
        NEXT_STEP();
        return Command_State;
    }

    uint32_t screen = (uint32_t)DuelField_Instance;
    SharedRef *ref = FIELD(SharedRef *, screen, 0x132c);
    if (ref != FIELD(SharedRef *, screen, 0x1330)) {
        do {
            void *obj = ref->obj;
            uint32_t busy = VCALL(obj, 4);
            if ((uint8_t)busy != 0)
                return busy;
            ref++;
        } while (ref != FIELD(SharedRef *, screen, 0x1330));
    }

    END_COMMAND();
    return Command_State;
}

/* adds the chain mark; the command waits five steps for it, or ends at once if there was nothing to add */
GAME_FN(0x408a40, CDECLCALL, void, Command_AddChainMark, (void))
{
    if (STEP == 0 && !CALL(ChainMarks_AddLink, PLAYER, ARG(1), ARG(2)))
        END_COMMAND();
    NEXT_STEP();
    if (STEP >= 5)
        END_COMMAND();
}

/* resumes the chain mark, then waits until its animation is over */
GAME_FN(0x408ab0, CDECLCALL, uint32_t, Command_ResolveChainMark, (void))
{
    if (STEP == 0) {
        CALL(ChainMarks_ResumeLink, PLAYER, ARG(1), ARG(2));
        NEXT_STEP();
        return Command_State;
    }

    uint32_t animating = CALL(ChainMarks_IsAnimating);
    if (animating == 0) {
        END_COMMAND();
        return Command_State;
    }
    return animating;
}

/* shows the deck's top card again after it changed */
GAME_FN(0x408b20, CDECLCALL, uint32_t, Command_RefreshDeckTop, (uint32_t player))
{
    uint32_t face_up = CALL(Card_IsFaceUp, player, PLACE_DECK, 0) != 0;

    void *pile = (void *)CALL(CardViews_GetPile, player, PLACE_DECK);
    VCALL(pile, 0x10, PLAYER_OF(player)->deck[0].id);

    pile = (void *)CALL(CardViews_GetPile, player, PLACE_DECK);
    return CALL(Pile_SetPlace, pile, player, PLACE_DECK, (player & 0xffffff00u) | face_up);
}

/* EVENT_SHUFFLE_DECK: step 0 queues a shuffle effect, step 1 waits for it, then shuffles the deck with the event's seed */
GAME_FN(0x408b90, CDECLCALL, uint32_t, Command_ShuffleDeck, (void)) {
    uint32_t player = PLAYER;
    uint32_t seed = (uint32_t)Event_Arg1;
    seed = ((uint32_t)Event_Arg2 << 16) | seed;
    uint32_t state = STEP;

    switch (state) {
    case 0: {
        /* the deck needs at least two cards */
        if ((FIELD(uint16_t, PLAYER_OF(player), 4) & 0xff00) < 0x200) {
            uint32_t done = Command_State & ~0x4000u;
            Command_State = done;
            return done;
        }
        uint32_t effect = CALL(Mem_Alloc, 0xa4);
        if (effect)
            effect = CALL(ShuffleEffect_Construct, effect, player);
        Vector *effects = &FIELD(Vector, DuelField_Instance, 0x1328);
        SharedRef ref;
        ref.obj = NULL;
        ref.vtbl = ADDR(EffectRef_Vtable);
        ref.prev = NULL;
        ref.next = NULL;
        CALL_THIS(EffectRef_Vtable[1], &ref);
        if (effect) {
            ref.obj = (void *)effect;
            ref.prev = &ref;
            ref.next = &ref;
        }
        CALL(Vector_InsertEffectRef, effects, (uint32_t)effects->last, (uint32_t)&ref);
        ref.vtbl = ADDR(EffectRef_Vtable);
        CALL(SharedRef_Release, &ref);
        uint32_t pile = CALL(CardViews_GetPile, player, PLACE_DECK);
        CALL(Pile_StartShuffle, (void *)pile);
        uint32_t word = Command_State;
        word ^= (word ^ (word + 1)) & 0x7f;
        Command_State = word;
        return word;
    }
    case 1: {
        Vector *effects = &FIELD(Vector, DuelField_Instance, 0x1328);
        SharedRef *ref = (SharedRef *)effects->first;
        SharedRef *end = (SharedRef *)effects->last;
        while (ref != end) {
            uint32_t ready = VCALL(ref->obj, 4);
            if (ready & 0xff) {
                /* the callee only writes AL; the vector's end pointer survives in the upper bits of EAX */
                return ((uint32_t)end & 0xffffff00u) | (ready & 0xff);
            }
            end = (SharedRef *)effects->last;
            ref++;
        }
        CALL(Rand_SetSeed, seed);
        CALL(Deck_Shuffle, player, 3);
        CALL(Command_RefreshDeckTop, player);
        uint32_t done = Command_State & ~0x4000u;
        Command_State = done;
        return done;
    }
    }
    return state - 1;
}

/* EVENT_MOVE_PLACE_CARD: shows the card of one table place flying to its new one, then clears the place it left */
GAME_FN(0x408d30, CDECLCALL, void, Command_MovePlaceCard, (void)) {
    uint16_t from_args = Event_Arg1;
    uint32_t to_args = Event_Arg2;
    uint32_t from_spot = (uint32_t)(from_args & 0xff);
    uint32_t from_place = (uint32_t)((from_args >> 8) & 0xff);
    uint32_t to_spot = (uint32_t)(to_args & 0xff);
    uint32_t to_place = (uint32_t)((to_args >> 8) & 0xff);
    uint32_t state = Command_State;
    uint32_t step = state & 0x7f;

    if (step == 0) {
        Command_State = state ^ (((state + 1) ^ state) & 0x7f);
        return;
    }

    uint32_t from_player = from_spot & 1;
    uint32_t offset = 144u * from_place + 3396u * from_player;

    if (step == 1) {
        uint32_t *from = (uint32_t *)(uintptr_t)(ADDR(Place_Card) + offset);
        CALL(Card_Copy, &Moving_Card, from);

        /* where the card flies from, as the animation takes it: player, place, defense and face up in the top bits */
        uint16_t flags = *(uint16_t *)(uintptr_t)(ADDR(Place_Flags) + offset);
        uint32_t packed = (uint32_t)(uint16_t)((uint32_t)flags << 13);
        packed |= from_place & 0x1f;
        packed = (packed << 1) | from_player;
        uint16_t shown_from = (uint16_t)packed;

        /* the destination's facing bits come out of a stack slot this function never wrote */
        uint32_t stack_value = ORIG_STACK(uint32_t, 0x4);
        uint8_t stack_byte = (uint8_t)stack_value;

        uint32_t picked = to_spot;
        picked ^= stack_byte;
        picked &= 1;
        picked ^= stack_value;
        picked &= 0xc001;
        picked |= (to_place & 0x1f) << 1;
        uint16_t shown_to = (uint16_t)picked;

        /* the flight keeps the source's defense and face up bits on top of the destination's spot */
        uint32_t flight = (((uint32_t)shown_to ^ (uint32_t)shown_from) & 0x3fff) ^ (uint32_t)shown_from;
        uint16_t shown = (uint16_t)flight;
        if ((int32_t)to_place >= PLACE_SPELL) {
            shown = (uint16_t)(shown & 0xbfff);
        }
        if (to_place == PLACE_GRAVE || to_place == PLACE_BANISHED) {
            shown = (uint16_t)((shown & 0xc07f) | 0x8040);
        }

        uint32_t card = Moving_Card & 0xfff;
        CALL(Command_ShowCardMove, card, &shown_from, &shown);

        state = Command_State;
        state = state ^ (((state + 1) ^ state) & 0x7f);
        Command_State = state;
        return;
    }

    CALL(MemZero, (void *)(uintptr_t)(ADDR(Place_Card) + offset), 0x90u);
    state = Command_State & 0xffffbfff;
    Command_State = state;
}

/* Carries out EVENT_MOVE_CARD: step 0 takes the card the arguments name out of its pile, puts it down where
 * asked and shows the move; step 1 waits until the animation is over. If the source no longer holds the card,
 * the command just ends */
GAME_FN(0x408ee0, CDECLCALL, void, Command_MoveCard, (void)) {
    uint32_t source = Event_Arg1;               /* player | place << 1 | serial << 8 of the card to move */
    uint32_t from = (source >> 1) & 0x7f;       /* its place, later the packed from-spot for the animation */
    uint32_t from_player = source & 1;
    /* where Card_FindLocation found it: player | place << 8 | index << 16; its low word is reused below
     * for the packed to-spot */
    uint32_t where = CALL(Card_FindLocation, source >> 8);
    uint32_t from_index = where >> 16;
    uint32_t dest = Event_Arg2 & 0xffff;        /* player | place << 1 | index << 8 */
    uint32_t to_player = dest & 1;
    uint32_t to_index = dest >> 8;
    uint32_t how = Event_Arg3;                  /* how the card is put down */
    uint32_t to_place = (dest >> 1) & 0x7f;
    uint32_t step = Command_State & 0x7f;

    if (step == 0) {
        if ((uint8_t)CALL(CardViews_AnyMoving, Duel_CardViews) != 0)
            return;
        if ((where & 0xff) == from_player && ((where >> 8) & 0xff) == from) {
            uint32_t *card = (uint32_t *)CALL(Card_At, from_player, from, from_index);
            uint32_t word = *card;
            uint32_t updated = ((how & 1) << 22) | (word & 0xff1fffff);  /* how it lies, in spare bits */
            *card = updated;
            if (from == PLACE_HAND)
                *card = ((how & 0x30) << 15) | (updated & 0xffe7ffff);
            if ((int32_t)to_place >= PLACE_HAND && (int32_t)to_place <= PLACE_DECK)
                *card &= 0xffe7bfff;    /* back into a pile, so it was not summoned */
            CALL(Card_Copy, &Moving_Card, card);
            if (to_place == PLACE_HAND)
                to_index = PLAYER_OF(to_player)->hand_count;

            {
                uint32_t spot = ((((from_index & 0xff) << 5) | (from & 0x1f)) << 1)
                              | ((((from_player ^ from) & 1) ^ from) & 0xc001);
                from = (from & 0xffff0000) | (spot & 0xffff);
            }
            {
                uint32_t packed = from & 0xffff;
                uint32_t defense = CALL(Card_IsInDefense, packed & 1, (packed >> 1) & 0x1f, (packed >> 6) & 0xff);
                uint32_t spot = ((defense & 1) << 14) | (from & 0xbfff);
                from = (from & 0xffff0000) | (spot & 0xffff);
            }
            {
                uint32_t packed = from & 0xffff;
                uint32_t face_up = CALL(Card_IsFaceUp, packed & 1, (packed >> 1) & 0x1f, (packed >> 6) & 0xff);
                uint32_t spot = (face_up << 15) | (from & 0x7fff);
                from = (from & 0xffff0000) | (spot & 0xffff);
            }
            {
                uint32_t spot = ((((to_index & 0xff) << 5) | (to_place & 0x1f)) << 1)
                              | ((((to_player ^ where) & 1) ^ where) & 0xc001);
                where = (where & 0xffff0000) | (spot & 0xffff);
            }
            {
                uint32_t packed = from & 0xffff;
                CALL(Card_TakeAway, packed & 1, (packed >> 1) & 0x1f, from_index);
            }
            {
                uint32_t index;
                uint32_t packed;
                if (to_place == PLACE_BANISHED)
                    index = 0;
                else
                    index = (where >> 6) & 0xff;
                if (how & 0x80)
                    index = 0x80;       /* a random spot in the pile */
                packed = where & 0xffff;
                CALL(Card_PutAt, packed & 1, (packed >> 1) & 0x1f, index, &Moving_Card);
            }
            {
                uint32_t packed = where & 0xffff;
                uint32_t defense = CALL(Card_IsInDefense, packed & 1, (packed >> 1) & 0x1f, (packed >> 6) & 0xff);
                uint32_t spot = ((defense & 1) << 14) | (where & 0xbfff);
                where = (where & 0xffff0000) | (spot & 0xffff);
            }
            {
                uint32_t packed = where & 0xffff;
                uint32_t face_up = CALL(Card_IsFaceUp, packed & 1, (packed >> 1) & 0x1f, (packed >> 6) & 0xff);
                uint32_t spot = (face_up << 15) | (where & 0x7fff);
                where = (where & 0xffff0000) | (spot & 0xffff);
            }
            CALL(Command_ShowCardMove, Moving_Card & 0xfff, &from, &where);
            {
                uint32_t state = Command_State;
                Command_State = state ^ (((state + 1) ^ state) & 0x7f);
            }
            return;
        }
    } else {
        if (step != 1)
            return;
        if ((uint8_t)CALL(CardViews_AnyMoving, Duel_CardViews) != 0)
            return;
    }
    END_COMMAND();
}

/* moves the card named by EVENT_MOVE_CARD, keeping the position bits needed to show the move */
GAME_FN(0x409240, CDECLCALL, void, Command_TransferCard, (void)) {
    /* the spot left behind by the command that ran before this one */
    uint32_t old_spot = ORIG_STACK(uint32_t, 0x0c);
    uint32_t to_word = (uint32_t)GAME_VAR(uint16_t, ADDR(Event_Arg2));
    uint32_t from_word = (uint32_t)Event_Arg1;
    uint32_t how = (uint32_t)Event_Arg3;

    uint32_t to_player = to_word & 1u;
    uint32_t to_place = (to_word >> 1) & 0x7fu;
    uint32_t from_player = from_word & 1u;
    uint32_t from_place = (from_word >> 1) & 0x7fu;
    uint32_t place_sum = (from_word >> 8) + from_place;
    uint32_t from_index = from_word >> 8;
    uint32_t from_zone = from_place;
    if (place_sum <= 10u) {
        from_index = 0;
        from_zone = place_sum;
    }
    uint32_t initial_to_index = to_word >> 8;

    uint32_t state = Command_State;
    uint32_t mode = state & 0x7fu;
    if (mode != 0u) {
        if (mode == 1u) {
            Command_State = state & 0xffffbfffu;
        }
        return;
    }

    uint32_t how_bits = (((how >> 5) & 1u) << 1) | ((how >> 4) & 1u);
    uint32_t *card_ptr = (uint32_t *)CALL(Card_At, from_player, from_zone, from_index);
    uint32_t old_word = *card_ptr;
    uint32_t new_word = (((((how & 1u) << 3) | (how_bits & 3u)) << 19) |
                         (old_word & 0xff07ffffu));
    *card_ptr = new_word;

    /* a monster of its owner's going to the graveyard: unless it is a token, Last Will may answer */
    if (from_player == to_player && (int32_t)from_zone < 5 && to_place == 0xeu) {
        if ((how & 8u) == 0u) {
            uint32_t kind = (uint16_t)CALL(Card_Kind, new_word & 0xfffu);
            int not_token = (kind < 0x780u);
            if (!not_token) {
                kind = (uint16_t)CALL(Card_Kind, (*card_ptr) & 0xfffu);
                not_token = (kind > 0x783u);
            }
            if (not_token) {
                uint32_t *player_state = (uint32_t *)(ADDR(Player_State) + from_player * 0xd44u);
                *player_state = *player_state | 0x01000000u;
            }
        }
    }

    if (to_place >= 0xbu && to_place <= 0xdu) {
        *card_ptr = new_word & 0xffe7bfffu;
    }

    CALL(Card_Copy, (uint32_t *)ADDR(Moving_Card), card_ptr);

    uint32_t to_index = initial_to_index;
    switch (to_place) {
    case 0xbu:
        to_index = (uint32_t)*(uint8_t *)(ADDR(Player_HandCount) + to_player * 0xd44u);
        CALL(Player_SetFlag, to_player, 4, 1);
        break;
    case 0xcu:
        if (to_index != 0u) {
            to_index = ((uint32_t)*(uint16_t *)(ADDR(Player_GraveCount) + to_player * 0xd44u)) >> 8;
        }
        break;
    case 0xdu:
        if (to_index != 0u) {
            to_index = ((uint32_t)*(uint16_t *)(ADDR(Player_HandCount) + to_player * 0xd44u)) >> 8;
        }
        break;
    case 0xeu:
        if (to_index != 0u) {
            to_index = (uint32_t)*(uint8_t *)(ADDR(Player_GraveCount) + to_player * 0xd44u);
        }
        break;
    case 0xfu:
        if (to_index != 0u) {
            to_index = (uint32_t)*(uint8_t *)(ADDR(Player_BanishedCount) + to_player * 0xd44u);
        }
        break;
    }

    uint32_t from_bits = (((from_player ^ (uint8_t)old_spot) & 1u) ^ old_spot) & 0xc001u;
    uint32_t from_spot_base = (((from_index & 0xffu) << 5) | (from_zone & 0x1fu)) << 1;
    uint16_t from_spot = (uint16_t)(from_spot_base | from_bits);

    uint32_t result = CALL(Card_IsInDefense, from_spot & 1u, (from_spot >> 1) & 0x1fu,
                           (from_spot >> 6) & 0xffu);
    from_spot = (uint16_t)((from_spot & 0xbfffu) | ((result & 1u) << 14));

    result = CALL(Card_IsFaceUp, from_spot & 1u, (from_spot >> 1) & 0x1fu,
                  (from_spot >> 6) & 0xffu);
    from_spot = (uint16_t)((from_spot & 0x7fffu) | (result << 15));

    uint32_t to_spot_base = (((to_index & 0xffu) << 5) | (to_place & 0x1fu)) << 1;
    uint32_t to_bits = (((to_player ^ (from_index & 0xffu)) & 1u) ^ from_index) & 0xc001u;
    uint16_t to_spot = (uint16_t)(to_spot_base | to_bits);

    CALL(Card_TakeAway, from_spot & 1u, (from_spot >> 1) & 0x1fu,
         (from_spot >> 6) & 0xffu);

    uint32_t put_flags = (to_place == 0xfu) ? 0u : (((uint32_t)to_spot >> 6) & 0xffu);
    if ((how & 0x40u) != 0u) {
        uint8_t place_bits = (uint8_t)(((uint8_t)from_zone) << 2);
        uint8_t packed = (uint8_t)(((from_spot >> 14) & 1u) | place_bits);
        packed = (uint8_t)((packed << 1) | ((from_spot >> 15) & 1u));
        packed = (uint8_t)((packed << 1) | (from_player & 0xfu));
        put_flags = ((uint32_t)packed << 8) | 0x40u;
    }

    CALL(Card_PutAt, to_spot & 1u, (to_spot >> 1) & 0x1fu, put_flags,
         (uint32_t *)ADDR(Moving_Card));

    result = CALL(Card_IsInDefense, to_spot & 1u, (to_spot >> 1) & 0x1fu,
                  (to_spot >> 6) & 0xffu);
    to_spot = (uint16_t)((to_spot & 0xbfffu) | ((result & 1u) << 14));

    result = CALL(Card_IsFaceUp, to_spot & 1u, (to_spot >> 1) & 0x1fu,
                  (to_spot >> 6) & 0xffu);
    to_spot = (uint16_t)((to_spot & 0x7fffu) | (result << 15));

    CALL(Command_ShowCardMove, Moving_Card & 0xfffu, &from_spot, &to_spot);

    uint32_t end_state = Command_State;
    end_state = end_state ^ (((end_state + 1u) ^ end_state) & 0x7fu);
    Command_State = end_state;
}

/* EVENT_PUT_ON_FIELD: takes the card the event names out of its pile and lays it on the table */
GAME_FN(0x409700, CDECLCALL, void, Command_PutOnField, (void)) {
    uint32_t pile_card = (uint32_t)Event_Arg1;      /* player | place << 1 | serial << 8 of a card in a pile */
    uint32_t zone = (pile_card >> 1) & 0x7f;
    uint32_t serial = pile_card >> 8;
    uint32_t player = pile_card & 1;

    uint32_t found = CALL(Card_FindLocation, serial);
    uint16_t to = (uint16_t)(found >> 16);          /* first its index in the pile, then the spot it goes to */

    uint32_t target = Event_Arg2 & 0xffff;          /* the player and place to put it on */
    uint32_t to_player = target & 1;
    uint32_t zone_extra = target >> 8;
    uint32_t to_zone = (target >> 1) & 0x7f;

    uint16_t how = (uint16_t)Event_Arg3;            /* face up in the low byte, defense in the high one */
    uint32_t face_up = how & 0xff;
    uint32_t defense = (how >> 8) & 0xff;

    uint32_t step = Command_State & 0x7f;

    if (step == 0) {
        uint32_t moving = CALL(CardViews_AnyMoving, Duel_CardViews);
        if ((moving & 0xff) == 0) {
            uint32_t card = CALL(Card_At, player, zone, (uint32_t)to);
            uint32_t word = *(uint32_t *)card;
            word &= 0xff1fffff;
            *(uint32_t *)card = word;
            CALL(Card_Copy, ADDR(Moving_Card), card);        /* Moving_Card: &Moving_Card */

            uint32_t base = ((((to & 0xff) << 5) | (zone & 0x1f)) << 1);
            uint32_t player_bit = player;
            player_bit ^= (zone & 0xff);
            player_bit &= 1;
            player_bit ^= zone;
            player_bit &= 0xc001;
            uint16_t from = (uint16_t)(base | player_bit);

            uint32_t is_defense = CALL(Card_IsInDefense,
                                     (uint32_t)(from & 1),
                                     (uint32_t)((from >> 1) & 0x1f),
                                     (uint32_t)((from >> 6) & 0xff));
            from = (uint16_t)((from & 0xbfff) | ((is_defense & 1) << 14));

            uint32_t is_face_up = CALL(Card_IsFaceUp,
                                     (uint32_t)(from & 1),
                                     (uint32_t)((from >> 1) & 0x1f),
                                     (uint32_t)((from >> 6) & 0xff));
            from = (uint16_t)((from & 0x7fff) | ((is_face_up & 1) << 15));

            uint32_t toggle = ((to_player ^ (to & 0xff)) & 1);
            to = (uint16_t)(to ^ toggle);

            uint32_t place_bits = (((zone_extra + to_zone) << 1) & 0x3e) ^ (to & 1);
            uint32_t face_bits = ((face_up << 1) | (defense & 1)) << 14;
            to = (uint16_t)((place_bits | face_bits) & 0xffff);

            CALL(Card_TakeAway,
                       (uint32_t)(from & 1),
                       (uint32_t)((from >> 1) & 0x1f),
                       (uint32_t)((from >> 6) & 0xff));

            uint32_t to32 = (uint32_t)to;
            CALL(Card_PutAt,
                       to32 & 1,
                       (to32 >> 1) & 0x1f,
                       (defense << 8) | face_up,
                       ADDR(Moving_Card));

            uint32_t kind = Moving_Card & 0xfff;
            CALL(Command_ShowCardMove, kind, (uint32_t)&from, (uint32_t)&to);

            uint32_t prev = Command_State;
            uint32_t bump = ((prev + 1) ^ prev) & 0x7f;
            Command_State = prev ^ bump;
        }
    } else if (step == 1) {
        uint32_t prev = Command_State;
        Command_State = prev & 0xffffbfff;
    }
}
