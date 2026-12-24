#include "../decomp.h"

/* calls helper on this, then if flag at +0x28 is set invokes a virtual method on a global object; returns helper result */
GAME_FN(0x475430, THISCALL, uint32_t, sub_475430, (void *self)) {
    uint32_t result = CALL_THIS(0x4869a0, self);
    if (FIELD(uint32_t, self, 0x28) != 0) {
        uint32_t obj = GAME_VAR(uint32_t, 0x5f33e0);
        uint32_t vtbl = FIELD(uint32_t, obj, 0);
        CALL_THIS(FIELD(uint32_t, vtbl, 0x18), obj);
    }
    return result;
}
