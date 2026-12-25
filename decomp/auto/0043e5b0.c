#include "../types/popup.h"

/* moves the button to its spot in the picture list, shifted by the given offset */
GAME_FN(0x43e5b0, THISCALL, uint32_t, DialogButton_Place, (DialogButton *self, uint32_t offset_x, uint32_t offset_y)) {
    uint32_t y = offset_y;
    uint8_t *entries = (uint8_t *)FIELD(uint32_t, (void *)(uintptr_t)DialogButton_Pictures, 0x8);
    uint8_t *entry = entries + self->kind * 0x20;
    uint32_t x = FIELD(uint32_t, entry, 0x4) + offset_x;
    y += FIELD(uint32_t, entry, 0xc);

    self->control.x = x;
    self->control.y = y;
    return offset_y;
}
