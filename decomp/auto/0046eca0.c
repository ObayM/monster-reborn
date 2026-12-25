#include "../types/asset_list.h"
#include "../types/surface.h"
#include "../types/thin_scroll_bar.h"

/* draws the lit arrow while the pointer is on one, then the thumb */
GAME_FN(0x46eca0, THISCALL, uint32_t, DetailBar_Draw, (ThinScrollBar *self, uint32_t *target)) {
    volatile int32_t number;
    int32_t offset = 3;

    if (!self->enabled)
        return 0;
    Layout *pictures = &self->pictures;
    int32_t part = self->pointed_part;

    if (part == -1 || part == 1) {
        number = part == -1 ? 2 : 3;
        VCALL(self->pictures.list.ref.obj, 0, &number);
        VCALL(pictures, ASSETLIST_USE, number, 0xffffffff);
        FIELD(int32_t *, pictures, 0x28)[number] = 0;

        int32_t y;
        if (part == 1)
            y = self->track_height + self->arrow_height + self->control.y + self->control.origin_y;
        else
            y = self->control.y + self->control.origin_y;
        int32_t x = self->control.x + self->control.origin_x;
        VCALL(target, SURFACE_COPY_KEYED, ((OwnedPtr *)pictures->list.images.first)[number].ptr, x, y, 0, 0, 0);
    }

    /* unknown_2c == 3 keeps the thumb at unknown_30, otherwise it follows the value */
    if (self->unknown_2c == 3) {
        offset = self->unknown_30;
    } else {
        int32_t room = self->track_height - self->thumb_height;
        int32_t passed = self->value - self->min;
        int32_t range = self->max - self->min;
        offset = (int32_t)((int64_t)(range / 2 + room * passed) / range);
    }

    number = 0;
    VCALL(self->pictures.list.ref.obj, 0, &number);
    VCALL(pictures, ASSETLIST_USE, number, 0xffffffff);
    FIELD(int32_t *, pictures, 0x28)[number] = 0;
    int32_t y = self->arrow_height + self->control.y + self->control.origin_y + offset;
    int32_t x = self->control.x + self->control.origin_x;
    VCALL(target, SURFACE_COPY_KEYED, ((OwnedPtr *)pictures->list.images.first)[number].ptr, x, y, 0, 0, 0);
    return 0;
}
