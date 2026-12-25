#include "../types/mouse.h"

/* forget the current and remembered state of both buttons */
GAME_FN(0x54b2f0, THISCALL, void, MouseState_ClearButtons, (MouseState *mouse)) {
    mouse->mouse.old_right = 0;
    mouse->mouse.old_left = 0;
    mouse->right_now = 0;
    mouse->left_now = 0;
}
