#include "../types/std.h"

/* stores a length and NUL-terminates the string buffer at that position */
GAME_FN(0x402960, THISCALL, void, String_SetLength, (String *self, uint32_t len))
{
    self->length = len;
    self->text[len] = 0;
}
