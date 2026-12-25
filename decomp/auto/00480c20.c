#include "../decomp.h"

/* advances a state-dependent counter at +0xa4 */
GAME_FN(0x480c20, THISCALL, uint32_t, PhaseName_Update, (uint8_t *self)) {
    uint32_t state = FIELD(uint32_t, self, 0xa0);
    if (state == 0xffffffffu)
        return state;
    if (state == 3) {
        uint32_t v = FIELD(uint32_t, self, 0xa4);
        if ((int32_t)v >= 0x40 && (int32_t)v < 0x80) {
            FIELD(uint32_t, self, 0xa4) = v + 4;
            return v + 4;
        }
        FIELD(uint32_t, self, 0xa4) = v + 8;
        return v;
    }
    FIELD(uint32_t, self, 0xa4) = FIELD(uint32_t, self, 0xa4) + 8;
    return state;
}
