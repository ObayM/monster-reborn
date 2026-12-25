#include "../decomp.h"

/* destructor path: restores the derived vtable, destroys the member at +0xc, then chains to the base ~exception */
GAME_FN(0x5c1bbe, THISCALL, uint32_t, LogicError_Destruct, (void *self)) {
    *(uint32_t *)self = ADDR(LogicError_Vtable);
    CALL(String_Tidy, (char *)self + 0xc, 1);
    return CALL(Exception_Destruct, self);
}
