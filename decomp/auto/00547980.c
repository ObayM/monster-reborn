#include "../types/pad.h"

/* asks the impl whether a button is down, false when there is none */
GAME_FN(0x547980, THISCALL, uint8_t, Pad_IsDown, (Pad *self, uint32_t button)) {
    if (self->impl == NULL)
        return 0;
    return (uint8_t)VCALL(self->impl, PAD_IS_DOWN, button);
}
