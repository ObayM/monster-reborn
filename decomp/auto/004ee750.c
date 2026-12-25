#include "../decomp.h"

/* Sets the red field (bits 10..14) of both packed 555 pixels from bits 3..7 and duplicates the low word */
GAME_FN(0x4ee750, THISCALL, uint32_t, PixelPair555_SetRed, (uint32_t *self, uint32_t param)) {
    uint32_t value = ((param & 0xf8) << 7) | (*self & 0x3ff);
    *self = value * 0x10001;
    return value;
}
