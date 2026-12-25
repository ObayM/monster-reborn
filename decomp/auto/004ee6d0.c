#include "../decomp.h"

/* Sets the blue field (bits 0..4) of both packed 565 pixels and duplicates the low word */
GAME_FN(0x4ee6d0, THISCALL, void, PixelPair565_SetBlue, (uint32_t *self, uint32_t param)) {
    uint32_t value = ((param & 0xff) >> 3) | (*self & 0xffe0);
    *self = (value << 16) + value;
}
