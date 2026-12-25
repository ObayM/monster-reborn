#include "../pixels.h"
#include "../types/surface.h"

GAME_FN(0x41ad10, THISCALL, uint8_t, Surface_HasAlpha, (Surface *self)) {
    return self->has_alpha;
}
