#include "../types/std.h"

/* Rolls a dice or coin: the new dice effect is hung on the field's list, then the effects
 * already there are asked in turn whether one of them answers with its own result */
GAME_FN(0x40a6a0, CDECLCALL, uint32_t, Command_RollDice, (void)) {
    uint32_t state = Command_State;
    uint32_t answer = (uint32_t)Event_Arg1;

    if ((state & 0x7fu) == 0) {
        uint32_t sides = (uint32_t)GAME_VAR(uint8_t, ADDR(Event_Arg2));
        uint32_t step = ((state + 1u) ^ state) & 0x7fu;
        uint32_t stepped = state ^ step;
        Command_State = stepped;

        uint16_t current = GAME_VAR(uint16_t, ADDR(Event_Current));
        uint32_t kind = 0xc000u | (sides & 0x1fu);
        kind <<= 1;
        uint16_t roll = (uint16_t)(kind | ((uint32_t)current >> 15));

        uint8_t *frame = (uint8_t *)guest_frame();
        uint16_t *roll_slot = (uint16_t *)(frame + 0x8);
        SharedRef *ref = (SharedRef *)(frame + 0xc);
        *roll_slot = roll;

        uint32_t effect;
        uint32_t dice = CALL(Mem_Alloc, 0xacu);
        if (dice != 0) effect = CALL(DiceEffect_Construct, dice, roll_slot, answer);
        else effect = 0;

        uint32_t field = (uint32_t)DuelField_Instance;
        uint32_t effects = field + 0x1328u;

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

        uint32_t insert_at = *(uint32_t *)(effects + 8u);
        CALL(Vector_InsertEffectRef, effects, insert_at, ref);

        ref->vtbl = ADDR(EffectRef_Vtable);
        CALL(SharedRef_Release, ref);
    }

    uint32_t field = (uint32_t)DuelField_Instance;
    uint32_t it = *(uint32_t *)(field + 0x132cu);
    uint32_t end_at = field + 0x1330u;
    uint32_t end = *(uint32_t *)end_at;
    if (it != end) {
        do {
            uint32_t obj = *(uint32_t *)(it + 4u);
            uint32_t vtbl = *(uint32_t *)obj;
            uint32_t fn = *(uint32_t *)(vtbl + 4u);
            uint32_t found = CALL_THIS(fn, obj);
            if ((found & 0xffu) != 0) return found;
            end = *(uint32_t *)end_at;
            it += 0x10u;
        } while (it != end);
    }

    uint32_t cleared = Command_State;
    cleared &= 0xffffbfffu;
    Command_State = cleared;
    return cleared;
}
