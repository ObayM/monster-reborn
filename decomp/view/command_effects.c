/* Animated commands: Destiny Board, Exodia, coins, dice */
#include "../types/anim.h"
#include "../cards.h"
#include "../types/duel_field.h"

/* One letter of the Destiny Board appears on the field. */
GAME_FN(0x409940, CDECLCALL, void, Command_ShowSpiritLetter, (void)) {
    uint32_t player = (Event_Current & 0xffffu) >> 15;
    uint32_t letter_index = Event_Arg2 & 0xffffu;
    uint32_t kind = Event_Arg1;

    if (STEP == 0) {
        uint32_t saved = ORIG_STACK(uint32_t, 0x8);
        uint32_t base = saved ^ ((player ^ saved) & 1);
        int32_t letter = (int32_t)letter_index % 5;
        uint32_t word = (base & 0xc00bu) | (((uint32_t)letter & 0xffu) << 6) | 0xau;
        uint32_t card = (saved & 0xffff0000u) | (word & 0xffffu);

        uint32_t effect = CALL(Mem_Alloc, 0x130);
        if (effect != 0)
            effect = (uint32_t)CALL(BoardEffect_Construct, effect, kind, &card, 0);

        DuelField *duel = DuelField_Instance;
        Vector *effects = &FIELD(Vector, duel, 0x1328);

        SharedRef ref;
        ref.obj = NULL;
        ref.vtbl = ADDR(EffectRef_Vtable);
        ref.prev = NULL;
        ref.next = NULL;
        CALL_THIS(GAME_VAR(uint32_t, ADDR(EffectRef_Vtable) + 0x4), &ref);

        if (effect != 0) {
            ref.obj = (void *)effect;
            ref.prev = &ref;
            ref.next = &ref;
        }

        CALL(Vector_InsertEffectRef, effects, effects->last, &ref);

        ref.vtbl = ADDR(EffectRef_Vtable);
        CALL(SharedRef_Release, &ref);

        uint32_t state = Command_State;
        Command_State = state ^ (((state + 1) ^ state) & 0x7fu);   /* on to the next step */
        return;
    }

    if (STEP == 1) {
        DuelField *duel = DuelField_Instance;
        Vector *effects = &FIELD(Vector, duel, 0x1328);

        for (SharedRef *it = (SharedRef *)effects->first; it != (SharedRef *)effects->last; it++) {
            if ((uint8_t)VCALL(it->obj, 0x04) != 0)
                return;
        }
        END_COMMAND();
    }
}

/* bumps the 7 bit step counter */
static uint32_t StepOn(void)
{
    uint32_t state = Command_State;
    uint32_t next = state ^ (((state + 1) ^ state) & 0x7f);

    Command_State = next;
    return next;
}

/* Fades the duel field, then shows a letter for every card of the Destiny Board lying in the player's spell
 * zones, then waits until the effects are done. */
GAME_FN(0x409ab0, CDECLCALL, uint32_t, Command_ShowDestinyBoard, (void)) {
    uint32_t player = (Event_Current & 0xffff) >> 15;
    uint32_t step = Command_State & 0x7f;

    if (step == 0) {
        uint32_t fade = CALL(Mem_Alloc, 0x10);
        if (fade != 0)
            fade = CALL(SceneFade_Construct, fade);

        DuelField *screen = DuelField_Instance;
        SharedRef ref;
        CALL(SharedRef_InitEffect, &ref, 0, 0);
        VCALL(&ref, 4);
        if (fade != 0) {
            ref.obj = (void *)fade;
            ref.prev = &ref;
            ref.next = &ref;
        }
        CALL(Vector_InsertEffectRef, &screen->overlays, screen->overlays.last, &ref);
        CALL(SharedRef_DestructEffect, &ref);
        return StepOn();
    }

    if (step != 1) {
        DuelField *screen = DuelField_Instance;
        for (SharedRef *ref = (SharedRef *)screen->overlays.first; ref != (SharedRef *)screen->overlays.last; ref++) {
            uint32_t busy = VCALL(ref->obj, EFFECT_IS_BUSY);
            if (busy & 0xff)
                return busy;
        }
        return Command_State &= ~0x4000u;
    }

    uint32_t slot = ORIG_STACK(uint32_t, 0x8);      /* whatever earlier calls left there */
    uint16_t spot = (slot & 0xffcb) | 0xa;
    spot = (spot & 0xfffe) | (player & 1);

    uint32_t spell_cards = ADDR(SpellPlace_Card) + SIDE * player;
    for (uint32_t letter = 0; letter < 5; letter++) {
        for (uint32_t zone = 0; zone < 5; zone++) {
            uint32_t id = CALL(Card_FromKind, (uint16_t)DestinyBoard_Cards[letter]);
            if ((uint16_t)id == ((Place *)(spell_cards + zone * 0x90))->card.id) {
                uint32_t found_spot = (slot & 0xffff0000) | (uint16_t)((zone & 0xff) << 6 | (spot & 0xc03f));
                uint32_t effect = CALL(Mem_Alloc, 0x130);
                if (effect != 0)
                    effect = CALL(BoardEffect_Construct, effect, letter, &found_spot, 1);

                DuelField *screen = DuelField_Instance;
                SharedRef ref;
                ref.vtbl = ADDR(EffectRef_Vtable);
                ref.obj = NULL;
                ref.next = NULL;
                ref.prev = NULL;
                CALL_THIS(EffectRef_Vtable[1], &ref);
                if (effect != 0) {
                    ref.obj = (void *)effect;
                    ref.prev = &ref;
                    ref.next = &ref;
                }
                CALL(Vector_InsertEffectRef, &screen->overlays, screen->overlays.last, &ref);
                CALL(SharedRef_DestructEffect, &ref);
                break;
            }
        }
    }
    return StepOn();
}

typedef struct Mgr {
    uint8_t pad0[0x1328];
    Vector effects;     /* 0x1328  shared refs to the effects on the field */
} Mgr;

typedef struct SlotEntry {
    uint8_t pad0[0x10];
    uint32_t card_id;   /* 0x10 */
    uint8_t pad14[0x0c];
    uint8_t unknown20;  /* 0x20 */
} SlotEntry;
_Static_assert(offsetof(Mgr, effects) == 0x1328, "Mgr");
_Static_assert(offsetof(SlotEntry, card_id) == 0x10 && offsetof(SlotEntry, unknown20) == 0x20, "SlotEntry");

static void ShowExodia_AdvanceStep(void)
{
    uint32_t state = Command_State;
    state ^= ((state + 1) ^ state) & 0x7fu;
    Command_State = state;
}

/* lets every effect on the field run once, in vector order; true while one of them still has work */
static int Field_EffectsBusy(Mgr *mgr)
{
    SharedRef *node = (SharedRef *)mgr->effects.first;
    SharedRef *end = (SharedRef *)mgr->effects.last;

    while (node != end) {
        void *object = node->obj;
        if ((uint8_t)VCALL(object, 4)) return 1;
        end = (SharedRef *)mgr->effects.last;   /* an effect may have put another one in the vector */
        node++;
    }
    return 0;
}

/* keeps an effect on the field as a new shared ref */
static void Field_KeepEffect(Mgr *mgr, uint32_t effect)
{
    SharedRef node;

    CALL(SharedRef_InitEffect, &node, 0, 0);
    CALL(SharedRef_Set, &node, effect);
    CALL(Vector_InsertEffectRef, &mgr->effects, mgr->effects.last, &node);
    CALL(SharedRef_DestructEffect, &node);
}

/* the exodia win, step by step: fades for the pieces in hand, then the sound cue */
GAME_FN(0x409d00, CDECLCALL, void, Command_ShowExodia, (void)) {
    uint32_t state = Command_State;
    uint32_t player = (Event_Current & 0xffffu) >> 15;

    switch (state & 0x7f) {
    case 0:
        if ((state & 0x3f80u) == 0) CALL(Duel_PlayNullCue, player);
        ShowExodia_AdvanceStep();
        return;

    case 1:
        if ((uint8_t)CALL(EffectList_AnyBusy, (uint8_t *)(uintptr_t)DuelField_Instance + 0x1324)) return;
        ShowExodia_AdvanceStep();
        return;

    case 2: {
        /* a fade on each exodia piece in hand, one piece every 16 frames of the counter in bits 7..13 */
        if ((state & 0x780u) == 0) {
            Vector *views = (Vector *)(uintptr_t)(Duel_CardViews + player * 0x460u);
            uint8_t *first = views->first;
            int32_t count = 0;

            if (first) count = (int32_t)(views->last - first) >> 4;
            for (int32_t i = 0; i < count; i++) {
                uint32_t entry = CALL(CardViews_Get, player, PLACE_HAND, i);
                uint32_t current = Command_State;
                uint32_t piece = (current >> 11) & 7;
                uint16_t kind = *(uint16_t *)&Exodia_Pieces[piece];
                SlotEntry *slot = (SlotEntry *)(uintptr_t)entry;
                uint32_t card_id = slot->card_id;
                uint32_t packed = (entry & 0xffff0000u) | kind;

                if (card_id != (CALL(Card_FromKind, packed) & 0xffffu)) continue;

                slot->unknown20 = 0;
                uint32_t effect = 0;
                uint32_t mem = CALL(Mem_Alloc, 0x24);
                if (mem != 0) effect = CALL(CardFadeEffect_Construct, (void *)(uintptr_t)mem, entry);
                Field_KeepEffect((Mgr *)(uintptr_t)DuelField_Instance, effect);
                break;
            }
        }

        /* count a frame in bits 7..13 of the state, on to the next step after 0x50 of them */
        uint32_t v = Command_State;
        v ^= (((v & 0xffffff80u) + 0x80u) ^ v) & 0x3f80u;
        Command_State = v;
        if ((v & 0x3f80u) >= 0x2800u) {
            v ^= ((v + 1) ^ v) & 0x7fu;
            Command_State = v;
        }
        return;
    }

    case 3: {
        Mgr *mgr = (Mgr *)(uintptr_t)DuelField_Instance;
        if (Field_EffectsBusy(mgr)) return;

        uint32_t cue = CALL(Mem_Alloc, 0x18);
        if (cue != 0) {
            CALL(ScreenObject_Construct, (void *)(uintptr_t)cue, 1);
            FIELD(uint32_t, cue, 0x10) = 0;
            FIELD(uint32_t, cue, 0x14) = 0;
            FIELD(uint32_t, cue, 0) = ADDR(SoundCue_Vtable);
            FIELD(uint8_t, cue, 4) = 0;
        }
        Field_KeepEffect((Mgr *)(uintptr_t)DuelField_Instance, cue);
        ShowExodia_AdvanceStep();
        return;
    }

    case 4:
        if (Field_EffectsBusy((Mgr *)(uintptr_t)DuelField_Instance)) return;
        ShowExodia_AdvanceStep();
        return;

    case 5: {
        uint32_t effect = 0;
        uint32_t mem = CALL(Mem_Alloc, 0xbc);
        if (mem != 0) effect = CALL(ExodiaEffect_Construct, (void *)(uintptr_t)mem);

        Mgr *mgr = (Mgr *)(uintptr_t)DuelField_Instance;
        SharedRef node;
        node.obj = NULL;
        node.vtbl = ADDR(EffectRef_Vtable);
        node.prev = NULL;
        node.next = NULL;
        CALL(SharedRef_Set, &node, effect);
        CALL(Vector_InsertEffectRef, &mgr->effects, mgr->effects.last, &node);
        CALL(SharedRef_DestructEffect, &node);
        ShowExodia_AdvanceStep();
        return;
    }

    case 6: {
        if (Field_EffectsBusy((Mgr *)(uintptr_t)DuelField_Instance)) return;
        uint32_t v = Command_State;
        v &= 0xffffbfffu;
        Command_State = v;
        return;
    }

    default:
        return;
    }
}

/* whether any of the refs in the list at self+8 still reports busy: each is asked through
 * its object's vtable, and the first yes comes back with the answer's low byte set to 1 */
GAME_FN(0x40a0a0, THISCALL, uint32_t, EffectList_AnyBusy, (uint8_t *self)) {
    SharedRef *ref = FIELD(SharedRef *, self, 8);
    uint32_t end = FIELD(uint32_t, self, 0xc);
    while ((uint32_t)ref != end) {
        uint32_t busy = VCALL(ref->obj, 4);
        if (busy & 0xff)
            return (busy & ~0xffu) | 1;
        end = FIELD(uint32_t, self, 0xc);
        ++ref;
    }
    return end & ~0xffu;
}

/* The "show a card list" command: at step 0 it builds the link effect named by the two
 * spots in the arguments and hangs it on the duel field, then it waits while anything
 * in that list is busy, adds the link and ends the command. */
GAME_FN(0x40a0d0, CDECLCALL, uint32_t, Command_ShowCardList, (void)) {
    uint32_t card = CALL(Card_FromKind, Event_Arg3) & 0xffff;

    if (STATE & 0x7f) {
        Vector *refs = (Vector *)((uint8_t *)DuelField_Instance + 0x1328);
        SharedRef *ref = (SharedRef *)refs->first;
        SharedRef *end = (SharedRef *)refs->last;
        while (ref != end) {
            uint32_t busy = VCALL(ref->obj, 4);
            if (busy & 0xff)
                return busy;
            end = (SharedRef *)refs->last;
            ++ref;
        }
        CALL(Place_AddLink, GAME_VAR(uint16_t, ADDR(Event_Arg2)), Event_Arg1, 1);
        return END_COMMAND();
    }

    NEXT_STEP();

    /* the arguments are TABLE_SPOTs; turn them into the player | place << 1 form a link takes */
    uint32_t from_spot = Event_Arg1;
    uint32_t to_spot = Event_Arg2;
    from_spot = (from_spot & 1) | ((from_spot >> 7) & 0x3e);
    to_spot = (to_spot & 1) | ((to_spot >> 7) & 0x3e);

    void *obj = (void *)CALL(Mem_Alloc, 0x20);
    uint32_t effect = obj ? CALL(LinkEffect_Construct, obj, card, &to_spot, &from_spot) : 0;

    Vector *refs = (Vector *)((uint8_t *)DuelField_Instance + 0x1328);

    SharedRef ref;
    ref.obj = NULL;
    ref.vtbl = ADDR(EffectRef_Vtable);
    ref.next = NULL;
    ref.prev = NULL;
    CALL_THIS(EffectRef_Vtable[1], &ref);
    if (effect) {
        ref.obj = (void *)effect;
        ref.prev = &ref;
        ref.next = &ref;
    }
    CALL(Vector_InsertEffectRef, refs, (uint32_t)refs->last, &ref);
    return CALL(SharedRef_DestructEffect, &ref);
}

/* Equips a monster: builds the lasting effect tying the two cards together and links their places. */
GAME_FN(0x40a230, CDECLCALL, void, Command_LinkCard, (void)) {
    if (STEP == 0) {
        GO_TO_STEP(1);

        uint32_t player = Event_Arg1 & 1;
        uint32_t place = Event_Arg1 >> 8;
        Place *target = PLACE_OF(player, place);
        uint32_t card_id = target->card.id;
        uint16_t target_spot = (uint16_t)(player | (place & 0x1f) << 1 | target->face_up << 15);
        uint16_t from_spot = (uint16_t)((Event_Arg2 & 1) | (Event_Arg2 >> 7 & 0x3e));

        uint32_t effect = 0;
        uint32_t memory = CALL(Mem_Alloc, 0x20);
        if (memory != 0)
            effect = CALL(LinkEffect_Construct, memory, card_id, &from_spot, &target_spot);

        Vector *refs = (Vector *)((uint8_t *)DuelField_Instance + 0x1328);

        SharedRef ref;
        ref.obj = NULL;
        ref.vtbl = ADDR(EffectRef_Vtable);
        ref.prev = NULL;
        ref.next = NULL;
        CALL_THIS(EffectRef_Vtable[1], &ref);

        if (effect != 0) {
            ref.obj = (void *)effect;
            ref.prev = &ref;
            ref.next = &ref;
        }

        CALL(Vector_InsertEffectRef, refs, refs->last, &ref);
        CALL(SharedRef_DestructEffect, &ref);
        return;
    }

    Vector *refs = (Vector *)((uint8_t *)DuelField_Instance + 0x1328);
    SharedRef *entry = (SharedRef *)refs->first;
    SharedRef *end = (SharedRef *)refs->last;

    while (entry != end) {
        if (VCALL(entry->obj, 4) & 0xff)
            return;
        end = (SharedRef *)refs->last;
        entry++;
    }

    uint32_t spot = (uint16_t)Event_Arg2;
    uint32_t from = Event_Arg1;
    uint32_t link = ((uint32_t)end & 0xffff0000u) | Event_Arg3;
    CALL(Place_AddLink, spot, from, link);

    END_COMMAND();
}

typedef struct {
    uint8_t unknown_00[0x0c];
    volatile uint32_t zone;     /* 0x0c  later the spot of the arrival animation */
    uint32_t card;              /* 0x10 */
    volatile uint32_t face_up;  /* 0x14 */
    volatile uint32_t defense;  /* 0x18  later the spot of the summon effect */
    SharedRef ref;              /* 0x1c */
} SpecialSummonFrame;

/* Places the special summoned card, shows its arrival, then waits for the field's effects to finish. */
GAME_FN(0x40a3c0, CDECLCALL, uint32_t, Command_SpecialSummon, (void)) {
    SpecialSummonFrame *frame = (SpecialSummonFrame *)guest_frame();
    uint32_t how = ((uint8_t *)&Event_Arg1)[1];
    uint32_t current = Event_Current;
    uint32_t zone = how >> 4;
    uint32_t defense = (how >> 1) & 1;
    uint32_t face_up = how & 1;
    frame->zone = zone;
    frame->defense = defense;
    frame->face_up = face_up;
    uint32_t card = (uint32_t)Event_Arg3 << 16 | (Event_Arg2 & 0xffff);
    frame->card = card;
    uint32_t player = (current >> 15) & 1;
    uint32_t found = CALL(Card_FromKind, card & 0xfff);
    frame->card = (frame->card & 0xfffff000) | (found & 0xfff);
    uint32_t id = frame->card & 0xfff;

    uint32_t state = Command_State;
    uint32_t step = state & 0x7f;
    if (step > 3)
        return step;

    switch (step) {
    case 0: {
        uint32_t put_zone = frame->zone;
        uint32_t put_defense = frame->defense;
        uint32_t put_face_up = frame->face_up;
        CALL(Place_PutMonster, player, put_zone, &frame->card, put_defense, put_face_up);

        uint32_t placed_zone = frame->zone;
        uint32_t state_at = ADDR(Place_State) + placed_zone * sizeof(Place) + (player & 1) * sizeof(Player);
        GAME_VAR(uint32_t, state_at) |= (1u << PLACE_FLAG_SPECIAL_SUMMONED) | (1u << PLACE_FLAG_POSITION_LOCKED);

        Card *placed = (Card *)CALL(Card_At, player, placed_zone, 0);
        uint16_t *summons = &COUNT(player, 2);
        Card stamped = *placed;
        uint32_t serial = *(uint8_t *)summons;
        uint32_t face = *(volatile uint8_t *)&frame->face_up;
        stamped.copy = serial;
        *placed = stamped;
        ++*summons;

        uint32_t sideways = *(volatile uint8_t *)&frame->defense;
        uint32_t lying = ((face << 1) | (sideways & 1)) & 0xff;
        uint32_t spot = lying << 8 | *(volatile uint8_t *)&frame->zone;
        *(uint16_t *)&frame->defense = spot << 6 | (player & 1);

        uint32_t effect = CALL(Mem_Alloc, 0x188);
        if (effect != 0)
            effect = CALL(SpSummonEffect_Construct, effect, id, (uint16_t *)&frame->defense);

        DuelField *screen = DuelField_Instance;
        volatile SharedRef *ref = &frame->ref;
        ref->obj = NULL;
        ref->vtbl = ADDR(EffectRef_Vtable);
        ref->prev = NULL;
        ref->next = NULL;
        CALL(SharedRef_Set, &frame->ref, effect);
        uint8_t *last = screen->overlays.last;
        CALL(Vector_InsertEffectRef, &screen->overlays, last, &frame->ref);
        CALL(SharedRef_DestructEffect, &frame->ref);

        DuelField *now = DuelField_Instance;
        VCALL(now->card_panel, 0x24, id);

        uint32_t next = Command_State & 0xffffc07f;
        next ^= ((next + 1) ^ next) & 0x7f;
        Command_State = next;
        return next;
    }
    case 1: {
        /* bits 7 to 13 count 8 calls */
        uint32_t counted = state ^ ((((state & ~0x7f) + 0x80) ^ state) & 0x3f80);
        Command_State = counted;
        if ((counted & 0x3f80) >= 0x400) {
            uint32_t next = counted & 0xffffc07f;
            Command_State = next ^ (((next + 1) ^ next) & 0x7f);
        }
        return counted & 0x3f80;
    }
    case 2: {
        uint32_t lying = (((uint8_t)face_up << 1) | (defense & 1)) & 0xff;
        uint32_t spot = lying << 8 | (uint8_t)zone;
        *(uint16_t *)&frame->zone = spot << 6 | (player & 1);

        CALL(CardAnim_Summon, id, (uint16_t *)&frame->zone);

        uint32_t next = Command_State;
        next ^= ((next + 1) ^ next) & 0x7f;
        Command_State = next;
        return next;
    }
    default: {
        DuelField *screen = DuelField_Instance;
        uint32_t entry = FIELD(uint32_t, screen, 0x132c);    /* overlays.first */
        uint32_t end = FIELD(uint32_t, screen, 0x1330);      /* overlays.last */
        if (entry == end) {
            END_COMMAND();
            return end;
        }
        for (;;) {
            uint32_t effect = GAME_VAR(uint32_t, entry + 4);
            uint32_t busy = VCALL(effect, EFFECT_IS_BUSY);
            if (busy & 0xff)
                return busy;
            end = FIELD(uint32_t, screen, 0x1330);
            entry += sizeof(SharedRef);
            if (entry == end)
                break;
        }
        END_COMMAND();
        return end;
    }
    }
}

/* Rolls a dice or coin: the new dice effect is hung on the field's list, then the effects
 * already there are asked in turn whether one of them answers with its own result */
GAME_FN(0x40a6a0, CDECLCALL, uint32_t, Command_RollDice, (void)) {
    uint32_t answer = (uint32_t)Event_Arg1;

    if (STEP == 0) {
        uint8_t sides = GAME_VAR(uint8_t, ADDR(Event_Arg2));
        NEXT_STEP();

        Event *current = &EVENTS.current;
        uint16_t roll = (uint16_t)(0x8000 | (sides & 0x1f) << 1 | current->player);

        uint8_t *frame = (uint8_t *)guest_frame();
        uint16_t *roll_slot = (uint16_t *)(frame + 0x8);
        SharedRef *ref = (SharedRef *)(frame + 0xc);
        *roll_slot = roll;

        uint32_t effect = 0;
        uint32_t dice = CALL(Mem_Alloc, 0xac);
        if (dice != 0) effect = CALL(DiceEffect_Construct, dice, roll_slot, answer);

        Vector *effects = &FIELD(Vector, DuelField_Instance, 0x1328);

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

        CALL(Vector_InsertEffectRef, effects, effects->last, ref);

        ref->vtbl = ADDR(EffectRef_Vtable);
        CALL(SharedRef_Release, ref);
    }

    Vector *effects = &FIELD(Vector, DuelField_Instance, 0x1328);
    for (SharedRef *it = (SharedRef *)effects->first; it != (SharedRef *)effects->last; ++it) {
        uint32_t found = VCALL(it->obj, 4);
        if (found & 0xff) return found;
    }

    END_COMMAND();
    return Command_State;
}

/* Tosses a coin, adds its effect to the duel field and waits until no effect reports itself running. */
GAME_FN(0x40a7c0, CDECLCALL, void, Command_TossCoin, (void)) {
    /* the coin's place and the reference go on the original's stack frame: the effect and the
     * field's vector keep their addresses after this command returns */
    uint8_t *frame = (uint8_t *)guest_frame();
    uint16_t *coin_place = (uint16_t *)(frame + 8);
    SharedRef *ref = (SharedRef *)(frame + 0xc);

    uint32_t guess_zero = (ARG(1) == 0);
    uint32_t fell_zero = (ARG(2) == 0);

    if (STEP == 0) {
        NEXT_STEP();

        *coin_place = (uint16_t)(((ARG(3) & 0x1f) | 0xc000) << 1 | PLAYER);

        uint32_t coin_effect = 0;
        uint32_t allocated = CALL(Mem_Alloc, 0x134);
        if (allocated != 0)
            coin_effect = CALL(CoinEffect_Construct, allocated, coin_place, fell_zero, guess_zero, 1);

        Vector *effects = &FIELD(Vector, DuelField_Instance, 0x1328);

        ref->obj = NULL;
        ref->vtbl = ADDR(EffectRef_Vtable);
        ref->prev = NULL;
        ref->next = NULL;
        CALL_THIS(EffectRef_Vtable[1], ref);

        if (coin_effect != 0) {
            ref->obj = (void *)coin_effect;
            ref->prev = ref;
            ref->next = ref;
        }

        CALL(Vector_InsertEffectRef, effects, effects->last, ref);

        ref->vtbl = ADDR(EffectRef_Vtable);
        CALL(SharedRef_Release, ref);
    }

    Vector *effects = &FIELD(Vector, DuelField_Instance, 0x1328);
    for (SharedRef *entry = (SharedRef *)effects->first; entry != (SharedRef *)effects->last; entry++) {
        void *effect = entry->obj;
        uint32_t running = VCALL(effect, 0x4);
        if ((running & 0xff) != 0)
            return;
    }

    END_COMMAND();
}

typedef struct {
    uint8_t unknown_00[0x08];
    uint16_t coin_place;        /* 0x08 */
    SharedRef ref;              /* 0x0c */
} CoinFrame;

/* tosses three coins for the event being carried out, then polls the coin effects until all have landed */
GAME_FN(0x40a900, CDECLCALL, void, Command_TossThreeCoins, (void)) {
    /* the coin's place and the reference go on the original's stack frame: the effect and the
     * field's vector keep their addresses after this command returns */
    CoinFrame *frame = (CoinFrame *)guest_frame();
    uint32_t guess_zero = (ARG(1) == 0);
    uint32_t heads = ~(Event_Arg2 & 0xffff);

    if (STEP == 0) {
        NEXT_STEP();

        frame->coin_place = (uint16_t)(((ARG(3) & 0x1f) | 0xc000) << 1 | PLAYER);

        uint32_t effect = CALL(Mem_Alloc, 0x134);
        if (effect != 0)
            effect = CALL(CoinEffect_Construct, effect, &frame->coin_place, heads, guess_zero, 3);

        DuelField *screen = DuelField_Instance;
        volatile SharedRef *ref = &frame->ref;
        ref->obj = NULL;
        ref->vtbl = ADDR(EffectRef_Vtable);
        ref->prev = NULL;
        ref->next = NULL;
        CALL_THIS(EffectRef_Vtable[1], ref);
        if (effect != 0) {
            ref->obj = (void *)effect;
            ref->next = (SharedRef *)ref;
            ref->prev = (SharedRef *)ref;
        }
        uint8_t *last = screen->overlays.last;
        CALL(Vector_InsertEffectRef, &screen->overlays, last, ref);
        ref->vtbl = ADDR(EffectRef_Vtable);
        CALL(SharedRef_Release, ref);
    }

    DuelField *screen = DuelField_Instance;
    uint32_t entry = FIELD(uint32_t, screen, 0x132c);    /* overlays.first */
    uint32_t end = FIELD(uint32_t, screen, 0x1330);      /* overlays.last */
    if (entry != end) {
        for (;;) {
            uint32_t effect = GAME_VAR(uint32_t, entry + 4);
            uint32_t busy = VCALL(effect, EFFECT_IS_BUSY);
            if (busy & 0xff)
                return;
            entry += sizeof(SharedRef);
            end = FIELD(uint32_t, screen, 0x1330);
            if (entry == end)
                break;
        }
    }
    END_COMMAND();
}
