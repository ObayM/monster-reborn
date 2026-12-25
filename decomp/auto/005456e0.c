#include "../decomp.h"

/* initializes a timing/rate object: resets state, sets rate and derives a period from it */
GAME_FN(0x5456e0, THISCALL, void, Pace_Init, (uint32_t *self, uint32_t rate)) {
    CALL(Pace_Reset, self);
    CALL(Pace_ClearSlept, self);
    FIELD(uint32_t, self, 0x11c) = 0;
    FIELD(uint32_t, self, 0x14) = 0;
    FIELD(uint32_t, self, 0x118) = 0;
    FIELD(uint32_t, self, 0x0) = rate;
    if (rate != 0) {
        FIELD(uint32_t, self, 0xc) = 0;
        FIELD(uint32_t, self, 0x4) = 0x3e80000u / rate;
    }
}
