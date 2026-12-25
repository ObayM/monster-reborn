#include "../decomp.h"

/* returns field at 0x24 minus field at 0x28 */
GAME_FN(0x40fb20, THISCALL, int32_t, GameMouse_GetWheelMove, (uint8_t *self)) {
    return (int32_t)(FIELD(uint32_t, self, 0x24) - FIELD(uint32_t, self, 0x28));
}
