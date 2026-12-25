#include "../decomp.h"

/* returns the field at offset 4 of the object */
GAME_FN(0x4ac0f0, THISCALL, uint32_t, Surface_GetDirectDraw, (uint32_t *self)) {
    return FIELD(uint32_t, self, 0x4);
}
