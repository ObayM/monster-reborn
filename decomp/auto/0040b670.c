#include "../decomp.h"

/* Updates a global state flag and calls an object's virtual update method */
GAME_FN(0x40b670, CDECLCALL, uint32_t, Command_ClearTutorialBustUp, (void)) {
    uint32_t state = Command_State;

    if ((uint8_t)state & 0x7f) {
        uint32_t obj = FIELD(uint32_t, (void *)(uint32_t)DuelField_Instance, 0x133c);
        uint32_t vtbl = FIELD(uint32_t, (void *)obj, 0);
        uint32_t result = CALL_THIS(FIELD(uint32_t, (void *)vtbl, 4), (void *)obj);

        if ((uint8_t)result == 0) {
            uint32_t v = Command_State & 0xffffbfff;
            Command_State = v;
            return v;
        }
        return result;
    } else {
        uint32_t v = state ^ ((state + 1) ^ state) & 0x7f;
        Command_State = v;

        uint32_t obj = FIELD(uint32_t, (void *)(uint32_t)DuelField_Instance, 0x133c);
        FIELD(uint8_t, (void *)obj, 0xc4) = 0;
        return obj;
    }
}
