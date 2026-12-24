#include "../decomp.h"

/* decrements a global reference count and releases two cached objects when it reaches zero */
GAME_FN(0x4187f0, THISCALL, void, sub_4187f0, (uint32_t *self))
{
    uint32_t *obj;
    uint32_t *vtbl;

    *self = 0x5da888;
    uint32_t count = GAME_VAR(uint32_t, 0x5f2ff0) - 1;
    GAME_VAR(uint32_t, 0x5f2ff0) = count;
    if (count != 0)
        return;

    obj = (uint32_t *)GAME_VAR(uint32_t, 0x5f2ff8);
    if (obj != 0) {
        vtbl = (uint32_t *)*obj;
        CALL_THIS(vtbl[0x34 / 4], obj, 1);
        GAME_VAR(uint32_t, 0x5f2ff8) = 0;
    }

    obj = (uint32_t *)GAME_VAR(uint32_t, 0x5f2ff4);
    if (obj != 0) {
        vtbl = (uint32_t *)*obj;
        CALL_THIS(vtbl[0x34 / 4], obj, 1);
        GAME_VAR(uint32_t, 0x5f2ff4) = 0;
    }
}
