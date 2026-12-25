#include "../types/anim.h"
#include "../types/duel_field.h"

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
