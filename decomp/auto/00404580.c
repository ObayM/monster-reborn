#include "../decomp.h"

/* per-frame update: every 128th tick queue new objects on the game's list, otherwise poll list entries */
GAME_FN(0x404580, CDECLCALL, void, Command_StartDuel, (void)) {
    uint32_t loc[4];
    uint32_t obj;
    uint32_t ctx;
    uint32_t list;

    if ((GAME_VAR(uint8_t, ADDR(Command_State)) & 0x7f) == 0) {
        obj = CALL(Mem_Alloc, 0xa0);
        if (obj != 0) obj = CALL(DuelStartEffect_Construct, obj);
        ctx = (uint32_t)DuelField_Instance;
        list = ctx + 0x1328;
        CALL(SharedRef_InitEffect, (uint32_t)loc, 0, 0);
        CALL_THIS(((uint32_t *)loc[0])[1], (uint32_t)loc);
        if (obj != 0) {
            loc[1] = obj;
            loc[3] = (uint32_t)loc;
            loc[2] = (uint32_t)loc;
        }
        CALL(Vector_InsertEffectRef, list, FIELD(uint32_t, list, 8), (uint32_t)loc);
        CALL(SharedRef_DestructEffect, (uint32_t)loc);

        if (CALL(Duel_IsMode5Or7) != 0) {
            obj = CALL(Mem_Alloc, 0xa0);
            if (obj != 0) obj = CALL(SpinLabel_Construct, obj);
            ctx = (uint32_t)DuelField_Instance;
            list = ctx + 0x1328;
            CALL(SharedRef_InitEffect, (uint32_t)loc, 0, 0);
            CALL_THIS(((uint32_t *)loc[0])[1], (uint32_t)loc);
            if (obj != 0) {
                loc[1] = obj;
                loc[3] = (uint32_t)loc;
                loc[2] = (uint32_t)loc;
            }
            CALL(Vector_InsertEffectRef, list, FIELD(uint32_t, list, 8), (uint32_t)loc);
            CALL(SharedRef_DestructEffect, (uint32_t)loc);
        }

        if (CALL(Duel_IsNetGame) != 0) {
            obj = CALL(Mem_Alloc, 0xa4);
            if (obj != 0) obj = CALL(LayerLabel_Construct, obj);
            ctx = (uint32_t)DuelField_Instance;
            loc[1] = 0;
            loc[0] = ADDR(EffectRef_Vtable);
            loc[3] = 0;
            list = ctx + 0x1328;
            loc[2] = 0;
            CALL_THIS(GAME_VAR(uint32_t, 0x5da43c), (uint32_t)loc);
            if (obj != 0) {
                loc[1] = obj;
                loc[3] = (uint32_t)loc;
                loc[2] = (uint32_t)loc;
            }
            CALL(Vector_InsertEffectRef, list, FIELD(uint32_t, list, 8), (uint32_t)loc);
            CALL(SharedRef_DestructEffect, (uint32_t)loc);
        }

        {
            uint32_t v = Command_State;
            Command_State = v ^ (((v + 1) ^ v) & 0x7f);
        }
        return;
    }

    {
        uint32_t c = (uint32_t)DuelField_Instance;
        uint32_t it = FIELD(uint32_t, c, 0x132c);
        uint32_t endp = c + 0x1330;
        if (it != FIELD(uint32_t, c, 0x1330)) {
            do {
                uint32_t o = FIELD(uint32_t, it, 4);
                uint32_t r = CALL_THIS(((uint32_t *)FIELD(uint32_t, o, 0))[1], o);
                if ((r & 0xff) != 0) return;
                it += 0x10;
            } while (it != FIELD(uint32_t, endp, 0));
        }
        Command_State = Command_State & 0xffffbfff;
    }
}
