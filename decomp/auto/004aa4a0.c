#include "../decomp.h"

/* The transparent color goes back to being the top left pixel. */
GAME_FN(0x4aa4a0, THISCALL, void, Surface_ResetKeyColor, (uint8_t *self)) {
    self[0x55] = 1;
    FIELD(uint32_t, self, 0x60) = 0;
    FIELD(uint32_t, self, 0x5c) = 0;
    FIELD(uint32_t, self, 0x64) = 0;
}
