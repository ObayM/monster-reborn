#include "../types/dash_rect.h"

/* draws the four sides of the rectangle whose corners are the four dwords */
GAME_FN(0x477610, THISCALL, uint32_t, DashRect_DrawOutline, (DashRect *self, uint32_t dst, volatile uint32_t *corners)) {
    CALL(DashRect_DrawSide, self, dst, corners[0], corners[1], corners[2], corners[1], 9999);
    CALL(DashRect_DrawSide, self, dst, corners[2], corners[1], corners[2], corners[3], 9999);
    CALL(DashRect_DrawSide, self, dst, corners[0], corners[3], corners[2], corners[3], 9999);
    return CALL(DashRect_DrawSide, self, dst, corners[0], corners[1], corners[0], corners[3], 9999);
}
