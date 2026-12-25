#include "../cards.h"
#include "../types/std.h"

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
