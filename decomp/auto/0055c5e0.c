#include "../decomp.h"

GAME_FN(0x55c5e0, THISCALL, uint32_t, sub_55c5e0, (uint32_t *self, uint32_t value)) {
    FIELD(uint32_t, self, 0x14) = 2;
    FIELD(uint32_t, self, 0x18) = value;
    return value;
}
