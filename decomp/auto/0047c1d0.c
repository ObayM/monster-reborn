#include "../decomp.h"

/* Initializes a subobject, overwrites a vtable pointer, then calls another initializer. */
GAME_FN(0x47c1d0, THISCALL, uint32_t, sub_47c1d0, (uint8_t *self)) {
    CALL_THIS(0x4a9db0, (uint8_t *)((uint32_t)self + 0x3d4));
    {
        uint32_t p = (self != 0) ? (uint32_t)self + 0x3c4 : 0;
        *(volatile uint32_t *)p = 0x5da8dc;
    }
    return CALL_THIS(0x5632f0, self);
}
