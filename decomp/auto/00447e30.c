#include "../types/button.h"
#include "../pictures.h"
#include "../types/surface.h"

/* draws the button's picture for the state it is in, onto dst */
GAME_FN(0x447e30, THISCALL, void, Button_Draw, (Button *self, uint8_t *dst))
{
    if (!self->enabled)
        return;

    uint32_t picture;
    uint32_t slot_draw;
    if (self->pointed_at) {
        if (self->draw_mode == 0) {
            picture = self->down;
            slot_draw = SURFACE_COPY_KEYED;
        } else if (self->draw_mode == 1) {
            picture = self->down;
            slot_draw = SURFACE_DRAW;
        } else {
            return;
        }
    } else {
        if (!self->is_default)
            return;
        if (self->draw_mode == 0) {
            picture = 2;
            slot_draw = SURFACE_COPY_KEYED;
        } else if (self->draw_mode == 1) {
            picture = 2;
            slot_draw = SURFACE_DRAW;
        } else {
            return;
        }
    }

    ImageList *list = &self->pictures.list;
    void *picker = list->ref.obj;
    uint32_t *picker_vtbl = *(uint32_t **)picker;
    uint32_t *index = (uint32_t *)(guest_frame() + 0xc);
    *index = picture;
    CALL_THIS(picker_vtbl[0], picker, index);
    picture = *index;

    VCALL(list, 8, picture, -1);
    FIELD(uint32_t *, list, 0x28)[picture] = 0;

    int32_t x = self->x + self->offset_x;
    int32_t y = self->y + self->offset_y;
    VCALL(dst, slot_draw, ((OwnedPtr *)list->images.first)[picture].ptr, x, y, 0, 0, 0);
}
