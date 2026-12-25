#include "../types/exceptions.h"

/* returns the message text, falling back to a global empty string when there is none */
GAME_FN(0x5c1b94, THISCALL, uint32_t, LogicError_What, (const LogicError *self)) {
    const char *text = self->text.text;
    if (!text) {
        text = (const char *)&String_Empty;
    }
    return (uint32_t)text;
}
