#include "../types/card_info.h"
#include "../pictures.h"

/* Measures the picture and sets the track to its height. */
GAME_FN(0x41c920, THISCALL, uint32_t, DetailScrollBar_Attach, (DetailScrollBar *self, Surface *picture)) {
    /* the measuring call is handed pointers into this function's own frame: the slots that held this and the picture */
    uint8_t *frame = (uint8_t *)guest_frame();
    uint32_t *width_slot = (uint32_t *)(frame + 4);
    uint32_t *picture_slot = (uint32_t *)(frame + 0xc);

    *width_slot = (uint32_t)self;
    picture = (Surface *)*picture_slot;
    self->picture = picture;

    VCALL(picture, SURFACE_GET_SIZE, width_slot, picture_slot);

    self->breadth = 0x10;
    self->arrow_length = 0x10;
    self->knob_length = 0x10;
    self->track_length = (int32_t)(*picture_slot - 0x20);
    self->step = 0x13;
    self->horizontal = 0;
    return VCALL(self, CONTROL_SET_ORIGIN, 0xba, 0x16c);
}
