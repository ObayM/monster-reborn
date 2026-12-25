#include "../types/mouse.h"

/* which buttons are down now and weren't in the last frame */
GAME_FN(0x54b1d0, THISCALL, uint32_t, MouseState_GetClicks, (MouseState *self, uint8_t *out_left, uint8_t *out_right))
{
    *out_right = !self->mouse.old_right && self->right_now;
    return *out_left = !self->mouse.old_left && self->left_now;
}
