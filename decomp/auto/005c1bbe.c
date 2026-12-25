#include "../types/exceptions.h"

/* destroys the member string at +0xc, then chains to the base ~exception */
GAME_FN(0x5c1bbe, THISCALL, uint32_t, LogicError_Destruct, (LogicError *self)) {
    self->base.vtbl = ADDR(LogicError_Vtable);
    CALL(String_Tidy, &self->text, 1);
    return CALL(Exception_Destruct, self);
}
