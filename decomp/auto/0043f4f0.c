#include "../decomp.h"

/* returns true when the field at 0x114 is zero */
GAME_FN(0x43f4f0, THISCALL, uint32_t, OkDialog_IsIdle, (uint8_t *self)) {
    return FIELD(uint32_t, self, 0x114) == 0;
}
