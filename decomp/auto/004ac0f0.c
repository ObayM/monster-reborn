#include "../types/surface.h"

/* returns the DirectDraw object this surface was created from */
GAME_FN(0x4ac0f0, THISCALL, uint32_t, Surface_GetDirectDraw, (Surface *self)) {
    return self->ddraw;
}
