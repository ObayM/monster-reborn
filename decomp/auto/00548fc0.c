#include "../types/pad.h"

/* Returns the button state with the index's upper 24 bits passed through in the result. */
GAME_FN(0x548fc0, THISCALL, uint32_t, Buttons_IsDown, (Buttons *self, uint32_t index)) {
    uint32_t offset = (self->current << 8) + index;
    uint32_t down = self->down[self->current][index] != 0;
    return (offset & 0xffffff00u) | down;
}
