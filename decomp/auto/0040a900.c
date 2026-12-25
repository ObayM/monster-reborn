#include "../types/std.h"

/* tosses three coins for the event being carried out, then polls the coin effects until all have landed */
GAME_FN(0x40a900, CDECLCALL, void, Command_TossThreeCoins, (void)) {
    uint8_t *frame = (uint8_t *)guest_frame();
    uint32_t match;
    uint32_t not_fell;
    uint32_t state;
    uint32_t duel_field, entry, end, updated;

    match = (Event_Arg1 == 0) ? 1 : 0;
    not_fell = ~(Event_Arg2 & 0xffff);
    state = Command_State;

    if ((state & 0x7f) == 0) {
        uint32_t next_state, event_word, kind, coin, alloc, effect, duel_field, ready, refs, pos, key_addr, ref_addr;
        volatile SharedRef *ref;

        next_state = state ^ (((state + 1) ^ state) & 0x7f);    /* STEP + 1 */
        Command_State = next_state;

        event_word = GAME_VAR(uint16_t, ADDR(Event_Current));
        kind = GAME_VAR(uint8_t, ADDR(Event_Arg3)) & 0x1f;
        coin = (0xc000 | kind) << 1;
        coin |= event_word >> 15;
        *(volatile uint16_t *)(frame + 0x8) = (uint16_t)coin;

        key_addr = (uint32_t)(uintptr_t)(frame + 0x8);
        alloc = CALL(Mem_Alloc, 0x134);
        if (alloc != 0) {
            effect = CALL(CoinEffect_Construct, alloc, key_addr, not_fell, match, 3);
        } else {
            effect = 0;
        }

        duel_field = (uint32_t)DuelField_Instance;
        ref_addr = (uint32_t)(uintptr_t)(frame + 0xc);
        ref = (volatile SharedRef *)ref_addr;
        ref->obj = NULL;
        ref->vtbl = ADDR(EffectRef_Vtable);
        ref->prev = NULL;
        ref->next = NULL;
        ready = GAME_VAR(uint32_t, ADDR(EffectRef_Vtable) + 0x4);    /* EffectRef_Vtable, slot 4: has the coin landed */
        CALL_THIS(ready, ref_addr);
        if (effect != 0) {
            ref->obj = (void *)(uintptr_t)effect;
            ref->next = (SharedRef *)ref_addr;
            ref->prev = (SharedRef *)ref_addr;
        }
        refs = duel_field + 0x1328;
        pos = GAME_VAR(uint32_t, refs + 8);
        CALL(Vector_InsertEffectRef, refs, pos, ref_addr);
        ref->vtbl = ADDR(EffectRef_Vtable);
        CALL(SharedRef_Release, ref_addr);
    }

    duel_field = (uint32_t)DuelField_Instance;
    entry = GAME_VAR(uint32_t, duel_field + 0x132c);
    end = GAME_VAR(uint32_t, duel_field + 0x1330);
    if (entry != end) {
        for (;;) {
            uint32_t object, vtable, run, result;
            object = GAME_VAR(uint32_t, entry + 4);
            vtable = GAME_VAR(uint32_t, object);
            run = GAME_VAR(uint32_t, vtable + 4);
            result = CALL_THIS(run, object);
            if ((result & 0xff) != 0) {
                return;
            }
            entry += sizeof(SharedRef);
            end = GAME_VAR(uint32_t, duel_field + 0x1330);
            if (entry == end) break;
        }
    }
    updated = Command_State & ~0x4000u;
    Command_State = updated;
}
