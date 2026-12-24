#include "../decomp.h"

/* advances a counter, clamping it down to 1 if it reaches 1 or more; clears a flag and resets two fields when it stays below 1 */
GAME_FN(0x4753f0, THISCALL, int32_t, Counter_IncClamp_4753f0, (uint8_t *self)) {
    int32_t eax = FIELD(int32_t, self, 0xbc) + 1;
    if (eax >= 1) {
        eax = 1;
    }
    FIELD(int32_t, self, 0xbc) = eax;
    if (eax < 1) {
        FIELD(uint32_t, self, 0xc4) = 1;
        FIELD(uint32_t, self, 0xc0) = 0;
        FIELD(uint8_t, self, 0x04) = 0;
        return 0;
    }
    FIELD(uint8_t, self, 0x04) = 0;
    return eax;
}
