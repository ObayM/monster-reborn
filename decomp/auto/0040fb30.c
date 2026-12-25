#include "../decomp.h"

/* copies field 0x24 to field 0x28 of the object; leaves the value in EAX */
GAME_FN(0x40fb30, THISCALL, uint32_t, GameMouse_EndWheelMove, (uint8_t *self)) {
    uint32_t v = FIELD(uint32_t, self, 0x24);
    FIELD(uint32_t, self, 0x28) = v;
    return v;
}
