#include "../decomp.h"

/* constructor-like initializer: zeroes fields, stores two params and 4 values from param_4, sets up a critical section */
GAME_FN(0x401000, THISCALL, uint32_t, sub_401000, (uint8_t *self, uint32_t param_2, uint32_t param_3, uint32_t *param_4)) {
    uint32_t counter;
    int i;

    for (i = 0; i < 7; i++) {
        FIELD(uint32_t, self, 0x254 + i * 4) = 0;
    }

    counter = GAME_VAR(uint32_t, 0x5eb420) + 1;
    GAME_VAR(uint32_t, 0x5eb420) = counter;
    FIELD(uint32_t, self, 0x268) = counter;
    FIELD(uint32_t, self, 0x0) = 0x5da350;
    GAME_VAR(uint32_t, 0x5f23d0) = (uint32_t)(uintptr_t)self;
    FIELD(uint32_t, self, 0x38) = param_2;
    FIELD(uint32_t, self, 0x3c) = param_3;
    FIELD(uint32_t, self, 0x4) = 0;

    FIELD(uint32_t, self, 0x20) = param_4[0];
    FIELD(uint32_t, self, 0x24) = param_4[1];
    FIELD(uint32_t, self, 0x28) = param_4[2];
    FIELD(uint32_t, self, 0x34) = 0;
    FIELD(uint32_t, self, 0x2c) = param_4[3];

    FIELD(uint32_t, self, 0x280) = 0;
    FIELD(uint32_t, self, 0x284) = 0;
    FIELD(uint32_t, self, 0x274) = 0;
    FIELD(uint32_t, self, 0x44) = 0;
    FIELD(uint32_t, self, 0x27c) = 0;
    FIELD(uint32_t, self, 0x290) = 0;
    FIELD(uint32_t, self, 0x294) = 0;
    FIELD(uint32_t, self, 0x298) = 0;
    FIELD(uint32_t, self, 0x29c) = 0;

    FIELD(uint32_t, self, 0x40) = 0;
    CALL(Mbsncpy_5c31a0, (uint32_t)(uintptr_t)(self + 0x14c), 0x5f23d4, 0x103);
    CALL_STD(GAME_VAR(uint32_t, 0x5da1b8), (uint32_t)(uintptr_t)(self + 8));

    for (i = 0; i < 7; i++) {
        FIELD(uint32_t, self, 0x254 + i * 4) = 0;
    }
    FIELD(uint32_t, self, 0x26c) = (uint32_t)(uintptr_t)(self + 0x254);
    return (uint32_t)(uintptr_t)self;
}
