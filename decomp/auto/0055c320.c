#include "../decomp.h"

/* resets state fields and sets current value from one of two sources depending on flag at 0x1c */
GAME_FN(0x55c320, THISCALL, uint32_t, sub_55c320_55c320, (uint8_t *self)) {
    uint8_t flag = FIELD(uint8_t, self, 0x1c);
    FIELD(uint32_t, self, 0x14) = 0;
    FIELD(uint8_t, self, 0x18) = 0;
    FIELD(uint8_t, self, 0x19) = 0;
    FIELD(uint8_t, self, 0x1b) = 0;
    if (flag == 0) {
        uint32_t v = FIELD(uint32_t, self, 0x8);
        FIELD(uint32_t, self, 0x4) = v;
        return v;
    }
    FIELD(uint32_t, self, 0x4) = FIELD(uint32_t, self, 0x20);
    return 0;
}
