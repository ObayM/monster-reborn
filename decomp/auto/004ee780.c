#include "../decomp.h"

GAME_FN(0x4ee780, THISCALL, uint32_t, PixelPair555_SetGreen, (uint32_t *self, uint32_t param)) {
    uint32_t v = ((param & 0xfc) << 2) | (*self & 0x7c1f);
    *self = v + (v << 16);
    return v;
}
