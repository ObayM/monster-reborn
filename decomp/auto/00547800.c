#include "../decomp.h"

/* returns this + 8 + field[4] * 256 (pointer into this's tail data) */
GAME_FN(0x547800, THISCALL, uint32_t, Buttons_GetCurrent, (uint32_t self)) {
    return (FIELD(uint32_t, self, 0x4) << 8) + 8 + self;
}
