#include "../decomp.h"

/* packs a 5-bit value from the low byte of param into a 16-bit field, replicating the 11-bit raw field twice */
GAME_FN(0x4ee670, THISCALL, void, PixelPair565_SetRed, (uint32_t *self, uint32_t param)) {
    uint32_t v = (((param & 0xf8u) << 8) | (*self & 0x7ffu));
    *self = (v << 16) + v;
}
