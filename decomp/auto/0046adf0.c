#include "../decomp.h"

/* resets two fields and copies two colours/values, then tail-calls the frame update at CardTile_AimBounce */
GAME_FN(0x46adf0, THISCALL, uint32_t, CardTile_Bounce, (uint8_t *self)) {
    FIELD(uint32_t, self, 0x20) = 1;
    FIELD(uint8_t, self, 0x84) = 1;
    FIELD(uint32_t, self, 0x60) = FIELD(uint32_t, self, 0x58);
    FIELD(uint32_t, self, 0x5c) = FIELD(uint32_t, self, 0x54);
    return CALL(CardTile_AimBounce, self);
}
