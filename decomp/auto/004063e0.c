#include "../types/anim.h"
#include "../cards.h"
#include "../types/duel_field.h"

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
