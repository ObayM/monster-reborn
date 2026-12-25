#include "../decomp.h"

/* Returns the old value. */
GAME_FN(0x4923b0, THISCALL, uint8_t, AudioReader_SetLooping, (uint8_t *self, uint8_t value)) {
    uint8_t old = FIELD(uint8_t, self, -8);
    FIELD(uint8_t, self, -8) = value;
    return old;
}
