#include "../decomp.h"

/* destructor of an exception-derived class: installs its vtable, cleans up the member at +0xc, then chains to ~exception */
GAME_FN(0x5c1d5c, THISCALL, uint32_t, ExceptionDerived_Dtor_5c1d5c, (void *self)) {
    FIELD(uint32_t, self, 0) = 0x5ddc64;
    CALL(RefString_Release, (uint8_t *)self + 0xc, 1u);
    return CALL(exception_destructor, self);
}
