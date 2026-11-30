#include "../decomp.h"

/* stores two 32-bit values into this+0x14 and this+0x1c */
GAME_FN(0x41c030, THISCALL, void, SetFields_41c030, (uint32_t self, uint32_t a, uint32_t b)) {
    FIELD(uint32_t, self, 0x14) = a;
    FIELD(uint32_t, self, 0x1c) = b;
}
