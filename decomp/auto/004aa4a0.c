#include "../types/surface.h"

/* The transparent color goes back to being the top left pixel. */
GAME_FN(0x4aa4a0, THISCALL, void, Surface_ResetKeyColor, (Surface *self)) {
    self->key_from_pixel = 1;
    self->key_y = 0;
    self->key_x = 0;
    self->key_pixel = 0;
}
