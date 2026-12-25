#include "../decomp.h"

GAME_FN(0x496c90, THISCALL, uint32_t, Canvas_GetDC, (void *self)) {
    return FIELD(uint32_t, self, 0x60);
}
