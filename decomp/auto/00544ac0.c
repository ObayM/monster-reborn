#include "../decomp.h"

/* sets the mode field at +0x14 from an enum value, remapping 3 and 4 to 4 and 3 */
GAME_FN(0x544ac0, THISCALL, void, Obj_SetMode_544ac0, (uint8_t *self, uint32_t mode)) {
    switch (mode) {
    case 0: FIELD(uint32_t, self, 0x14) = 0; break;
    case 1: FIELD(uint32_t, self, 0x14) = 1; break;
    case 2: FIELD(uint32_t, self, 0x14) = 2; break;
    case 3: FIELD(uint32_t, self, 0x14) = 4; break;
    case 4: FIELD(uint32_t, self, 0x14) = 3; break;
    default: break;
    }
}
