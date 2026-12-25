#include "../types/surface.h"

GAME_FN(0x4ac2b0, THISCALL, uint32_t, Surface_Unlock, (Surface *self)) {
    if (self->locked) {
        self->locked = 0;
        uint32_t obj = CALL(Surface_GetDirectDraw, self);
        CALL_STD(*(uint32_t *)(*(uint32_t *)obj + 0x80), obj, 0);
    }
    return 0;
}
