#include "../types/button.h"
#include "../types/keys.h"

/* follows the mouse to update the button's down, released and clicked state */
GAME_FN(0x447bf0, THISCALL, void, Button_Update, (Button *self))
{
    uint8_t *frame = (uint8_t *)guest_frame();
    void *mouse;
    uint32_t vtbl, mouse_y, mouse_x, on_picture;

    if (self->enabled == 0)
        return;

    mouse = self->input.obj;
    vtbl = FIELD(uint32_t, mouse, 0);
    CALL_THIS(FIELD(uint32_t, vtbl, 4), mouse, frame + 0xc, frame + 8);

    mouse_y = FIELD(uint32_t, frame, 8);
    mouse_x = FIELD(uint32_t, frame, 0xc);

    if ((CALL(Button_HitTest, self, mouse_x, mouse_y) & 0xff) != 0) {
        uint32_t image = CALL(ImageList_Get, &self->pictures.list, 0);
        vtbl = FIELD(uint32_t, image, 0);
        CALL_THIS(FIELD(uint32_t, vtbl, 0x40), image);
        mouse_y = mouse_y - self->y;
        mouse_x = mouse_x - self->x;
        vtbl = FIELD(uint32_t, image, 0);
        on_picture = (CALL_THIS(FIELD(uint32_t, vtbl, 0x6c), image, mouse_x, mouse_y) != 0);
    } else {
        on_picture = 0;
    }

    mouse = self->input.obj;
    vtbl = FIELD(uint32_t, mouse, 0);
    CALL_THIS(FIELD(uint32_t, vtbl, 0x14), mouse, frame + 4, frame + 5);

    mouse = self->input.obj;
    vtbl = FIELD(uint32_t, mouse, 0);
    CALL_THIS(FIELD(uint32_t, vtbl, 0x30), mouse, frame + 6, frame + 7);

    self->clicking = 0;

    {
        uint32_t left_mask = self->by_left;
        uint32_t right_mask = self->by_right;
        uint32_t pressed = ((frame[4] & left_mask) != 0 || (frame[5] & right_mask) != 0);
        uint32_t released = ((frame[6] & left_mask) != 0 || (frame[7] & right_mask) != 0);
        self->released = (uint8_t)released;

        if (pressed != 0 && on_picture != 0) {
            self->down = 1;
            mouse = self->input.obj;
            vtbl = FIELD(uint32_t, mouse, 0);
            CALL_THIS(FIELD(uint32_t, vtbl, 0x18), mouse);
        }
        if (on_picture != 0) {
            if (self->released == 0 || self->down == 0) {
                if ((CALL(Keys_IsPressed, Keys_Object, KEY_CONFIRM) & 0xff) == 0)
                    goto done;
            }
            self->clicking = 1;
        }
        self->down = 0;
    }
done:
    self->clicked = (self->clicking != 0) ? 1 : 0;
}
