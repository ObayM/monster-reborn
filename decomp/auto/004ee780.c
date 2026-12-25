#include "../decomp.h"

/* Sets the green field (bits 4..9) of both packed 555 pixels and duplicates the low word */
GAME_FN(0x4ee780, THISCALL, uint32_t, PixelPair555_SetGreen, (uint32_t *self, uint32_t param)) {
    uint32_t value = ((param & 0xfc) << 2) | (*self & 0x7c1f);
    *self = value + (value << 16);
    return value;
}
