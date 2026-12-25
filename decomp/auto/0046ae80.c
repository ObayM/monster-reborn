#include "../types/card_tile.h"

/* Starts a spiral move to a new target, ending at a given scale, with a random spin */
GAME_FN(0x46ae80, THISCALL, uint32_t, CardTile_SpiralTo, (CardTile *self, int32_t to_x, int32_t to_y, int32_t end_scale)) {
    self->to_x = to_x;
    self->to_y = to_y;
    self->motion = TILE_SPIRAL;
    self->moving = 1;
    self->from_x = self->x;
    self->from_y = self->y;

    uint32_t flip = CALL(Random_Next, ADDR(Rand_Twister));
    uint32_t spin = CALL(Random_Next, ADDR(Rand_Twister));

    self->end_scale = end_scale;
    self->spin = ((flip & 1) ? 1 : -1) * (int32_t)(spin & 0x7f);
    self->start_scale = self->scale;

    return CALL(CardTile_AimSpiral, self);
}
