#include "../types/mouse.h"

/* per-frame update: counts down the lock, saves the old buttons, reads the new ones */
GAME_FN(0x54b100, THISCALL, uint32_t, MouseState_Update, (MouseState *self)) {
    if (self->locked_for != 0) {
        self->locked_for = self->locked_for - 1;
    }
    self->mouse.old_left = self->left_now;
    self->mouse.old_right = self->right_now;
    if (CALL(Mouse_Read, self, &self->x, &self->y, &self->buttons) != 0) {
        self->left_now = 0;
        self->right_now = 0;
        return 1;
    }
    self->right_now = self->buttons & 1;
    self->left_now = (self->buttons >> 1) & 1;
    return 0;
}
