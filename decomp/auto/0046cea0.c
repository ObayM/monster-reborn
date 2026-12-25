#include "../decomp.h"

/* sets a state field based on a flag, marks the object active, then notifies the sound system */
GAME_FN(0x46cea0, THISCALL, uint32_t, TrunkPanel_Toggle, (uint32_t self)) {
    if (FIELD(uint32_t, self, 0x104) == 0) {
        FIELD(uint32_t, self, 0x100) = 1;
    } else {
        FIELD(uint32_t, self, 0x100) = 2;
    }
    FIELD(uint8_t, self, 0x108) = 1;
    return CALL(Sound_Play, 0x10000010, 0);
}
