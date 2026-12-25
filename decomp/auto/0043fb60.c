#include "../decomp.h"

/* checks whether two flags/pointers at offsets 0x114 and 0x14c are both null */
GAME_FN(0x43fb60, THISCALL, uint32_t, YesNoDialog_IsIdle, (uint8_t *self)) {
    if (FIELD(uint32_t, self, 0x114) == 0 && FIELD(uint32_t, self, 0x14c) == 0) {
        return 1;
    }
    return 0;
}
