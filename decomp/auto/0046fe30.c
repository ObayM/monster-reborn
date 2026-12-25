#include "../types/label.h"

/* sets a selection index on a widget; if changed, redraws the matching sub-rectangle via the global manager */
GAME_FN(0x46fe30, THISCALL, void, Label_SetCell, (Label *self, int32_t idx)) {
    if (FIELD(uint8_t, self, 0xc0) != 0) {
        self->unknown_a8 = idx;
        return;
    }
    if (idx != self->unknown_a8 || self->unknown_9c != FIELD(int32_t, self, 0x98)) {
        Surface *surface = &self->surface;
        uint32_t surface_vtbl = surface->vtbl;
        uint32_t *slot = (uint32_t *)((uint8_t *)guest_frame() + 0x1c);
        int32_t rect[4];

        self->unknown_9c = FIELD(int32_t, self, 0x98);
        self->unknown_a8 = idx;
        CALL_THIS(FIELD(uint32_t, surface_vtbl, 0x68), surface,
                  FIELD(uint32_t, self, 0x90), FIELD(uint32_t, self, 0x94), 0);

        int32_t glyph = idx;
        if (glyph == -1)
            glyph = 10;
        int32_t cell_width = FIELD(int32_t, self, 0x90);
        uint32_t pictures = Label_Pictures;
        rect[0] = cell_width * glyph;
        rect[1] = 0;
        rect[2] = cell_width * (glyph + 1);
        rect[3] = FIELD(int32_t, self, 0x94);

        *slot = FIELD(uint32_t, self, 0x98);

        uint32_t loader = FIELD(uint32_t, pictures, 0x50);
        CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, loader, 0), 0), loader, (uint32_t)slot);
        CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, pictures, 0), 8), pictures, *slot, 0xffffffff);
        FIELD(uint32_t, FIELD(uint32_t, pictures, 0x28), *slot * 4) = 0;
        uint32_t src = FIELD(uint32_t, FIELD(uint32_t, pictures, 0x60), *slot * 8 + 4);
        CALL(Surface_BlitConvert, surface, src, 0, 0, (uint32_t)rect, 0, 0);
        surface->keep_pixels = 1;
        VCALL(surface, SURFACE_SET_KEY_FROM_PIXEL, 0, 0);
    }
}
