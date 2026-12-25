#include "../decomp.h"

GAME_FN(0x44f9f0, THISCALL, uint32_t, SummonEffect_Update, (uint8_t *self)) {
    uint32_t v = *(uint32_t *)(self + 0x10) + 8u;
    *(uint32_t *)(self + 0x10) = v;
    uint8_t b = ((int32_t)v <= 0x100) ? 1 : 0;
    *(uint8_t *)(self + 0x4) = b;
    return (v & 0xFFFFFF00u) | b;
}
