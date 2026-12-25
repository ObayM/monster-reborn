#include "../decomp.h"

/* advances a ring index (mod 9) unless the stored head/tail indices are equal; returns pointer to slot */
GAME_FN(0x462fb0, THISCALL, uint32_t, UndoRing_StepForward, (uint32_t *self)) {
    int32_t eax = (int32_t)FIELD(uint32_t, self, 0xd8);
    int32_t edx = (int32_t)FIELD(uint32_t, self, 0xdc);
    if (edx == eax) {
        return 0;
    }
    eax = eax + 1;
    edx = eax % 9;
    FIELD(uint32_t, self, 0xd8) = (uint32_t)edx;
    return (uint32_t)((uint8_t *)self + (uint32_t)(edx * 3) * 8);
}
