#include "../decomp.h"

GAME_FN(0x55c490, THISCALL, int32_t, Object_GetValuePlus96, (uint8_t *self)) {
    return FIELD(int32_t, self, 0x4) + 0x60;
}
