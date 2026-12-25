#include "../decomp.h"

/* builds a 565 pixel from param's red bits and the pair's low 11 bits, then writes it to both halves */
GAME_FN(0x4ee670, THISCALL, void, PixelPair565_SetRed, (uint32_t *self, uint32_t param)) {
    uint32_t pixel = ((param & 0xf8) << 8) | (*self & 0x7ff);
    *self = (pixel << 16) + pixel;
}
