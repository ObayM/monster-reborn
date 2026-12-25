#include "../types/card_info.h"
#include "../pictures.h"

/* draws the part `source` of the bar's picture at height `top` */
#define DRAW_PIECE(top) \
    do { \
        Surface *picture = self->picture; \
        int32_t x = self->control.x + self->control.origin_x; \
        int32_t y = top; \
        VCALL(target, SURFACE_DRAW, picture, x, y, source, 0, 0); \
    } while (0)

/* A hidden bar draws only the top of its picture, one arrow high. Otherwise the two arrows and the knob. */
GAME_FN(0x41c980, THISCALL, uint32_t, DetailScrollBar_Draw, (DetailScrollBar *self, Surface *target))
{
    volatile struct rect *source = (volatile struct rect *)((uint8_t *)guest_frame() + 0x0c);

    if (self->shown == 0) {
        Surface *picture = self->picture;

        source->left = picture->clip_left;
        source->top = picture->clip_top;
        source->right = picture->clip_right;
        source->right = self->arrow_length;
        source->bottom = picture->clip_bottom;
        int32_t x = self->control.x + self->control.origin_x;
        int32_t y = self->control.y + self->control.origin_y;
        VCALL(target, SURFACE_DRAW, picture, x, y, source, 0, 0);
        return 0;
    }

    if (self->reported_part == -1) {                /* the top arrow is held down */
        source->left = 0x20;
        source->top = 0;
        source->right = 0x30;
        source->bottom = 0x10;
    } else {
        source->left = 0x10;
        source->top = 0;
        source->right = 0x20;
        source->bottom = 0x10;
    }
    DRAW_PIECE(self->control.y + self->control.origin_y);

    int32_t reported_part = self->reported_part;
    int32_t track_length = self->track_length;
    if (reported_part == 1) {                       /* the bottom arrow is held down */
        source->left = 0x20;
        source->right = 0x30;
    } else {
        source->left = 0x10;
        source->right = 0x20;
    }
    source->top = track_length + 0x10;
    source->bottom = track_length + 0x20;
    DRAW_PIECE(self->arrow_length + track_length + self->control.origin_y + self->control.y);

    int32_t drag_mode = self->drag_mode;
    int32_t knob_offset;

    source->left = 0x10;
    source->top = 0x10;
    source->right = 0x20;
    source->bottom = 0x20;
    if (drag_mode == 3) {                           /* the knob is being dragged */
        knob_offset = self->drag_position;
    } else {
        uint32_t slack = self->track_length - self->knob_length;
        int32_t minimum = self->minimum;
        int32_t maximum = self->maximum;
        uint32_t scaled = slack * (uint32_t)(self->value - minimum);
        int32_t span = maximum - minimum;
        knob_offset = (int32_t)(scaled + (uint32_t)(span / 2)) / span;
    }
    DRAW_PIECE(self->arrow_length + self->control.origin_y + knob_offset + self->control.y);
    return 0;
}
