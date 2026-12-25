#include "../decomp.h"

/* Advances a timer/counter by 8 in most cases and sets a flag based on whether it stays below 0x180. */
GAME_FN(0x4877b0, THISCALL, int32_t, FusionMark_Update, (uint8_t *self)) {
    int32_t delta = (*(uint8_t *)(self + 0x10) != 0 ||
                     *(int32_t *)(self + 0x14) < 0x80) ? 8 : 0;
    uint32_t value = (uint32_t)*(int32_t *)(self + 0x14) + (uint32_t)delta;

    *(uint32_t *)(self + 0x14) = value;
    *(uint8_t *)(self + 4) = ((int32_t)value < 0x180) ? 1 : 0;
    return (int32_t)value;
}
