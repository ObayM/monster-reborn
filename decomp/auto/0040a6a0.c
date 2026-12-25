#include "../cards.h"
#include "../types/std.h"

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
