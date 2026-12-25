#include "../decomp.h"

/* computes a scaled value from fields relative to a pointer-adjusted base */
GAME_FN(0x492010, THISCALL, int32_t, DShowReader_SecondsToBytes, (uint32_t self, uint32_t multiplier)) {
    uint32_t delta = FIELD(uint32_t, (void *)(uintptr_t)(self - 4), 0);
    uint32_t base = self - delta;
    uint32_t value = (uint32_t)FIELD(uint16_t, (void *)(uintptr_t)(base - 0x2c), 0);
    value *= FIELD(uint32_t, (void *)(uintptr_t)(base - 0x34), 0);
    value *= multiplier;
    return (int32_t)value;
}
