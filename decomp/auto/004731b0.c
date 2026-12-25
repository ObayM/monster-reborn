#include "../types/duel_list.h"
#include "../pictures.h"

/* asks the shared object of the pictures for a free picture index, marks the layout slot taken and returns the index */
static uint32_t ListScrollBar_TakeIndex(ScrollBar *self, uint32_t index) {
    Layout *pictures = &self->pictures;
    void *shared = (void *)pictures->list.ref.obj;
    VCALL(shared, 0, &index);
    VCALL(pictures, 8, index, 0xffffffff);
    FIELD(uint32_t, FIELD(uint32_t, pictures, 0x28), index * 4) = 0;
    return index;
}

/* draws the scroll bar by sending one message per part to the target window */
GAME_FN(0x4731b0, THISCALL, uint32_t, ListScrollBar_Draw, (ScrollBar *self, void *target)) {
    Layout *pictures = &self->pictures;
    if (!self->shown) return 0;

    if (self->reported_part == -1) {
        uint32_t index = ListScrollBar_TakeIndex(self, 2);
        void *picture = ((OwnedPtr *)pictures->list.images.first)[index].ptr;
        VCALL(target, 8, picture, 0x115, 0x49, 0, 0, 0);
    } else if (self->reported_part == 1) {
        uint32_t index = ListScrollBar_TakeIndex(self, 3);
        void *picture = ((OwnedPtr *)pictures->list.images.first)[index].ptr;
        VCALL(target, 8, picture, 0x115, self->track_width + self->arrow_width + 0x49, 0, 0, 0);
    }

    int32_t position;
    if (self->drag_mode == 3) {
        position = self->drag_position;
    } else {
        int32_t track = self->track_width - self->knob_width;
        int32_t range = self->maximum - self->minimum;
        position = (range / 2 + track * (self->value - self->minimum)) / range;
    }

    uint32_t index = ListScrollBar_TakeIndex(self, 0);
    void *picture = ((OwnedPtr *)pictures->list.images.first)[index].ptr;
    VCALL(target, 8, picture, 0x115, self->arrow_width + position + 0x49, 0, 0, 0);
    return 0;
}
