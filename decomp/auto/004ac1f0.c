#include "../types/surface.h"

GAME_FN(0x4ac1f0, THISCALL, uint32_t, Surface_GetFillColor, (Surface *self)) {
    return self->fill_pixel;
}
