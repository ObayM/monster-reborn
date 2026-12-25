#include "../types/list_screen.h"
#include "../pictures.h"

/* moves the mouse pointer to the row chosen in this list's picture */
GAME_FN(0x4721b0, THISCALL, uint32_t, ListScreen_PointAtRow, (ListScreen *self, uint32_t row)) {
    uint32_t *scratch = (uint32_t *)((uint8_t *)guest_frame() + 0x8);
    Layout *pictures = &self->panel.pictures;

    scratch[0] = 1;
    void *chosen = pictures->list.ref.obj;
    CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, chosen, 0), 0), chosen, &scratch[0]);

    uint32_t index = scratch[0];
    CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, pictures, 0), 8), pictures, index, 0xffffffffu);

    ((uint32_t *)FIELD(uint32_t, pictures, 0x28))[scratch[0]] = 0;

    OwnedPtr *slots = (OwnedPtr *)pictures->list.images.first;
    Surface *picture = slots[scratch[0]].ptr;
    VCALL(picture, SURFACE_GET_SIZE, &scratch[1], &scratch[4]);

    CALL(Panel_GetPosition, self, &scratch[2], &scratch[3]);
    uint32_t x = scratch[2] - (uint32_t)((int32_t)scratch[1] / 2) + 0x3c;

    uint32_t top_row = CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, self->scroll, 0), 0x2c),
                                 self->scroll);
    uint32_t rows_down = row - top_row;
    uint32_t y = rows_down + (scratch[3] + (rows_down << 4)) + 0x5d;

    return CALL(PointerGlide_Start, Pointer_Object, x, y);
}
