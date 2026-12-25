#include "../types/exceptions.h"

/* destructor for a length_error: sets its vtable, releases the message string, then destroys the base */
GAME_FN(0x5c1c74, THISCALL, uint32_t, LengthError_Destruct, (LogicError *self)) {
    self->base.vtbl = ADDR(LogicError_Vtable);
    CALL(String_Tidy, &self->text, 1);
    return CALL(Exception_Destruct, self);
}
