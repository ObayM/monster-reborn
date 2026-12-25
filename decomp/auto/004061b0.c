#include "../cards.h"

/* state-machine tick: waits for pending list entries, builds and appends an entry for the queued card, then advances the state */
GAME_FN(0x4061b0, CDECLCALL, void, Command_ShowSummonEffect, (void)) {
    uint8_t *frame = (uint8_t *)guest_frame();
    uint32_t card_kind = (uint32_t)Event_Arg1;
    uint32_t player = (Event_Current & 0xffffu) >> 15;      /* the event's player bit */
    uint32_t id = CALL(Card_FromKind, card_kind) & 0xffffu;
    uint32_t state = Command_State & 0x7fu;
    uint32_t place = Event_Arg2 & 0xffffu;
    uint32_t how = (uint32_t)Event_Arg3;
    uint32_t out = (uint32_t)(uintptr_t)(frame + 0x16);
    uint32_t spot = (uint32_t)(uintptr_t)(frame + 0x10);
    uint32_t ref = (uint32_t)(uintptr_t)(frame + 0x1c);
    uint32_t field, entry, list, mem, effect, view, returned;

    *(volatile uint32_t *)(frame + 0x18) = id;

    if (state == 0) {
        uint32_t updated = Command_State;
        updated ^= ((updated + 1) ^ updated) & 0x7fu;
        Command_State = updated;
    } else if (state != 1) {
        if (state != 2) return;
        field = (uint32_t)DuelField_Instance;
        entry = FIELD(uint32_t, field, 0x132c);
        if (entry != FIELD(uint32_t, field, 0x1330)) {
            do {
                uint32_t obj = FIELD(uint32_t, entry, 4);
                uint32_t vtbl = FIELD(uint32_t, obj, 0);
                if ((uint8_t)CALL_THIS(FIELD(uint32_t, vtbl, 4), obj) != 0) return;
                entry += 0x10;
            } while (entry != FIELD(uint32_t, field, 0x1330));
        }
        END_COMMAND();
        return;
    }

    field = (uint32_t)DuelField_Instance;
    entry = FIELD(uint32_t, field, 0x132c);
    *(volatile uint32_t *)(frame + 0x10) = field + 0x1330;
    if (entry != FIELD(uint32_t, field, 0x1330)) {
        do {
            uint32_t obj = FIELD(uint32_t, entry, 4);
            uint32_t vtbl = FIELD(uint32_t, obj, 0);
            if ((uint8_t)CALL_THIS(FIELD(uint32_t, vtbl, 4), obj) != 0) return;
            entry += 0x10;
        } while (entry != FIELD(uint32_t, field, 0x1330));
    }

    view = CALL(CardViews_Get, player, place, 0);
    returned = CALL(CardView_GetSpot, view, out);
    *(volatile uint16_t *)(frame + 0x10) = *(volatile uint16_t *)(uintptr_t)returned;

    if (how == 2) {
        mem = CALL(Mem_Alloc, 0x188);
        if (mem != 0) {
            effect = CALL(SpSummonEffect_Construct, mem, id, spot);
        } else {
            effect = 0;
        }
        field = (uint32_t)DuelField_Instance;
        list = field + 0x1328;
        CALL(SharedRef_InitEffect, ref, 0, 0);
        CALL(SharedRef_Set, ref, effect);
        CALL(Vector_InsertEffectRef, list, FIELD(uint32_t, list, 8), ref);
        *(volatile uint32_t *)(frame + 0x1c) = ADDR(EffectRef_Vtable);
        CALL(SharedRef_Release, ref);
    } else {
        mem = CALL(Mem_Alloc, 0xb4);
        if (mem != 0) {
            effect = CALL(SummonEffect_Construct, mem, id, spot);
        } else {
            effect = 0;
        }
        field = (uint32_t)DuelField_Instance;
        list = field + 0x1328;
        CALL(SharedRef_InitEffect, ref, 0, 0);
        CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, ref, 0), 4), ref);
        if (effect != 0) {
            *(volatile uint32_t *)(frame + 0x20) = effect;
            *(volatile uint32_t *)(frame + 0x28) = ref;
            *(volatile uint32_t *)(frame + 0x24) = ref;
        }
        CALL(Vector_InsertEffectRef, list, FIELD(uint32_t, list, 8), ref);
        CALL(SharedRef_DestructEffect, ref);
    }

    {
        uint32_t panel = (uint32_t)DuelField_Instance + 0x3c;
        CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, panel, 0), 0x24), panel, id);
    }
    {
        uint32_t updated = Command_State;
        updated ^= ((updated + 1) ^ updated) & 0x7fu;
        Command_State = updated;
    }
}
