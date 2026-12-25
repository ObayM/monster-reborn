#include "../types/duel_list.h"

/* centers the bar's position (control.x / control.y) around a point, using the stored sizes */
GAME_FN(0x43bc40, THISCALL, void, ScrollBar_CenterAt, (ScrollBar *self, int32_t x, int32_t y)) {
    uint32_t half_width = (uint32_t)self->track_width + (uint32_t)self->arrow_width * 2;
    self->control.x = (int32_t)((uint32_t)x - (uint32_t)((int32_t)half_width / 2));
    self->control.y = (int32_t)((uint32_t)y - (uint32_t)(self->height / 2));
}
