#include "../types/dialogs.h"

/* works out where one of the attribute icons sits, from the window's position */
GAME_FN(0x442a10, THISCALL, uint32_t *, AttributeDialog_GetSlotPos, (AttributeDialog *self, uint32_t *out, uint32_t index)) {
    uint32_t x = (index - 3) << 5;
    x += self->dialog.popup.x;
    uint32_t y = self->dialog.popup.y - 0x10;
    out[0] = x;
    out[1] = y;
    return out;
}
