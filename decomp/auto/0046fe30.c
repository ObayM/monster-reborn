#include "../types/asset_list.h"
#include "../types/label.h"

/* shows a cell of the digit strip on the label, redrawn only when it or the strip changed */
GAME_FN(0x46fe30, THISCALL, void, Label_SetCell, (Label *self, int32_t cell)) {
    if (FIELD(uint8_t, self, 0xc0) != 0) {
        self->unknown_a8 = cell;
        return;
    }
    if (cell == self->unknown_a8 && self->unknown_9c == FIELD(int32_t, self, 0x98))
        return;

    Surface *surface = &self->surface;
    uint32_t vtbl = surface->vtbl;
    uint32_t *number = (uint32_t *)((uint8_t *)guest_frame() + 0x1c);
    int32_t rect[4];

    self->unknown_9c = FIELD(int32_t, self, 0x98);
    self->unknown_a8 = cell;
    CALL_THIS(FIELD(uint32_t, vtbl, SURFACE_CREATE_CLEARED), surface,
              FIELD(uint32_t, self, 0x90), FIELD(uint32_t, self, 0x94), 0);

    int32_t digit = cell;
    if (digit == -1)
        digit = 10;
    int32_t width = FIELD(int32_t, self, 0x90);
    uint32_t pictures = Label_Pictures;
    rect[0] = width * digit;
    rect[1] = 0;
    rect[2] = width * (digit + 1);
    rect[3] = FIELD(int32_t, self, 0x94);
    *number = FIELD(uint32_t, self, 0x98);

    VCALL(FIELD(uint32_t, pictures, 0x50), 0, number);
    VCALL(pictures, ASSETLIST_USE, *number, 0xffffffff);
    FIELD(uint32_t *, pictures, 0x28)[*number] = 0;
    uint32_t strip = FIELD(uint32_t, FIELD(uint32_t, pictures, 0x60), *number * 8 + 4);
    CALL(Surface_BlitConvert, surface, strip, 0, 0, rect, 0, 0);
    surface->keep_pixels = 1;
    VCALL(surface, SURFACE_SET_KEY_FROM_PIXEL, 0, 0);
}
