#include "../decomp.h"

/* one-time guarded cleanup that marks a flag and invokes a virtual cleanup on a global object */
GAME_FN(0x4a6380, THISCALL, uint32_t, DirectInput_DestructHolder, (void *self)) {
    uint8_t flag = DirectInput_HolderExitGuard;
    if ((flag & 1) != 0) {
        return 1;
    }

    uint8_t new_flag = (uint8_t)(flag | 1);
    uint8_t enabled = DirectInput_Owned;
    DirectInput_HolderExitGuard = new_flag;

    if (enabled == 0) {
        return 1;
    }

    void *obj = (void *)DirectInput_Object;
    if (obj == 0) {
        return 1;
    }

    uint32_t vtable = FIELD(uint32_t, obj, 0);
    uint32_t fn = FIELD(uint32_t, (void *)vtable, 0);
    return CALL_THIS(fn, obj, 1);
}
