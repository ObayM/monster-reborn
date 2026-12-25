#include "../decomp.h"

/* Swaps the values 3 and 4 before storing. */
GAME_FN(0x544ac0, THISCALL, void, Font_SetQuality, (uint8_t *self, uint32_t mode)) {
    switch (mode) {
    case 0: FIELD(uint32_t, self, 0x14) = 0; break;
    case 1: FIELD(uint32_t, self, 0x14) = 1; break;
    case 2: FIELD(uint32_t, self, 0x14) = 2; break;
    case 3: FIELD(uint32_t, self, 0x14) = 4; break;
    case 4: FIELD(uint32_t, self, 0x14) = 3; break;
    default: break;
    }
}
