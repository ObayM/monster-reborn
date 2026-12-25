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
