#include "../decomp.h"

/* returns a duration-based value scaled by a field at (this - *(this-4) - 0x30) */
GAME_FN(0x491920, THISCALL, int32_t, AcmReader_MsToBytes, (uint8_t *self, int32_t value)) {
    uint32_t base = (uint32_t)(uintptr_t)self - *(uint32_t *)(self - 4);
    int32_t scaled = value / 1000;
    int32_t multiplier = *(int32_t *)(uintptr_t)(base - 0x30);
    return (int32_t)((uint32_t)scaled * (uint32_t)multiplier);
}
