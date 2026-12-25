#include "../types/mouse.h"

/* true once the right button has been let go and a new click can come */
GAME_FN(0x54b2b0, THISCALL, uint32_t, MouseState_IsRightReleased, (MouseState *mouse)) {
    if (FIELD(uint8_t, mouse, 0x6) != 0 && mouse->right_now == 0 && mouse->locked_for == 0) {
        return 1;
    }
    return 0;
}
