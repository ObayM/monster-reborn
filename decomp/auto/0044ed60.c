#include "../types/surface.h"
#include "../types/text_input.h"

/* Draws the text and its cursor, the cursor only while it shows. */
GAME_FN(0x44ed60, THISCALL, void, TextInput_Draw, (TextInput *self, Surface *surface)) {
    int32_t rect[4];
    CALL(TextKeys_Update, self->keyboard);
    VCALL(surface, 0x4c, self->sprite, self->x, self->y, 0, 0, self);
    if (!self->active) return;
    int32_t *offsets = (int32_t *)self->cursor_x.first;
    int32_t x = offsets[self->cursor] + self->x;
    if (self->blink < 0x80) {
        rect[0] = x;
        rect[1] = self->y;
        rect[2] = x + 1;
        rect[3] = self->height - 1;
        uint32_t fill = CALL(Surface_GetFillColor, surface);
        CALL(Surface_SetFillColor, surface, self->color);
        VCALL(surface, SURFACE_FILL_RECT, rect);
        CALL(Surface_SetFillColor, surface, fill);
    }
    self->blink = (self->blink + 8) & 0xff;
}
