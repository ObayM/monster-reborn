#include "../types/mouse.h"

/* true once the left button has been let go and a new click can come */
GAME_FN(0x54b2d0, THISCALL, uint32_t, MouseState_IsLeftReleased, (MouseState *mouse)) {
    return mouse->mouse.old_left != 0 && mouse->left_now == 0 && mouse->locked_for == 0;
}
