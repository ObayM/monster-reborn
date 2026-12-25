#include "../cards.h"
#include "../types/std.h"

/* Turns a card's "negated" flag on or off, and hangs the animation object for it on the duel screen. */

/* steps the command on: the low 7 bits of its state count the steps */
static uint32_t next_step(void) {
    uint32_t state = Command_State;
    state ^= ((state + 1u) ^ state) & 0x7fu;
    Command_State = state;
    return state;
}

/* ends the command: clears the bit that keeps it running */
static uint32_t end_command(void) {
    uint32_t state = Command_State;
    state &= 0xffffbfffu;
    Command_State = state;
    return state;
}

GAME_FN(0x408730, CDECLCALL, uint32_t, Command_DisableCard, (void)) {
    uint8_t *frame = (uint8_t *)guest_frame();

    uint32_t current = Event_Current;
    uint32_t player = (current & 0xffff) >> 15;
    uint32_t place = (uint32_t)Event_Arg1;
    uint32_t arg3 = (uint32_t)Event_Arg3;
    FIELD(uint32_t, frame, 0x14) = arg3;

    /* wait until every effect shown on the duel screen says it is done */
    uint32_t screen = (uint32_t)DuelField_Instance;
    uint32_t link = FIELD(uint32_t, screen, 0x132c);
    if (link != FIELD(uint32_t, screen, 0x1330)) {
        do {
            uint32_t shown = FIELD(uint32_t, link, 4);
            uint32_t vtable = FIELD(uint32_t, shown, 0);
            uint32_t busy = CALL_THIS(FIELD(uint32_t, vtable, 4), shown);
            if ((uint8_t)busy != 0) {
                return busy;
            }
            link += 0x10;
        } while (link != FIELD(uint32_t, screen, 0x1330));
    }

    if (STEP != 0 || (int32_t)place > 10) {
        return end_command();
    }

    uint32_t offset = place * 0x90u + player * 0xd44u;
    if ((FIELD(uint32_t, ADDR(Place_Card), offset) & 0xfffu) == 0) {
        return end_command();
    }

    uint32_t set_to = Event_Arg2 & 0xffffu;
    CALL(Place_SetFlag, player, place, PLACE_FLAG_NEGATED, set_to);

    if ((uint16_t)Event_Arg2 == 0) {
        return next_step();
    }
    if (FIELD(uint32_t, frame, 0x14) != 0) {
        return next_step();
    }

    /* build the spot the animation is shown at: player, zone, place in the zone, and how the card lies */
    uint16_t at = ORIG_STACK(uint16_t, 0x10);   /* whatever earlier calls left there */
    uint8_t owner = (uint8_t)(player ^ (uint32_t)(at & 0xffu));
    owner &= 1;
    at = (uint16_t)(at ^ (uint16_t)(uint32_t)owner);
    FIELD(uint16_t, frame, 0x10) = at;

    uint32_t zone;
    if ((int32_t)place >= 10) {
        zone = 10;
    } else {
        zone = (place / 5u) * 5u;
    }

    uint32_t merged = FIELD(uint32_t, frame, 0x10);
    merged = (merged & 0xffc1u) | ((zone & 0x1fu) << 1);
    FIELD(uint16_t, frame, 0x10) = (uint16_t)merged;

    uint32_t in_zone;
    if ((int32_t)place >= 10) {
        in_zone = 0;
    } else {
        in_zone = place % 5u;
    }

    uint32_t lying = (uint32_t)FIELD(uint8_t, ADDR(Place_Flags), offset);   /* defense position and face up */
    merged = (((lying << 8) | (in_zone & 0xffu)) << 6) | ((uint32_t)FIELD(uint8_t, frame, 0x10) & 0x3fu);
    FIELD(uint16_t, frame, 0x10) = (uint16_t)merged;

    /* fold the spot into the word from Event_Arg3, field by field */
    uint32_t word = FIELD(uint32_t, frame, 0x14);
    uint32_t at_word = FIELD(uint32_t, frame, 0x10);
    uint8_t at_low = (uint8_t)(at_word & 0xffu);
    word ^= at_word;
    word &= 0x7ffeu;
    word ^= at_word;
    uint16_t effect = (uint16_t)word;
    FIELD(uint16_t, frame, 0x14) = effect;

    word = FIELD(uint32_t, frame, 0x14);
    word ^= at_word;
    word &= 0x4000u;
    effect ^= (uint16_t)word;
    FIELD(uint16_t, frame, 0x14) = effect;

    uint8_t low = (uint8_t)FIELD(uint16_t, frame, 0x14);
    low ^= at_low;
    word = (uint32_t)low & 0x3eu;
    effect ^= (uint16_t)word;
    FIELD(uint16_t, frame, 0x14) = effect;

    word = FIELD(uint32_t, frame, 0x14);
    word ^= at_word;
    word &= 0x3fc0u;
    effect ^= (uint16_t)word;
    FIELD(uint16_t, frame, 0x14) = effect;

    /* the effect object to show, and a shared reference to it for the screen's list */
    uint32_t created = 0;
    uint32_t allocated = CALL(Mem_Alloc, 0xa4);
    if (allocated != 0) {
        created = CALL(DisableEffect_Construct, allocated, frame + 0x14);
    }

    screen = (uint32_t)DuelField_Instance;
    SharedRef *ref = (SharedRef *)(frame + 0x18);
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

    uint32_t pos = FIELD(uint32_t, screen, 0x1330);
    CALL(Vector_InsertEffectRefs, screen + 0x1328, pos, 1, ref);

    SharedRef *entered = ref->next;
    ref->vtbl = ADDR(EffectRef_Vtable);

    if (entered == NULL) {
        return next_step();
    }

    if (entered == ref) {
        uint32_t held = FIELD(uint32_t, frame, 0x1c);
        if (held == 0) {
            return next_step();
        }
        uint32_t held_vtable = FIELD(uint32_t, held, 0);
        CALL_THIS(FIELD(uint32_t, held_vtable, 0), held, 1);
        return next_step();
    }

    SharedRef *prev = ref->prev;
    entered->prev = prev;
    prev = ref->prev;
    entered = ref->next;
    prev->next = entered;

    return next_step();
}
