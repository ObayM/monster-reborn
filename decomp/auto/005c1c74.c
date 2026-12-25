#include "../decomp.h"

/* destructor for an exception-derived object: sets its vtable, releases the member at +0xc, then destroys the base */
GAME_FN(0x5c1c74, THISCALL, uint32_t, LengthError_Destruct, (uint8_t *self)) {
    *(uint32_t *)self = ADDR(LogicError_Vtable);
    CALL(String_Tidy, self + 0xc, 1);
    return CALL(Exception_Destruct, self);
}
