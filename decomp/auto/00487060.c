#include "../decomp.h"

GAME_FN(0x487060, THISCALL, uint32_t, sub_487060, (uint8_t *self)) {
    uint32_t oldValue = FIELD(uint32_t, self, 0x14);
    uint32_t step;

    if ((FIELD(uint8_t, self, 0x10) != 0) || ((int32_t)oldValue < 0x80))
        step = 1;
    else
        step = 0;

    uint32_t newValue = oldValue + (step << 3);
    FIELD(uint32_t, self, 0x14) = newValue;
    FIELD(uint8_t, self, 0x4) = ((int32_t)newValue <= 0x180) ? 1 : 0;

    if (newValue == 0x88)
        return CALL_CDECL(0x5c03d0, 0x1000000c, 0);
    return newValue;
}
