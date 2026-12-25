#include "../decomp.h"

/* returns true if flag at +0x20 is clear and the check helper returns true */
GAME_FN(0x40fb00, THISCALL, uint32_t, GameMouse_IsReleased2, (uint8_t *self)) {
    if (self[0x20] == 0) {
        if ((uint8_t)CALL(MouseState_IsLeftReleased, self) != 0) {
            return 1;
        }
    }
    return 0;
}
