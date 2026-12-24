#include "../decomp.h"

/* sets two flags and a field, then forwards the remaining args to two helpers on the sub-object at +0x48 */
GAME_FN(0x55d4f0, THISCALL, uint32_t, sub_55d4f0, (uint32_t self, uint32_t a, uint32_t b, uint32_t c, uint32_t d)) {
    FIELD(uint8_t, self, 0x44) = 1;
    FIELD(uint8_t, self, 0x45) = 1;
    FIELD(uint32_t, self, 0x6c) = a;
    CALL_THIS(0x55c350, self + 0x48, c, d, b);
    return CALL_THIS(0x55c320, self + 0x48);
}
