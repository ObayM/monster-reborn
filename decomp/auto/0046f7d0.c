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
    if (FIELD(uint8_t, self, 0xc0) == 0)
        return;
    if (FIELD(uint8_t, self, 0xd5) == 0)
        return;

    ClickFrame *frame = (ClickFrame *)guest_frame();
    VCALL(FIELD(uint8_t *, self, 0xd0), 0x04, &frame->pointer_x, &frame->pointer_y);
    int32_t x = ORIG_STACK(int32_t, 0x10);
    int32_t y = ORIG_STACK(int32_t, 0x0c);

    uint8_t pointed = 0;
    if (x > self->x && x < self->x + FIELD(int32_t, self, 0x90) &&
        y > self->y && y < self->y + FIELD(int32_t, self, 0x94)) {
        FIELD(uint8_t, self, 0xcc) = 1;
        CALL(Label_GetCellRect, self, self->unknown_a8, &frame->cell_left);
        Surface *picture = (Surface *)CALL(ImageList_Get, Label_Pictures, FIELD(uint32_t, self, 0x98));
        uint32_t vtbl = picture->vtbl;
        CALL_THIS(FIELD(uint32_t, vtbl, SURFACE_HAS_ALPHA), picture);
        int32_t at_y = ORIG_STACK(int32_t, 0x18) - self->y + y;
        int32_t at_x = ORIG_STACK(int32_t, 0x14) - self->x + x;
        pointed = CALL_THIS(FIELD(uint32_t, vtbl, SURFACE_GET_PIXEL_OPACITY), picture, at_x, at_y) != 0;
    } else {
        FIELD(uint8_t, self, 0xcc) = 0;
    }

    VCALL(FIELD(uint8_t *, self, 0xd0), 0x14, &frame->pressed_left, &frame->pressed_right);
    VCALL(FIELD(uint8_t *, self, 0xd0), 0x30, &frame->released_left, &frame->released_right);

    /* 0xcd and 0xce say which of the two mouse buttons count */
    uint8_t watch_left = FIELD(uint8_t, self, 0xcd);
    uint8_t pressed_left = frame->pressed_left;
    FIELD(uint8_t, self, 0xc3) = 0;
    int pressed = (watch_left & pressed_left) != 0 || (frame->pressed_right & FIELD(uint8_t, self, 0xce)) != 0;
    int released = (frame->released_left & watch_left) != 0
        || (frame->released_right & FIELD(uint8_t, self, 0xce)) != 0;
    FIELD(uint8_t, self, 0xc2) = released;

    /* 0xc1 is set by a press on the label, 0xc3 by the release that follows it */
    if (pressed && pointed)
        FIELD(uint8_t, self, 0xc1) = 1;
    if (pointed) {
        if (!released)
            return;
        if (FIELD(uint8_t, self, 0xc1) == 0)
            return;
        FIELD(uint8_t, self, 0xc3) = 1;
    }
    FIELD(uint8_t, self, 0xc1) = 0;
}
