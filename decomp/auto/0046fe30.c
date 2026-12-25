#include "../types/asset_list.h"
#include "../types/label.h"

/* shows a cell of the digit strip on the label, redrawn only when it or the strip changed */
GAME_FN(0x46fe30, THISCALL, void, Label_SetCell, (Label *self, int32_t cell)) {
    if (self->draws_cell != 0) {
        self->shown = cell;
        return;
    }
    if (cell == self->shown && self->shown_picture == self->picture)
        return;

    Surface *surface = &self->surface;
    uint32_t vtbl = surface->vtbl;
    uint32_t *number = (uint32_t *)((uint8_t *)guest_frame() + 0x1c);
    int32_t rect[4];

    self->shown_picture = self->picture;
    self->shown = cell;
    CALL_THIS(FIELD(uint32_t, vtbl, SURFACE_CREATE_CLEARED), surface,
              self->cell_width, self->cell_height, 0);

    int32_t digit = cell;
    if (digit == -1)
        digit = 10;
    int32_t width = self->cell_width;
    uint32_t pictures = Label_Pictures;
    rect[0] = width * digit;
    rect[1] = 0;
    rect[2] = width * (digit + 1);
    rect[3] = self->cell_height;
    *number = self->picture;

    VCALL(FIELD(uint32_t, pictures, 0x50), 0, number);
    VCALL(pictures, ASSETLIST_USE, *number, 0xffffffff);
    FIELD(uint32_t *, pictures, 0x28)[*number] = 0;
    uint32_t strip = FIELD(uint32_t, FIELD(uint32_t, pictures, 0x60), *number * 8 + 4);
    CALL(Surface_BlitConvert, surface, strip, 0, 0, rect, 0, 0);
    surface->keep_pixels = 1;
    VCALL(surface, SURFACE_SET_KEY_FROM_PIXEL, 0, 0);
}
