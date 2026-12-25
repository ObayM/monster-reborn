#include "../decomp.h"

GAME_FN(0x4ee7b0, THISCALL, void, PixelPair555_SetBlue, (uint32_t *self, uint32_t value)) {
    uint32_t t = ((value & 0xff) >> 3) | (*self & 0x7fe0);
    *self = (t << 16) + t;
}
