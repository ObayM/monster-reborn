#include "../types/text_layout.h"

/* creates the box's drawing surface, whose pixels are kept for restoring */
GAME_FN(0x47b6e0, THISCALL, uint32_t, TextBox_CreateSurface, (TextBox *self, uint32_t width, uint32_t height)) {
    uint32_t result = VCALL(&self->surface, SURFACE_CREATE_CLEARED, width, height, 0);
    self->surface.keep_pixels = 1;
    return result;
}
