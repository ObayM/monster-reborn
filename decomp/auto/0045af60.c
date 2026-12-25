#include "../decomp.h"

GAME_FN(0x45af60, THISCALL, uint32_t, Holder_ReleaseSurface, (uint8_t *self)) {
    return CALL(Canvas_Release, FIELD(uint32_t, self, 0x8));
}
