#include "../types/exceptions.h"

/* returns the exception's message, falling back to a default when it has none */
GAME_FN(0x5c6062, THISCALL, uint32_t, Exception_GetMessage, (Exception *self)) {
    if (self->message == 0) {
        return STR(0x5ddd98, "Unknown exception");
    }
    return (uint32_t)self->message;
}
