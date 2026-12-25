#include "../types/pad.h"

/* stores the new button count and clears the button state */
GAME_FN(0x547CA0, THISCALL, uint32_t, Joystick_SetButtonCount, (Joystick *self, uint32_t value)) {
    self->button_count = value;
    VCALL(self, PAD_CLEAR);
    return 0;
}
