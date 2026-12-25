#include "../decomp.h"

/* adjusts a global 16-bit value, updates a 32-bit state, then calls either a helper or a virtual method */
GAME_FN(0x4086c0, THISCALL, uint32_t, Command_SetTerrain, (void *self)) {
    uint16_t oldWord = GAME_VAR(uint16_t, ADDR(Duel_Terrain));
    uint16_t cx = Event_Arg1;
    uint32_t ax = ((uint32_t)(uint8_t)oldWord ^ (uint32_t)(uint8_t)cx) & 0xf;
    GAME_VAR(uint16_t, ADDR(Duel_Terrain)) = (uint16_t)(oldWord ^ (uint16_t)ax);

    uint32_t state = Command_State;
    if ((state & 0x7f) == 0) {
        uint32_t edx = ((state + 1) ^ state) & 0x7f;
        state ^= edx;
        Command_State = state;
        uint32_t obj = (uint32_t)DuelField_Instance;
        return CALL(FieldView_SetTerrain, (void *)(obj + 0x310), (uint32_t)cx);
    } else {
        uint32_t obj = (uint32_t)DuelField_Instance;
        uint32_t thisPtr = obj + 0x310;
        uint32_t vtbl = FIELD(uint32_t, (void *)obj, 0x310);
        uint32_t fn = FIELD(uint32_t, (void *)vtbl, 4);
        uint32_t res = CALL_THIS(fn, (void *)thisPtr);
        if ((res & 0xff) != 0)
            return res;
        uint32_t v = Command_State;
        v &= 0xffffbfffu;
        Command_State = v;
        return v;
    }
}
