#include "../types/pad.h"

/* asks the impl whether a button was pressed since the last poll, false when there is none */
GAME_FN(0x5479a0, THISCALL, uint32_t, Pad_IsPressed, (Pad *self, uint32_t button)) {
    if (self->impl == NULL)
        return 0;
    return VCALL(self->impl, PAD_IS_PRESSED, button);
}
