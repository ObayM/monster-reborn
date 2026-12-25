#include "../types/card_info.h"
#include "../pictures.h"

/* draws the scroll bar onto a surface through its draw slot: one piece when hidden, otherwise arrows and knob */
GAME_FN(0x41c980, THISCALL, uint32_t, DetailScrollBar_Draw, (DetailScrollBar *self, Surface *target))
{
    volatile uint32_t *rect = (volatile uint32_t *)((uint8_t *)guest_frame() + 0x0c);

    if (FIELD(uint8_t, self, 0x3c) == 0) {
        uint32_t picture, clips, draw_x, draw_y, draw_fn;

        picture = FIELD(uint32_t, self, 0x64);
        clips = picture + 0x18;
        rect[0] = *(uint32_t *)(uintptr_t)clips;
        rect[1] = *(uint32_t *)(uintptr_t)(clips + 0x04);
        rect[2] = *(uint32_t *)(uintptr_t)(clips + 0x08);
        rect[2] = FIELD(uint32_t, self, 0x44);      /* arrow_length */
        rect[3] = *(uint32_t *)(uintptr_t)(clips + 0x0c);

        draw_x = FIELD(uint32_t, self, 0x18) + FIELD(uint32_t, self, 0x14);
        draw_y = FIELD(uint32_t, self, 0x20) + FIELD(uint32_t, self, 0x1c);
        draw_fn = *(uint32_t *)(uintptr_t)(FIELD(uint32_t, target, 0) + 0x0c);
        CALL_THIS(draw_fn, target, picture, draw_x, draw_y, (uint32_t)(uintptr_t)rect, 0, 0);
        return 0;
    }

    {
        uint32_t reported_part = FIELD(uint32_t, self, 0x28);
        uint32_t picture, draw_x, draw_y, draw_fn;

        if (reported_part == 0xffffffffu) {         /* the top arrow is held down */
            rect[0] = 0x20;
            rect[1] = 0;
            rect[2] = 0x30;
            rect[3] = 0x10;
        } else {
            rect[0] = 0x10;
            rect[1] = 0;
            rect[2] = 0x20;
            rect[3] = 0x10;
        }

        picture = FIELD(uint32_t, self, 0x64);
        draw_x = FIELD(uint32_t, self, 0x18) + FIELD(uint32_t, self, 0x14);
        draw_y = FIELD(uint32_t, self, 0x20) + FIELD(uint32_t, self, 0x1c);
        draw_fn = *(uint32_t *)(uintptr_t)(FIELD(uint32_t, target, 0) + 0x0c);
        CALL_THIS(draw_fn, target, picture, draw_x, draw_y, (uint32_t)(uintptr_t)rect, 0, 0);
    }

    {
        uint32_t reported_part = FIELD(uint32_t, self, 0x28);
        uint32_t track_length = FIELD(uint32_t, self, 0x4c);
        uint32_t picture, draw_x, draw_y, draw_fn;

        if (reported_part == 1) {                   /* the bottom arrow is held down */
            rect[0] = 0x20;
            rect[2] = 0x30;
            rect[1] = track_length + 0x10;
            rect[3] = track_length + 0x20;
        } else {
            rect[0] = 0x10;
            rect[2] = 0x20;
            rect[1] = track_length + 0x10;
            rect[3] = track_length + 0x20;
        }

        picture = FIELD(uint32_t, self, 0x64);
        draw_x = FIELD(uint32_t, self, 0x18) + FIELD(uint32_t, self, 0x14);
        draw_y = FIELD(uint32_t, self, 0x44) + track_length
               + FIELD(uint32_t, self, 0x1c) + FIELD(uint32_t, self, 0x20);
        draw_fn = *(uint32_t *)(uintptr_t)(FIELD(uint32_t, target, 0) + 0x0c);
        CALL_THIS(draw_fn, target, picture, draw_x, draw_y, (uint32_t)(uintptr_t)rect, 0, 0);
    }

    {
        uint32_t drag_mode = FIELD(uint32_t, self, 0x2c);
        uint32_t knob_offset;
        uint32_t picture, draw_x, draw_y, draw_fn;

        rect[0] = 0x10;
        rect[1] = 0x10;
        rect[2] = 0x20;
        rect[3] = 0x20;

        if (drag_mode == 3) {                       /* the knob is being dragged */
            knob_offset = FIELD(uint32_t, self, 0x30);
        } else {
            uint32_t track_length = FIELD(uint32_t, self, 0x4c);
            uint32_t knob_length = FIELD(uint32_t, self, 0x48);
            uint32_t minimum = FIELD(uint32_t, self, 0x58);
            uint32_t maximum = FIELD(uint32_t, self, 0x5c);
            uint32_t value = FIELD(uint32_t, self, 0x54);
            uint32_t prod = (track_length - knob_length) * (value - minimum);
            int32_t span = (int32_t)(maximum - minimum);
            int32_t half = span / 2;
            uint32_t num_bits = prod + (uint32_t)half;
            knob_offset = (uint32_t)((int32_t)num_bits / span);
        }

        picture = FIELD(uint32_t, self, 0x64);
        draw_x = FIELD(uint32_t, self, 0x18) + FIELD(uint32_t, self, 0x14);
        draw_y = FIELD(uint32_t, self, 0x44) + FIELD(uint32_t, self, 0x1c)
               + knob_offset + FIELD(uint32_t, self, 0x20);
        draw_fn = *(uint32_t *)(uintptr_t)(FIELD(uint32_t, target, 0) + 0x0c);
        CALL_THIS(draw_fn, target, picture, draw_x, draw_y, (uint32_t)(uintptr_t)rect, 0, 0);
    }

    return 0;
}
