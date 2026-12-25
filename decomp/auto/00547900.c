#include "../types/pad.h"

/* keeps the count and passes it on to the impl, if there is one */
GAME_FN(0x547900, THISCALL, uint32_t, Pad_SetButtonCount, (Pad *self, uint32_t value)) {
    self->button_count = value;
    if (self->impl == NULL)
        return 0;
    return VCALL(self->impl, PAD_SET_BUTTON_COUNT, value);
}
