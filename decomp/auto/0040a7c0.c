#include "../decomp.h"

/* Tosses a coin, adds its effect to the duel field and waits until no effect reports itself running. */
GAME_FN(0x40a7c0, CDECLCALL, void, Command_TossCoin, (void)) {
    uint8_t *frame = (uint8_t *)guest_frame();
    uint8_t *color = frame + 8;
    uint8_t *ref = frame + 0xc;

    uint32_t guess_zero = (Event_Arg1 == 0) ? 1u : 0u;
    uint32_t fell_zero = (GAME_VAR(uint16_t, ADDR(Event_Arg2)) == 0) ? 1u : 0u;
    uint32_t state = Command_State;

    if ((state & 0x7f) == 0) {
        uint32_t changed = (state + 1) ^ state;
        changed &= 0x7f;
        Command_State = state ^ changed;

        uint32_t spot = (uint32_t)GAME_VAR(uint8_t, ADDR(Event_Arg3)) & 0x1f;
        spot |= 0xc000;
        spot <<= 1;
        spot |= (uint32_t)(GAME_VAR(uint16_t, ADDR(Event_Current)) >> 15);
        *(uint16_t *)color = (uint16_t)spot;

        uint32_t effect;
        uint32_t allocated = CALL(Mem_Alloc, 0x134);
        if (allocated != 0) {
            effect = CALL(CoinEffect_Construct, allocated, (uint32_t)color, fell_zero, guess_zero, 1u);
        } else {
            effect = 0;
        }

        uint32_t base = (uint32_t)DuelField_Instance;
        uint32_t effects = base + 0x1328;

        *(uint32_t *)(ref + 4) = 0;
        *(uint32_t *)(ref + 0) = ADDR(EffectRef_Vtable);
        *(uint32_t *)(ref + 0xc) = 0;
        *(uint32_t *)(ref + 0x8) = 0;
        CALL_THIS(GAME_VAR(uint32_t, ADDR(EffectRef_Vtable) + 0x4), (uint32_t)ref);

        if (effect != 0) {
            *(uint32_t *)(ref + 4) = effect;
            *(uint32_t *)(ref + 0xc) = (uint32_t)ref;
            *(uint32_t *)(ref + 0x8) = (uint32_t)ref;
        }

        uint32_t pos = *(uint32_t *)(effects + 8);
        CALL(Vector_InsertEffectRef, effects, pos, (uint32_t)ref);

        *(uint32_t *)(ref + 0) = ADDR(EffectRef_Vtable);
        CALL(SharedRef_Release, (uint32_t)ref);
    }

    uint32_t base = (uint32_t)DuelField_Instance;
    uint32_t current = *(uint32_t *)(base + 0x132c);
    if (current != *(uint32_t *)(base + 0x1330)) {
        do {
            uint32_t object = *(uint32_t *)(current + 4);
            uint32_t vtable = *(uint32_t *)object;
            uint32_t running = CALL_THIS(*(uint32_t *)(vtable + 4), object);
            if ((running & 0xff) != 0) {
                return;
            }
            current += 0x10;
        } while (current != *(uint32_t *)(base + 0x1330));
    }

    Command_State &= ~0x4000u;
}
