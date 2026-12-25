#include "../types/label.h"
#include "../pictures.h"

/* Tracks the pointer and clicks. */
GAME_FN(0x46f7d0, THISCALL, void, Label_Update, (Label *self)) {
    if (FIELD(uint8_t, self, 0xc0) == 0) {
        return;
    }
    if (FIELD(uint8_t, self, 0xd5) == 0) {
        return;
    }

    uint8_t *frame = (uint8_t *)guest_frame();

    /* the pointer position, asked from the input object */
    uint8_t *input = FIELD(uint8_t *, self, 0xd0);
    VCALL(input, 0x04, frame + 0x10, frame + 0x0c);
    int32_t x = ORIG_STACK(int32_t, 0x10);
    int32_t y = ORIG_STACK(int32_t, 0x0c);

    uint8_t pointed;
    if ((x > self->x) &&
        (x < (int32_t)((uint32_t)self->x + (uint32_t)FIELD(int32_t, self, 0x90))) &&
        (y > self->y) &&
        (y < (int32_t)((uint32_t)self->y + (uint32_t)FIELD(int32_t, self, 0x94)))) {
        FIELD(uint8_t, self, 0xcc) = 1;
        CALL(Label_GetCellRect, self, FIELD(uint32_t, self, 0xa8), frame + 0x14);
        Surface *picture = (Surface *)CALL(ImageList_Get, Label_Pictures, FIELD(uint32_t, self, 0x98));
        uint8_t *vt = *(uint8_t **)picture;
        CALL_THIS(*(uint32_t *)(vt + SURFACE_HAS_ALPHA), picture);
        uint32_t rel_y = (uint32_t)ORIG_STACK(int32_t, 0x18) - (uint32_t)self->y + (uint32_t)y;
        uint32_t rel_x = (uint32_t)ORIG_STACK(int32_t, 0x14) - (uint32_t)self->x + (uint32_t)x;
        pointed = (CALL_THIS(*(uint32_t *)(vt + SURFACE_GET_PIXEL_OPACITY), picture, rel_x, rel_y) != 0) ? 1 : 0;
    } else {
        FIELD(uint8_t, self, 0xcc) = 0;
        pointed = 0;
    }

    /* button states from the input object */
    input = FIELD(uint8_t *, self, 0xd0);
    VCALL(input, 0x14, frame + 0x08, frame + 0x09);
    input = FIELD(uint8_t *, self, 0xd0);
    VCALL(input, 0x30, frame + 0x0a, frame + 0x0b);

    uint8_t watched = FIELD(uint8_t, self, 0xcd);
    uint8_t buttons = frame[0x08];
    FIELD(uint8_t, self, 0xc3) = 0;

    uint8_t pressed;
    if ((watched & buttons) != 0) {
        pressed = 1;
    } else if ((frame[0x09] & FIELD(uint8_t, self, 0xce)) != 0) {
        pressed = 1;
    } else {
        pressed = 0;
    }

    uint8_t released;
    if ((frame[0x0a] & watched) != 0) {
        released = 1;
    } else if ((frame[0x0b] & FIELD(uint8_t, self, 0xce)) != 0) {
        released = 1;
    } else {
        released = 0;
    }

    FIELD(uint8_t, self, 0xc2) = released;

    if (pressed) {
        if (pointed == 0) {
            goto clear_held;
        }
        FIELD(uint8_t, self, 0xc1) = 1;
    }
    if (pointed) {
        if (released == 0) {
            return;
        }
        if (FIELD(uint8_t, self, 0xc1) == 0) {
            return;
        }
        FIELD(uint8_t, self, 0xc3) = 1;
    }

clear_held:
    FIELD(uint8_t, self, 0xc1) = 0;
}
