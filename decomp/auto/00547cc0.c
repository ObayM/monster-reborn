#include "../decomp.h"

/* stores a value at offset 0x224, then reinitializes related state */
GAME_FN(0x547cc0, THISCALL, uint32_t, Joystick_SetDevice, (uint8_t *self, uint32_t value)) {
    FIELD(uint32_t, self, 0x224) = value;
    CALL(Duel_CanViewAll);
    return CALL(Joystick_Init, self);
}
