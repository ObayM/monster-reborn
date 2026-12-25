#include "../types/surface.h"

GAME_FN(0x41ac50, THISCALL, uint32_t, Surface_GetKeyPixel, (Surface *self)) {
    return self->key_pixel;
}
