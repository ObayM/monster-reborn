#include "../decomp.h"

/* resets the object's vtable and releases the shared singleton when the last reference goes away */
GAME_FN(0x41f780, THISCALL, uint32_t, sub_41f780, (uint32_t *self)) {
    self[0] = 0x5daba8;

    GAME_VAR(uint32_t, 0x5f3010) = GAME_VAR(uint32_t, 0x5f3010) - 1;
    if (GAME_VAR(uint32_t, 0x5f3010) == 0) {
        uint32_t obj = GAME_VAR(uint32_t, 0x5f3014);
        if (obj != 0) {
            uint32_t *vtbl = *(uint32_t **)obj;
            CALL_THIS(vtbl[0x34 / 4], (void *)obj, 1);
            GAME_VAR(uint32_t, 0x5f3014) = 0;
        }
    }

    return CALL_THIS(0x45cfe0, self);
}
