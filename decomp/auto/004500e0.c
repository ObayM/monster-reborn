#include "../decomp.h"

GAME_FN(0x4500e0, THISCALL, uint32_t, SpSummonEffect_Update, (uint8_t *self)) {
    uint32_t v = FIELD(uint32_t, self, 0x10) + 8u;
    FIELD(uint32_t, self, 0x10) = v;
    uint32_t c = ((int32_t)v <= 0x140) ? 1u : 0u;
    FIELD(uint8_t, self, 0x04) = (uint8_t)c;
    return (v & 0xffffff00u) | c;
}
