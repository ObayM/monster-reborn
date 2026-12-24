#include "../decomp.h"

/* returns 1 if the object's field at 0x20 is zero */
GAME_FN(0x55ccf0, THISCALL, int32_t, sub_55ccf0, (uint8_t *self)) {
    return FIELD(uint32_t, self, 0x20) == 0;
}
