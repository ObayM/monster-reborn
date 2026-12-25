#include "../decomp.h"

/* stores a value at this+0x228 then notifies the object (probably a setter + refresh) */
GAME_FN(0x548640, THISCALL, uint32_t, DirectPad_SetDevice, (uint8_t *self, uint32_t value)) {
    FIELD(uint32_t, self, 0x228) = value;
    CALL(DirectPad_Release, self);
    return 0;
}
