#include "../decomp.h"

/* one-time guarded cleanup that marks a flag and invokes a virtual cleanup on a global object */
GAME_FN(0x4a6380, THISCALL, uint32_t, DirectInput_DestructHolder, (void *self)) {
    if (DirectInput_HolderExitGuard & 1) {
        return 1;
    }
    DirectInput_HolderExitGuard |= 1;

    if (!DirectInput_Owned) {
        return 1;
    }

    void *obj = (void *)DirectInput_Object;
    if (!obj) {
        return 1;
    }

    return CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, obj, 0), 0), obj, 1);
}
