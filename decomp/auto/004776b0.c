#include "../types/dash_rect.h"

/* draws the selection: a line when there's no area, a dashed rectangle otherwise */
GAME_FN(0x4776b0, THISCALL, uint32_t, DashRect_Draw, (DashRect *self, uint32_t dst))
{
    if (self->has_area == 1) return CALL(DashRect_DrawOutline, self, dst, &self->left);
    return CALL(DashRect_DrawSide, self, dst, self->left, self->top, self->right, self->bottom, 9999);
}
