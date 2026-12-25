#include "../types/game_mouse.h"

/* reads the two release slots of the vtable into the two output bytes */
GAME_FN(0x40fac0, THISCALL, void, GameMouse_GetReleases, (GameMouse *self, uint8_t *out_released2, uint8_t *out_released1)) {
    *out_released2 = (uint8_t)VCALL(self, MOUSE_IS_RELEASED2);
    *out_released1 = (uint8_t)VCALL(self, MOUSE_IS_RELEASED1);
}
