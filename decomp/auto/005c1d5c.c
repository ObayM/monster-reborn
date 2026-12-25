#include "../decomp.h"

/* destructor of an exception-derived class: installs its vtable, cleans up the member at +0xc, then chains to ~exception */
GAME_FN(0x5c1d5c, THISCALL, uint32_t, OutOfRange_Destruct, (void *self)) {
    FIELD(uint32_t, self, 0) = ADDR(LogicError_Vtable);
    CALL(String_Tidy, (uint8_t *)self + 0xc, 1u);
    return CALL(Exception_Destruct, self);
}
