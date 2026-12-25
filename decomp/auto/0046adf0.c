#include "../types/card_tile.h"

/* Starts a bounce move from the card's current spot to its target */
GAME_FN(0x46adf0, THISCALL, uint32_t, CardTile_Bounce, (CardTile *self)) {
    self->motion = TILE_BOUNCE;
    self->moving = 1;
    self->from_y = self->y;
    self->from_x = self->x;
    return CALL(CardTile_AimBounce, self);
}
