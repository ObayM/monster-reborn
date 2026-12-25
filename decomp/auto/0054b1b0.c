#include "../types/mouse.h"

/* writes position and button state into caller-supplied output pointers */
GAME_FN(0x54b1b0, THISCALL, uint32_t, MouseState_Get, (MouseState *self, uint32_t *out_x, uint32_t *out_y, uint32_t *out_buttons)) {
    *out_x = self->x;
    *out_y = self->y;
    *out_buttons = self->buttons;
    return 0;
}
