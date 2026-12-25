#include "../types/card_tile.h"

/* the tile keeps moving until its time counter has reached 0x100 */
GAME_FN(0x464b10, THISCALL, uint32_t, CardTile_IsMoving, (CardTile *self)) {
    return self->time != 0x100;
}
