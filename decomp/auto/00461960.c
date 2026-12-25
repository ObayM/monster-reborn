#include "../types/panel.h"
#include "../pictures.h"

/* Reports the point in the middle of the panel's current picture. */
GAME_FN(0x461960, THISCALL, void, Panel_GetCenter, (Panel *self, uint32_t *outX, uint32_t *outY)) {
    uint8_t *frame = (uint8_t *)guest_frame();
    uint32_t *index = (uint32_t *)(frame + 0x0c);
    uint32_t *width = (uint32_t *)(frame + 0x10);
    uint32_t *height = (uint32_t *)(frame + 0x14);
    Layout *pictures = &self->pictures;

    uint8_t *shared = (uint8_t *)pictures->list.ref.obj;
    *index = 0;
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

    CALL(Panel_GetPosition, self, outX, outY);

    uint32_t picture_width = *width;
    uint32_t x = *outX;
    uint32_t picture_height = *height;
    *outX = x + (uint32_t)((int32_t)picture_width / 2);
    uint32_t y = *outY;
    *outY = y + (uint32_t)((int32_t)picture_height / 2);
}
