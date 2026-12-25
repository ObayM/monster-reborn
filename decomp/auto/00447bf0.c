#include "../types/button.h"
#include "../types/keys.h"
#include "../types/surface.h"

/* follows the mouse to update the button's down, released and clicked state */
GAME_FN(0x447bf0, THISCALL, void, Button_Update, (Button *self))
{
    struct {
        uint32_t unused;
        uint8_t pressed_left;
        uint8_t pressed_right;
        uint8_t released_left;
        uint8_t released_right;
        int32_t y;
        int32_t x;
    } *mouse = (void *)guest_frame();

    if (!self->enabled)
        return;

    VCALL(self->input.obj, 4, &mouse->x, &mouse->y);
    int32_t y = mouse->y;
    int32_t x = mouse->x;

    uint32_t on_picture = 0;
    if ((uint8_t)CALL(Button_HitTest, self, x, y)) {
        uint32_t image = CALL(ImageList_Get, &self->pictures.list, 0);
        VCALL(image, SURFACE_HAS_ALPHA);
        y -= self->y;
        x -= self->x;
        on_picture = VCALL(image, SURFACE_GET_PIXEL_OPACITY, x, y) != 0;
    }

    VCALL(self->input.obj, 0x14, &mouse->pressed_left, &mouse->pressed_right);
    VCALL(self->input.obj, 0x30, &mouse->released_left, &mouse->released_right);

    self->clicking = 0;

    uint32_t left = self->by_left;
    uint32_t right = self->by_right;
    uint32_t pressed = (mouse->pressed_left & left) != 0 || (mouse->pressed_right & right) != 0;
    uint32_t released = (mouse->released_left & left) != 0 || (mouse->released_right & right) != 0;
    self->released = released;

    if (pressed && on_picture) {
        self->down = 1;
        VCALL(self->input.obj, 0x18);
    }
    if (on_picture) {
        /* a press that is still held keeps the button down */
        if (!(self->released && self->down) && !(uint8_t)CALL(Keys_IsPressed, Keys_Object, KEY_CONFIRM))
            goto done;
        self->clicking = 1;
    }
    self->down = 0;
done:
    self->clicked = self->clicking != 0;
}
