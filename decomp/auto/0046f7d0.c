#include "../types/label.h"
#include "../pictures.h"

/* what the input object is asked to fill in, in this function's stack frame */
typedef struct ClickFrame {
    uint8_t unknown_00[8];
    uint8_t pressed_left;       /* 0x08 */
    uint8_t pressed_right;      /* 0x09 */
    uint8_t released_left;      /* 0x0a */
    uint8_t released_right;     /* 0x0b */
    int32_t pointer_y;          /* 0x0c */
    int32_t pointer_x;          /* 0x10 */
    int32_t cell_left;          /* 0x14 */
    int32_t cell_top;           /* 0x18 */
} ClickFrame;

/* Tracks the pointer and clicks. */
GAME_FN(0x46f7d0, THISCALL, void, Label_Update, (Label *self)) {
    if (self->draws_cell == 0)
        return;
    if (self->enabled == 0)
        return;

    ClickFrame *frame = (ClickFrame *)guest_frame();
    VCALL(self->mouse, 0x04, &frame->pointer_x, &frame->pointer_y);
    int32_t x = ORIG_STACK(int32_t, 0x10);
    int32_t y = ORIG_STACK(int32_t, 0x0c);

    uint8_t pointed = 0;
    if (x > self->x && x < self->x + self->cell_width &&
        y > self->y && y < self->y + self->cell_height) {
        self->pointed = 1;
        CALL(Label_GetCellRect, self, self->shown, &frame->cell_left);
        Surface *picture = (Surface *)CALL(ImageList_Get, Label_Pictures, self->picture);
        uint32_t vtbl = picture->vtbl;
        CALL_THIS(FIELD(uint32_t, vtbl, SURFACE_HAS_ALPHA), picture);
        int32_t at_y = ORIG_STACK(int32_t, 0x18) - self->y + y;
        int32_t at_x = ORIG_STACK(int32_t, 0x14) - self->x + x;
        pointed = CALL_THIS(FIELD(uint32_t, vtbl, SURFACE_GET_PIXEL_OPACITY), picture, at_x, at_y) != 0;
    } else {
        self->pointed = 0;
    }

    VCALL(self->mouse, 0x14, &frame->pressed_left, &frame->pressed_right);
    VCALL(self->mouse, 0x30, &frame->released_left, &frame->released_right);

    uint8_t watch_left = self->takes_left;
    uint8_t pressed_left = frame->pressed_left;
    self->clicked = 0;
    int pressed = (watch_left & pressed_left) != 0 || (frame->pressed_right & self->takes_right) != 0;
    int released = (frame->released_left & watch_left) != 0
        || (frame->released_right & self->takes_right) != 0;
    self->released = released;

    if (pressed && pointed)
        self->held = 1;
    if (pointed) {
        if (!released)
            return;
        if (self->held == 0)
            return;
        self->clicked = 1;
    }
    self->held = 0;
}
