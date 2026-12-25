#include "../decomp.h"

/* returns 1 if the object's flag at 0x20 is clear and the virtual-ish check at MouseState_IsRightReleased succeeds */
GAME_FN(0x40fae0, THISCALL, uint32_t, GameMouse_IsReleased1, (uint8_t *self)) {
    if (self[0x20] == 0) {
        if ((uint8_t)CALL(MouseState_IsRightReleased, self) != 0) {
            return 1;
        }
    }
    return 0;
}
