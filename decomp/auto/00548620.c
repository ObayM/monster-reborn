#include "../decomp.h"

/* stores a value at this+0x214 and invokes the update routine on this */
GAME_FN(0x548620, THISCALL, uint32_t, DirectPad_SetButtonCount, (uint8_t *self, uint32_t value)) {
    FIELD(uint32_t, self, 0x214) = value;
    CALL(DirectPad_Release, self);
    return 0;
}
