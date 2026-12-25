#include "../types/exceptions.h"

/* copy constructor: builds the base, then copies the member string from the argument */
GAME_FN(0x5c1c17, THISCALL, uint32_t, LogicError_CopyConstruct, (LogicError *self, const LogicError *arg)) {
    CALL(StrObj_Construct, self, arg);

    self->text.alloc = arg->text.alloc;
    CALL(String_Tidy, &self->text, 0);
    CALL(String_AssignSub, &self->text, &arg->text, 0, String_NoPosition);

    self->base.vtbl = ADDR(LogicError_Vtable);
    return (uint32_t)self;
}
