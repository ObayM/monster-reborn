#include "../types/card_tile.h"

/* Aims a bounce move: the peak overshoots the target by 20%, and the move starts from where the tile is now */
GAME_FN(0x46ad90, THISCALL, uint32_t, CardTile_AimBounce, (CardTile *self)) {
    uint32_t x = self->x;
    uint32_t y = self->y;

    self->time = 0;

    self->peak_x = (int32_t)((int32_t)(((uint32_t)self->to_x - x) * 12u) / 10 + x);
    self->peak_y = (int32_t)((int32_t)(((uint32_t)self->to_y - y) * 12u) / 10 + y);

    self->from_x = self->x;
    self->from_y = self->y;

    return y;
}
