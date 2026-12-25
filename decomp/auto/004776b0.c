#include "../decomp.h"

/* 477610 or 4773d0 with the rectangle at 0x134 */
GAME_FN(0x4776b0, THISCALL, uint32_t, DashRect_Draw, (uint8_t *self, uint32_t a))
{
    if (FIELD(uint32_t, self, 0x144) == 1) return CALL(DashRect_DrawOutline, self, a, self + 0x134);
    return CALL(DashRect_DrawSide, self, a, FIELD(uint32_t, self, 0x134), FIELD(uint32_t, self, 0x138), FIELD(uint32_t, self, 0x13c), FIELD(uint32_t, self, 0x140), 9999);
}
