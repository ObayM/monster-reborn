#include "../decomp.h"

/* resets some state: flags a byte and clears three dwords */
GAME_FN(0x4aa4a0, THISCALL, void, sub_4aa4a0, (uint8_t *self)) {
    self[0x55] = 1;
    FIELD(uint32_t, self, 0x60) = 0;
    FIELD(uint32_t, self, 0x5c) = 0;
    FIELD(uint32_t, self, 0x64) = 0;
}
