#include "../types/game_mouse.h"
#include "../types/keys.h"
#include "../types/tutorial.h"

/* runs one step of the balloon's text layout, and closes it (or clears its skip flag) once a
 * confirm press arrives; returns how often the cursor frame has wrapped around */
GAME_FN(0x48c510, THISCALL, int32_t, Balloon_Update, (Balloon *self)) {
    uint8_t *layout = self->text_layout;  /* the text object the balloon shows */

    VCALL(layout, 0x10, 1);
    if ((uint8_t)VCALL(layout, 0x14) != 0 &&
        (self->option_11 != 0 || (uint8_t)VCALL(layout, 0x18) != 0) &&
        ((uint8_t)VCALL(Mouse_Object, MOUSE_IS_PRESSED2) != 0 ||
         (uint8_t)CALL(Keys_IsPressed, Keys_Object, KEY_CONFIRM) != 0)) {
        if ((uint8_t)VCALL(layout, 0x18) != 0) {
            VCALL(layout, 0x1c);
            VCALL(layout, 0x0c);
        } else {
            self->active = 0;
            self->option_11 = 0;
        }
    }

    int32_t next = self->cursor_frame + 1;
    self->cursor_frame = next % 0x24;
    return next / 0x24;
}
