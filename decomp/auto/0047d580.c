#include "../types/card_album.h"
#include "../pictures.h"

/* asks the mouse where it is, through a temporary shared ref, and tests that spot against the picture of the
 * scroll bar part it is over */
GAME_FN(0x47d580, THISCALL, uint32_t, AlbumScrollBar_HandleMouse, (AlbumScrollBar *self)) {
    uint8_t *frame = (uint8_t *)guest_frame();
    SharedRef *returned = (SharedRef *)VCALL(self, 0x24, frame + 0x18);
    void *mouse = returned->obj;
    VCALL(mouse, 0x04, frame + 0x0c, frame + 0x08);
    SharedRef *mouse_ref = (SharedRef *)(frame + 0x18);
    mouse_ref->vtbl = ADDR(MouseRef_Vtable);

    SharedRef *next = mouse_ref->next;
    if (next) {
        if (frame + 0x18 == (uint8_t *)next) {
            if (mouse_ref->obj) VCALL(mouse_ref->obj, 0x24, 1);
        } else {
            next->prev = mouse_ref->prev;
            mouse_ref->prev->next = mouse_ref->next;
        }
    }

    /* frame 0x0c and 0x08 hold the mouse x and y, made relative to the scroll bar here */
    int32_t x = FIELD(int32_t, frame, 0x0c) - (FIELD(int32_t, self, 0x14) + FIELD(int32_t, self, 0x18));
    int32_t top = FIELD(int32_t, self, 0x1c);
    int32_t y = FIELD(int32_t, frame, 0x08);
    FIELD(int32_t, frame, 0x0c) = x;
    top += FIELD(int32_t, self, 0x20);
    int32_t arrow = FIELD(int32_t, self, 0x44);
    y -= top;
    FIELD(int32_t, self, 0x24) = 0;
    FIELD(int32_t, frame, 0x08) = y;

    /* which part it is on: top arrow, knob track or bottom arrow */
    int32_t part;
    int32_t *index;
    int32_t first;
    if (y < arrow) {
        part = 0;
        index = (int32_t *)(frame + 0x10);
        first = 4;
    } else if (y >= arrow + FIELD(int32_t, self, 0x4c)) {
        part = 2;
        index = (int32_t *)(frame + 0x14);
        first = 7;
    } else {
        part = 1;
        index = (int32_t *)(frame + 0x10);
        first = 0;
    }

    void *loader = self->pictures.list.ref.obj;
    *index = first;
    VCALL(loader, 0, index);
    VCALL(&self->pictures, 0x08, *index, 0xffffffff);
    FIELD(uint32_t *, &self->pictures, 0x28)[*index] = 0;
    void *picture = ((OwnedPtr *)self->pictures.list.images.first)[*index].ptr;

    int32_t picture_y;
    if (part == 0) {
        picture_y = FIELD(int32_t, frame, 0x08);
    } else if (part == 1) {
        picture_y = FIELD(int32_t, frame, 0x08) - FIELD(int32_t, self, 0x44);
    } else {
        picture_y = FIELD(int32_t, frame, 0x08) - FIELD(int32_t, self, 0x44);
        picture_y -= FIELD(int32_t, self, 0x4c);
    }

    if (VCALL(picture, SURFACE_GET_PIXEL_OPACITY, FIELD(int32_t, frame, 0x0c), picture_y)) return CALL(ScrollBar_SetHitRegion, self);
    return 0;
}
