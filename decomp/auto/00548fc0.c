#include "../decomp.h"

/* returns a flag byte at an index derived from field +0x04 and an argument, preserving the index's upper 24 bits in the return value */
GAME_FN(0x548fc0, THISCALL, uint32_t, Buttons_IsDown, (uint8_t *self, uint32_t index)) {
    uint32_t i = (FIELD(uint32_t, self, 0x04) << 8) + index;
    uint32_t flag = (*(uint8_t *)((uint32_t)self + i + 8) != 0) ? 1u : 0u;
    return (i & 0xffffff00u) | flag;
}
