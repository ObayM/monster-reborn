#include "../decomp.h"

/* clears the two dwords at offsets 0x10 and 0x14 of the object; returns 0 in EAX */
GAME_FN(0x446de0, THISCALL, uint32_t, Prize_ResetTimers, (uint8_t *self)) {
    FIELD(uint32_t, self, 0x10) = 0;
    FIELD(uint32_t, self, 0x14) = 0;
    return 0;
}
