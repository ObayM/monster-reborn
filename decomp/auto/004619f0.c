#include "../types/panel.h"
#include "../pictures.h"

/* Returns whether the mouse points inside the panel's current picture. */
GAME_FN(0x4619f0, THISCALL, uint32_t, Panel_HitTest, (Panel *self)) {
    uint8_t *frame = (uint8_t *)guest_frame();
    uint32_t *index = (uint32_t *)(frame + 0x08);
    uint32_t *pos_x = (uint32_t *)(frame + 0x0c);
    uint32_t *mouse_x = (uint32_t *)(frame + 0x10);
    uint32_t *width = (uint32_t *)(frame + 0x14);
    uint32_t *pos_y = (uint32_t *)(frame + 0x18);
    uint32_t *mouse_y = (uint32_t *)(frame + 0x1c);
    uint32_t *height = (uint32_t *)(frame + 0x20);
    Layout *pictures = &self->pictures;

    uint8_t *shared = (uint8_t *)pictures->list.ref.obj;
    *index = self->page;
    uint32_t *shared_vtbl = *(uint32_t **)shared;
    CALL_THIS(shared_vtbl[0], shared, index);

    uint32_t slot = *index;
    uint32_t *pictures_vtbl = *(uint32_t **)pictures;
    CALL_THIS(pictures_vtbl[2], pictures, slot, 0xffffffff);

    uint32_t *entries = FIELD(uint32_t *, pictures, 0x28);
    entries[*index] = 0;

    OwnedPtr *images = (OwnedPtr *)pictures->list.images.first;
    uint8_t *picture = (uint8_t *)images[*index].ptr;
    uint32_t *picture_vtbl = *(uint32_t **)picture;
    CALL_THIS(picture_vtbl[14], picture, width, height);

    CALL(Panel_GetPosition, self, pos_x, pos_y);

    uint8_t *mouse = (uint8_t *)self->mouse;
    uint32_t *mouse_vtbl = *(uint32_t **)mouse;
    CALL_THIS(mouse_vtbl[1], mouse, mouse_x, mouse_y);

    uint32_t left = *pos_x;
    uint32_t point_x = *mouse_x;
    if ((int32_t)left >= (int32_t)point_x)
        return left & 0xffffff00u;

    uint32_t right_x = left + *width;
    if ((int32_t)right_x <= (int32_t)point_x)
        return right_x & 0xffffff00u;

    uint32_t top = *pos_y;
    uint32_t point_y = *mouse_y;
    if ((int32_t)top >= (int32_t)point_y)
        return top & 0xffffff00u;

    uint32_t bottom_y = top + *height;
    if ((int32_t)bottom_y <= (int32_t)point_y)
        return bottom_y & 0xffffff00u;

    return (bottom_y & 0xffffff00u) | 1;
}
