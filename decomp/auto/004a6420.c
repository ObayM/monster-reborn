#include "../decomp.h"

/* destructor-like teardown: reset vtable, call helpers, free the global library handle */
GAME_FN(0x4a6420, THISCALL, void, sub_4a6420, (uint32_t *self)) {
    *self = 0x5dc6a4;
    CALL(Owner_ReleaseChildren, self);
    CALL(ComThread_Release);
    if (GAME_VAR(uint32_t, 0x5f6d54) != 0) {
        CALL_STD(GAME_VAR(uint32_t, 0x5da1cc), GAME_VAR(uint32_t, 0x5f6d54));
        GAME_VAR(uint32_t, 0x5f6d54) = 0;
    }
}
