#include "../decomp.h"

/* Combines six bits from the parameter with selected bits of the dword and replicates the low 16 bits */
GAME_FN(0x4ee6a0, THISCALL, uint32_t, PixelPair565_SetGreen, (uint32_t *self, uint32_t param)) {
    uint32_t combined = ((param & 0xfc) << 3) | (*self & 0xf81f);
    *self = (combined << 16) + combined;
    return combined;
}
