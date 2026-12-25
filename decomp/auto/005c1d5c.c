#include "../types/exceptions.h"

/* destructor for an out_of_range: sets its vtable, releases the message string, then destroys the base */
GAME_FN(0x5c1d5c, THISCALL, uint32_t, OutOfRange_Destruct, (LogicError *self)) {
    self->base.vtbl = ADDR(LogicError_Vtable);
    CALL(String_Tidy, &self->text, 1);
    return CALL(Exception_Destruct, self);
}
