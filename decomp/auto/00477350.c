#include "../types/dash_rect.h"

/* sets a normalized rectangle (left,top,right,bottom) and a value on an object, flagging whether it is non-degenerate */
GAME_FN(0x477350, THISCALL, void, DashRect_SetRect, (DashRect *self, int32_t x1, int32_t y1, int32_t x2, int32_t y2, uint32_t val)) {
    int32_t left = x1, right = x2;
    int32_t top = y1, bottom = y2;
    if (x1 > x2) {
        left = x2;
        right = x1;
    }
    if (y1 > y2) {
        top = y2;
        bottom = y1;
    }
    FIELD(uint32_t, self, 0xc) = val;
    self->left = left;
    self->top = top;
    self->right = right;
    self->bottom = bottom;
    if (top != bottom && left != right) {
        self->has_area = 1;
        self->base.active = 1;
        return;
    }
    self->has_area = 0;
    self->base.active = 1;
}
