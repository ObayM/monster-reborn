#include "../decomp.h"

/* initializes a game entity after a (re)spawn: stores parameters, resets state, randomizes direction */
GAME_FN(0x46ae80, THISCALL, uint32_t, CardTile_SpiralTo, (uint8_t *self, uint32_t a1, uint32_t a2, uint32_t a3)) {
    FIELD(uint32_t, self, 0x64) = a1;
    FIELD(uint32_t, self, 0x68) = a2;
    FIELD(uint32_t, self, 0x20) = 2;
    FIELD(uint8_t, self, 0x84) = 1;
    FIELD(uint32_t, self, 0x5c) = FIELD(uint32_t, self, 0x54);
    FIELD(uint32_t, self, 0x60) = FIELD(uint32_t, self, 0x58);

    uint32_t r1 = CALL(Random_Next, 0x5f25e8);
    uint32_t r2 = CALL(Random_Next, 0x5f25e8);

    FIELD(uint32_t, self, 0x3c) = a3;
    FIELD(int32_t, self, 0x38) = (((r1 & 1) != 0) ? 1 : -1) * (int32_t)(r2 & 0x7f);
    FIELD(uint32_t, self, 0x40) = FIELD(uint32_t, self, 0x78);

    return CALL(CardTile_AimSpiral, self);
}
