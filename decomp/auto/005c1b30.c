#include "../types/exceptions.h"

/* logic_error's constructor: an exception with a blank message and a copy of the given text. */
GAME_FN(0x5c1b30, THISCALL, uint32_t, LogicError_Construct, (LogicError *self, const String *text)) {
    uint32_t blank[2];
    blank[0] = (uint32_t)self;
    blank[1] = ADDR(String_Blank);
    CALL(RefStr_Construct, self, &blank[1]);

    self->text.alloc = text->alloc;
    CALL(String_Tidy, &self->text, 0);
    CALL(String_AssignSub, &self->text, text, 0, String_NoPosition);

    self->base.vtbl = ADDR(LogicError_Vtable);
    return (uint32_t)self;
}
