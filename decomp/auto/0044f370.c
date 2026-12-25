#include "../decomp.h"

/* Adds 12 to a counter and records whether the signed result is at most 0x100. */
GAME_FN(0x44f370, THISCALL, uint32_t, SetEffect_Update, (uint8_t *self)) {
    uint32_t value = *(uint32_t *)(self + 0x10) + 0x0c;
    uint8_t flag = (int32_t)value <= 0x100;

    *(uint32_t *)(self + 0x10) = value;
    *(uint8_t *)(self + 0x04) = flag;

    return (value & 0xffffff00u) | (uint32_t)flag;
}
