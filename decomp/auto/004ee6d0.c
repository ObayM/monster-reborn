#include "../decomp.h"

/* updates a 16-bit packed field: low 5 bits from (arg & 0xff) >> 3, rest kept, duplicated into both halves */
GAME_FN(0x4ee6d0, THISCALL, void, PixelPair565_SetBlue, (uint32_t *self, uint32_t param)) {
    uint32_t v = ((param & 0xff) >> 3) | (*self & 0xffe0);
    *self = (v << 16) + v;
}
