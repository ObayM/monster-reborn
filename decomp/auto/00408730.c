#include "../types/anim.h"
#include "../cards.h"
#include "../types/duel_field.h"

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
