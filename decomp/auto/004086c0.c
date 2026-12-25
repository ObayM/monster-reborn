#include "../decomp.h"

/* sets the duel's terrain from the command's argument and shows it on the field view, which answers whether it has finished */
GAME_FN(0x4086c0, THISCALL, uint32_t, Command_SetTerrain, (void *self)) {
    uint16_t oldTerrain = GAME_VAR(uint16_t, ADDR(Duel_Terrain));
    uint16_t terrain = Event_Arg1;
    uint32_t delta = ((uint32_t)(uint8_t)oldTerrain ^ (uint32_t)(uint8_t)terrain) & 0xf;
    GAME_VAR(uint16_t, ADDR(Duel_Terrain)) = (uint16_t)(oldTerrain ^ (uint16_t)delta);

    uint32_t state = Command_State;
    if ((state & 0x7f) == 0) {
        state ^= ((state + 1) ^ state) & 0x7f;
        Command_State = state;
        uint32_t obj = (uint32_t)DuelField_Instance;
        return CALL(FieldView_SetTerrain, (void *)(obj + 0x310), (uint32_t)terrain);
    }

    uint32_t obj = (uint32_t)DuelField_Instance;
    uint32_t view = obj + 0x310;
    uint32_t vtbl = FIELD(uint32_t, (void *)obj, 0x310);
    uint32_t fn = FIELD(uint32_t, (void *)vtbl, 4);
    uint32_t result = CALL_THIS(fn, (void *)view);
    if ((result & 0xff) != 0)
        return result;
    state = Command_State;
    state &= 0xffffbfffu;
    Command_State = state;
    return state;
}
