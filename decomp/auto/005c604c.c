#include "../types/exceptions.h"

/* exception::~exception, frees the message it owns */
GAME_FN(0x5c604c, THISCALL, void, Exception_Destruct, (Exception *self)) {
    self->vtbl = ADDR(Exception_Vtable);
    if (self->owns_message) CALL(Mem_Free, self->message);
}
