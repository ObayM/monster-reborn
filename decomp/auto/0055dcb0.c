#include "../decomp.h"

/* reads the running flag byte */
GAME_FN(0x55dcb0, THISCALL, uint8_t, SingleInstance_IsRunning, (void *self)) {
    return FIELD(uint8_t, self, 8);
}
