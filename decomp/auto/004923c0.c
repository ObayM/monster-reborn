#include "../decomp.h"

/* computes an adjusted object pointer from the stored offset-to-top and reads a field at -0x10 */
GAME_FN(0x4923c0, THISCALL, uint32_t, PcmReader_GetWaveFormat, (void *self)) {
    uint32_t delta = *(uint32_t *)((uint8_t *)self - 4);
    uint8_t *adjusted = (uint8_t *)((uint32_t)(uintptr_t)self - delta);
    return *(uint32_t *)(adjusted - 0x10);
}
