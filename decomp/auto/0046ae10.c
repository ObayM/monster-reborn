#include "../types/card_tile.h"

/* Starts a move: how far it is to the target and in which direction */
GAME_FN(0x46ae10, THISCALL, void, CardTile_AimSpiral, (CardTile *self)) {
    int dx = self->to_x - self->from_x;
    int dy = self->to_y - self->from_y;
    self->direction = atan2l(dy, dx);
    self->peak_y = (int)(int64_t)sqrtl(dx * dx + dy * dy);
    self->from_x = self->x;
    self->from_y = self->y;
    self->time = 0;
}
