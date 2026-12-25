#include "../decomp.h"

/* Scales a 32-bit argument by 1000 and divides it by a divisor obtained through a self-relative object pointer */
GAME_FN(0x491950, THISCALL, uint64_t, AcmReader_BytesToMs, (uint8_t *self, uint32_t value)) {
    uint32_t rel = (uint32_t)(uintptr_t)self - *(uint32_t *)(self - 4);
    uint32_t obj = *(uint32_t *)((uint8_t *)(uintptr_t)rel - 0x3c);
    uint32_t divisor = *(uint32_t *)((uint8_t *)(uintptr_t)obj + 8);
    uint64_t dividend = (uint64_t)value * 1000u;
    return dividend / (uint64_t)divisor;
}
