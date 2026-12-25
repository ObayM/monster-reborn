#include "../decomp.h"

/* clears a flag byte and a 32-bit field, returning the old field value */
GAME_FN(0x40f060, THISCALL, uint32_t, OwnedPtr_Detach, (uint8_t *self)) {
    uint32_t old = FIELD(uint32_t, self, 0x04);
    FIELD(uint8_t, self, 0x00) = 0;
    FIELD(uint32_t, self, 0x04) = 0;
    return old;
}
