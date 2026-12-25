#include "../decomp.h"

/* Sets the green field (bits 5..10) of both packed 565 pixels from bits 2..7 and duplicates the low word */
GAME_FN(0x4ee6a0, THISCALL, uint32_t, PixelPair565_SetGreen, (uint32_t *self, uint32_t param)) {
    uint32_t value = ((param & 0xfc) << 3) | (*self & 0xf81f);
    *self = (value << 16) + value;
    return value;
}
