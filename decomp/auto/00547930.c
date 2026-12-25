#include "../types/pad.h"

/* selects a device and drops whatever impl the pad had */
GAME_FN(0x547930, THISCALL, uint32_t, Pad_SetDevice, (Pad *self, uint32_t value)) {
    self->device = value;
    CALL(Pad_DropDevice, self);
    return 0;
}
