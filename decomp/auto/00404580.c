#include "../decomp.h"

/* per-frame update: every 128th call queue the duel screen's lasting effects on its list, otherwise poll the list */
GAME_FN(0x404580, CDECLCALL, void, Command_StartDuel, (void)) {
    uint32_t ref[4];            /* a SharedRef, its fields are set by hand */
    uint32_t obj;
    uint32_t screen;
    uint32_t list;

    if ((GAME_VAR(uint8_t, ADDR(Command_State)) & 0x7f) == 0) {
        obj = CALL(Mem_Alloc, 0xa0);
        if (obj != 0) obj = CALL(DuelStartEffect_Construct, obj);
        screen = (uint32_t)DuelField_Instance;
        list = screen + 0x1328;
        CALL(SharedRef_InitEffect, (uint32_t)ref, 0, 0);
        CALL_THIS(((uint32_t *)ref[0])[1], (uint32_t)ref);
        if (obj != 0) {
            ref[1] = obj;
            ref[3] = (uint32_t)ref;
            ref[2] = (uint32_t)ref;
        }
        CALL(Vector_InsertEffectRef, list, FIELD(uint32_t, list, 8), (uint32_t)ref);
        CALL(SharedRef_DestructEffect, (uint32_t)ref);

        if (CALL(Duel_IsMode5Or7) != 0) {
            obj = CALL(Mem_Alloc, 0xa0);
            if (obj != 0) obj = CALL(SpinLabel_Construct, obj);
            screen = (uint32_t)DuelField_Instance;
            list = screen + 0x1328;
            CALL(SharedRef_InitEffect, (uint32_t)ref, 0, 0);
            CALL_THIS(((uint32_t *)ref[0])[1], (uint32_t)ref);
            if (obj != 0) {
                ref[1] = obj;
                ref[3] = (uint32_t)ref;
                ref[2] = (uint32_t)ref;
            }
            CALL(Vector_InsertEffectRef, list, FIELD(uint32_t, list, 8), (uint32_t)ref);
            CALL(SharedRef_DestructEffect, (uint32_t)ref);
        }

        if (CALL(Duel_IsNetGame) != 0) {
            obj = CALL(Mem_Alloc, 0xa4);
            if (obj != 0) obj = CALL(LayerLabel_Construct, obj);
            screen = (uint32_t)DuelField_Instance;
            ref[1] = 0;
            ref[0] = ADDR(EffectRef_Vtable);
            ref[3] = 0;
            list = screen + 0x1328;
            ref[2] = 0;
            CALL_THIS(EffectRef_Vtable[1], (uint32_t)ref);
            if (obj != 0) {
                ref[1] = obj;
                ref[3] = (uint32_t)ref;
                ref[2] = (uint32_t)ref;
            }
            CALL(Vector_InsertEffectRef, list, FIELD(uint32_t, list, 8), (uint32_t)ref);
            CALL(SharedRef_DestructEffect, (uint32_t)ref);
        }

        /* the step counter moves on, so the objects are queued only on every 128th call */
        uint32_t state = Command_State;
        Command_State = state ^ (((state + 1) ^ state) & 0x7f);
        return;
    }

    screen = (uint32_t)DuelField_Instance;
    uint32_t entry = FIELD(uint32_t, screen, 0x132c);
    uint32_t list_end = screen + 0x1330;
    if (entry != FIELD(uint32_t, screen, 0x1330)) {
        do {
            obj = FIELD(uint32_t, entry, 4);
            uint32_t busy = CALL_THIS(((uint32_t *)FIELD(uint32_t, obj, 0))[1], obj);
            if ((busy & 0xff) != 0) return;
            entry += 0x10;
        } while (entry != FIELD(uint32_t, list_end, 0));
    }
    Command_State = Command_State & 0xffffbfff;
}
